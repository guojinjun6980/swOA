#include <slave.h>
#include <stdio.h>
#include <math.h>
#include <simd.h>
#include <sys/time.h>
#include "ecnu_args.h"
#include "ecnu_sgemm.h"

typedef struct timeval TIME_T;
#define MARK_TIME(t) gettimeofday(&t, NULL)
#define DIFF_TIME(start, end) ((end.tv_sec-start.tv_sec)*1e3+(end.tv_usec-start.tv_usec)*1e-3) // ms

#define false 0
#define true 1
#define epsilon 1e-6

// 使用额外空间对任意矩阵转置
void transpose_extra(float *src, float *dest, int row, int col) {
    for (int j = 0; j < col; ++j) {
        for (int i = 0; i < row; ++i) {
            dest[i * col + j] = src[j * row + i];
        }
    }
}
// 针对方阵进行原地转置
void transpose(float *mat, int row, int col) {
    for (int i = 0; i < row; ++i) {
        for (int j = i + 1; j < col; ++j) {
            float temp = mat[i * col + j];
            mat[i * col + j] = mat[j * row + i];
            mat[j * row + i] = temp;
        }
    }
}

// 单精度naive计算核心
void kernel_smm_naive(float *A, float *B, float *C, int M, int N, int K) {
    int i, j, k;
    for (i = 0; i < M; ++i) {
        for (k = 0; k < K; ++k) {
            float cur_A = A[i * K + k];
            for (j = 0; j < N; ++j) {
                C[i * N + j] -= cur_A * B[k * N + j];
            }
        }
    }
}
// 双精度naive计算核心
void kernel_dmm_naive(double *A, double *B, double *C, int M, int N, int K) {
    int i, j, k;
    for (i = 0; i < M; ++i) {
        for (k = 0; k < K; ++k) {
            double cur_A = A[i * K + k];
            for (j = 0; j < N; ++j) {
                C[i * N + j] -= cur_A * B[k * N + j];
            }
        }
    }
}

// 使用8 * 8 * 8汇编调优计算核心
void kernel_mm_8(float *A, float *B, double *C, int M, int N, int K) {
    int i, j, k;
    for (i = 0; i < M; i += 8)
        for (j = 0; j < N; j += 8)
            for (k = 0; k < K; k += 8)
                sgemm_8_8_8(A + i * K + k, B + k * N + j, C + i * N + j, K, N);
}
// 使用8 * 16 * 8汇编调优计算核心
void kernel_mm_16(float *A, float *B, double *C, int M, int N, int K) {
    int i, j, k;
    for (i = 0; i < M; i += 8)
        for (j = 0; j < N; j += 8)
            for (k = 0; k < K; k += 16)
                sgemm_8_16_8(A + i * K + k, B + k * N + j, C + i * N + j, K, N);
}
// 使用8 * 32 * 8汇编调优计算核心
void kernel_mm_32(float *A, float *B, double *C, int M, int N, int K) {
    int i, j, k;
    for (i = 0; i < M; i += 8)
        for (j = 0; j < N; j += 8)
            for (k = 0; k < K; k += 32)
                sgemm_8_32_8(A + i * K + k, B + k * N + j, C + i * N + j, K, N);
}
// 使用8 * 64 * 8汇编调优计算核心
void kernel_mm_64(float *A, float *B, double *C, int M, int N, int K) {
    int i, j, k;
    for (i = 0; i < M; i += 8)
        for (j = 0; j < N; j += 8)
            for (k = 0; k < K; k += 64)
                sgemm_8_64_8(A + i * K + k, B + k * N + j, C + i * N + j, K, N);
}
// 调用汇编调优计算核心
void kernel_mm(float *A, float *B, double *C, int M, int N, int K, int kernel_type) {
    switch (kernel_type) {
    case 8:
        kernel_mm_8(A, B, C, M, N, K);
        break;
    case 16:
        kernel_mm_16(A, B, C, M, N, K);
        break;
    case 32:
        kernel_mm_32(A, B, C, M, N, K);
        break;
    case 64:
        kernel_mm_64(A, B, C, M, N, K);
        break;
    }
}

