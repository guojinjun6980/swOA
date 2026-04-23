/*
    single core group gemm
*/
#include <iostream>
#include <memory>
#include <athread.h>
#include <mpi.h>
#include "ecnu_args.h"
#include "ecnu_summa.h"
#include "ecnu_scggemm.h"

#define USE_BLAS 1
// #define TRANSPOSE_BY_MPE
#define TRANSPOSE_BY_CPE
// #define PADDING_BY_MPE
#define USE_CPES

typedef struct timeval TIME_T;
#define MARK_TIME(t) gettimeofday(&t, NULL)
#define DIFF_TIME(start, end) ((end.tv_sec-start.tv_sec)*1e3+(end.tv_usec-start.tv_usec)*1e-3) // ms

extern "C" {
    extern void sgemm_(char *transa, char *transb, int *m, int *n, int *k, float *alpha, float *a, int *lda, float *b, int *ldb, float *beta, float *c, int *ldc);
    void SLAVE_FUN(igemm_bcast)();
    void SLAVE_FUN(sgemm_bcast)();
    void SLAVE_FUN(sgemm_bcast_and_transpose)();
    void SLAVE_FUN(sgemm_bcast_transpose_padding)();
    void SLAVE_FUN(dgemm_bcast)();
    void SLAVE_FUN(f_sgemm)();
    void SLAVE_FUN(f_sgemm_padding)();
    
    // void SLAVE_FUN(dgemm_bcast_and_transpose)();
    // float* s_omatcpy(char* ordering, char* transpose, float alpha, int m, int n, float* mat_a, int lda);
    // double* d_omatcpy(char* ordering, char* transpose, double alpha, int m, int n, double* mat_a, int lda);
}

// 矩阵转置
template <typename T>
void transpose(const T* src, T* dest, int row, int col) {
    for (int j = 0; j < col; ++j) {
        for (int i = 0; i < row; ++i) {
            dest[i * col + j] = src[j * row + i];
        }
    }
    // float alpha = 1.0;
    // dest = s_omatcpy('C', 'T', alpha, col, row, src, row);
}

template <typename T>
void mpe_matrix_multipilication(const T* A, const T* B, T* C, int M, int N, int K) {
    std::cout << "Using mpe_matrix_multipilication..." << std::endl;
    for (int k = 0; k < K; ++k) {
        for (int i = 0; i < M; ++i) {
            T tmp_A = A[i * K + k];
            for (int j = 0; j < N; ++j) {
                C[i * N + j] += tmp_A * B[k * N + j];
            }
        }
    }
}

// 这个函数没有必要，只要在从核中开辟padding的空间，只dma读取非padding的数据即可
template <typename T>
void padding_zero(const T* src, T* dest, int M, int N, int newM, int newN, int use_master) {
    if (use_master) {
        int i;
        for (i = 0; i < M; ++i) {
            memcpy(dest + i * newN, src + i * N, N * sizeof(T));
            memset(dest + i * newN + N, 0, (newN - N)* sizeof(T));
        }
        for (; i < newM; i++) {
            memset(dest + i * newN, 0, newN * sizeof(T));
        }
    // } else {
    //     swpex_mmPara para;
    //     para.src = src;
    //     para.dest = dest;
    //     para.M = M;
    //     para.N = N;
    //     para.newM = newM;
    //     para.newN = newN;
    //     athread_spawn_cgs(s_padding_zero, &para);
    //     athread_join_cgs();
    }
}

template <typename T>
void f_padding_zero(const T* src, T* dest, int M, int N, int newM, int newN, int use_master) {
    if (use_master) {
        int i;
        for (i = 0; i < N; ++i) {
            memcpy(dest + i * newM, src + i * M, M * sizeof(T));
            memset(dest + i * newM + M, 0, (newM - M)* sizeof(T));
        }
        for (; i < newN; i++) {
            memset(dest + i * newM, 0, newM * sizeof(T));
        }
    }
}

template <typename T>
void padding_restore(const T* src, T* dest, int M, int N, int newM, int newN, int use_master) {
    if (use_master) {
        int i;
        for (i = 0; i < M; ++i) {
            memcpy(dest + i * N, src + i * newN, N  * sizeof(T));
        }
    // } else {
    //     swpex_mmPara para;
    //     para.src = src;
    //     para.dest = dest;
    //     para.M = M;
    //     para.N = N;
    //     para.newM = newM;
    //     para.newN = newN;
    //     athread_spawn_cgs(s_padding_restore, &para);
    //     athread_join_cgs();
    }
}

template <typename T>
void f_padding_restore(const T* src, T* dest, int M, int N, int newM, int newN, int use_master) {
    if (use_master) {
        int i;
        for (i = 0; i < N; ++i) {
            memcpy(dest + i * M, src + i * newM, M  * sizeof(T));
        }
    }
}

// 针对不同数据类型、不同形状的矩阵
// 可能需要进一步细化此函数的划分
void get_block_size(int *blockSize, int len) {
    if (len / 1024 > 0) {
        *blockSize = 512;
    } else if (len / 768 > 0) {
        *blockSize = 384;
    } else if (len / 512 > 0) {
        *blockSize = 512;
    } else if (len / 384 > 0) {
        *blockSize = 384;
    } else if (len / 256 > 0) {
    // if (len / 256 > 0) {
        *blockSize = 256;
    } else if (len / 128 > 0) {
        *blockSize = 128;
    } else if (len / 64 > 0) {
        *blockSize = 64;
    } else {
        *blockSize = 64;
    }
}

// 针对不同数据类型、不同形状的矩阵
// 可能需要进一步细化此函数的划分
void get_kernel_type(int *kerneltype, int block_K) {
    if (block_K == 512) {
        *kerneltype = 64;
    } else if (block_K == 384) {
        *kerneltype = 16;
    } else if (block_K == 256) {
        *kerneltype = 32;
    } else if (block_K == 128) {
        *kerneltype = 16;
    } else if (block_K == 64) {
        *kerneltype = 8;
    } else {
        *kerneltype = 8;
    }
}

void get_padding_size(int *newLen, int blockSize, int len) {
    if (len % blockSize == 0) {
        *newLen = len;
    } else {
        *newLen = (len / blockSize + 1) * blockSize;
    }
}