// 单精度矩阵乘法
// 输入、输出均为Fortran（列优先）存储格式
// 使用DMA行列广播、双缓冲、汇编调优计算核心，包含转置和padding
void f_sgemm_padding(gemm_args_slave_t para) {
    // TIME_T total_st, total_ed, calc_st, calc_ed, trans_st, trans_ed;
    // float calc_time = 0.0, trans_time = 0.0;
    // float reduce_buf[64];
    // MARK_TIME(total_st);

    int rid = _ROW;                         // 从核行号
    int cid = _COL;                         // 从核列号
    float *sub_A = (float *)para->sub_A;    // 核组内矩阵 subA
    float *sub_B = (float *)para->sub_B;    // 核组内矩阵 subB
    float *sub_C = (float *)para->sub_C;    // 核组内矩阵 subC
    int sub_M = para->sub_M;                // subA、subC 的行数
    int sub_N = para->sub_N;                // subB、subC 的列数
    int sub_K = para->sub_K;                // subA 的列数，subB 的行数
    int padding_M = para->pad_M;            // padding后的 subA、subC 的逻辑行数
    int padding_N = para->pad_N;            // padding后的 subB、subC 的逻辑列数
    int padding_K = para->pad_K;            // padding后的 subA 的逻辑列数，subB 的逻辑行数
    int block_M = para->block_M;            // 核组内 M 维分块大小
    int block_N = para->block_N;            // 核组内 N 维分块大小
    int block_K = para->block_K;            // 核组内 K 维分块大小
    int local_M = block_M / 8;              // 从核内 M 维分块大小
    int local_N = block_N / 8;              // 从核内 N 维分块大小
    int local_K = block_K / 8;              // 从核内 K 维分块大小
    int round_M = padding_M / block_M;      // M 维分块后需计算的轮次 
    int round_N = padding_N / block_N;      // N 维分块后需计算的轮次
    int round_K = padding_K / block_K;      // K 维分块后需计算的轮次
    int kernel_type = para->kernel_type;    // 使用的计算核心的类型
    int type1 = 0, type2 = 7;               // type1：主对角线从核；type2：副对角线从核
    int boundary_idx_M = sub_M / local_M;   // 核组内矩阵 M 维位于padding矩阵的边界位置
    int boundary_idx_N = sub_N / local_N;   // 核组内矩阵 N 维位于padding矩阵的边界位置
    int boundary_idx_K = sub_K / local_K;   // 核组内矩阵 K 维位于padding矩阵的边界位置
    int node_type = (cid ^ rid);            // 从核类型
    float alpha = para->alpha;
    float beta = para->beta;
    floatv8 valpha = alpha, vbeta = beta;
    int lenA = local_M * local_K * sizeof(float);
    int lenB = local_K * local_N * sizeof(float);
    int lenC = local_M * local_N * sizeof(float);
    int bsizeA = local_M * sizeof(float);
    int bsizeB = local_K * sizeof(float);
    int bsizeC = local_M * sizeof(float);
    int strideA = (sub_M - local_M) * sizeof(float);
    int strideB = (sub_K - local_K) * sizeof(float);
    int strideC = (sub_M - local_M) * sizeof(float);
    float *a_ldm = (float *)ldm_malloc(2 * lenA);
    float *b_ldm = (float *)ldm_malloc(2 * lenB);
    float *c_ldm = (float *)ldm_malloc(2 * lenC);
    float *dma_A = a_ldm;                       // 存储下一次计算所需 subA 数据
    float *rma_A = a_ldm + local_M * local_K;   // 存储当前计算所需 subA 数据
    float *dma_B = b_ldm;                       // 存储下一次计算所需 subB 数据
    float *rma_B = b_ldm + local_K * local_N;   // 存储当前计算所需 subB 数据
    float *dma_C = c_ldm;                       // 存储当前计算所需 subC 数据
    float *put_C = c_ldm + local_M * local_N;   // 存储完成计算待传回的 subC 数据
    double *c_ldm_new = (double *)ldm_malloc(local_M * local_N * sizeof(double));
    // memset(c_ldm_new, 0, local_M * local_N * sizeof(double));
    doublev8 zeros = 0;
    for (int i = 0; i < local_M * local_N; i += 8) simd_store(zeros, c_ldm_new + i);
    int idx_M = rid, idx_K = 0, idx_N = cid;    // 从核当前计算的位置
    athread_rply_t get_reply_A = 0, get_reply_B = 0, get_reply_C = 0, put_reply = 0;
    athread_rply_t rma_reply_A = 0, rma_reply_B = 0;
    int special_A = false, special_B = false;  // 标志本轮DMA数据传输是否需要特殊处理
    int condition_A;
    int local_M_boundary = sub_M - boundary_idx_M * local_M;
    int local_N_boundary = sub_N - boundary_idx_N * local_N;
    int local_K_boundary = sub_K - boundary_idx_K * local_K;
    int bsizeA_boundary = local_M_boundary * sizeof(float);
    int bsizeB_boundary = local_K_boundary * sizeof(float);
    int bsizeC_boundary = local_M_boundary * sizeof(float);
    int strideA_boundary = boundary_idx_M * local_M * sizeof(float);
    int strideB_boundary = boundary_idx_K * local_K * sizeof(float);
    int strideC_boundary = boundary_idx_M * local_M * sizeof(float);
    float *a_ldm_tmp = (float *)ldm_malloc(lenA);
    if (a_ldm_tmp == NULL) {
        printf("a_ldm_tmp malloc ERROR!!!\n");
        return;
    }
    float *b_ldm_tmp = (float *)ldm_malloc(lenB);
    if (b_ldm_tmp == NULL) {
        printf("b_ldm_tmp malloc ERROR!!!\n");
        return;
    }
    float *c_ldm_tmp = (float *)ldm_malloc(4);
    if (c_ldm_tmp == NULL) {
        printf("c_ldm_tmp malloc ERROR!!!\n");
        return;
    }
    float *pre_c_ldm_tmp = (float *)ldm_malloc(lenC);
    if (pre_c_ldm_tmp == NULL) {
        printf("pre_c_ldm_tmp malloc ERROR!!!\n");
        return;
    }

    // if (_MYID == 0) printf("boundary_idx_M = %d boundary_idx_N = %d boundary_idx_K = %d\n", boundary_idx_M, boundary_idx_N, boundary_idx_K);

    // 获取第一次计算所需数据
    CRTS_ssync_col();
    if (idx_K >= boundary_idx_K || idx_N >= boundary_idx_N) {
        special_B = true;
        if (node_type == type2) {
            if (idx_K > boundary_idx_K || idx_N > boundary_idx_N) {
                memset(dma_B, 0, lenB);
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else if (idx_K < boundary_idx_K) { // idx_K < boundary_idx_K && idx_N == boundary_idx_N
                int amount_tmp = local_K * local_N_boundary;
                int lenB_tmp = amount_tmp * sizeof(float);
                if (lenB_tmp > 0) athread_dma_get_stride(dma_B, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB, strideB);
                memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else if (idx_N < boundary_idx_N) { // idx_K == boundary_idx_K && idx_N < boundary_idx_N
                int amount_tmp = local_K_boundary * local_N;
                int lenB_tmp = amount_tmp * sizeof(float);
                memset(dma_B, 0, lenB);
                if (lenB_tmp > 0) {
                    athread_dma_get_stride(b_ldm_tmp, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                    for (int j = 0; j < local_N; ++j) {
                        memcpy(dma_B + j * local_K, b_ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                    }
                }
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else {  // idx_K == boundary_idx_K && idx_N == boundary_idx_N
                int amount_tmp = local_K_boundary * local_N_boundary;
                int lenB_tmp = amount_tmp * sizeof(float);
                memset(dma_B, 0, lenB);
                if (lenB_tmp > 0) {
                    athread_dma_get_stride(b_ldm_tmp, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                    for (int j = 0; j < local_N_boundary; ++j) {
                        memcpy(dma_B + j * local_K, b_ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                    }
                }
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
        }
    }
    else {
        if (node_type == type2) {
            athread_dma_col_ibcast_stride(dma_B, sub_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
        }
    }
    CRTS_ssync_row();
    if (idx_M >= boundary_idx_M || idx_K >= boundary_idx_K) {
        special_A = true;
        if (node_type == type1) {
            if (idx_M > boundary_idx_M || idx_K > boundary_idx_K) {
                condition_A = 0;
                memset(dma_A, 0, lenA);
                get_reply_A = 1;
                // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_K == boundary_idx_K
                condition_A = 1;
                int amount_tmp = local_M * local_K_boundary;
                int lenA_tmp = amount_tmp * sizeof(float);
                memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                if (lenA_tmp > 0) athread_dma_iget_stride(dma_A, sub_A + rid * local_M, lenA_tmp, bsizeA, strideA, &get_reply_A);
                else get_reply_A = 1;
                // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else if (idx_K < boundary_idx_K) { // idx_M == boundary_idx_M && idx_K < boundary_idx_K
                condition_A = 2;
                int amount_tmp = local_M_boundary * local_K;
                int lenA_tmp = amount_tmp * sizeof(float);
                memset(dma_A, 0, lenA);
                if (lenA_tmp > 0) {
                    athread_dma_iget_stride(a_ldm_tmp, sub_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary, &get_reply_A);
                    // for (int j = 0; j < local_K; ++j) {
                    //     memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                    // }
                }
                else get_reply_A = 1;
                // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                condition_A = 3;
                int amount_tmp = local_M_boundary * local_K_boundary;
                int lenA_tmp = amount_tmp * sizeof(float);
                memset(dma_A, 0, lenA);
                if (lenA_tmp > 0) {
                    athread_dma_iget_stride(a_ldm_tmp, sub_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary, &get_reply_A);
                    // for (int j = 0; j < local_K_boundary; ++j) {
                    //     memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                    // }
                }
                else get_reply_A = 1;
                // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
        }
    }
    else {
        if (node_type == type1) {
            // athread_dma_row_ibcast_stride(dma_A, sub_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
            athread_dma_iget_stride(dma_A, sub_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
        }
    }

    int pre_idx_M, pre_idx_N, pre_lenC_tmp;
    float *cur_A, *next_A, *cur_B, *next_B, *cur_C, *pre_C;
    for (int jj = 0; jj < round_N; ++jj) {
        pre_idx_M = idx_M;
        idx_M = rid;
        pre_idx_N = idx_N;
        if (jj > 0) idx_N += 8;
        for (int ii = 0; ii < round_M; ++ii) {
            if (ii > 0) {
                pre_idx_M = idx_M;
                idx_M += 8;
                pre_idx_N = idx_N;
            }
            idx_K = 0;
            pre_C = cur_C;                                          // 上一轮次计算的 subC 分块
            cur_C = sub_C + jj * sub_M * block_N + ii * block_M;    // 本轮次计算的 subC 分块

            for (int kk = 0; kk < round_K; ++kk) {
                cur_A = sub_A + kk * sub_M * block_K + ii * block_M;    // 定位到当前A大块
                cur_B = sub_B + jj * sub_K * block_N + kk * block_K;    // 定位到当前B大块
                int next_idx_M, next_idx_N, next_idx_K, *p_next_idx_K = &idx_K;
                if (kk < round_K - 1) {
                    next_A = sub_A + (kk + 1) * sub_M * block_K + ii * block_M;
                    next_idx_M = idx_M;
                    next_B = sub_B + jj * sub_K * block_N + (kk + 1) * block_K;
                    next_idx_N = idx_N;
                }
                else {
                    next_idx_K = 0;
                    p_next_idx_K = &next_idx_K;
                    if (ii < round_M - 1) {
                        next_A = sub_A + (ii + 1) * block_M;
                        next_idx_M = idx_M + 8;
                        next_B = sub_B + jj * sub_K * block_N;
                        next_idx_N = idx_N;
                    }
                    else {
                        next_A = sub_A;
                        next_idx_M = rid;
                        if (jj < round_N - 1) {
                            next_B = sub_B + (jj + 1) * sub_K * block_N;
                            next_idx_N = idx_N + 8;
                        }
                        else {
                            next_A = NULL;
                            next_B = NULL;
                            next_idx_N = -1;
                        }      
                    }
                }
                for (int i = 0; i < 8; ++i) {
                    athread_ssync_array();
                    ++idx_K;
                    float *temp;
                    temp = dma_A; dma_A = rma_A; rma_A = temp;
                    temp = dma_B; dma_B = rma_B; rma_B = temp;
                    
                    if (node_type == type1) {
                        athread_dma_wait_value(&get_reply_A, 1);
                        get_reply_A = 0;
                        if (special_A) {
                            if (condition_A == 2) {
                                for (int j = 0; j < local_K; ++j) {
                                    memcpy(rma_A + j * local_M, a_ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                }
                            }
                            else if (condition_A == 3) {
                                for (int j = 0; j < local_K_boundary; ++j) {
                                    memcpy(rma_A + j * local_M, a_ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                }
                            }
                        }
                        CRTS_rma_row_ibcast_other(rma_A, rma_A, lenA, &rma_reply_A, &rma_reply_A);
                    }
                    CRTS_ssync_row();
                    special_A = false;
                    if (i < 7) {
                        if (idx_M >= boundary_idx_M || idx_K >= boundary_idx_K) {
                            special_A = true;
                            if (node_type == type1) {
                                if (idx_M > boundary_idx_M || idx_K > boundary_idx_K) {
                                    condition_A = 0;
                                    memset(dma_A, 0, lenA);
                                    get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_K == boundary_idx_K
                                    condition_A = 1;
                                    int amount_tmp = local_M * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                                    if (lenA_tmp > 0) athread_dma_iget_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA, strideA, &get_reply_A);
                                    else get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (idx_K < boundary_idx_K) { // idx_M == boundary_idx_M && idx_K < boundary_idx_K
                                    condition_A = 2;
                                    int amount_tmp = local_M_boundary * local_K;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_iget_stride(a_ldm_tmp, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary, &get_reply_A);
                                        // for (int j = 0; j < local_K; ++j) {
                                        //     memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        // }
                                    }
                                    else get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                                    condition_A = 3;
                                    int amount_tmp = local_M_boundary * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_iget_stride(a_ldm_tmp, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary, &get_reply_A);
                                        // for (int j = 0; j < local_K_boundary; ++j) {
                                        //     memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        // }
                                    }
                                    else get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                            }
                        }
                        else {
                            if (node_type == type1) {
                                // athread_dma_row_ibcast_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                                athread_dma_iget_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                            }
                        }
                    }
                    else if (next_A != NULL) {
                        if (next_idx_M >= boundary_idx_M || *p_next_idx_K >= boundary_idx_K) {
                            special_A = true;
                            if (node_type == type1) {
                                if (next_idx_M > boundary_idx_M || *p_next_idx_K > boundary_idx_K) {
                                    condition_A = 0;
                                    memset(dma_A, 0, lenA);
                                    get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (next_idx_M < boundary_idx_M) { // next_idx_M < boundary_idx_M && *p_next_idx_K == boundary_idx_K
                                    condition_A = 1;
                                    int amount_tmp = local_M * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                                    if (lenA_tmp > 0) athread_dma_iget_stride(dma_A, next_A + rid * local_M, lenA_tmp, bsizeA, strideA, &get_reply_A);
                                    else get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (*p_next_idx_K < boundary_idx_K) { // next_idx_M == boundary_idx_M && *p_next_idx_K < boundary_idx_K
                                    condition_A = 2;
                                    int amount_tmp = local_M_boundary * local_K;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_iget_stride(a_ldm_tmp, next_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary, &get_reply_A);
                                        // for (int j = 0; j < local_K; ++j) {
                                        //     memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        // }
                                    }
                                    else get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else {  // next_idx_M == boundary_idx_M && *p_next_idx_K == boundary_idx_K
                                    condition_A = 3;
                                    int amount_tmp = local_M_boundary * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_iget_stride(a_ldm_tmp, next_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary, &get_reply_A);
                                        // for (int j = 0; j < local_K_boundary; ++j) {
                                        //     memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        // }
                                    }
                                    else get_reply_A = 1;
                                    // athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                            }
                        }
                        else {
                            if (node_type == type1) {
                                // athread_dma_row_ibcast_stride(dma_A, next_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                                athread_dma_iget_stride(dma_A, next_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                            }
                        }
                    }

                    if (kk == 0) {
                        if (rid == i && beta >= epsilon) {
                            if (idx_M >= boundary_idx_M || idx_N >= boundary_idx_N) {
                                if (idx_M > boundary_idx_M || idx_N > boundary_idx_N) {
                                    memset(dma_C, 0, lenC);
                                    get_reply_C = 1;
                                }
                                else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_N == boundary_idx_N
                                    int amount_tmp = local_M * local_N_boundary;
                                    int lenC_tmp = amount_tmp * sizeof(float);
                                    if (lenC_tmp > 0) athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC, strideC, &get_reply_C);
                                    else get_reply_C = 1;
                                }
                                else if (idx_N < boundary_idx_N) { // idx_M == boundary_idx_M && idx_N < boundary_idx_N
                                    int amount_tmp = local_M_boundary * local_N;
                                    int lenC_tmp = amount_tmp * sizeof(float);
                                    if (lenC_tmp > 0) {
                                        athread_dma_iget_stride(c_ldm_tmp, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC_boundary, strideC_boundary, &get_reply_C);
                                    }
                                    else get_reply_C = 1;
                                }
                                else {  // idx_M == boundary_idx_M && idx_N == boundary_idx_N
                                    int amount_tmp = local_M_boundary * local_N_boundary;
                                    int lenC_tmp = amount_tmp * sizeof(float);
                                    if (lenC_tmp > 0) {
                                        athread_dma_iget_stride(c_ldm_tmp, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC_boundary, strideC_boundary, &get_reply_C);
                                    }
                                    else get_reply_C = 1;
                                }
                            }
                            else {
                                athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC, bsizeC, strideC, &get_reply_C);
                            }
                        }
                        if (rid == 7 - i && (ii > 0 || jj > 0)) {
                            if (pre_idx_M >= boundary_idx_M || pre_idx_N >= boundary_idx_N) {
                                if (pre_idx_M > boundary_idx_M || pre_idx_N > boundary_idx_N) {
                                    put_reply = jj * round_M + ii;
                                }
                                else if (pre_idx_M < boundary_idx_M) { // pre_idx_M < boundary_idx_M && pre_idx_N == boundary_idx_N
                                    int amount_tmp = local_M * local_N_boundary;
                                    pre_lenC_tmp = amount_tmp * sizeof(float);
                                    if (pre_lenC_tmp > 0) athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, pre_lenC_tmp, bsizeC, strideC, &put_reply);
                                    else put_reply = jj * round_M + ii;
                                }
                                else if (pre_idx_N < boundary_idx_N) { // pre_idx_M == boundary_idx_M && pre_idx_N < boundary_idx_N
                                    int amount_tmp = local_M_boundary * local_N;
                                    pre_lenC_tmp = amount_tmp * sizeof(float);
                                    if (pre_lenC_tmp > 0) {
                                        for (int j = 0; j < local_N; ++j) {
                                            memcpy(pre_c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                                        }
                                        athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, pre_c_ldm_tmp, pre_lenC_tmp, bsizeC_boundary, strideC_boundary, &put_reply);
                                    }
                                    else put_reply = jj * round_M + ii;
                                }
                                else {  // pre_idx_M == boundary_idx_M && pre_idx_N == boundary_idx_K
                                    int amount_tmp = local_M_boundary * local_N_boundary;
                                    pre_lenC_tmp = amount_tmp * sizeof(float);
                                    if (pre_lenC_tmp > 0) {
                                        for (int j = 0; j < local_N_boundary; ++j) {
                                            memcpy(pre_c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                                        }
                                        athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, pre_c_ldm_tmp, pre_lenC_tmp, bsizeC_boundary, strideC_boundary, &put_reply);
                                    }
                                    else put_reply = jj * round_M + ii;
                                }
                            }
                            else {
                                athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
                            }
                        }
                    }

                    if (special_B) {
                        athread_rma_wait_value(&rma_reply_B, 1 + (node_type == type2));
                        rma_reply_B = 0;
                    }
                    else if (node_type == type2) {
                        athread_dma_wait_value(&get_reply_B, 1);
                        get_reply_B = 0;
                    }
                    CRTS_ssync_col();
                    special_B = false;
                    if (i < 7) {
                        if (idx_K >= boundary_idx_K || idx_N >= boundary_idx_N) {
                            special_B = true;
                            if (node_type == type2) {
                                if (idx_K > boundary_idx_K || idx_N > boundary_idx_N) {
                                    memset(dma_B, 0, lenB);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (idx_K < boundary_idx_K) { // idx_K < boundary_idx_K && idx_N == boundary_idx_N
                                    int amount_tmp = local_K * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    if (lenB_tmp > 0) athread_dma_get_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB, strideB);
                                    memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (idx_N < boundary_idx_N) { // idx_K == boundary_idx_K && idx_N < boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(b_ldm_tmp, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N; ++j) {
                                            memcpy(dma_B + j * local_K, b_ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else {  // idx_K == boundary_idx_K && idx_N == boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(b_ldm_tmp, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N_boundary; ++j) {
                                            memcpy(dma_B + j * local_K, b_ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                            }
                        }
                        else {
                            if (node_type == type2) {
                                athread_dma_col_ibcast_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB, bsizeB, strideB, &get_reply_B);
                            }
                        }
                    }
                    else if (next_B != NULL) {
                        if (*p_next_idx_K >= boundary_idx_K || next_idx_N >= boundary_idx_N) {
                            special_B = true;
                            if (node_type == type2) {
                                if (*p_next_idx_K > boundary_idx_K || next_idx_N > boundary_idx_N) {
                                    memset(dma_B, 0, lenB);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (*p_next_idx_K < boundary_idx_K) { // *p_next_idx_K < boundary_idx_K && next_idx_N == boundary_idx_N
                                    int amount_tmp = local_K * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    if (lenB_tmp > 0) athread_dma_get_stride(dma_B, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB, strideB);
                                    memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (next_idx_N < boundary_idx_N) { // *p_next_idx_K == boundary_idx_K && next_idx_N < boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(b_ldm_tmp, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N; ++j) {
                                            memcpy(dma_B + j * local_K, b_ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else {  // *p_next_idx_K == boundary_idx_K && next_idx_N == boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(b_ldm_tmp, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N_boundary; ++j) {
                                            memcpy(dma_B + j * local_K, b_ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                            }
                        }
                        else {
                            if (node_type == type2) {
                                athread_dma_col_ibcast_stride(dma_B, next_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
                            }
                        }
                    }

                    // 使用汇编调优的计算核心计算 local 矩阵乘法
                    athread_rma_wait_value(&rma_reply_A, 1);
                    rma_reply_A = 0;

                    // MARK_TIME(trans_st);
                    // transpose_extra(rma_A, a_ldm_tmp, local_M, local_K);
                    // transpose_extra(rma_B, b_ldm_tmp, local_K, local_N);
                    transpose(rma_A, local_M, local_K);     // 注意！仅适用方形矩阵
                    transpose(rma_B, local_K, local_N);     // 注意！仅适用方形矩阵
                    // MARK_TIME(trans_ed);
                    // trans_time += DIFF_TIME(trans_st, trans_ed);

                    // MARK_TIME(calc_st);
                    // kernel_mm(a_ldm_tmp, b_ldm_tmp, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    kernel_mm(rma_A, rma_B, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    // MARK_TIME(calc_ed);
                    // calc_time += DIFF_TIME(calc_st, calc_ed);

                    // SIMD处理 subC 分块的计算结果
                    if (kk == round_K - 1 && i == 7) {
                        floatv8 vsrc_f[4], vdst_f[4];
                        doublev8 vsrc_d[4];
                        double *src = c_ldm_new;
                        // float *dst = c_ldm_tmp;
                        float *dst = dma_C;
                        if (beta < epsilon) {
                            for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                                simd_load(vsrc_d[0], src);
                                simd_load(vsrc_d[1], src + 8);
                                simd_load(vsrc_d[2], src + 16);
                                simd_load(vsrc_d[3], src + 24);
                                vsrc_f[0] = vsrc_d[0];
                                vsrc_f[1] = vsrc_d[1];
                                vsrc_f[2] = vsrc_d[2];
                                vsrc_f[3] = vsrc_d[3];
                                vdst_f[0] = - vsrc_f[0];
                                vdst_f[1] = - vsrc_f[1];
                                vdst_f[2] = - vsrc_f[2];
                                vdst_f[3] = - vsrc_f[3];
                                simd_store(zeros, src);
                                simd_store(zeros, src + 8);
                                simd_store(zeros, src + 16);
                                simd_store(zeros, src + 24);
                                simd_store(vdst_f[0], dst);
                                simd_store(vdst_f[1], dst + 8);
                                simd_store(vdst_f[2], dst + 16);
                                simd_store(vdst_f[3], dst + 24);
                            }
                        }
                        else {
                            CRTS_rma_wait_value(&get_reply_C, 1);
                            get_reply_C = 0;
                            if (idx_M >= boundary_idx_M || idx_N >= boundary_idx_N) {
                                if (idx_M > boundary_idx_M || idx_N > boundary_idx_N) {
                                    // do nothing
                                }
                                else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_N == boundary_idx_N
                                    int amount_tmp = local_M * local_N_boundary;
                                    int lenC_tmp = amount_tmp * sizeof(float);
                                    if (lenC_tmp > 0) memset(dma_C + amount_tmp, 0, lenC - lenC_tmp);
                                    else memset(dma_C, 0, lenC);
                                }
                                else if (idx_N < boundary_idx_N) { // idx_M == boundary_idx_M && idx_N < boundary_idx_N
                                    int amount_tmp = local_M_boundary * local_N;
                                    int lenC_tmp = amount_tmp * sizeof(float);
                                    memset(dma_C, 0, lenC);
                                    if (lenC_tmp > 0) {
                                        for (int j = 0; j < local_N; ++j) {
                                            memcpy(dma_C + j * local_M, c_ldm_tmp + j * local_M_boundary, bsizeC_boundary);
                                        }
                                    }
                                }
                                else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                                    int amount_tmp = local_M_boundary * local_N_boundary;
                                    int lenC_tmp = amount_tmp * sizeof(float);
                                    memset(dma_C, 0, lenC);
                                    if (lenC_tmp > 0) {
                                        for (int j = 0; j < local_N_boundary; ++j) {
                                            memcpy(dma_C + j * local_M, c_ldm_tmp + j * local_M_boundary, bsizeC_boundary);
                                        }
                                    }
                                }
                            }
                            // MARK_TIME(trans_st);
                            // transpose_extra(dma_C, c_ldm_tmp, local_M, local_N);
                            transpose(dma_C, local_M, local_N);     // 注意！仅适用方形矩阵
                            // MARK_TIME(trans_ed);
                            // trans_time += DIFF_TIME(trans_st, trans_ed);
                            for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                                simd_load(vsrc_d[0], src);
                                simd_load(vsrc_d[1], src + 8);
                                simd_load(vsrc_d[2], src + 16);
                                simd_load(vsrc_d[3], src + 24);
                                simd_load(vdst_f[0], dst);
                                simd_load(vdst_f[1], dst + 8);
                                simd_load(vdst_f[2], dst + 16);
                                simd_load(vdst_f[3], dst + 24);
                                vsrc_f[0] = vsrc_d[0];
                                vsrc_f[1] = vsrc_d[1];
                                vsrc_f[2] = vsrc_d[2];
                                vsrc_f[3] = vsrc_d[3];
                                vdst_f[0] = vbeta * vdst_f[0] - valpha * vsrc_f[0];
                                vdst_f[1] = vbeta * vdst_f[1] - valpha * vsrc_f[1];
                                vdst_f[2] = vbeta * vdst_f[2] - valpha * vsrc_f[2];
                                vdst_f[3] = vbeta * vdst_f[3] - valpha * vsrc_f[3];
                                simd_store(zeros, src);
                                simd_store(zeros, src + 8);
                                simd_store(zeros, src + 16);
                                simd_store(zeros, src + 24);
                                simd_store(vdst_f[0], dst);
                                simd_store(vdst_f[1], dst + 8);
                                simd_store(vdst_f[2], dst + 16);
                                simd_store(vdst_f[3], dst + 24);
                            }
                        }

                        // MARK_TIME(trans_st);
                        // transpose_extra(c_ldm_tmp, dma_C, local_N, local_M);
                        transpose(dma_C, local_N, local_M);     // 注意！仅适用方形矩阵
                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        CRTS_dma_wait_value(&put_reply, jj * round_M + ii);
                        temp = dma_C; dma_C = put_C; put_C = temp;
                    }
                }
            }
        }
    }
    put_reply = 0;
    pre_idx_M = idx_M;
    pre_idx_N = idx_N;
    if (pre_idx_M >= boundary_idx_M || pre_idx_N >= boundary_idx_N) {
        if (pre_idx_M > boundary_idx_M || pre_idx_N > boundary_idx_N) {
            // do nothing
        }
        else if (pre_idx_M < boundary_idx_M) { // pre_idx_M < boundary_idx_M && pre_idx_N == boundary_idx_N
            int amount_tmp = local_M * local_N_boundary;
            int lenC_tmp = amount_tmp * sizeof(float);
            if (lenC_tmp > 0) athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC_tmp, bsizeC, strideC);
        }
        else if (pre_idx_N < boundary_idx_N) { // pre_idx_M == boundary_idx_M && pre_idx_N < boundary_idx_N
            int amount_tmp = local_M_boundary * local_N;
            int lenC_tmp = amount_tmp * sizeof(float);
            if (lenC_tmp > 0) {
                for (int j = 0; j < local_N; ++j) {
                    memcpy(pre_c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                }
                athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, pre_c_ldm_tmp, lenC_tmp, bsizeC_boundary, strideC_boundary);
            }
        }
        else {  // pre_idx_M == boundary_idx_M && pre_idx_N == boundary_idx_K
            int amount_tmp = local_M_boundary * local_N_boundary;
            int lenC_tmp = amount_tmp * sizeof(float);
            if (lenC_tmp > 0) {
                for (int j = 0; j < local_N_boundary; ++j) {
                    memcpy(pre_c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                }
                athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, pre_c_ldm_tmp, lenC_tmp, bsizeC_boundary, strideC_boundary);
            }
        }
    }
    else {
        athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC);
    }
    ldm_free(a_ldm, 2 * lenA);
    ldm_free(b_ldm, 2 * lenB);
    ldm_free(c_ldm, 2 * lenC);
    ldm_free(c_ldm_new, local_M * local_N * sizeof(double));
    ldm_free(a_ldm_tmp, lenA);
    ldm_free(b_ldm_tmp, lenB);
    ldm_free(c_ldm_tmp, 4);
    ldm_free(pre_c_ldm_tmp, lenC);

    // MARK_TIME(total_ed);
    // float total_time = DIFF_TIME(total_st, total_ed);
    // float max_total_time, max_calc_time, max_trans_time;
    // athread_redurt(&total_time, &max_total_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&calc_time, &max_calc_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&trans_time, &max_trans_time, 1, athread_float, OP_max, reduce_buf, 64);
    // if (_MYID == 0 && _CGN == 0) printf("IN CPEs:\n\tmax_total_time is %.2f ms,\tmax_calc_time is %.2f ms,\tmax_trans_time is %.2f ms.\n", max_total_time, max_calc_time, max_trans_time);
}

// 单精度矩阵乘法
// 输入、输出均为Fortran（列优先）存储格式
// 使用DMA行列广播、双缓冲、汇编调优计算核心，包含转置
void f_sgemm(gemm_args_slave_t para) {
    // TIME_T total_st, total_ed, calc_st, calc_ed, trans_st, trans_ed;
    // float calc_time = 0.0, trans_time = 0.0;
    // float reduce_buf[64];
    // MARK_TIME(total_st);

    int rid = _ROW;                         // 从核行号
    int cid = _COL;                         // 从核列号
    float *sub_A = (float *)para->sub_A;    // 核组内矩阵 subA
    float *sub_B = (float *)para->sub_B;    // 核组内矩阵 subB
    float *sub_C = (float *)para->sub_C;    // 核组内矩阵 subC
    int sub_M = para->sub_M;                // subA、subC 的行数
    int sub_N = para->sub_N;                // subB、subC 的列数
    int sub_K = para->sub_K;                // subA 的列数，subB 的行数
    int block_M = para->block_M;            // M 维分块大小
    int block_N = para->block_N;            // N 维分块大小
    int block_K = para->block_K;            // K 维分块大小
    int local_M = block_M / 8;              // 从核内 M 维大小
    int local_N = block_N / 8;              // 从核内 N 维大小
    int local_K = block_K / 8;              // 从核内 K 维大小
    int round_M = sub_M / block_M;          // M 维分块后需计算的轮次 
    int round_N = sub_N / block_N;          // N 维分块后需计算的轮次
    int round_K = sub_K / block_K;          // K 维分块后需计算的轮次
    int kernel_type = para->kernel_type;    // 使用的计算核心的类型
    int type1 = 0, type2 = 7;               // type1：主对角线从核；type2：副对角线从核
    int node_type = (cid ^ rid);            // 从核类型
    float alpha = para->alpha;
    float beta = para->beta;
    floatv8 valpha = alpha, vbeta = beta;
    int lenA = local_M * local_K * sizeof(float);
    int lenB = local_K * local_N * sizeof(float);
    int lenC = local_M * local_N * sizeof(float);
    int bsizeA = local_M * sizeof(float);
    int bsizeB = local_K * sizeof(float);
    int bsizeC = local_M * sizeof(float);
    int strideA = (sub_M - local_M) * sizeof(float);
    int strideB = (sub_K - local_K) * sizeof(float);
    int strideC = (sub_M - local_M) * sizeof(float);
    float *a_ldm = (float *)ldm_malloc(2 * lenA);
    float *b_ldm = (float *)ldm_malloc(2 * lenB);
    float *c_ldm = (float *)ldm_malloc(2 * lenC);
    // float *cal_A = (float *)ldm_malloc(lenA);
    // float *cal_B = (float *)ldm_malloc(lenB);
    // float *cal_C = (float *)ldm_malloc(lenC);
    float *dma_A = a_ldm;                       // 存储下一次计算所需 subA 数据
    float *rma_A = a_ldm + local_M * local_K;   // 存储当前计算所需 subA 数据
    float *dma_B = b_ldm;                       // 存储下一次计算所需 subB 数据
    float *rma_B = b_ldm + local_K * local_N;   // 存储当前计算所需 subB 数据
    float *dma_C = c_ldm;                       // 存储当前计算所需 subC 数据
    float *put_C = c_ldm + local_M * local_N;   // 存储完成计算待传回的 subC 数据
    double *c_ldm_new = (double *)ldm_malloc(local_M * local_N * sizeof(double));
    doublev8 zeros = 0;
    for (int i = 0; i < local_M * local_N; i += 8) simd_store(zeros, c_ldm_new + i);

    crts_rply_t get_reply_A = 0, get_reply_B = 0, get_reply_C = 0, rma_reply = 0, put_reply = 0;
    int wait_value = 0;

    // 获取第一次计算所需数据
    CRTS_ssync_col();
    if (node_type == type2) {
        athread_dma_col_ibcast_stride(dma_B, sub_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
    }

    CRTS_ssync_row();
    if (node_type == type1) {
        athread_dma_iget_stride(dma_A, sub_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
    }

    float *cur_A, *next_A, *cur_B, *next_B, *cur_C, *pre_C;
    for (int jj = 0; jj < round_N; ++jj) {
        for (int ii = 0; ii < round_M; ++ii) {
            pre_C = cur_C;                                          // 上一轮次计算的 subC 分块
            cur_C = sub_C + jj * sub_M * block_N + ii * block_M;    // 本轮次计算的 subC 分块
            for (int kk = 0; kk < round_K; ++kk) {
                cur_A = sub_A + kk * sub_M * block_K + ii * block_M;    // 定位到当前A大块
                cur_B = sub_B + jj * sub_K * block_N + kk * block_K;    // 定位到当前B大块
                if (kk < round_K - 1) {
                    next_A = sub_A + (kk + 1) * sub_M * block_K + ii * block_M;
                    next_B = sub_B + jj * sub_K * block_N + (kk + 1) * block_K;
                }
                else {
                    if (ii < round_M - 1) {
                        next_A = sub_A + (ii + 1) * block_M;
                        next_B = sub_B + jj * sub_K * block_N;
                    }
                    else {
                        next_A = sub_A;
                        if (jj < round_N - 1) 
                            next_B = sub_B + (jj + 1) * sub_K * block_N;
                        else 
                            next_B = NULL;
                    }
                }
                for (int i = 0; i < 8; ++i) {
                    ++wait_value;
                    float *temp;
                    temp = dma_A; dma_A = rma_A; rma_A = temp;
                    temp = dma_B; dma_B = rma_B; rma_B = temp;
                    
                    if (node_type == type1) {
                        athread_dma_wait_value(&get_reply_A, wait_value);
                        CRTS_rma_row_ibcast_other(rma_A, rma_A, lenA, &rma_reply, &rma_reply);
                    }
                    if (node_type == type2) {
                        athread_dma_wait_value(&get_reply_B, wait_value);
                    }
                    
                    athread_ssync_array();

                    if (node_type == type1) {
                        if (i < 7) {
                            athread_dma_iget_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                        }
                        else {
                            athread_dma_iget_stride(dma_A, next_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                        }
                    }

                    if (kk == 0 && rid == i) {
                        if (beta >= epsilon) {
                            athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC, bsizeC, strideC, &get_reply_C);
                        }
                        if (ii > 0 || jj > 0) {
                            athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
                        }
                    }

                    if (node_type == type2) {
                        if (i < 7) {
                            athread_dma_col_ibcast_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB, bsizeB, strideB, &get_reply_B);
                        }
                        else if (next_B != NULL){
                            athread_dma_col_ibcast_stride(dma_B, next_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
                        }
                    }
                    // 使用汇编调优的计算核心计算 local 矩阵乘法
                    athread_rma_wait_value(&rma_reply, wait_value);

                    // MARK_TIME(trans_st);
                    // transpose_extra(rma_A, cal_A, local_M, local_K);
                    // transpose_extra(rma_B, cal_B, local_K, local_N);
                    transpose(rma_A, local_M, local_K);      // 注意！非方阵不能使用原地转置
                    transpose(rma_B, local_K, local_N);      // 注意！非方阵不能使用原地转置
                    // MARK_TIME(trans_ed);
                    // trans_time += DIFF_TIME(trans_st, trans_ed);

                    // MARK_TIME(calc_st);
                    // kernel_mm(cal_A, cal_B, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    kernel_mm(rma_A, rma_B, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    // MARK_TIME(calc_ed);
                    // calc_time += DIFF_TIME(calc_st, calc_ed);

                    // SIMD处理 subC 分块的计算结果
                    if (kk == round_K - 1 && i == 7) {
                        floatv8 vsrc_f[4], vdst_f[4];
                        doublev8 vsrc_d[4];
                        double *src = c_ldm_new;
                        // float *dst = cal_C;
                        float *dst = dma_C;
                        if (beta < epsilon) {
                            for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                                simd_load(vsrc_d[0], src);
                                simd_load(vsrc_d[1], src + 8);
                                simd_load(vsrc_d[2], src + 16);
                                simd_load(vsrc_d[3], src + 24);
                                vsrc_f[0] = vsrc_d[0];
                                vsrc_f[1] = vsrc_d[1];
                                vsrc_f[2] = vsrc_d[2];
                                vsrc_f[3] = vsrc_d[3];
                                vdst_f[0] = - vsrc_f[0];
                                vdst_f[1] = - vsrc_f[1];
                                vdst_f[2] = - vsrc_f[2];
                                vdst_f[3] = - vsrc_f[3];
                                simd_store(zeros, src);
                                simd_store(zeros, src + 8);
                                simd_store(zeros, src + 16);
                                simd_store(zeros, src + 24);
                                simd_store(vdst_f[0], dst);
                                simd_store(vdst_f[1], dst + 8);
                                simd_store(vdst_f[2], dst + 16);
                                simd_store(vdst_f[3], dst + 24);
                            }
                        }
                        else {
                            CRTS_rma_wait_value(&get_reply_C, 1);
                            get_reply_C = 0;
                            // MARK_TIME(trans_st);
                            // transpose_extra(dma_C, cal_C, local_M, local_N);
                            transpose(dma_C, local_M, local_N);     // 注意！非方阵不能使用原地转置
                            // MARK_TIME(trans_ed);
                            // trans_time += DIFF_TIME(trans_st, trans_ed);
                            for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                                simd_load(vsrc_d[0], src);
                                simd_load(vsrc_d[1], src + 8);
                                simd_load(vsrc_d[2], src + 16);
                                simd_load(vsrc_d[3], src + 24);
                                simd_load(vdst_f[0], dst);
                                simd_load(vdst_f[1], dst + 8);
                                simd_load(vdst_f[2], dst + 16);
                                simd_load(vdst_f[3], dst + 24);
                                vsrc_f[0] = vsrc_d[0];
                                vsrc_f[1] = vsrc_d[1];
                                vsrc_f[2] = vsrc_d[2];
                                vsrc_f[3] = vsrc_d[3];
                                vdst_f[0] = vbeta * vdst_f[0] - valpha * vsrc_f[0];
                                vdst_f[1] = vbeta * vdst_f[1] - valpha * vsrc_f[1];
                                vdst_f[2] = vbeta * vdst_f[2] - valpha * vsrc_f[2];
                                vdst_f[3] = vbeta * vdst_f[3] - valpha * vsrc_f[3];
                                simd_store(zeros, src);
                                simd_store(zeros, src + 8);
                                simd_store(zeros, src + 16);
                                simd_store(zeros, src + 24);
                                simd_store(vdst_f[0], dst);
                                simd_store(vdst_f[1], dst + 8);
                                simd_store(vdst_f[2], dst + 16);
                                simd_store(vdst_f[3], dst + 24);
                            }
                        }

                        // MARK_TIME(trans_st);
                        // transpose_extra(cal_C, dma_C, local_N, local_M);
                        transpose(dma_C, local_N, local_M);     // 注意！非方阵不能使用原地转置
                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        athread_dma_wait_value(&put_reply, jj * round_M + ii);
                        temp = dma_C; dma_C = put_C; put_C = temp;
                    }
                }
            }
        }
    }
    put_reply = 0;
    athread_dma_iput_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
    ldm_free(a_ldm, 2 * lenA);
    ldm_free(b_ldm, 2 * lenB);
    // ldm_free(cal_A, lenA);
    // ldm_free(cal_B, lenB);
    // ldm_free(cal_C, lenC);
    ldm_free(c_ldm_new, local_M * local_N * sizeof(double));
    athread_dma_wait_value(&put_reply, 1);
    ldm_free(c_ldm, 2 * lenC);

    // MARK_TIME(total_ed);
    // float total_time = DIFF_TIME(total_st, total_ed);
    // float max_total_time, max_calc_time, max_trans_time;
    // athread_redurt(&total_time, &max_total_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&calc_time, &max_calc_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&trans_time, &max_trans_time, 1, athread_float, OP_max, reduce_buf, 64);
    // if (_MYID == 0 && _CGN == 0) printf("IN CPEs:\n\tmax_total_time is %.2f ms,\tmax_calc_time is %.2f ms,\tmax_trans_time is %.2f ms.\n", max_total_time, max_calc_time, max_trans_time);
}

// 单精度矩阵乘法
// 输入、输出均为Fortran（列优先）存储格式
// 使用DMA行列广播、双缓冲、汇编调优计算核心，包含转置和padding
void sgemm_bcast_transpose_padding(gemm_args_slave_t para) {
    // TIME_T total_st, total_ed, calc_st, calc_ed, trans_st, trans_ed;
    // float calc_time = 0.0, trans_time = 0.0;
    // float reduce_buf[64];
    // MARK_TIME(total_st);

    int rid = _ROW;                         // 从核行号
    int cid = _COL;                         // 从核列号
    float *sub_A = (float *)para->sub_A;    // 核组内矩阵 subA
    float *sub_B = (float *)para->sub_B;    // 核组内矩阵 subB
    float *sub_C = (float *)para->sub_C;    // 核组内矩阵 subC
    int sub_M = para->sub_M;                // subA、subC 的行数
    int sub_N = para->sub_N;                // subB、subC 的列数
    int sub_K = para->sub_K;                // subA 的列数，subB 的行数
    int padding_M = para->pad_M;            // padding后的 subA、subC 的逻辑行数
    int padding_N = para->pad_N;            // padding后的 subB、subC 的逻辑列数
    int padding_K = para->pad_K;            // padding后的 subA 的逻辑列数，subB 的逻辑行数
    int block_M = para->block_M;            // 核组内 M 维分块大小
    int block_N = para->block_N;            // 核组内 N 维分块大小
    int block_K = para->block_K;            // 核组内 K 维分块大小
    int local_M = block_M / 8;              // 从核内 M 维分块大小
    int local_N = block_N / 8;              // 从核内 N 维分块大小
    int local_K = block_K / 8;              // 从核内 K 维分块大小
    int round_M = padding_M / block_M;      // M 维分块后需计算的轮次 
    int round_N = padding_N / block_N;      // N 维分块后需计算的轮次
    int round_K = padding_K / block_K;      // K 维分块后需计算的轮次
    int kernel_type = para->kernel_type;    // 使用的计算核心的类型
    int type1 = 0, type2 = 7;               // type1：主对角线从核；type2：副对角线从核
    int boundary_idx_M = sub_M / local_M;   // 核组内矩阵 M 维位于padding矩阵的边界位置
    int boundary_idx_N = sub_N / local_N;   // 核组内矩阵 N 维位于padding矩阵的边界位置
    int boundary_idx_K = sub_K / local_K;   // 核组内矩阵 K 维位于padding矩阵的边界位置
    int node_type = (cid ^ rid);            // 从核类型
    int lenA = local_M * local_K * sizeof(float);
    int lenB = local_K * local_N * sizeof(float);
    int lenC = local_M * local_N * sizeof(float);
    int bsizeA = local_M * sizeof(float);
    int bsizeB = local_K * sizeof(float);
    int bsizeC = local_M * sizeof(float);
    int strideA = (sub_M - local_M) * sizeof(float);
    int strideB = (sub_K - local_K) * sizeof(float);
    int strideC = (sub_M - local_M) * sizeof(float);
    float *a_ldm = (float *)ldm_malloc(2 * lenA);
    float *b_ldm = (float *)ldm_malloc(2 * lenB);
    float *c_ldm = (float *)ldm_malloc(2 * lenC);
    float *dma_A = a_ldm;                       // 存储下一次计算所需 subA 数据
    float *rma_A = a_ldm + local_M * local_K;   // 存储当前计算所需 subA 数据
    float *dma_B = b_ldm;                       // 存储下一次计算所需 subB 数据
    float *rma_B = b_ldm + local_K * local_N;   // 存储当前计算所需 subB 数据
    float *dma_C = c_ldm;                       // 存储当前计算所需 subC 数据
    float *put_C = c_ldm + local_M * local_N;   // 存储完成计算待传回的 subC 数据
    double *c_ldm_new = (double *)ldm_malloc(local_M * local_N * sizeof(double));
    memset(c_ldm_new, 0, local_M * local_N * sizeof(double));
    int idx_M = rid, idx_K = 0, idx_N = cid;    // 从核当前计算的位置
    athread_rply_t get_reply_A = 0, get_reply_B = 0, get_reply_C = 0, rma_reply = 0, put_reply = 0;
    athread_rply_t rma_reply_A = 0, rma_reply_B = 0;
    int special_A = false, special_B = false;  // 标志本轮DMA数据传输是否需要特殊处理
    int local_M_boundary = sub_M - boundary_idx_M * local_M;
    int local_N_boundary = sub_N - boundary_idx_N * local_N;
    int local_K_boundary = sub_K - boundary_idx_K * local_K;
    int bsizeA_boundary = local_M_boundary * sizeof(float);
    int bsizeB_boundary = local_K_boundary * sizeof(float);
    int bsizeC_boundary = local_M_boundary * sizeof(float);
    int strideA_boundary = boundary_idx_M * local_M * sizeof(float);
    int strideB_boundary = boundary_idx_K * local_K * sizeof(float);
    int strideC_boundary = boundary_idx_M * local_M * sizeof(float);
    int len = lenA > lenB ? lenA : lenB;
    float *ldm_tmp = (float *)ldm_malloc(len);
    float *c_ldm_tmp = (float *)ldm_malloc(lenC);
    float *pre_c_ldm_tmp = (float *)ldm_malloc(lenC);

    // 获取第一次计算所需数据
    CRTS_ssync_row();
    if (idx_M >= boundary_idx_M || idx_K >= boundary_idx_K) {
        special_A = true;
        if (node_type == type1) {
            if (idx_M > boundary_idx_M || idx_K > boundary_idx_K) {
                memset(dma_A, 0, lenA);
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_K == boundary_idx_K
                int amount_tmp = local_M * local_K_boundary;
                int lenA_tmp = amount_tmp * sizeof(float);
                if (lenA_tmp > 0) athread_dma_get_stride(dma_A, sub_A + rid * local_M, lenA_tmp, bsizeA, strideA);
                memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else if (idx_K < boundary_idx_K) { // idx_M == boundary_idx_M && idx_K < boundary_idx_K
                int amount_tmp = local_M_boundary * local_K;
                int lenA_tmp = amount_tmp * sizeof(float);
                memset(dma_A, 0, lenA);
                if (lenA_tmp > 0) {
                    athread_dma_get_stride(ldm_tmp, sub_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary);
                    for (int j = 0; j < local_K; ++j) {
                        memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                    }
                }
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                int amount_tmp = local_M_boundary * local_K_boundary;
                int lenA_tmp = amount_tmp * sizeof(float);
                memset(dma_A, 0, lenA);
                if (lenA_tmp > 0) {
                    athread_dma_get_stride(ldm_tmp, sub_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary);
                    for (int j = 0; j < local_K_boundary; ++j) {
                        memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                    }
                }
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
        }
    }
    else {
        if (node_type == type1) {
            athread_dma_row_ibcast_stride(dma_A, sub_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
        }
    }
    CRTS_ssync_col();
    if (idx_K >= boundary_idx_K || idx_N >= boundary_idx_N) {
        special_B = true;
        if (node_type == type2) {
            if (idx_K > boundary_idx_K || idx_N > boundary_idx_N) {
                memset(dma_B, 0, lenB);
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else if (idx_K < boundary_idx_K) { // idx_K < boundary_idx_K && idx_N == boundary_idx_N
                int amount_tmp = local_K * local_N_boundary;
                int lenB_tmp = amount_tmp * sizeof(float);
                if (lenB_tmp > 0) athread_dma_get_stride(dma_B, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB, strideB);
                memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else if (idx_N < boundary_idx_N) { // idx_K == boundary_idx_K && idx_N < boundary_idx_N
                int amount_tmp = local_K_boundary * local_N;
                int lenB_tmp = amount_tmp * sizeof(float);
                memset(dma_B, 0, lenB);
                if (lenB_tmp > 0) {
                    athread_dma_get_stride(ldm_tmp, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                    for (int j = 0; j < local_N; ++j) {
                        memcpy(dma_B + j * local_K, ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                    }
                }
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else {  // idx_K == boundary_idx_K && idx_N == boundary_idx_N
                int amount_tmp = local_K_boundary * local_N_boundary;
                int lenB_tmp = amount_tmp * sizeof(float);
                memset(dma_B, 0, lenB);
                if (lenB_tmp > 0) {
                    athread_dma_get_stride(ldm_tmp, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                    for (int j = 0; j < local_N_boundary; ++j) {
                        memcpy(dma_B + j * local_K, ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                    }
                }
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
        }
    }
    else {
        if (node_type == type2) {
            athread_dma_col_ibcast_stride(dma_B, sub_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
        }
    }

    int pre_idx_M, pre_idx_N, pre_lenC_tmp;
    float *cur_A, *next_A, *cur_B, *next_B, *cur_C, *pre_C;
    for (int jj = 0; jj < round_N; ++jj) {
        pre_idx_M = idx_M;
        idx_M = rid;
        pre_idx_N = idx_N;
        if (jj > 0) idx_N += 8;
        for (int ii = 0; ii < round_M; ++ii) {
            if (ii > 0) {
                pre_idx_M = idx_M;
                idx_M += 8;
                pre_idx_N = idx_N;
            }
            idx_K = 0;
            pre_C = cur_C;                                          // 上一轮次计算的 subC 分块
            cur_C = sub_C + jj * sub_M * block_N + ii * block_M;    // 本轮次计算的 subC 分块
            if (idx_M >= boundary_idx_M || idx_N >= boundary_idx_N) {
                if (idx_M > boundary_idx_M || idx_N > boundary_idx_N) {
                    memset(dma_C, 0, lenC);
                    get_reply_C = 1;
                }
                else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_N == boundary_idx_N
                    int amount_tmp = local_M * local_N_boundary;
                    int lenC_tmp = amount_tmp * sizeof(float);
                    if (lenC_tmp > 0) athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC, strideC, &get_reply_C);
                    else get_reply_C = 1;
                }
                else if (idx_N < boundary_idx_N) { // idx_M == boundary_idx_M && idx_N < boundary_idx_N
                    int amount_tmp = local_M_boundary * local_N;
                    int lenC_tmp = amount_tmp * sizeof(float);
                    if (lenC_tmp > 0) {
                        athread_dma_iget_stride(c_ldm_tmp, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC_boundary, strideC_boundary, &get_reply_C);
                    }
                    else get_reply_C = 1;
                }
                else {  // idx_M == boundary_idx_M && idx_N == boundary_idx_N
                    int amount_tmp = local_M_boundary * local_N_boundary;
                    int lenC_tmp = amount_tmp * sizeof(float);
                    if (lenC_tmp > 0) {
                        athread_dma_iget_stride(c_ldm_tmp, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC_boundary, strideC_boundary, &get_reply_C);
                    }
                    else get_reply_C = 1;
                }
            }
            else {
                athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC, bsizeC, strideC, &get_reply_C);
            }

            pre_lenC_tmp = 0;
            if (ii > 0 || jj > 0) {
                if (pre_idx_M >= boundary_idx_M || pre_idx_N >= boundary_idx_N) {
                    if (pre_idx_M > boundary_idx_M || pre_idx_N > boundary_idx_N) {
                        put_reply = jj * round_M + ii;
                    }
                    else if (pre_idx_M < boundary_idx_M) { // pre_idx_M < boundary_idx_M && pre_idx_N == boundary_idx_N
                        int amount_tmp = local_M * local_N_boundary;
                        pre_lenC_tmp = amount_tmp * sizeof(float);
                        if (pre_lenC_tmp > 0) athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, pre_lenC_tmp, bsizeC, strideC, &put_reply);
                        else put_reply = jj * round_M + ii;
                    }
                    else if (pre_idx_N < boundary_idx_N) { // pre_idx_M == boundary_idx_M && pre_idx_N < boundary_idx_N
                        int amount_tmp = local_M_boundary * local_N;
                        pre_lenC_tmp = amount_tmp * sizeof(float);
                        if (pre_lenC_tmp > 0) {
                            for (int j = 0; j < local_N; ++j) {
                                memcpy(pre_c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                            }
                            athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, pre_c_ldm_tmp, pre_lenC_tmp, bsizeC_boundary, strideC_boundary, &put_reply);
                        }
                        else put_reply = jj * round_M + ii;
                    }
                    else {  // pre_idx_M == boundary_idx_M && pre_idx_N == boundary_idx_K
                        int amount_tmp = local_M_boundary * local_N_boundary;
                        pre_lenC_tmp = amount_tmp * sizeof(float);
                        if (pre_lenC_tmp > 0) {
                            for (int j = 0; j < local_N_boundary; ++j) {
                                memcpy(pre_c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                            }
                            athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, pre_c_ldm_tmp, pre_lenC_tmp, bsizeC_boundary, strideC_boundary, &put_reply);
                        }
                        else put_reply = jj * round_M + ii;
                    }
                }
                else {
                    athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
                }
            }
            for (int kk = 0; kk < round_K; ++kk) {
                cur_A = sub_A + kk * sub_M * block_K + ii * block_M;    // 定位到当前A大块
                cur_B = sub_B + jj * sub_K * block_N + kk * block_K;    // 定位到当前B大块
                int next_idx_M, next_idx_N, next_idx_K, *p_next_idx_K = &idx_K;
                if (kk < round_K - 1) {
                    next_A = sub_A + (kk + 1) * sub_M * block_K + ii * block_M;
                    next_idx_M = idx_M;
                    next_B = sub_B + jj * sub_K * block_N + (kk + 1) * block_K;
                    next_idx_N = idx_N;
                }
                else {
                    next_idx_K = 0;
                    p_next_idx_K = &next_idx_K;
                    if (ii < round_M - 1) {
                        next_A = sub_A + (ii + 1) * block_M;
                        next_idx_M = idx_M + 8;
                        next_B = sub_B + jj * sub_K * block_N;
                        next_idx_N = idx_N;
                    }
                    else {
                        next_A = sub_A;
                        next_idx_M = rid;
                        if (jj < round_N - 1) {
                            next_B = sub_B + (jj + 1) * sub_K * block_N;
                            next_idx_N = idx_N + 8;
                        }
                        else {
                            next_A = NULL;
                            next_B = NULL;
                            next_idx_N = -1;
                        }      
                    }
                }
                for (int i = 0; i < 8; ++i) {
                    ++idx_K;
                    float *temp;
                    temp = dma_A; dma_A = rma_A; rma_A = temp;
                    temp = dma_B; dma_B = rma_B; rma_B = temp;
                    
                    if (special_A) {
                        athread_rma_wait_value(&rma_reply_A, 1 + (node_type == type1));
                        rma_reply_A = 0;
                    }
                    else if (node_type == type1) {
                        athread_dma_wait_value(&get_reply_A, 1);
                        get_reply_A = 0;
                    }
                    CRTS_ssync_row();
                    special_A = false;
                    if (i < 7) {
                        if (idx_M >= boundary_idx_M || idx_K >= boundary_idx_K) {
                            special_A = true;
                            if (node_type == type1) {
                                if (idx_M > boundary_idx_M || idx_K > boundary_idx_K) {
                                    memset(dma_A, 0, lenA);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_K == boundary_idx_K
                                    int amount_tmp = local_M * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    if (lenA_tmp > 0) athread_dma_get_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA, strideA);
                                    memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (idx_K < boundary_idx_K) { // idx_M == boundary_idx_M && idx_K < boundary_idx_K
                                    int amount_tmp = local_M_boundary * local_K;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary);
                                        for (int j = 0; j < local_K; ++j) {
                                            memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                                    int amount_tmp = local_M_boundary * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary);
                                        for (int j = 0; j < local_K_boundary; ++j) {
                                            memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                            }
                        }
                        else {
                            if (node_type == type1) {
                                athread_dma_row_ibcast_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                            }
                        }
                    }
                    else if (next_A != NULL) {
                        if (next_idx_M >= boundary_idx_M || *p_next_idx_K >= boundary_idx_K) {
                            special_A = true;
                            if (node_type == type1) {
                                if (next_idx_M > boundary_idx_M || *p_next_idx_K > boundary_idx_K) {
                                    memset(dma_A, 0, lenA);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (next_idx_M < boundary_idx_M) { // next_idx_M < boundary_idx_M && *p_next_idx_K == boundary_idx_K
                                    int amount_tmp = local_M * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    if (lenA_tmp > 0) athread_dma_get_stride(dma_A, next_A + rid * local_M, lenA_tmp, bsizeA, strideA);
                                    memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (*p_next_idx_K < boundary_idx_K) { // next_idx_M == boundary_idx_M && *p_next_idx_K < boundary_idx_K
                                    int amount_tmp = local_M_boundary * local_K;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, next_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary);
                                        for (int j = 0; j < local_K; ++j) {
                                            memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else {  // next_idx_M == boundary_idx_M && *p_next_idx_K == boundary_idx_K
                                    int amount_tmp = local_M_boundary * local_K_boundary;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    memset(dma_A, 0, lenA);
                                    if (lenA_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, next_A + rid * local_M, lenA_tmp, bsizeA_boundary, strideA_boundary);
                                        for (int j = 0; j < local_K_boundary; ++j) {
                                            memcpy(dma_A + j * local_M, ldm_tmp + j * local_M_boundary, bsizeA_boundary);
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                            }
                        }
                        else {
                            if (node_type == type1) {
                                athread_dma_row_ibcast_stride(dma_A, next_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                            }
                        }
                    }

                    if (special_B) {
                        athread_rma_wait_value(&rma_reply_B, 1 + (node_type == type2));
                        rma_reply_B = 0;
                    }
                    else if (node_type == type2) {
                        athread_dma_wait_value(&get_reply_B, 1);
                        get_reply_B = 0;
                    }
                    CRTS_ssync_col();
                    special_B = false;
                    if (i < 7) {
                        if (idx_K >= boundary_idx_K || idx_N >= boundary_idx_N) {
                            special_B = true;
                            if (node_type == type2) {
                                if (idx_K > boundary_idx_K || idx_N > boundary_idx_N) {
                                    memset(dma_B, 0, lenB);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (idx_K < boundary_idx_K) { // idx_K < boundary_idx_K && idx_N == boundary_idx_N
                                    int amount_tmp = local_K * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    if (lenB_tmp > 0) athread_dma_get_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB, strideB);
                                    memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (idx_N < boundary_idx_N) { // idx_K == boundary_idx_K && idx_N < boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N; ++j) {
                                            memcpy(dma_B + j * local_K, ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else {  // idx_K == boundary_idx_K && idx_N == boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N_boundary; ++j) {
                                            memcpy(dma_B + j * local_K, ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                            }
                        }
                        else {
                            if (node_type == type2) {
                                athread_dma_col_ibcast_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB, bsizeB, strideB, &get_reply_B);
                            }
                        }
                    }
                    else if (next_B != NULL) {
                        if (*p_next_idx_K >= boundary_idx_K || next_idx_N >= boundary_idx_N) {
                            special_B = true;
                            if (node_type == type2) {
                                if (*p_next_idx_K > boundary_idx_K || next_idx_N > boundary_idx_N) {
                                    memset(dma_B, 0, lenB);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (*p_next_idx_K < boundary_idx_K) { // *p_next_idx_K < boundary_idx_K && next_idx_N == boundary_idx_N
                                    int amount_tmp = local_K * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    if (lenB_tmp > 0) athread_dma_get_stride(dma_B, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB, strideB);
                                    memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (next_idx_N < boundary_idx_N) { // *p_next_idx_K == boundary_idx_K && next_idx_N < boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N; ++j) {
                                            memcpy(dma_B + j * local_K, ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else {  // *p_next_idx_K == boundary_idx_K && next_idx_N == boundary_idx_N
                                    int amount_tmp = local_K_boundary * local_N_boundary;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    memset(dma_B, 0, lenB);
                                    if (lenB_tmp > 0) {
                                        athread_dma_get_stride(ldm_tmp, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB_boundary, strideB_boundary);
                                        for (int j = 0; j < local_N_boundary; ++j) {
                                            memcpy(dma_B + j * local_K, ldm_tmp + j * local_K_boundary, bsizeB_boundary);
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                            }
                        }
                        else {
                            if (node_type == type2) {
                                athread_dma_col_ibcast_stride(dma_B, next_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
                            }
                        }
                    }

                    // 使用汇编调优的计算核心计算 local 矩阵乘法
                    // MARK_TIME(trans_st);
                    transpose(rma_A, local_M, local_K);
                    transpose(rma_B, local_K, local_N);
                    // MARK_TIME(trans_ed);
                    // trans_time += DIFF_TIME(trans_st, trans_ed);

                    // MARK_TIME(calc_st);
                    kernel_mm(rma_A, rma_B, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    // MARK_TIME(calc_ed);
                    // calc_time += DIFF_TIME(calc_st, calc_ed);

                    // SIMD处理 subC 分块的计算结果
                    if (kk == round_K - 1 && i == 7) {
                        CRTS_rma_wait_value(&get_reply_C, 1);
                        get_reply_C = 0;
                        if (idx_M >= boundary_idx_M || idx_N >= boundary_idx_N) {
                            if (idx_M > boundary_idx_M || idx_N > boundary_idx_N) {
                                // do nothing
                            }
                            else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_N == boundary_idx_N
                                int amount_tmp = local_M * local_N_boundary;
                                int lenC_tmp = amount_tmp * sizeof(float);
                                if (lenC_tmp > 0) memset(dma_C + amount_tmp, 0, lenC - lenC_tmp);
                                else memset(dma_C, 0, lenC);
                            }
                            else if (idx_N < boundary_idx_N) { // idx_M == boundary_idx_M && idx_N < boundary_idx_N
                                int amount_tmp = local_M_boundary * local_N;
                                int lenC_tmp = amount_tmp * sizeof(float);
                                memset(dma_C, 0, lenC);
                                if (lenC_tmp > 0) {
                                    for (int j = 0; j < local_N; ++j) {
                                        memcpy(dma_C + j * local_M, c_ldm_tmp + j * local_M_boundary, bsizeC_boundary);
                                    }
                                }
                            }
                            else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                                int amount_tmp = local_M_boundary * local_N_boundary;
                                int lenC_tmp = amount_tmp * sizeof(float);
                                memset(dma_C, 0, lenC);
                                if (lenC_tmp > 0) {
                                    for (int j = 0; j < local_N_boundary; ++j) {
                                        memcpy(dma_C + j * local_M, c_ldm_tmp + j * local_M_boundary, bsizeC_boundary);
                                    }
                                }
                            }
                        }

                        // MARK_TIME(trans_st);
                        transpose(dma_C, local_M, local_N);
                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        floatv8 vsrc_f[4], vdst_f[4];
                        doublev8 vsrc_d[4], zeros = 0;
                        double *src = c_ldm_new;
                        float *dst = dma_C;
                        for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                            simd_load(vsrc_d[0], src);
                            simd_load(vsrc_d[1], src + 8);
                            simd_load(vsrc_d[2], src + 16);
                            simd_load(vsrc_d[3], src + 24);
                            vsrc_f[0] = vsrc_d[0];
                            vsrc_f[1] = vsrc_d[1];
                            vsrc_f[2] = vsrc_d[2];
                            vsrc_f[3] = vsrc_d[3];
                            simd_load(vdst_f[0], dst);
                            simd_load(vdst_f[1], dst + 8);
                            simd_load(vdst_f[2], dst + 16);
                            simd_load(vdst_f[3], dst + 24);
                            vdst_f[0] = - vsrc_f[0] + vdst_f[0];
                            vdst_f[1] = - vsrc_f[1] + vdst_f[1];
                            vdst_f[2] = - vsrc_f[2] + vdst_f[2];
                            vdst_f[3] = - vsrc_f[3] + vdst_f[3];
                            simd_store(zeros, src);
                            simd_store(zeros, src + 8);
                            simd_store(zeros, src + 16);
                            simd_store(zeros, src + 24);
                            simd_store(vdst_f[0], dst);
                            simd_store(vdst_f[1], dst + 8);
                            simd_store(vdst_f[2], dst + 16);
                            simd_store(vdst_f[3], dst + 24);
                        }

                        // MARK_TIME(trans_st);
                        transpose(dma_C, local_N, local_M);
                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        CRTS_dma_wait_value(&put_reply, jj * round_M + ii);
                        temp = dma_C; dma_C = put_C; put_C = temp;
                    }
                }
            }
        }
    }
    put_reply = 0;
    if (pre_idx_M >= boundary_idx_M || pre_idx_N >= boundary_idx_N) {
        if (pre_idx_M > boundary_idx_M || pre_idx_N > boundary_idx_N) {
            // do nothing
        }
        else if (pre_idx_M < boundary_idx_M) { // pre_idx_M < boundary_idx_M && pre_idx_N == boundary_idx_N
            int amount_tmp = local_M * local_N_boundary;
            int lenC_tmp = amount_tmp * sizeof(float);
            if (lenC_tmp > 0) athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC_tmp, bsizeC, strideC);
        }
        else if (pre_idx_N < boundary_idx_N) { // pre_idx_M == boundary_idx_M && pre_idx_N < boundary_idx_N
            int amount_tmp = local_M_boundary * local_N;
            int lenC_tmp = amount_tmp * sizeof(float);
            if (lenC_tmp > 0) {
                for (int j = 0; j < local_N; ++j) {
                    memcpy(c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                }
                athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, c_ldm_tmp, lenC_tmp, bsizeC_boundary, strideC_boundary);
            }
        }
        else {  // pre_idx_M == boundary_idx_M && pre_idx_N == boundary_idx_K
            int amount_tmp = local_M_boundary * local_N_boundary;
            int lenC_tmp = amount_tmp * sizeof(float);
            if (lenC_tmp > 0) {
                for (int j = 0; j < local_N_boundary; ++j) {
                    memcpy(c_ldm_tmp + j * local_M_boundary, put_C + j * local_M, bsizeC_boundary);
                }
                athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, c_ldm_tmp, lenC_tmp, bsizeC_boundary, strideC_boundary);
            }
        }
    }
    else {
        athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC);
    }
    ldm_free(a_ldm, 2 * lenA);
    ldm_free(b_ldm, 2 * lenB);
    ldm_free(c_ldm, 2 * lenC);
    ldm_free(c_ldm_new, local_M * local_N * sizeof(double));
    ldm_free(ldm_tmp, len);
    ldm_free(c_ldm_tmp, lenC);
    ldm_free(pre_c_ldm_tmp, lenC);

    // MARK_TIME(total_ed);
    // float total_time = DIFF_TIME(total_st, total_ed);
    // float max_total_time, max_calc_time, max_trans_time;
    // athread_redurt(&total_time, &max_total_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&calc_time, &max_calc_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&trans_time, &max_trans_time, 1, athread_float, OP_max, reduce_buf, 64);
    // if (_MYID == 0 && _CGN == 0) printf("IN CPEs:\n\tmax_total_time is %.2f ms,\tmax_calc_time is %.2f ms,\tmax_trans_time is %.2f ms.\n", max_total_time, max_calc_time, max_trans_time);
}


void debug_sgemm_bcast_transpose_padding(gemm_args_slave_t para) {
    // TIME_T total_st, total_ed, calc_st, calc_ed, trans_st, trans_ed;
    // float calc_time = 0.0, trans_time = 0.0;
    // float reduce_buf[64];
    // MARK_TIME(total_st);

    int rid = _ROW;
    int cid = _COL;
    float *sub_A = (float *)para->sub_A;    // 核组内矩阵 subA
    float *sub_B = (float *)para->sub_B;    // 核组内矩阵 subB
    float *sub_C = (float *)para->sub_C;    // 核组内矩阵 subC
    int sub_M = para->sub_M;                // subA、subC 的行数
    int sub_N = para->sub_N;                // subB、subC 的列数
    int sub_K = para->sub_K;                // subA 的列数，subB 的行数
    int padding_M = para->pad_M;            // padding后的subA、subC 的行数
    int padding_N = para->pad_N;            // padding后的subB、subC 的列数
    int padding_K = para->pad_K;            // padding后的subA 的列数，subB 的行数
    int block_M = para->block_M;            // M 维分块大小
    int block_N = para->block_N;            // N 维分块大小
    int block_K = para->block_K;            // K 维分块大小
    int local_M = block_M / 8;              // 从核内 M 维大小
    int local_N = block_N / 8;              // 从核内 N 维大小
    int local_K = block_K / 8;              // 从核内 K 维大小
    int round_M = padding_M / block_M;      // M 维分块后需计算的轮次 
    int round_N = padding_N / block_N;      // N 维分块后需计算的轮次
    int round_K = padding_K / block_K;      // K 维分块后需计算的轮次
    int kernel_type = para->kernel_type;    // 使用的计算核心的类型
    int type1 = 0, type2 = 7;               // type1：主对角线从核；type2：副对角线从核
    int boundary_idx_M = sub_M / local_M;   // 真实矩阵 M 维位于padding矩阵的边界位置
    int boundary_idx_N = sub_N / local_N;   // 真实矩阵 N 维位于padding矩阵的边界位置
    int boundary_idx_K = sub_K / local_K;   // 真实矩阵 K 维位于padding矩阵的边界位置
    int node_type = (cid ^ rid);
    int lenA = local_M * local_K * sizeof(float);
    int lenB = local_K * local_N * sizeof(float);
    int lenC = local_M * local_N * sizeof(float);
    int bsizeA = local_M * sizeof(float);
    int bsizeB = local_K * sizeof(float);
    int bsizeC = local_M * sizeof(float);
    int strideA = (sub_M - local_M) * sizeof(float);
    int strideB = (sub_K - local_K) * sizeof(float);
    int strideC = (sub_M - local_M) * sizeof(float);
    float *a_ldm = (float *)ldm_malloc(2 * lenA);
    float *b_ldm = (float *)ldm_malloc(2 * lenB);
    float *c_ldm = (float *)ldm_malloc(2 * lenC);
    float *dma_A = a_ldm;                       // 存储下一次计算所需 subA 数据
    float *rma_A = a_ldm + local_M * local_K;   // 存储当前计算所需 subA 数据
    float *dma_B = b_ldm;                       // 存储下一次计算所需 subB 数据
    float *rma_B = b_ldm + local_K * local_N;   // 存储当前计算所需 subB 数据
    float *dma_C = c_ldm;                       // 存储当前计算所需 subC 数据
    float *put_C = c_ldm + local_M * local_N;   // 存储完成计算待传回的 subC 数据
    double *c_ldm_new = (double *)ldm_malloc(local_M * local_N * sizeof(double));
    memset(c_ldm_new, 0, local_M * local_N * sizeof(double));
    int idx_M = rid, idx_K = 0, idx_N = cid;
    athread_rply_t get_reply_A = 0, get_reply_B = 0, get_reply_C = 0, rma_reply = 0, put_reply = 0;
    athread_rply_t rma_reply_A = 0, rma_reply_B = 0;
    int special_A = false, special_B = false;  // 标志本轮DMA数据传输是否需要特殊处理

    if (_MYID == 0) printf("boundary_idx_M = %d boundary_idx_N = %d boundary_idx_K = %d\n", boundary_idx_M, boundary_idx_N, boundary_idx_K);

    // 获取第一次计算所需数据
    CRTS_ssync_row();
    if (idx_M >= boundary_idx_M || idx_K >= boundary_idx_K) {
        special_A = true;
        if (node_type == type1) {
            if (idx_M > boundary_idx_M || idx_K > boundary_idx_K) {
                // printf("tid %d is in condition 0 for A.\n", _MYID);
                memset(dma_A, 0, lenA);
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_K == boundary_idx_K
                // printf("tid %d is in condition 1 for A.\n", _MYID);
                int local_K_tmp = sub_K - boundary_idx_K * local_K;
                int amount_tmp = local_M * local_K_tmp;
                int lenA_tmp = amount_tmp * sizeof(float);
                if (lenA_tmp > 0) athread_dma_get_stride(dma_A, sub_A + rid * local_M, lenA_tmp, bsizeA, strideA);
                memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
            }
            else if (idx_K < boundary_idx_K) { // idx_M == boundary_idx_M && idx_K < boundary_idx_K
                // printf("tid %d is in condition 2 for A.\n", _MYID);
                int local_M_tmp = sub_M - boundary_idx_M * local_M;
                int amount_tmp = local_M_tmp * local_K;
                int lenA_tmp = amount_tmp * sizeof(float);
                int bsizeA_tmp = local_M_tmp * sizeof(float);
                int strideA_tmp = boundary_idx_M * local_M * sizeof(float);
                float *a_ldm_tmp = ldm_malloc(lenA_tmp);
                if (lenA_tmp > 0) athread_dma_get_stride(a_ldm_tmp, sub_A + rid * local_M, lenA_tmp, bsizeA_tmp, strideA_tmp);
                memset(dma_A, 0, lenA);
                int idx = 0;
                for (int j = 0; j < local_K; ++j) {
                    for (int i = 0; i < local_M_tmp; ++i) {
                        dma_A[j * local_M + i] = a_ldm_tmp[idx++];
                    }
                }
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                if (lenA_tmp > 0) ldm_free(a_ldm_tmp, lenA_tmp);
            }
            else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                // printf("tid %d is in condition 3 for A.\n", _MYID);
                int local_M_tmp = sub_M - boundary_idx_M * local_M;
                int local_K_tmp = sub_K - boundary_idx_K * local_K;
                int amount_tmp = local_M_tmp * local_K_tmp;
                int lenA_tmp = amount_tmp * sizeof(float);
                int bsizeA_tmp = local_M_tmp * sizeof(float);
                int strideA_tmp = boundary_idx_M * local_M * sizeof(float);
                float *a_ldm_tmp = ldm_malloc(lenA_tmp);
                if (lenA_tmp > 0) athread_dma_get_stride(a_ldm_tmp, sub_A + rid * local_M, lenA_tmp, bsizeA_tmp, strideA_tmp);
                memset(dma_A, 0, lenA);
                int idx = 0;
                for (int j = 0; j < local_K_tmp; ++j) {
                    for (int i = 0; i < local_M_tmp; ++i) {
                        dma_A[j * local_M + i] = a_ldm_tmp[idx++];
                    }
                }
                athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                if (lenA_tmp > 0) ldm_free(a_ldm_tmp, lenA_tmp);
            }
        }
    }
    else {
        if (node_type == type1) {
            athread_dma_row_ibcast_stride(dma_A, sub_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
        }
    }
    CRTS_ssync_col();
    if (idx_K >= boundary_idx_K || idx_N >= boundary_idx_N) {
        special_B = true;
        if (node_type == type2) {
            if (idx_K > boundary_idx_K || idx_N > boundary_idx_N) {
                // printf("tid %d is in condition 0 for B.\n", _MYID);
                memset(dma_B, 0, lenB);
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else if (idx_K < boundary_idx_K) { // idx_K < boundary_idx_K && idx_N == boundary_idx_N
                // printf("tid %d is in condition 1 for B.\n", _MYID);
                int local_N_tmp = sub_N - boundary_idx_N * local_N;
                int amount_tmp = local_K * local_N_tmp;
                int lenB_tmp = amount_tmp * sizeof(float);
                if (lenB_tmp > 0) athread_dma_get_stride(dma_B, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB, strideB);
                memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
            }
            else if (idx_N < boundary_idx_N) { // idx_K == boundary_idx_K && idx_N < boundary_idx_N
                // printf("tid %d is in condition 2 for B.\n", _MYID);
                int local_K_tmp = sub_K - boundary_idx_K * local_K;
                int amount_tmp = local_K_tmp * local_N;
                int lenB_tmp = amount_tmp * sizeof(float);
                int bsizeB_tmp = local_K_tmp * sizeof(float);
                int strideB_tmp = boundary_idx_K * local_K * sizeof(float);
                float *b_ldm_tmp = ldm_malloc(lenB_tmp);
                if (lenB_tmp > 0) athread_dma_get_stride(b_ldm_tmp, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB_tmp, strideB_tmp);
                memset(dma_B, 0, lenB);
                int idx = 0;
                for (int j = 0; j < local_N; ++j) {
                    for (int i = 0; i < local_K_tmp; ++i) {
                        dma_B[j * local_K + i] = b_ldm_tmp[idx++];
                    }
                }
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                if (lenB_tmp > 0) ldm_free(b_ldm_tmp, lenB_tmp);
            }
            else {  // idx_K == boundary_idx_K && idx_N == boundary_idx_N
                // printf("tid %d is in condition 3 for B.\n", _MYID);
                int local_K_tmp = sub_K - boundary_idx_K * local_K;
                int local_N_tmp = sub_N - boundary_idx_N * local_N;
                int amount_tmp = local_K_tmp * local_N_tmp;
                int lenB_tmp = amount_tmp * sizeof(float);
                int bsizeB_tmp = local_K_tmp * sizeof(float);
                int strideB_tmp = boundary_idx_K * local_K * sizeof(float);
                float *b_ldm_tmp = ldm_malloc(lenB_tmp);
                if (lenB_tmp > 0) athread_dma_get_stride(b_ldm_tmp, sub_B + cid * sub_K * local_N, lenB_tmp, bsizeB_tmp, strideB_tmp);
                memset(dma_B, 0, lenB);
                int idx = 0;
                for (int j = 0; j < local_N_tmp; ++j) {
                    for (int i = 0; i < local_K_tmp; ++i) {
                        dma_B[j * local_K + i] = b_ldm_tmp[idx++];
                    }
                }
                athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                if (lenB_tmp > 0) ldm_free(b_ldm_tmp, lenB_tmp);
            }
        }
    }
    else {
        if (node_type == type2) {
            athread_dma_col_ibcast_stride(dma_B, sub_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
        }
    }
    // if (_MYID == 0) printf("First DMA has done.\n");

    // if (node_type == type1) {
    //     athread_dma_row_ibcast_stride(dma_A, sub_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
    // }
    // if (node_type == type2) {
    //     athread_dma_col_ibcast_stride(dma_B, sub_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
    // }

    int pre_idx_M, pre_idx_N;
    float *cur_A, *next_A, *cur_B, *next_B, *cur_C, *pre_C;
    float *c_ldm_tmp = NULL;
    for (int jj = 0; jj < round_N; ++jj) {
        pre_idx_M = idx_M;
        idx_M = rid;
        pre_idx_N = idx_N;
        if (jj > 0) idx_N += 8;
        for (int ii = 0; ii < round_M; ++ii) {
            if (ii > 0) {
                pre_idx_M = idx_M;
                idx_M += 8;
                pre_idx_N = idx_N;
            }
            idx_K = 0;
            pre_C = cur_C;                                          // 上一轮次计算的 subC 分块
            cur_C = sub_C + jj * sub_M * block_N + ii * block_M;    // 本轮次计算的 subC 分块
            if (idx_M >= boundary_idx_M || idx_N >= boundary_idx_N) {
                if (idx_M > boundary_idx_M || idx_N > boundary_idx_N) {
                    // printf("tid %d is in condition 0 for C.\n", _MYID);
                    memset(dma_C, 0, lenC);
                    get_reply_C = 1;
                }
                else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_N == boundary_idx_N
                    // printf("tid %d is in condition 1 for C.\n", _MYID);
                    int local_N_tmp = sub_N - boundary_idx_N * local_N;
                    int amount_tmp = local_M * local_N_tmp;
                    int lenC_tmp = amount_tmp * sizeof(float);
                    if (lenC_tmp > 0) athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC, strideC, &get_reply_C);
                    else get_reply_C = 1;
                }
                else if (idx_N < boundary_idx_N) { // idx_M == boundary_idx_M && idx_N < boundary_idx_N
                    // printf("tid %d is in condition 2 for C.\n", _MYID);
                    int local_M_tmp = sub_M - boundary_idx_M * local_M;
                    int amount_tmp = local_M_tmp * local_N;
                    int lenC_tmp = amount_tmp * sizeof(float);
                    int bsizeC_tmp = local_M_tmp * sizeof(float);
                    int strideC_tmp = boundary_idx_M * local_M * sizeof(float);
                    c_ldm_tmp = (float *)ldm_malloc(lenC_tmp);
                    // printf("tid %d : local_M_tmp = %d\n", _MYID, local_M_tmp);
                    if (lenC_tmp > 0) athread_dma_iget_stride(c_ldm_tmp, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC_tmp, strideC_tmp, &get_reply_C);
                    else get_reply_C = 1;
                }
                else {  // idx_M == boundary_idx_M && idx_N == boundary_idx_N
                    // printf("tid %d is in condition 3 for C.\n", _MYID);
                    int local_M_tmp = sub_M - boundary_idx_M * local_M;
                    int local_N_tmp = sub_N - boundary_idx_N * local_N;
                    int amount_tmp = local_M_tmp * local_N_tmp;
                    int lenC_tmp = amount_tmp * sizeof(float);
                    int bsizeC_tmp = local_M_tmp * sizeof(float);
                    int strideC_tmp = boundary_idx_M * local_M * sizeof(float);
                    c_ldm_tmp = (float *)ldm_malloc(lenC_tmp);
                    if (lenC_tmp > 0) athread_dma_iget_stride(c_ldm_tmp, cur_C + cid * sub_M * local_N + rid * local_M, lenC_tmp, bsizeC_tmp, strideC_tmp, &get_reply_C);
                    else get_reply_C = 1;
                }
            }
            else {
                // printf("#[%d, %d] tid %d DMA for C has started.\n", ii, jj, _MYID);
                athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC, bsizeC, strideC, &get_reply_C);
            }
            // athread_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC, bsizeC, strideC, &get_reply_C);
            // printf("------tid %d has started DMA for C in round %d.-----\n", _MYID, jj * round_M + ii);

            if (ii > 0 || jj > 0) {
                // if (_MYID == 0) printf("pre_idx_M = %d pre_idx_N = %d.\n", pre_idx_M, pre_idx_N);
                if (pre_idx_M >= boundary_idx_M || pre_idx_N >= boundary_idx_N) {
                    if (pre_idx_M > boundary_idx_M || pre_idx_N > boundary_idx_N) {
                        put_reply = jj * round_M + ii;
                    }
                    else if (pre_idx_M < boundary_idx_M) { // pre_idx_M < boundary_idx_M && pre_idx_N == boundary_idx_N
                        int local_N_tmp = sub_N - boundary_idx_N * local_N;
                        int amount_tmp = local_M * local_N_tmp;
                        int lenC_tmp = amount_tmp * sizeof(float);
                        if (lenC_tmp > 0) athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, lenC_tmp, bsizeC, strideC, &put_reply);
                        else put_reply = jj * round_M + ii;
                    }
                    else if (pre_idx_N < boundary_idx_N) { // pre_idx_M == boundary_idx_M && pre_idx_N < boundary_idx_N
                        int local_M_tmp = sub_M - boundary_idx_M * local_M;
                        int amount_tmp = local_M_tmp * local_N;
                        int lenC_tmp = amount_tmp * sizeof(float);
                        int bsizeC_tmp = local_M_tmp * sizeof(float);
                        int strideC_tmp = boundary_idx_M * local_M * sizeof(float);
                        c_ldm_tmp = (float *)ldm_malloc(lenC_tmp);
                        int idx = 0;
                        for (int j = 0; j < local_N; ++j) {
                            memcpy(c_ldm_tmp + j * local_M_tmp, put_C + j * local_M, bsizeC_tmp);
                        }
                        if (lenC_tmp > 0) { 
                            athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, c_ldm_tmp, lenC_tmp, bsizeC_tmp, strideC_tmp, &put_reply);
                            ldm_free(c_ldm_tmp, lenC_tmp);
                        }
                        else put_reply = jj * round_M + ii;
                    }
                    else {  // pre_idx_M == boundary_idx_M && pre_idx_N == boundary_idx_K
                        int local_M_tmp = sub_M - boundary_idx_M * local_M;
                        int local_N_tmp = sub_N - boundary_idx_N * local_N;
                        int amount_tmp = local_M_tmp * local_N_tmp;
                        int lenC_tmp = amount_tmp * sizeof(float);
                        int bsizeC_tmp = local_M_tmp * sizeof(float);
                        int strideC_tmp = boundary_idx_M * local_M * sizeof(float);
                        c_ldm_tmp = (float *)ldm_malloc(lenC_tmp);
                        for (int j = 0; j < local_N_tmp; ++j) {
                            memcpy(c_ldm_tmp + j * local_M_tmp, put_C + j * local_M, bsizeC_tmp);
                        }
                        if (lenC_tmp > 0) {
                            athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, c_ldm_tmp, lenC_tmp, bsizeC_tmp, strideC_tmp, &put_reply);
                            ldm_free(c_ldm_tmp, lenC_tmp);
                        }
                        else put_reply = jj * round_M + ii;
                    }
                }
                else {
                    athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
                }
                // athread_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
            }
            for (int kk = 0; kk < round_K; ++kk) {
                cur_A = sub_A + kk * sub_M * block_K + ii * block_M;    // 定位到当前A大块
                cur_B = sub_B + jj * sub_K * block_N + kk * block_K;    // 定位到当前B大块
                int next_idx_M, next_idx_N, next_idx_K, *p_next_idx_K = &idx_K;
                if (kk < round_K - 1) {
                    next_A = sub_A + (kk + 1) * sub_M * block_K + ii * block_M;
                    next_idx_M = idx_M;
                    next_B = sub_B + jj * sub_K * block_N + (kk + 1) * block_K;
                    next_idx_N = idx_N;
                }
                else {
                    next_idx_K = 0;
                    p_next_idx_K = &next_idx_K;
                    if (ii < round_M - 1) {
                        next_A = sub_A + (ii + 1) * block_M;
                        next_idx_M = idx_M + 8;
                        next_B = sub_B + jj * sub_K * block_N;
                        next_idx_N = idx_N;
                    }
                    else {
                        next_A = sub_A;
                        next_idx_M = rid;
                        if (jj < round_N - 1) {
                            next_B = sub_B + (jj + 1) * sub_K * block_N;
                            next_idx_N = idx_N + 8;
                        }
                        else {
                            next_A = NULL;
                            next_B = NULL;
                            next_idx_N = -1;
                        }      
                    }
                    // if (jj < round_N - 1) {
                    //     next_A = sub_A + ii * block_M;
                    //     next_B = sub_B + (jj + 1) * sub_K * block_N;
                    // }
                    // else {
                    //     if (ii + 1 < round_M) 
                    //         next_A = sub_A + (ii + 1) * block_M;
                    //     else 
                    //         next_A = NULL;
                    //     next_B = sub_B;
                    // }
                }
                for (int i = 0; i < 8; ++i) {
                    athread_ssync_array();
                    if (_MYID == 0) 
                        printf("#[%d, %d]:round %d begin : [special_A = %d & special_B = %d, idx_M = %d, idx_N = %d, idx_K = %d]:\n", ii, jj, kk * 8 + i, special_A, special_B, idx_M, idx_N, idx_K + 1);
                    // printf("------tid %d in [%d, %d]:round %d-----\n", _MYID, ii, jj, kk * 8 + i);
                    // athread_ssync_array();
                    // for (int id = 0; id < 64; ++id) {
                    //     athread_ssync_array();
                    //     if (_MYID == id)
                    //         // printf("tid %d get_reply_A = %d, get_reply_B = %d, get_reply_C = %d, rma_reply_A = %d, rma_reply_B = %d\n", _MYID, (int)get_reply_A, (int)get_reply_B, (int)get_reply_C, (int)rma_reply_A, (int)rma_reply_B);
                    //         // printf("tid %d special_A = %d special_B = %d\n", _MYID, special_A, special_B);
                    //     athread_ssync_array();
                    // }
                    ++idx_K;
                    float *temp;
                    temp = dma_A; dma_A = rma_A; rma_A = temp;
                    temp = dma_B; dma_B = rma_B; rma_B = temp;
                    
                    if (special_A) {
                        athread_rma_wait_value(&rma_reply_A, 1 + (node_type == type1));
                        rma_reply_A = 0;
                    }
                    else if (node_type == type1) {
                        athread_dma_wait_value(&get_reply_A, 1);
                        get_reply_A = 0;
                    }
                    CRTS_ssync_row();
                    // athread_ssync(ROW_SCOPE, 0xff);
                    special_A = false;
                    // printf("------tid %d in [%d, %d]:round %d recieved A-----\n", _MYID, ii, jj, kk * 8 + i);
                    if (i < 7) {
                        if (idx_M >= boundary_idx_M || idx_K >= boundary_idx_K) {
                            special_A = true;
                            if (node_type == type1) {
                                if (idx_M > boundary_idx_M || idx_K > boundary_idx_K) {
                                    // printf("tid %d is in condition 0 for A in round %d.\n", _MYID, i);
                                    memset(dma_A, 0, lenA);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_K == boundary_idx_K
                                    // printf("tid %d is in condition 1 for A in round %d.\n", _MYID, i);
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int amount_tmp = local_M * local_K_tmp;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    if (lenA_tmp > 0) athread_dma_get_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA, strideA);
                                    memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (idx_K < boundary_idx_K) { // idx_M == boundary_idx_M && idx_K < boundary_idx_K
                                    // printf("tid %d is in condition 2 for A in round %d.\n", _MYID, i);
                                    int local_M_tmp = sub_M - boundary_idx_M * local_M;
                                    int amount_tmp = local_M_tmp * local_K;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    int bsizeA_tmp = local_M_tmp * sizeof(float);
                                    int strideA_tmp = boundary_idx_M * local_M * sizeof(float);
                                    float *a_ldm_tmp = ldm_malloc(lenA_tmp);
                                    // printf("tid %d a_ldm_tmp = %p local_M_tmp = %d lenA_tmp = %d bsizeA_tmp = %d strideA_tmp = %d.\n", _MYID, a_ldm_tmp, local_M_tmp, lenA_tmp / 4, bsizeA_tmp / 4, strideA_tmp / 4);
                                    if (lenA_tmp > 0) athread_dma_get_stride(a_ldm_tmp, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA_tmp, strideA_tmp);
                                    memset(dma_A, 0, lenA);
                                    // printf("tid %d local_M_tmp = %d.\n", _MYID, local_M_tmp);
                                    int idx = 0;
                                    for (int j = 0; j < local_K; ++j) {
                                        for (int i = 0; i < local_M_tmp; ++i) {
                                            dma_A[j * local_M + i] = a_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                    if (lenA_tmp > 0) ldm_free(a_ldm_tmp, lenA_tmp);
                                }
                                else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                                    // printf("tid %d is in condition 3 for A in round %d.\n", _MYID, i);
                                    int local_M_tmp = sub_M - boundary_idx_M * local_M;
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int amount_tmp = local_M_tmp * local_K_tmp;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    int bsizeA_tmp = local_M_tmp * sizeof(float);
                                    int strideA_tmp = boundary_idx_M * local_M * sizeof(float);
                                    float *a_ldm_tmp = ldm_malloc(lenA_tmp);
                                    if (lenA_tmp > 0) athread_dma_get_stride(a_ldm_tmp, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA_tmp, bsizeA_tmp, strideA_tmp);
                                    memset(dma_A, 0, lenA);
                                    int idx = 0;
                                    for (int j = 0; j < local_K_tmp; ++j) {
                                        for (int i = 0; i < local_M_tmp; ++i) {
                                            dma_A[j * local_M + i] = a_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                    if (lenA_tmp > 0) ldm_free(a_ldm_tmp, lenA_tmp);
                                }
                            }
                        }
                        else {
                            if (node_type == type1) {
                                athread_dma_row_ibcast_stride(dma_A, cur_A + (i + 1) * sub_M * local_K + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                            }
                        }
                    }
                    else if (next_A != NULL) {
                        if (next_idx_M >= boundary_idx_M || *p_next_idx_K >= boundary_idx_K) {
                            special_A = true;
                            if (node_type == type1) {
                                // printf("tid %d next_A = %p\n", _MYID, next_A);
                                if (next_idx_M > boundary_idx_M || *p_next_idx_K > boundary_idx_K) {
                                    // printf("tid %d is in condition 0 for A in round %d.\n", _MYID, i);
                                    memset(dma_A, 0, lenA);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (next_idx_M < boundary_idx_M) { // next_idx_M < boundary_idx_M && *p_next_idx_K == boundary_idx_K
                                    // printf("tid %d is in condition 1 for A in round %d.\n", _MYID, i);
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int amount_tmp = local_M * local_K_tmp;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    if (lenA_tmp > 0) athread_dma_get_stride(dma_A, next_A + rid * local_M, lenA_tmp, bsizeA, strideA);
                                    memset(dma_A + amount_tmp, 0, lenA - lenA_tmp);
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                }
                                else if (*p_next_idx_K < boundary_idx_K) { // next_idx_M == boundary_idx_M && *p_next_idx_K < boundary_idx_K
                                    // printf("tid %d is in condition 2 for A in round %d.\n", _MYID, i);
                                    int local_M_tmp = sub_M - boundary_idx_M * local_M;
                                    int amount_tmp = local_M_tmp * local_K;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    int bsizeA_tmp = local_M_tmp * sizeof(float);
                                    int strideA_tmp = boundary_idx_M * local_M * sizeof(float);
                                    float *a_ldm_tmp = ldm_malloc(lenA_tmp);
                                    if (lenA_tmp > 0) athread_dma_get_stride(a_ldm_tmp, next_A + rid * local_M, lenA_tmp, bsizeA_tmp, strideA_tmp);
                                    memset(dma_A, 0, lenA);
                                    int idx = 0;
                                    for (int j = 0; j < local_K; ++j) {
                                        for (int i = 0; i < local_M_tmp; ++i) {
                                            dma_A[j * local_M + i] = a_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                    if (lenA_tmp > 0) ldm_free(a_ldm_tmp, lenA_tmp);
                                }
                                else {  // next_idx_M == boundary_idx_M && *p_next_idx_K == boundary_idx_K
                                    // printf("tid %d is in condition 3 for A in round %d.\n", _MYID, i);
                                    int local_M_tmp = sub_M - boundary_idx_M * local_M;
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int amount_tmp = local_M_tmp * local_K_tmp;
                                    int lenA_tmp = amount_tmp * sizeof(float);
                                    int bsizeA_tmp = local_M_tmp * sizeof(float);
                                    int strideA_tmp = boundary_idx_M * local_M * sizeof(float);
                                    float *a_ldm_tmp = ldm_malloc(lenA_tmp);
                                    if (lenA_tmp > 0) athread_dma_get_stride(a_ldm_tmp, next_A + rid * local_M, lenA_tmp, bsizeA_tmp, strideA_tmp);
                                    memset(dma_A, 0, lenA);
                                    int idx = 0;
                                    for (int j = 0; j < local_K_tmp; ++j) {
                                        for (int i = 0; i < local_M_tmp; ++i) {
                                            dma_A[j * local_M + i] = a_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_row_ibcast(dma_A, dma_A, lenA, &rma_reply_A, &rma_reply_A);
                                    if (lenA_tmp > 0) ldm_free(a_ldm_tmp, lenA_tmp);
                                }
                            }
                        }
                        else {
                            if (node_type == type1) {
                                athread_dma_row_ibcast_stride(dma_A, next_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                            }
                        }
                    }
                    // if (i < 7) {
                    //     athread_dma_row_ibcast_stride(dma_A, cur_A + rid * local_M + (i + 1) * sub_M * local_K, lenA, bsizeA, strideA, &get_reply_A);
                    // }
                    // else if (next_A != NULL) {
                    //     athread_dma_row_ibcast_stride(dma_A, next_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                    // }
                    // if (node_type == type1) printf("#[%d] tid %d has started DMA for A.\n", i, _MYID);
                    
                    athread_ssync_array();
                    if (special_B) {
                        athread_rma_wait_value(&rma_reply_B, 1 + (node_type == type2));
                        rma_reply_B = 0;
                    }
                    else if (node_type == type2) {
                        athread_dma_wait_value(&get_reply_B, 1);
                        get_reply_B = 0;
                    }
                    printf("tid %d idx_K = %d idx_N = %d\n", _MYID, idx_K, idx_N);
                    CRTS_ssync_col();
                    // athread_ssync(COL_SCOPE, 0xff);
                    special_B = false;
                    // printf("------tid %d in [%d, %d]:round %d recieved B-----\n", _MYID, ii, jj, kk * 8 + i);
                    
                    if (i < 7) {
                        if (idx_K >= boundary_idx_K || idx_N >= boundary_idx_N) {
                            special_B = true;
                            if (node_type == type2) {
                                if (idx_K > boundary_idx_K || idx_N > boundary_idx_N) {
                                    printf("tid %d is in condition 0 for B in round %d.\n", _MYID, i);
                                    memset(dma_B, 0, lenB);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (idx_K < boundary_idx_K) { // idx_K < boundary_idx_K && idx_N == boundary_idx_N
                                    printf("tid %d is in condition 1 for B in round %d.\n", _MYID, i);
                                    int local_N_tmp = sub_N - boundary_idx_N * local_N;
                                    int amount_tmp = local_K * local_N_tmp;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    if (lenB_tmp > 0) athread_dma_get_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB, strideB);
                                    memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (idx_N < boundary_idx_N) { // idx_K == boundary_idx_K && idx_N < boundary_idx_N
                                    printf("tid %d is in condition 2 for B in round %d.\n", _MYID, i);
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int amount_tmp = local_K_tmp * local_N;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    int bsizeB_tmp = local_K_tmp * sizeof(float);
                                    int strideB_tmp = boundary_idx_K * local_K * sizeof(float);
                                    float *b_ldm_tmp = ldm_malloc(lenB_tmp);
                                    // printf("b_ldm_tmp = %p\n", b_ldm_tmp);
                                    if (lenB_tmp > 0) athread_dma_get_stride(b_ldm_tmp, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB_tmp, strideB_tmp);
                                    memset(dma_B, 0, lenB);
                                    int idx = 0;
                                    for (int j = 0; j < local_N; ++j) {
                                        for (int i = 0; i < local_K_tmp; ++i) {
                                            dma_B[j * local_K + i] = b_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                    if (lenB_tmp > 0) ldm_free(b_ldm_tmp, lenB_tmp);
                                }
                                else {  // idx_K == boundary_idx_K && idx_N == boundary_idx_N
                                    printf("tid %d is in condition 3 for B in round %d.\n", _MYID, i);
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int local_N_tmp = sub_N - boundary_idx_N * local_N;
                                    int amount_tmp = local_K_tmp * local_N_tmp;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    int bsizeB_tmp = local_K_tmp * sizeof(float);
                                    int strideB_tmp = boundary_idx_K * local_K * sizeof(float);
                                    float *b_ldm_tmp = ldm_malloc(lenB_tmp);
                                    if (lenB_tmp > 0) athread_dma_get_stride(b_ldm_tmp, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB_tmp, bsizeB_tmp, strideB_tmp);
                                    memset(dma_B, 0, lenB);
                                    int idx = 0;
                                    for (int j = 0; j < local_N_tmp; ++j) {
                                        for (int i = 0; i < local_K_tmp; ++i) {
                                            dma_B[j * local_K + i] = b_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                    if (lenB_tmp > 0) ldm_free(b_ldm_tmp, lenB_tmp);
                                }
                            }
                        }
                        else {
                            if (node_type == type2) {
                                athread_dma_col_ibcast_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB, bsizeB, strideB, &get_reply_B);
                            }
                        }
                    }
                    else if (next_B != NULL) {
                        // if (_MYID == 7) printf("next_B = %p\n", next_B);
                        if (*p_next_idx_K >= boundary_idx_K || next_idx_N >= boundary_idx_N) {
                            special_B = true;
                            if (node_type == type2) {
                                if (*p_next_idx_K > boundary_idx_K || next_idx_N > boundary_idx_N) {
                                    printf("tid %d is in condition 0 for B in round %d.\n", _MYID, i);
                                    memset(dma_B, 0, lenB);
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                }
                                else if (*p_next_idx_K < boundary_idx_K) { // *p_next_idx_K < boundary_idx_K && next_idx_N == boundary_idx_N
                                    printf("tid %d is in condition 1 for B in round %d.\n", _MYID, i);
                                    int local_N_tmp = sub_N - boundary_idx_N * local_N;
                                    int amount_tmp = local_K * local_N_tmp;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    printf("----------------0-------------\n");
                                    if (lenB_tmp > 0) athread_dma_get_stride(dma_B, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB, strideB);
                                    printf("----------------1-------------\n");
                                    memset(dma_B + amount_tmp, 0, lenB - lenB_tmp);
                                    printf("----------------2-------------\n");
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                    printf("----------------3-------------\n");
                                }
                                else if (next_idx_N < boundary_idx_N) { // *p_next_idx_K == boundary_idx_K && next_idx_N < boundary_idx_N
                                    printf("tid %d is in condition 2 for B in round %d.\n", _MYID, i);
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int amount_tmp = local_K_tmp * local_N;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    int bsizeB_tmp = local_K_tmp * sizeof(float);
                                    int strideB_tmp = boundary_idx_K * local_K * sizeof(float);
                                    float *b_ldm_tmp = ldm_malloc(lenB_tmp);
                                    if (lenB_tmp > 0) athread_dma_get_stride(b_ldm_tmp, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB_tmp, strideB_tmp);
                                    memset(dma_B, 0, lenB);
                                    int idx = 0;
                                    for (int j = 0; j < local_N; ++j) {
                                        for (int i = 0; i < local_K_tmp; ++i) {
                                            dma_B[j * local_K + i] = b_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                    if (lenB_tmp > 0) ldm_free(b_ldm_tmp, lenB_tmp);
                                }
                                else {  // *p_next_idx_K == boundary_idx_K && next_idx_N == boundary_idx_N
                                    printf("tid %d is in condition 3 for B in round %d.\n", _MYID, i);
                                    int local_K_tmp = sub_K - boundary_idx_K * local_K;
                                    int local_N_tmp = sub_N - boundary_idx_N * local_N;
                                    int amount_tmp = local_K_tmp * local_N_tmp;
                                    int lenB_tmp = amount_tmp * sizeof(float);
                                    int bsizeB_tmp = local_K_tmp * sizeof(float);
                                    int strideB_tmp = boundary_idx_K * local_K * sizeof(float);
                                    float *b_ldm_tmp = ldm_malloc(lenB_tmp);
                                    if (lenB_tmp > 0) athread_dma_get_stride(b_ldm_tmp, next_B + cid * sub_K * local_N, lenB_tmp, bsizeB_tmp, strideB_tmp);
                                    memset(dma_B, 0, lenB);
                                    int idx = 0;
                                    for (int j = 0; j < local_N_tmp; ++j) {
                                        for (int i = 0; i < local_K_tmp; ++i) {
                                            dma_B[j * local_K + i] = b_ldm_tmp[idx++];
                                        }
                                    }
                                    athread_rma_col_ibcast(dma_B, dma_B, lenB, &rma_reply_B, &rma_reply_B);
                                    if (lenB_tmp > 0) ldm_free(b_ldm_tmp, lenB_tmp);
                                }
                            }
                        }
                        else {
                            if (node_type == type2) {
                                athread_dma_col_ibcast_stride(dma_B, next_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
                            }
                        }
                    }
                    // if (node_type == type2) printf("#[%d] tid %d has started DMA for B.\n", i, _MYID);
                    // if (node_type == type2) printf("#%d:%d tid %d DMA for B has started.\n", _MYID, jj * round_M + ii, i);
                    // if (i < 7) {
                    //     athread_dma_col_ibcast_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB, bsizeB, strideB, &get_reply_B);
                    // }
                    // else {
                    //     athread_dma_col_ibcast_stride(dma_B, next_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
                    // }
                    
                    // 使用汇编调优的计算核心计算 local 矩阵乘法
                    // MARK_TIME(trans_st);

                    // transpose(rma_A, cal_A, local_M, local_K);
                    // transpose(rma_B, cal_B, local_K, local_N);
                    transpose(rma_A, local_M, local_K);
                    transpose(rma_B, local_K, local_N);

                    // MARK_TIME(trans_ed);
                    // trans_time += DIFF_TIME(trans_st, trans_ed);

                    // MARK_TIME(calc_st);

                    // kernel_mm(cal_A, cal_B, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    kernel_mm(rma_A, rma_B, c_ldm_new, local_M, local_N, local_K, kernel_type);

                    // MARK_TIME(calc_ed);
                    // calc_time += DIFF_TIME(calc_st, calc_ed);

                    // SIMD处理 subC 分块的计算结果
                    if (kk == round_K - 1 && i == 7) {
                        CRTS_rma_wait_value(&get_reply_C, 1);
                        printf("------tid %d in [%d, %d]:round %d recieved C-----\n", _MYID, ii, jj, kk * 8 + i);
                        get_reply_C = 0;
                        if (idx_M >= boundary_idx_M || idx_N >= boundary_idx_N) {
                            if (idx_M > boundary_idx_M || idx_N > boundary_idx_N) {
                                // do nothing
                            }
                            else if (idx_M < boundary_idx_M) { // idx_M < boundary_idx_M && idx_N == boundary_idx_N
                                int local_N_tmp = sub_N - boundary_idx_N * local_N;
                                int amount_tmp = local_M * local_N_tmp;
                                int lenC_tmp = amount_tmp * sizeof(float);
                                memset(dma_C + amount_tmp, 0, lenC - lenC_tmp);
                            }
                            else if (idx_N < boundary_idx_N) { // idx_M == boundary_idx_M && idx_N < boundary_idx_N
                                int local_M_tmp = sub_M - boundary_idx_M * local_M;
                                int amount_tmp = local_M_tmp * local_N;
                                int lenC_tmp = amount_tmp * sizeof(float);
                                memset(dma_C, 0, lenC);
                                int idx = 0;
                                for (int j = 0; j < local_N; ++j) {
                                    for (int i = 0; i < local_M_tmp; ++i) {
                                        dma_C[j * local_M + i] = c_ldm_tmp[idx++];
                                    }
                                }
                                if (lenC_tmp > 0) ldm_free(c_ldm_tmp, lenC_tmp);
                            }
                            else {  // idx_M == boundary_idx_M && idx_K == boundary_idx_K
                                int local_M_tmp = sub_M - boundary_idx_M * local_M;
                                int local_N_tmp = sub_N - boundary_idx_N * local_N;
                                int amount_tmp = local_M_tmp * local_N_tmp;
                                int lenC_tmp = amount_tmp * sizeof(float);
                                memset(dma_C, 0, lenC);
                                int idx = 0;
                                for (int j = 0; j < local_N_tmp; ++j) {
                                    for (int i = 0; i < local_M_tmp; ++i) {
                                        dma_C[j * local_M + i] = c_ldm_tmp[idx++];
                                    }
                                }
                                // for (int i = 0; i < local_M_tmp; ++i) {
                                //     for (int j = 0; j < local_N_tmp; ++j) {
                                //         printf("%f ", dma_C[j * local_M + i]);
                                //     }
                                //     printf("\n");
                                // }
                                if (lenC_tmp > 0) ldm_free(c_ldm_tmp, lenC_tmp);
                            }
                        }

                        // MARK_TIME(trans_st);

                        // transpose(dma_C, cal_C, local_M, local_N);
                        transpose(dma_C, local_M, local_N);

                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        floatv8 vsrc_f[4], vdst_f[4];
                        doublev8 vsrc_d[4], zeros = 0;
                        double *src = c_ldm_new;
                        // float *dst = cal_C;
                        float *dst = dma_C;
                        for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                            simd_load(vsrc_d[0], src);
                            simd_load(vsrc_d[1], src + 8);
                            simd_load(vsrc_d[2], src + 16);
                            simd_load(vsrc_d[3], src + 24);
                            vsrc_f[0] = vsrc_d[0];
                            vsrc_f[1] = vsrc_d[1];
                            vsrc_f[2] = vsrc_d[2];
                            vsrc_f[3] = vsrc_d[3];
                            simd_load(vdst_f[0], dst);
                            simd_load(vdst_f[1], dst + 8);
                            simd_load(vdst_f[2], dst + 16);
                            simd_load(vdst_f[3], dst + 24);
                            vdst_f[0] = - vsrc_f[0] + vdst_f[0];
                            vdst_f[1] = - vsrc_f[1] + vdst_f[1];
                            vdst_f[2] = - vsrc_f[2] + vdst_f[2];
                            vdst_f[3] = - vsrc_f[3] + vdst_f[3];
                            simd_store(zeros, src);
                            simd_store(zeros, src + 8);
                            simd_store(zeros, src + 16);
                            simd_store(zeros, src + 24);
                            simd_store(vdst_f[0], dst);
                            simd_store(vdst_f[1], dst + 8);
                            simd_store(vdst_f[2], dst + 16);
                            simd_store(vdst_f[3], dst + 24);
                        }

                        // MARK_TIME(trans_st);

                        // transpose(cal_C, dma_C, local_N, local_M);
                        transpose(dma_C, local_N, local_M);
                        
                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        CRTS_dma_wait_value(&put_reply, jj * round_M + ii);
                        temp = dma_C; dma_C = put_C; put_C = temp;
                    }
                }
            }
        }
    }
    // printf("-----tid %d----\n", _MYID);
    put_reply = 0;
    if (pre_idx_M >= boundary_idx_M || pre_idx_N >= boundary_idx_N) {
        if (pre_idx_M > boundary_idx_M || pre_idx_N > boundary_idx_N) {
            // do nothing
        }
        else if (pre_idx_M < boundary_idx_M) { // pre_idx_M < boundary_idx_M && pre_idx_N == boundary_idx_N
            int local_N_tmp = sub_N - boundary_idx_N * local_N;
            int amount_tmp = local_M * local_N_tmp;
            int lenC_tmp = amount_tmp * sizeof(float);
            if (lenC_tmp > 0) athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC_tmp, bsizeC, strideC);
        }
        else if (pre_idx_N < boundary_idx_N) { // pre_idx_M == boundary_idx_M && pre_idx_N < boundary_idx_N
            int local_M_tmp = sub_M - boundary_idx_M * local_M;
            int amount_tmp = local_M_tmp * local_N;
            int lenC_tmp = amount_tmp * sizeof(float);
            int bsizeC_tmp = local_M_tmp * sizeof(float);
            int strideC_tmp = boundary_idx_M * local_M * sizeof(float);
            c_ldm_tmp = (float *)ldm_malloc(lenC_tmp);
            int idx = 0;
            for (int j = 0; j < local_N; ++j) {
                memcpy(c_ldm_tmp + j * local_M_tmp, put_C + j * local_M, bsizeC_tmp);
            }
            if (lenC_tmp > 0) athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, c_ldm_tmp, lenC_tmp, bsizeC_tmp, strideC_tmp);
            if (lenC_tmp > 0) ldm_free(c_ldm_tmp, lenC_tmp);
        }
        else {  // pre_idx_M == boundary_idx_M && pre_idx_N == boundary_idx_K
            int local_M_tmp = sub_M - boundary_idx_M * local_M;
            int local_N_tmp = sub_N - boundary_idx_N * local_N;
            int amount_tmp = local_M_tmp * local_N_tmp;
            int lenC_tmp = amount_tmp * sizeof(float);
            int bsizeC_tmp = local_M_tmp * sizeof(float);
            int strideC_tmp = boundary_idx_M * local_M * sizeof(float);
            c_ldm_tmp = (float *)ldm_malloc(lenC_tmp);
            for (int j = 0; j < local_N_tmp; ++j) {
                memcpy(c_ldm_tmp + j * local_M_tmp, put_C + j * local_M, bsizeC_tmp);
            }
            // if (_MYID == 0) {
            //     for (int i = 0; i < local_M_tmp; ++i) {
            //         for (int j = 0; j < local_N_tmp; ++j) {
            //             printf("%f ", c_ldm_tmp[local_M_tmp * j + i]);
            //         }
            //         printf("\n");
            //     }
            // }
            if (lenC_tmp > 0) athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, c_ldm_tmp, lenC_tmp, bsizeC_tmp, strideC_tmp);
            if (lenC_tmp > 0) ldm_free(c_ldm_tmp, lenC_tmp);
        }
    }
    else {
        athread_dma_put_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC);
    }
    // CRTS_dma_iput_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
    ldm_free(a_ldm, 2 * lenA);
    ldm_free(b_ldm, 2 * lenB);
    ldm_free(c_ldm_new, local_M * local_N * sizeof(double));
    // CRTS_dma_wait_value(&put_reply, 1);
    ldm_free(c_ldm, 2 * lenC);

    // MARK_TIME(total_ed);
    // float total_time = DIFF_TIME(total_st, total_ed);
    // float max_total_time, max_calc_time, max_trans_time;
    // athread_redurt(&total_time, &max_total_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&calc_time, &max_calc_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&trans_time, &max_trans_time, 1, athread_float, OP_max, reduce_buf, 64);
    // if (_MYID == 0 && _CGN == 0) printf("IN CPEs:\n\tmax_total_time is %.2f ms,\tmax_calc_time is %.2f ms,\tmax_trans_time is %.2f ms.\n", max_total_time, max_calc_time, max_trans_time);
}


// 单精度矩阵乘，使用DMA广播，包含转置，输入、输出均为Fortran存储格式
void sgemm_bcast_and_transpose(gemm_args_slave_t para) {
    // TIME_T total_st, total_ed, calc_st, calc_ed, trans_st, trans_ed;
    // float calc_time = 0.0, trans_time = 0.0;
    // float reduce_buf[64];
    // MARK_TIME(total_st);

    int rid = _ROW;
    int cid = _COL;
    float *sub_A = (float *)para->sub_A;    // 核组内矩阵 subA
    float *sub_B = (float *)para->sub_B;    // 核组内矩阵 subB
    float *sub_C = (float *)para->sub_C;    // 核组内矩阵 subC
    int sub_M = para->sub_M;                // subA、subC 的行数
    int sub_N = para->sub_N;                // subB、subC 的列数
    int sub_K = para->sub_K;                // subA 的列数，subB 的行数
    int block_M = para->block_M;            // M 维分块大小
    int block_N = para->block_N;            // N 维分块大小
    int block_K = para->block_K;            // K 维分块大小
    int local_M = block_M / 8;              // 从核内 M 维大小
    int local_N = block_N / 8;              // 从核内 N 维大小
    int local_K = block_K / 8;              // 从核内 K 维大小
    int round_M = sub_M / block_M;          // M 维分块后需计算的轮次 
    int round_N = sub_N / block_N;          // N 维分块后需计算的轮次
    int round_K = sub_K / block_K;          // K 维分块后需计算的轮次
    int kernel_type = para->kernel_type;    // 使用的计算核心的类型
    int type1 = 0, type2 = 7;               // type1：主对角线从核；type2：副对角线从核
    int node_type = (cid ^ rid);
    int lenA = local_M * local_K * sizeof(float);
    int lenB = local_K * local_N * sizeof(float);
    int lenC = local_M * local_N * sizeof(float);
    int bsizeA = local_M * sizeof(float);
    int bsizeB = local_K * sizeof(float);
    int bsizeC = local_M * sizeof(float);
    int strideA = (sub_M - local_M) * sizeof(float);
    int strideB = (sub_K - local_K) * sizeof(float);
    int strideC = (sub_M - local_M) * sizeof(float);
    float *a_ldm = (float *)ldm_malloc(2 * lenA);
    float *b_ldm = (float *)ldm_malloc(2 * lenB);
    float *c_ldm = (float *)ldm_malloc(2 * lenC);
    // float *cal_A = (float *)ldm_malloc(lenA);
    // float *cal_B = (float *)ldm_malloc(lenB);
    // float *cal_C = (float *)ldm_malloc(lenC);
    float *dma_A = a_ldm;                       // 存储下一次计算所需 subA 数据
    float *rma_A = a_ldm + local_M * local_K;   // 存储当前计算所需 subA 数据
    float *dma_B = b_ldm;                       // 存储下一次计算所需 subB 数据
    float *rma_B = b_ldm + local_K * local_N;   // 存储当前计算所需 subB 数据
    float *dma_C = c_ldm;                       // 存储当前计算所需 subC 数据
    float *put_C = c_ldm + local_M * local_N;   // 存储完成计算待传回的 subC 数据
    double *c_ldm_new = (double *)ldm_malloc(local_M * local_N * sizeof(double));
    memset(c_ldm_new, 0, local_M * local_N * sizeof(double));

    crts_rply_t get_reply_A = 0, get_reply_B = 0, get_reply_C = 0, rma_reply = 0, put_reply = 0;
    if (node_type == type1) {
        athread_dma_row_ibcast_stride(dma_A, sub_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
    }
    if (node_type == type2) {
        athread_dma_col_ibcast_stride(dma_B, sub_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
    }
    float *cur_A, *next_A, *cur_B, *next_B, *cur_C, *pre_C;
    for (int ii = 0; ii < round_M; ++ii) {
        for (int jj = 0; jj < round_N; ++jj) {
            pre_C = cur_C;                                          // 上一轮次计算的 subC 分块
            cur_C = sub_C + ii * block_M * sub_N + jj * block_N;    // 本轮次计算的 subC 分块
            CRTS_dma_iget_stride(dma_C, cur_C + cid * sub_M * local_N + rid * local_M, lenC, bsizeC, strideC, &get_reply_C);
            if (ii > 0 || jj > 0) {
                CRTS_dma_iput_stride(pre_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
            }
            for (int kk = 0; kk < round_K; ++kk) {
                cur_A = sub_A + ii * block_M + kk * sub_M * block_K;
                cur_B = sub_B + kk * block_K + jj * sub_K * block_N;
                if (kk < round_K - 1) {
                    next_A = sub_A + ii * block_M + (kk + 1) * sub_M * block_K;
                    next_B = sub_B + (kk + 1) * block_K + jj * sub_K * block_N;
                }
                else {
                    if (jj < round_N - 1) {
                        next_A = sub_A + ii * block_M;
                        next_B = sub_B + (jj + 1) * sub_K * block_N;
                    }
                    else {
                        if (ii + 1 < round_M) 
                            next_A = sub_A + (ii + 1) * block_M;
                        else 
                            next_A = NULL;
                        next_B = sub_B;
                    }
                }
                for (int i = 0; i < 8; ++i) {
                    float *temp;
                    temp = dma_A; dma_A = rma_A; rma_A = temp;
                    temp = dma_B; dma_B = rma_B; rma_B = temp;

                    if (node_type == type1) {
                        CRTS_dma_wait_value(&get_reply_A, 1);
                    }
                    CRTS_ssync_row();
                    if (node_type == type1) {
                        get_reply_A = 0;
                        if (i < 7) {
                            athread_dma_row_ibcast_stride(dma_A, cur_A + rid * local_M + (i + 1) * sub_M * local_K, lenA, bsizeA, strideA, &get_reply_A);
                        }
                        else if (next_A != NULL) {
                            athread_dma_row_ibcast_stride(dma_A, next_A + rid * local_M, lenA, bsizeA, strideA, &get_reply_A);
                        }
                    }

                    if (node_type == type2) {
                        CRTS_dma_wait_value(&get_reply_B, 1);
                    }
                    CRTS_ssync_col();
                    if (node_type == type2) {
                        get_reply_B = 0;
                        if (i < 7) {
                            athread_dma_col_ibcast_stride(dma_B, cur_B + cid * sub_K * local_N + (i + 1) * local_K, lenB, bsizeB, strideB, &get_reply_B);
                        }
                        else {
                            athread_dma_col_ibcast_stride(dma_B, next_B + cid * sub_K * local_N, lenB, bsizeB, strideB, &get_reply_B);
                        }
                    }
                    // 使用汇编调优的计算核心计算 local 矩阵乘法
                    // MARK_TIME(trans_st);

                    // transpose(rma_A, cal_A, local_M, local_K);
                    // transpose(rma_B, cal_B, local_K, local_N);
                    transpose(rma_A, local_M, local_K);
                    transpose(rma_B, local_K, local_N);

                    // MARK_TIME(trans_ed);
                    // trans_time += DIFF_TIME(trans_st, trans_ed);

                    // MARK_TIME(calc_st);

                    // kernel_mm(cal_A, cal_B, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    kernel_mm(rma_A, rma_B, c_ldm_new, local_M, local_N, local_K, kernel_type);

                    // MARK_TIME(calc_ed);
                    // calc_time += DIFF_TIME(calc_st, calc_ed);

                    // SIMD处理 subC 分块的计算结果
                    if (kk == round_K - 1 && i == 7) {
                        CRTS_rma_wait_value(&get_reply_C, 1);
                        get_reply_C = 0;

                        // MARK_TIME(trans_st);

                        // transpose(dma_C, cal_C, local_M, local_N);
                        transpose(dma_C, local_M, local_N);

                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        floatv8 vsrc_f[4], vdst_f[4];
                        doublev8 vsrc_d[4], zeros = 0;
                        double *src = c_ldm_new;
                        // float *dst = cal_C;
                        float *dst = dma_C;
                        for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                            simd_load(vsrc_d[0], src);
                            simd_load(vsrc_d[1], src + 8);
                            simd_load(vsrc_d[2], src + 16);
                            simd_load(vsrc_d[3], src + 24);
                            vsrc_f[0] = vsrc_d[0];
                            vsrc_f[1] = vsrc_d[1];
                            vsrc_f[2] = vsrc_d[2];
                            vsrc_f[3] = vsrc_d[3];
                            simd_load(vdst_f[0], dst);
                            simd_load(vdst_f[1], dst + 8);
                            simd_load(vdst_f[2], dst + 16);
                            simd_load(vdst_f[3], dst + 24);
                            vdst_f[0] = - vsrc_f[0] + vdst_f[0];
                            vdst_f[1] = - vsrc_f[1] + vdst_f[1];
                            vdst_f[2] = - vsrc_f[2] + vdst_f[2];
                            vdst_f[3] = - vsrc_f[3] + vdst_f[3];
                            simd_store(zeros, src);
                            simd_store(zeros, src + 8);
                            simd_store(zeros, src + 16);
                            simd_store(zeros, src + 24);
                            simd_store(vdst_f[0], dst);
                            simd_store(vdst_f[1], dst + 8);
                            simd_store(vdst_f[2], dst + 16);
                            simd_store(vdst_f[3], dst + 24);
                        }

                        // MARK_TIME(trans_st);

                        // transpose(cal_C, dma_C, local_N, local_M);
                        transpose(dma_C, local_N, local_M);
                        
                        // MARK_TIME(trans_ed);
                        // trans_time += DIFF_TIME(trans_st, trans_ed);

                        CRTS_dma_wait_value(&put_reply, ii * round_N + jj);
                        temp = dma_C; dma_C = put_C; put_C = temp;
                    }
                }
            }
        }
    }
    put_reply = 0;
    CRTS_dma_iput_stride(cur_C + cid * sub_M * local_N + rid * local_M, put_C, lenC, bsizeC, strideC, &put_reply);
    ldm_free(a_ldm, 2 * lenA);
    ldm_free(b_ldm, 2 * lenB);
    // ldm_free(cal_A, lenA);
    // ldm_free(cal_B, lenB);
    // ldm_free(cal_C, lenC);
    ldm_free(c_ldm_new, local_M * local_N * sizeof(double));
    CRTS_dma_wait_value(&put_reply, 1);
    ldm_free(c_ldm, 2 * lenC);

    // MARK_TIME(total_ed);
    // float total_time = DIFF_TIME(total_st, total_ed);
    // float max_total_time, max_calc_time, max_trans_time;
    // athread_redurt(&total_time, &max_total_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&calc_time, &max_calc_time, 1, athread_float, OP_max, reduce_buf, 64);
    // athread_redurt(&trans_time, &max_trans_time, 1, athread_float, OP_max, reduce_buf, 64);
    // if (_MYID == 0 && _CGN == 0) printf("IN CPEs:\n\tmax_total_time is %.2f ms,\tmax_calc_time is %.2f ms,\tmax_trans_time is %.2f ms.\n", max_total_time, max_calc_time, max_trans_time);
}

// 单精度矩阵乘，使用DMA广播，输入、输出均为C/C++存储格式
void sgemm_bcast(gemm_args_slave_t para) {
    int rid = _ROW;
    int cid = _COL;
    // if (rid == 0 && cid == 0) printf("sgemm_bcast is running ...\n");
    float *sub_A = (float *)para->sub_A;    // 核组内矩阵 subA
    float *sub_B = (float *)para->sub_B;    // 核组内矩阵 subB
    float *sub_C = (float *)para->sub_C;    // 核组内矩阵 subC
    int sub_M = para->sub_M;                // subA、subC 的行数
    int sub_N = para->sub_N;                // subB、subC 的列数
    int sub_K = para->sub_K;                // subA 的列数，subB 的行数
    int block_M = para->block_M;            // M 维分块大小
    int block_N = para->block_N;            // N 维分块大小
    int block_K = para->block_K;            // K 维分块大小
    int local_M = block_M / 8;              // 从核内 M 维大小
    int local_N = block_N / 8;              // 从核内 N 维大小
    int local_K = block_K / 8;              // 从核内 K 维大小
    int round_M = sub_M / block_M;          // M 维分块后需计算的轮次 
    int round_N = sub_N / block_N;          // N 维分块后需计算的轮次
    int round_K = sub_K / block_K;          // K 维分块后需计算的轮次
    int kernel_type = para->kernel_type;    // 使用的计算核心的类型
    int type1 = 0, type2 = 7;               // type1：主对角线从核；type2：副对角线从核
    int node_type = (cid ^ rid);
    int lenA = local_M * local_K * sizeof(float);
    int lenB = local_K * local_N * sizeof(float);
    int lenC = local_M * local_N * sizeof(float);
    int bsizeA = local_K * sizeof(float);
    int bsizeB = local_N * sizeof(float);
    int bsizeC = local_N * sizeof(float);
    int strideA = (sub_K - local_K) * sizeof(float);
    int strideB = (sub_N - local_N) * sizeof(float);
    int strideC = (sub_N - local_N) * sizeof(float);
    float *a_ldm = (float *)ldm_malloc(2 * lenA);
    float *b_ldm = (float *)ldm_malloc(2 * lenB);
    float *c_ldm = (float *)ldm_malloc(2 * lenC);
    float *dma_A = a_ldm;                       // 存储下一次计算所需 subA 数据
    float *rma_A = a_ldm + local_M * local_K;   // 存储当前计算所需 subA 数据
    float *dma_B = b_ldm;                       // 存储下一次计算所需 subB 数据
    float *rma_B = b_ldm + local_K * local_N;   // 存储当前计算所需 subB 数据
    float *cal_C = c_ldm;                       // 存储当前计算所需 subC 数据
    float *put_C = c_ldm + local_M * local_N;   // 存储完成计算待传回的 subC 数据
    double *c_ldm_new = (double *)ldm_malloc(local_M * local_N * sizeof(double));
    memset(c_ldm_new, 0, local_M * local_N * sizeof(double));
    
    crts_rply_t get_reply_A = 0, get_reply_B = 0, get_reply_C = 0, rma_reply = 0, put_reply = 0;
    if (node_type == type1) {
        athread_dma_row_ibcast_stride(dma_A, sub_A + rid * local_M * sub_K, lenA, bsizeA, strideA, &get_reply_A);
    }
    if (node_type == type2) {
        athread_dma_col_ibcast_stride(dma_B, sub_B + cid * local_N, lenB, bsizeB, strideB, &get_reply_B);
    }
    float *cur_A, *next_A, *cur_B, *next_B, *cur_C, *pre_C;
    for (int ii = 0; ii < round_M; ++ii) {
        for (int jj = 0; jj < round_N; ++jj) {
            pre_C = cur_C;                                          // 上一轮次计算的 subC 分块
            cur_C = sub_C + ii * block_M * sub_N + jj * block_N;    // 本轮次计算的 subC 分块
            CRTS_dma_iget_stride(cal_C, cur_C + rid * local_M * sub_N + cid * local_N, lenC, bsizeC, strideC, &get_reply_C);
            if (ii > 0 || jj > 0) {
                CRTS_dma_iput_stride(pre_C + rid * local_M * sub_N + cid * local_N, put_C, lenC, bsizeC, strideC, &put_reply);
            }
            for (int kk = 0; kk < round_K; ++kk) {
                cur_A = sub_A + ii * block_M * sub_K + kk * block_K;
                cur_B = sub_B + kk * block_K * sub_N + jj * block_N;
                if (kk < round_K - 1) {
                    next_A = sub_A + ii * block_M * sub_K + (kk + 1) * block_K;
                    next_B = sub_B + (kk + 1) * block_K * sub_N + jj * block_N;
                }
                else {
                    if (jj < round_N - 1) {
                        next_A = sub_A + ii * block_M * sub_K;
                        next_B = sub_B + (jj + 1) * block_N;
                    }
                    else {
                        if (ii + 1 < round_M) 
                            next_A = sub_A + (ii + 1) * block_M * sub_K;
                        else 
                            next_A = NULL;
                        next_B = sub_B;
                    }
                }
                for (int i = 0; i < 8; ++i) {
                    float *temp;
                    temp = dma_A; dma_A = rma_A; rma_A = temp;
                    temp = dma_B; dma_B = rma_B; rma_B = temp;

                    if (node_type == type1) {
                        CRTS_dma_wait_value(&get_reply_A, 1);
                    }
                    CRTS_ssync_row();
                    if (node_type == type1) {
                        get_reply_A = 0;
                        if (i < 7) {
                            athread_dma_row_ibcast_stride(dma_A, cur_A + rid * local_M * sub_K + (i + 1) * local_K, lenA, bsizeA, strideA, &get_reply_A);
                        }
                        else if (next_A != NULL) {
                            athread_dma_row_ibcast_stride(dma_A, next_A + rid * local_M * sub_K, lenA, bsizeA, strideA, &get_reply_A);
                        }
                    }

                    if (node_type == type2) {
                        CRTS_dma_wait_value(&get_reply_B, 1);
                    }
                    CRTS_ssync_col();
                    if (node_type == type2) {
                        get_reply_B = 0;
                        if (i < 7) {
                            athread_dma_col_ibcast_stride(dma_B, cur_B + (i + 1) * local_K * sub_N + cid * local_N, lenB, bsizeB, strideB, &get_reply_B);
                        }
                        else {
                            athread_dma_col_ibcast_stride(dma_B, next_B + cid * local_N, lenB, bsizeB, strideB, &get_reply_B);
                        }
                    }
                    // 使用汇编调优的计算核心计算 local 矩阵乘法
                    kernel_mm(rma_A, rma_B, c_ldm_new, local_M, local_N, local_K, kernel_type);
                    // SIMD处理 subC 分块的计算结果
                    if (kk == round_K - 1 && i == 7) {
                        CRTS_rma_wait_value(&get_reply_C, 1);
                        get_reply_C = 0;
                        floatv8 vsrc_f[4], vdst_f[4];
                        doublev8 vsrc_d[4], zeros = 0;
                        double *src = c_ldm_new;
                        float *dst = cal_C;
                        for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                            simd_load(vsrc_d[0], src);
                            simd_load(vsrc_d[1], src + 8);
                            simd_load(vsrc_d[2], src + 16);
                            simd_load(vsrc_d[3], src + 24);
                            vsrc_f[0] = vsrc_d[0];
                            vsrc_f[1] = vsrc_d[1];
                            vsrc_f[2] = vsrc_d[2];
                            vsrc_f[3] = vsrc_d[3];
                            simd_load(vdst_f[0], dst);
                            simd_load(vdst_f[1], dst + 8);
                            simd_load(vdst_f[2], dst + 16);
                            simd_load(vdst_f[3], dst + 24);
                            vdst_f[0] = - vsrc_f[0] + vdst_f[0];
                            vdst_f[1] = - vsrc_f[1] + vdst_f[1];
                            vdst_f[2] = - vsrc_f[2] + vdst_f[2];
                            vdst_f[3] = - vsrc_f[3] + vdst_f[3];
                            simd_store(zeros, src);
                            simd_store(zeros, src + 8);
                            simd_store(zeros, src + 16);
                            simd_store(zeros, src + 24);
                            simd_store(vdst_f[0], dst);
                            simd_store(vdst_f[1], dst + 8);
                            simd_store(vdst_f[2], dst + 16);
                            simd_store(vdst_f[3], dst + 24);
                        }
                        CRTS_dma_wait_value(&put_reply, ii * round_N + jj);
                        temp = cal_C; cal_C = put_C; put_C = temp;
                    }
                }
            }
        }
    }
    put_reply = 0;
    CRTS_dma_iput_stride(cur_C + rid * local_M * sub_N + cid * local_N, put_C, lenC, bsizeC, strideC, &put_reply);
    ldm_free(a_ldm, 2 * lenA);
    ldm_free(b_ldm, 2 * lenB);
    ldm_free(c_ldm_new, local_M * local_N * sizeof(double));
    CRTS_dma_wait_value(&put_reply, 1);
    ldm_free(c_ldm, 2 * lenC);
}

void dgemm_bcast(gemm_args_slave_t para) {
    int rid = _ROW;
    int cid = _COL;
    double *sub_A = (double *)para->sub_A;  // 核组内矩阵 subA
    double *sub_B = (double *)para->sub_B;  // 核组内矩阵 subB
    double *sub_C = (double *)para->sub_C;  // 核组内矩阵 subC
    int sub_M = para->sub_M;                // subA、subC 的行数
    int sub_N = para->sub_N;                // subB、subC 的列数
    int sub_K = para->sub_K;                // subA 的列数，subB 的行数
    int block_M = para->block_M;            // M 维分块大小
    int block_N = para->block_N;            // N 维分块大小
    int block_K = para->block_K;            // K 维分块大小
    int local_M = block_M / 8;              // 从核内 M 维大小
    int local_N = block_N / 8;              // 从核内 N 维大小
    int local_K = block_K / 8;              // 从核内 K 维大小
    int round_M = sub_M / block_M;          // M 维分块后需计算的轮次 
    int round_N = sub_N / block_N;          // N 维分块后需计算的轮次
    int round_K = sub_K / block_K;          // K 维分块后需计算的轮次
    int kernel_type = para->kernel_type;    // 使用的计算核心的类型
    int type1 = 0, type2 = 7;               //type1：主对角线从核；type2：副对角线从核
    int node_type = (cid ^ rid);
    int lenA = local_M * local_K * sizeof(double);
    int lenB = local_K * local_N * sizeof(double);
    int lenC = local_M * local_N * sizeof(double);
    int bsizeA = local_K * sizeof(double);
    int bsizeB = local_N * sizeof(double);
    int bsizeC = local_N * sizeof(double);
    int strideA = (sub_K - local_K) * sizeof(double);
    int strideB = (sub_N - local_N) * sizeof(double);
    int strideC = (sub_N - local_N) * sizeof(double);
    double *a_ldm = (double *)ldm_malloc(2 * lenA);
    double *b_ldm = (double *)ldm_malloc(2 * lenB);
    double *c_ldm = (double *)ldm_malloc(2 * lenC);
    double *dma_A = a_ldm;                       // 存储下一次计算所需 subA 数据
    double *rma_A = a_ldm + local_M * local_K;   // 存储当前计算所需 subA 数据
    double *dma_B = b_ldm;                       // 存储下一次计算所需 subB 数据
    double *rma_B = b_ldm + local_K * local_N;   // 存储当前计算所需 subB 数据
    double *cal_C = c_ldm;                       // 存储当前计算所需 subC 数据
    double *put_C = c_ldm + local_M * local_N;   // 存储完成计算待传回的 subC 数据
    double *c_ldm_new = (double *)ldm_malloc(local_M * local_N * sizeof(double));
    memset(c_ldm_new, 0, local_M * local_N * sizeof(double));
    
    crts_rply_t get_reply_A = 0, get_reply_B = 0, get_reply_C = 0, rma_reply = 0, put_reply = 0;
    if (node_type == type1) {
        athread_dma_row_ibcast_stride(dma_A, sub_A + rid * local_M * sub_K, lenA, bsizeA, strideA, &get_reply_A);
    }
    if (node_type == type2) {
        athread_dma_col_ibcast_stride(dma_B, sub_B + cid * local_N, lenB, bsizeB, strideB, &get_reply_B);
    }
    double *cur_A, *next_A, *cur_B, *next_B, *cur_C, *pre_C;
    for (int ii = 0; ii < round_M; ++ii) {
        for (int jj = 0; jj < round_N; ++jj) {
            pre_C = cur_C;                                          // 上一轮次计算的 subC 分块
            cur_C = sub_C + ii * block_M * sub_N + jj * block_N;    // 本轮次计算的 subC 分块
            CRTS_dma_iget_stride(cal_C, cur_C + rid * local_M * sub_N + cid * local_N, lenC, bsizeC, strideC, &get_reply_C);
            if (ii > 0 || jj > 0) {
                CRTS_dma_iput_stride(pre_C + rid * local_M * sub_N + cid * local_N, put_C, lenC, bsizeC, strideC, &put_reply);
            }
            for (int kk = 0; kk < round_K; ++kk) {
                cur_A = sub_A + ii * block_M * sub_K + kk * block_K;
                cur_B = sub_B + kk * block_K * sub_N + jj * block_N;
                if (kk < round_K - 1) {
                    next_A = sub_A + ii * block_M * sub_K + (kk + 1) * block_K;
                    next_B = sub_B + (kk + 1) * block_K * sub_N + jj * block_N;
                }
                else {
                    if (jj < round_N - 1) {
                        next_A = sub_A + ii * block_M * sub_K;
                        next_B = sub_B + (jj + 1) * block_N;
                    }
                    else {
                        if (ii + 1 < round_M) 
                            next_A = sub_A + (ii + 1) * block_M * sub_K;
                        else 
                            next_A = NULL;
                        next_B = sub_B;
                    }
                }
                for (int i = 0; i < 8; ++i) {
                    double *temp;
                    temp = dma_A; dma_A = rma_A; rma_A = temp;
                    temp = dma_B; dma_B = rma_B; rma_B = temp;

                    if (node_type == type1) {
                        CRTS_dma_wait_value(&get_reply_A, 1);
                    }
                    CRTS_ssync_row();
                    if (node_type == type1) {
                        get_reply_A = 0;
                        if (i < 7) {
                            athread_dma_row_ibcast_stride(dma_A, cur_A + rid * local_M * sub_K + (i + 1) * local_K, lenA, bsizeA, strideA, &get_reply_A);
                        }
                        else if (next_A != NULL) {
                            athread_dma_row_ibcast_stride(dma_A, next_A + rid * local_M * sub_K, lenA, bsizeA, strideA, &get_reply_A);
                        }
                    }

                    if (node_type == type2) {
                        CRTS_dma_wait_value(&get_reply_B, 1);
                    }
                    CRTS_ssync_col();
                    if (node_type == type2) {
                        get_reply_B = 0;
                        if (i < 7) {
                            athread_dma_col_ibcast_stride(dma_B, cur_B + (i + 1) * local_K * sub_N + cid * local_N, lenB, bsizeB, strideB, &get_reply_B);
                        }
                        else {
                            athread_dma_col_ibcast_stride(dma_B, next_B + cid * local_N, lenB, bsizeB, strideB, &get_reply_B);
                        }
                    }

                    kernel_dmm_naive(rma_A, rma_B, c_ldm_new, local_M, local_N, local_K);
                    // SIMD处理 subC 分块的计算结果
                    if (kk == round_K - 1 && i == 7) {
                        CRTS_rma_wait_value(&get_reply_C, 1);
                        get_reply_C = 0;
                        doublev8 vsrc_d[4], vdst_d[4], zeros = 0;
                        double *src = c_ldm_new;
                        double *dst = cal_C;
                        for (int j = 0; j < local_M * local_N; j += 32, src += 32, dst += 32) {
                            simd_load(vsrc_d[0], src);
                            simd_load(vsrc_d[1], src + 8);
                            simd_load(vsrc_d[2], src + 16);
                            simd_load(vsrc_d[3], src + 24);
                            simd_load(vdst_d[0], dst);
                            simd_load(vdst_d[1], dst + 8);
                            simd_load(vdst_d[2], dst + 16);
                            simd_load(vdst_d[3], dst + 24);
                            vdst_d[0] = - vsrc_d[0] + vdst_d[0];
                            vdst_d[1] = - vsrc_d[1] + vdst_d[1];
                            vdst_d[2] = - vsrc_d[2] + vdst_d[2];
                            vdst_d[3] = - vsrc_d[3] + vdst_d[3];
                            simd_store(zeros, src);
                            simd_store(zeros, src + 8);
                            simd_store(zeros, src + 16);
                            simd_store(zeros, src + 24);
                            simd_store(vdst_d[0], dst);
                            simd_store(vdst_d[1], dst + 8);
                            simd_store(vdst_d[2], dst + 16);
                            simd_store(vdst_d[3], dst + 24);
                        }
                        CRTS_dma_wait_value(&put_reply, ii * round_N + jj);
                        temp = cal_C; cal_C = put_C; put_C = temp;
                    }
                }
            }
        }
    }
    put_reply = 0;
    CRTS_dma_iput_stride(cur_C + rid * local_M * sub_N + cid * local_N, put_C, lenC, bsizeC, strideC, &put_reply);
    ldm_free(a_ldm, 2 * lenA);
    ldm_free(b_ldm, 2 * lenB);
    ldm_free(c_ldm_new, local_M * local_N * sizeof(double));
    CRTS_dma_wait_value(&put_reply, 1);
    ldm_free(c_ldm, 2 * lenC);
}