template <typename T>
void scggemm(MPI_Comm comm, T* A_f, T* B_f, T* C_f, int M, int N, int K) {
    TIME_T st, ed;
    float prep_time = 0.0, cpe_time = 0.0;

    MARK_TIME(st);
    int size, rank;
    MPI_Comm_size(comm, &size);
    MPI_Comm_rank(comm, &rank);
    
    if (USE_BLAS) {
        char transa = 'N';
        char transb = 'N';
        float alpha = 1.0;
        float beta = 0.0;
        float* A = A_f;
        float* B = B_f;
        float* C = C_f;
        MARK_TIME(st);
        sgemm_(&transa, &transb, &M, &N, &K, &alpha, A, &M, B, &K, &beta, C, &M);
        MARK_TIME(ed);
        cpe_time = DIFF_TIME(st, ed);
    }
    else {
    // for (int pid = 0; pid < 64; ++pid) {
    // MPI_Barrier(comm);
    // if (rank == pid) {
    // printf("pid %d\n", rank);

    // 使用主核进行矩阵转置，需要在主存开辟空间用于存储转置后的矩阵
#ifdef TRANSPOSE_BY_MPE
    std::unique_ptr<T> _A(new T[M * K]);
    std::unique_ptr<T> _B(new T[K * N]);
    std::unique_ptr<T> _C(new T[M * N]);
    T* A = _A.get();
    T* B = _B.get();
    T* C = _C.get();
    transpose<T>(A_f, A, M, K);
    transpose<T>(B_f, B, K, N);
    transpose<T>(C_f, C, M, N);
    // std::cout << "Original Matrix A data in memory: " << std::endl;
    // for (int i = 0; i < M * K; ++i) std::cout << A_f[i] << " ";
    // std::cout << std::endl;
    // std::cout << "Logical Fortran matrix: " << std::endl;
    // for (int i = 0; i < M; ++i) {
    //     for (int j = 0; j < K; ++j) {
    //         std::cout << A_f[j * M + i] << " ";
    //     }
    //     std::cout << std::endl;
    // }
    // std::cout << "Transposed matrix A data in memory: " << std::endl;
    // for (int i = 0; i < M * K; ++i) std::cout << A[i] << " ";
    // std::cout << std::endl;
    // std::cout << "Logical C matrix: " << std::endl;
    // for (int i = 0; i < M; ++i) {
    //     for (int j = 0; j < K; ++j) {
    //         std::cout << A[i * K + j] << " ";
    //     }
    //     std::cout << std::endl;
    // }
#endif // TRANSPOSE_BY_MPE

    // 从核计算时进行矩阵转置，主核部分保留Fortran格式
#ifdef TRANSPOSE_BY_CPE
    T* A = A_f;
    T* B = B_f;
    T* C = C_f;
#endif // TRANSPOSE_BY_CPE

    // 使用纯主核计算
#ifndef USE_CPES
    mpe_matrix_multipilication(A, B, C, M, N, K);
    transpose<T>(C, C_f, N, M);
    return;
#endif

    gemm_args_slave arg;
    arg.alpha = 1.0;                    // 暂时直接设置为1（待调整！）
    arg.beta = 0.0;                     // 暂时直接设置为0（待调整！）
    int block_M, block_N, block_K;      // 核组内矩阵分块大小
    int kernel_type;                    // 计算核心的类型
    get_block_size(&block_M, M);
    get_block_size(&block_N, N);
    get_block_size(&block_K, K);
    get_kernel_type(&kernel_type, block_K);
    int unaligned = 0;
    T *newA, *newB, *newC;
    int newM, newN, newK;
    // 如果矩阵尺寸不规整则进行padding
    if (M % block_M != 0 || N % block_N != 0 || K % block_K != 0) {
        unaligned = 1;
        get_padding_size(&newM, block_M, M);
        get_padding_size(&newN, block_N, N);
        get_padding_size(&newK, block_K, K);
        // std::unique_ptr<T> _newA(new T[newM * newK]);
        // std::unique_ptr<T> _newB(new T[newK * newN]);
        // std::unique_ptr<T> _newC(new T[newM * newN]);
        // newA = _newA.get();
        // newB = _newB.get();
        // newC = _newC.get();
#ifdef PADDING_BY_MPE
        newA = new T[newM * newK];
        newB = new T[newK * newN];
        newC = new T[newM * newN];
#ifdef TRANSPOSE_BY_MPE
        padding_zero(A, newA, M, K, newM, newK, 1);
        padding_zero(B, newB, K, N, newK, newN, 1);
        padding_zero(C, newC, M, N, newM, newN, 1);
#endif // TRANSPOSE_BY_MPE
#ifdef TRANSPOSE_BY_CPE
        f_padding_zero(A, newA, M, K, newM, newK, 1);
        f_padding_zero(B, newB, K, N, newK, newN, 1);
        f_padding_zero(C, newC, M, N, newM, newN, 1);
#endif // TRANSPOSE_BY_CPE
#else
        arg.pad_M = newM;
        arg.pad_N = newN;
        arg.pad_K = newK;
#endif // PADDING_BY_MPE
        // printf("newM = %d, newN = %d, newK = %d\n", newM, newN, newK);
    }
    // printf("block_M = %d, block_N = %d, block_K = %d\n", block_M, block_N, block_K);
    // printf("kernel_type = %d\n", kernel_type);
#ifdef PADDING_BY_MPE
    if (unaligned) {
        arg.sub_A = newA;
        arg.sub_B = newB;
        arg.sub_C = newC;
        arg.sub_M = newM;
        arg.sub_N = newN;
        arg.sub_K = newK;
    } else {
        arg.sub_A = A;
        arg.sub_B = B;
        arg.sub_C = C;
        arg.sub_M = M;
        arg.sub_N = N;
        arg.sub_K = K;
    }
#else
    // if (rank == 0) {
    //     std::cout << "RANK " << rank << " sub_M = " << M << " sub_N = " << N << " sub_K = " << K << std::endl;
    //     std::cout << "pad_M = " << arg.pad_M << " pad_N = " << arg.pad_N << " pad_K = " << arg.pad_K << std::endl;
    //     std::cout << "block_M = " << block_M << " block_N = " << block_N << " block_K = " << block_K << std::endl;
    // }
    arg.sub_A = A;
    arg.sub_B = B;
    arg.sub_C = C;
    arg.sub_M = M;
    arg.sub_N = N;
    arg.sub_K = K;
#endif // PADDING_BY_MPE
    arg.block_M = block_M;
    arg.block_N = block_N;
    arg.block_K = block_K;
    arg.kernel_type = kernel_type;
    MARK_TIME(ed);
    prep_time = DIFF_TIME(st, ed);

    MARK_TIME(st);
    if (std::is_same<T, int>::value) {

#ifdef TRANSPOSE_BY_MPE
        athread_spawn(slave_sgemm_bcast, &arg);
#endif // TRANSPOSE_BY_MPE

#ifdef TRANSPOSE_BY_CPE
        athread_spawn(slave_f_sgemm_padding, &arg);
#endif // TRANSPOSE_BY_CPE

    }
    else if (std::is_same<T, float>::value) {
#ifdef PADDING_BY_MPE
#ifdef TRANSPOSE_BY_MPE
        athread_spawn(slave_sgemm_bcast, &arg);
#endif // TRANSPOSE_BY_MPE

#ifdef TRANSPOSE_BY_CPE
        athread_spawn(slave_sgemm_bcast_and_transpose, &arg);
#endif // TRANSPOSE_BY_CPE

#else
        // if (rank == 0) std::cout << "Calling sgemm_bcast_transpose_padding ... " << std::endl;
        // athread_spawn(slave_sgemm_bcast_transpose_padding, &arg);
        // if (rank == 0) std::cout << "Calling slave_f_sgemm_padding ... " << std::endl;
        if  (unaligned) athread_spawn(slave_f_sgemm_padding, &arg);
        else athread_spawn(slave_f_sgemm, &arg);
#endif // PADDING_BY_MPE
    }
    else if (std::is_same<T, double>::value) {
#ifdef TRANSPOSE_BY_MPE
        athread_spawn(slave_dgemm_bcast, &arg);
#endif // TRANSPOSE_BY_MPE

// #ifdef TRANSPOSE_BY_CPE
//         athread_spawn(slave_dgemm_bcast_and_transpose, &arg);
// #endif // TRANSPOSE_BY_CPE

    }
    athread_join();
    MARK_TIME(ed);
    cpe_time = DIFF_TIME(st, ed);

    MARK_TIME(st);
    // 将padding矩阵中有效数据赋值回真实矩阵
#ifdef PADDING_BY_MPE
    if (unaligned) {

#ifdef TRANSPOSE_BY_MPE
        padding_restore<T>(newC, C, M, N, newM, newN, 1);
#endif // TRANSPOSE_BY_MPE

#ifdef TRANSPOSE_BY_CPE
        f_padding_restore<T>(newC, C, M, N, newM, newN, 1);
#endif // TRANSPOSE_BY_CPE

        delete[] newA;
        delete[] newB;
        delete[] newC;
    }
#endif // PADDING_BY_MPE

#ifdef TRANSPOSE_BY_MPE
    transpose<T>(C, C_f, N, M);
#endif // TRANSPOSE_BY_MPE
    MARK_TIME(ed);
    prep_time = DIFF_TIME(st, ed);

    // }
    // }
    
    }

    float max_prep_time = prep_time, max_cpe_time = cpe_time;
    // if (size > 1) MPI_Reduce(&prep_time, &max_prep_time, 1, MPI_FLOAT, MPI_MAX, 0, comm);
    // if (size > 1) MPI_Reduce(&cpe_time, &max_cpe_time, 1, MPI_FLOAT, MPI_MAX, 0, comm);
    // if (rank == 0) {
    //     std::cout << "In SCGGEMM:" << std::endl;
    //     std::cout << "\tmax prep_time is " << max_prep_time << " ms" << "\tmax max_cpe_time is " << max_cpe_time << " ms" << std::endl;
    // }
}

// template void scggemm<int>(int* A, int* B, int* C, int M, int N, int K);
template void scggemm<float>(MPI_Comm comm, float* A, float* B, float* C, int M, int N, int K);
// template void scggemm<double>(double* A, double* B, double* C, int M, int N, int K);
