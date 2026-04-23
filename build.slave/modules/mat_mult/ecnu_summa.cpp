#include <iostream>
#include <string>
#include <memory>
#include <athread.h>
#include "ecnu_summa.h"
#include "ecnu_scggemm.h"

#include <sys/time.h>

// #define DEBUG_ECNU_SUMMA
#define use_CPE

typedef struct timeval TIME_T;
#define MARK_TIME(t) gettimeofday(&t, NULL)
#define DIFF_TIME(start, end) ((end.tv_sec-start.tv_sec)*1e3+(end.tv_usec-start.tv_usec)*1e-3) // ms

void calc_interval(std::vector<std::pair<int, int>>& interval, int comm_size, int K_nb, int K) {
    for (int i = 0; i < comm_size; ++i) {
        interval[i].first = i == 0 ? 0 : interval[i - 1].second + 1;
        interval[i].second = interval[i].first + K_nb - 1 < K ? interval[i].first + K_nb - 1 : K - 1;
    }
}

void calc_interval_balanced(std::vector<std::pair<int, int>>& interval, int comm_size, int K_nb, int K) {
    for (int i = 0; i < comm_size; ++i) {
        interval[i].first = i == 0 ? 0 : interval[i - 1].second + 1;
        interval[i].second = interval[i].first + K_nb - 2 + (i < K % comm_size || K % comm_size == 0 ? 1 : 0);
    }
}

/*
    SUMMA方法实现分布式矩阵乘
    全局矩阵A、B、C分布式存储在各个核组内，单个核组内局部矩阵记为A'、B'、C'
    MPI_Comm comm_grid：二维通信域
    int Pr：进程网格行数
    int Pc：进程网格列数
    const int row_A：局部矩阵 A' 行数
    const int col_A：局部矩阵 A' 列数
    const int row_B：局部矩阵 B' 行数
    const int col_B：局部矩阵 B' 列数
    const int K：全局矩阵 A 列数，全局矩阵 B 行数
    const int K_col_nb：全局矩阵 A 列的进程级分块大小
    const int K_row_nb：全局矩阵 B 行的进程级分块大小
    const int block_size：K 维计算时的分块大小，block <= max(K_col_nb, K_row_nb);
    float A_local[]：局部矩阵 A'
    float B_local[]：局部矩阵 B'
    float C_local[]：局部矩阵 C'
*/
template <typename T>
void summa(MPI_Comm comm_grid, int Pr, int Pc, const int row_A, const int col_A, const int row_B, const int col_B, 
            const int K, const int K_col_nb, const int K_row_nb, const int block_size,
            T* A_local, T* B_local, T* C_local) {
    double calc_start, calc_end, calc_time = 0.0;
    unsigned long start, end;
    unsigned long communication_cycle = 0, calculation_cycle = 0;
    double summa_start = MPI_Wtime();

    int size, rank;
    MPI_Comm_size(comm_grid, &size);
    MPI_Comm_rank(comm_grid, &rank);
    // if (rank == 0) printf("ecnu_summa is running...\n");
    // if (rank == 0) printf("comm size is %d\n", size);
    
#ifdef use_CPE
    athread_init();
#endif

    if (size == 1) {
        calc_start = MPI_Wtime();
        memset(C_local, 0, row_A * col_B * sizeof(T));
#ifdef use_CPE
        // 启动从核计算局部矩阵乘法
        scggemm(comm_grid, A_local, B_local, C_local, row_A, col_B, K);
#else
        // 主核直接计算局部矩阵乘法
        std::cout << "Using MPE for calculation." << std::endl;
        for (int jj = 0; jj < col_B; ++jj) {
            for (int ii = 0; ii < row_A; ++ii) {
                for (int kk = 0; kk < K; ++kk) {
                    C_local[jj * row_A + ii] += A_local[kk * row_A + ii] * B_local[jj * row_B + kk];
                    // std::cout << A_local[kk * row_A + ii] << " * " << B_local[jj * row_B + kk] << " = " << C_local[jj * row_A + ii] << std::endl;
                }
            }
        }
#endif // use_CPE
        calc_end = MPI_Wtime();
        calc_time = calc_end - calc_start;
    }
    else {
        // 划分通信域
        MPI_Comm row_comm, col_comm;
        int row_color = rank % Pr;
        int col_color = rank / Pr;
        MPI_Comm_split(comm_grid, row_color, col_color, &row_comm);     // 行通信域
        MPI_Comm_split(comm_grid, col_color, row_color, &col_comm);     // 列通信域
        deleted_unique_ptr<MPI_Comm> _row_comm(&row_comm, MPI_Comm_Deleter);
        int row_comm_size, row_comm_rank;
        MPI_Comm_size(row_comm, &row_comm_size);
        MPI_Comm_rank(row_comm, &row_comm_rank); // 获取行通信域内的进程号
        deleted_unique_ptr<MPI_Comm> _col_comm(&col_comm, MPI_Comm_Deleter);
        int col_comm_size, col_comm_rank;
        MPI_Comm_size(col_comm, &col_comm_size);
        MPI_Comm_rank(col_comm, &col_comm_rank); // 获取列通信域内的进程号
        // if (rank == 0) printf("row_comm_size is %d\n", row_comm_size);
        // if (rank == 0) printf("col_comm_size is %d\n", col_comm_size);

        // 计算各核组内局部矩阵 A' 列号分布区间和 B' 行号分布区间
        std::vector<std::pair<int, int>> A_col_interval(row_comm_size);
        std::vector<std::pair<int, int>> B_row_interval(col_comm_size);
        calc_interval_balanced(A_col_interval, row_comm_size, K_col_nb, K);
        calc_interval_balanced(B_row_interval, col_comm_size, K_row_nb, K);
#ifdef DEBUG_ECNU_SUMMA
        for (int i = 0; i < row_comm_size; ++i) {
            if (rank == 0) std::cout << "A_col_interval[" << i << "].first = " << A_col_interval[i].first << ", A_col_interval[" << i << "].second = " << A_col_interval[i].second << std::endl;
        }
        for (int i = 0; i < col_comm_size; ++i) {
            if (rank == 0) std::cout << "B_row_interval[" << i << "].first = " << B_row_interval[i].first << ", B_row_interval[" << i << "].second = " << B_row_interval[i].second << std::endl;
        }
#endif // DEBUG_ECNU_SUMMA

        int MPI_DATA_TYPE;
        if (std::is_same<T, float>::value) {
            MPI_DATA_TYPE = MPI_FLOAT;
        }
        else if (std::is_same<T, double>::value) {
            MPI_DATA_TYPE = MPI_DOUBLE;
        }
        // std::cout << "rank " << rank << ":  row_A = " << row_A << ", col_B = " << col_B << ", block_size = " << block_size << std::endl;
        memset(C_local, 0, row_A * col_B * sizeof(T));
        std::unique_ptr<T> buffer_A_0(new T[row_A * block_size]);
        std::unique_ptr<T> buffer_A_1(new T[row_A * block_size]);
        std::unique_ptr<T> buffer_B_0(new T[block_size * col_B]);
        std::unique_ptr<T> buffer_B_1(new T[block_size * col_B]);
        T* buff_ptr_A_cur = buffer_A_0.get();
        T* buff_ptr_B_cur = buffer_B_0.get();
        T* buff_ptr_A_next;
        T* buff_ptr_B_next;
        int nb_global = K / block_size + (K % block_size == 0 ? 0 : 1);
        
#ifdef DEBUG_ECNU_SUMMA
        if (rank == 0) std::cout << "Pr = " << Pr << " Pc = " << Pc <<  " block_size = " << block_size << " nb_global = " << nb_global << std::endl;
#endif // DEBUG_ECNU_SUMMA

        int owner_A = 0, owner_B = 0;
        int st = 0;
        int ed = block_size - 1;   // 由于输入要求block_size <= 分块大小，因此无需判断
        int bcast_size = block_size;

        // A第一块数据一定在行通信域首个进程中
        // comm_start = MPI_Wtime();
        // start = athread_time_cycle();
        if (row_comm_rank == owner_A) {
            buff_ptr_A_cur = A_local;       // 需广播的A部分在内存中已经连续
        }
        // std::cout << "rank " << rank << ": A bcast size is = " << row_A * bcast_size << std::endl;
        MPI_Bcast(buff_ptr_A_cur, row_A * bcast_size, MPI_DATA_TYPE, owner_A, row_comm);
        // std::cout << "rank " << rank << ": A bcast has done." << std::endl;
        if (ed == A_col_interval[owner_A].second) ++owner_A;
        
        // B第一块数据一定在列通信域首个进程中
        if (col_comm_rank == owner_B) {
            int idx = 0;
            for (int j = 0; j < col_B; ++j) {
                for (int i = 0; i < bcast_size; ++i) {
                    buff_ptr_B_cur[idx++] = B_local[j * row_B + i];     // 将需广播的B部分装入连续内存
                }
            }
        }
        // std::cout << "rank " << rank << ": B bcast size is = " << bcast_size * col_B << std::endl;
        MPI_Bcast(buff_ptr_B_cur, bcast_size * col_B, MPI_DATA_TYPE, owner_B, col_comm);
        // std::cout << "rank " << rank << ": B bcast has done." << std::endl;
        if (ed == B_row_interval[owner_B].second) ++owner_B;
        // end = athread_time_cycle();
        // communication_cycle = end - start;
        // comm_end = MPI_Wtime();
        // comm_time += comm_end - comm_start;
        // double max_comm_time;
        // MPI_Reduce(&comm_time, &max_comm_time, 1, MPI_DOUBLE, MPI_MAX, 0, comm_grid);
        // if (rank == 0) std::cout << "first communication time is " << max_comm_time * 1e3 << " ms" << std::endl;

        MPI_Request* request_A = new MPI_Request[nb_global];
        MPI_Request* request_B = new MPI_Request[nb_global];
        bool flag = 1;
        int calc_size;  // 记录上一轮数据需要计算的尺寸
        for (int k = 1; k < nb_global; ++k) {
            flag = !flag;
            buff_ptr_A_next = flag ? buffer_A_0.get() : buffer_A_1.get();
            buff_ptr_B_next = flag ? buffer_B_0.get() : buffer_B_1.get();
            // 列范围为[k * block_size, (k + 1) * block_size - 1]
            // 数组存储每个进程的列范围，例如{[0, 2], [3, 5], [6]}
            // 记录上次广播的进程号
            // 如果本次列范围在进程号列范围内，则该进程广播；若部分在范围内则部分广播，进程号+1进程广播剩余部分（需保证block_size <= 分块大小， 即一次广播的数据最多分散在两个进程上）
            st = k * block_size;
            ed = st + block_size - 1;
            calc_size = bcast_size;
            bcast_size = block_size;
            if (ed >= K) {
                ed = K - 1;
                bcast_size = K - st;
            }
            if (st >= A_col_interval[owner_A].first && ed <= A_col_interval[owner_A].second) {  // owner_A具有全部需广播的数据
                if (row_comm_rank == owner_A) {
                    T* A_local_ptr = A_local + (st - A_col_interval[owner_A].first) * row_A;
                    buff_ptr_A_next = A_local_ptr;       // 需广播的A部分在内存中已经连续
                }
                MPI_Ibcast(buff_ptr_A_next, row_A * bcast_size, MPI_DATA_TYPE, owner_A, row_comm, request_A + k);
// #ifdef DEBUG_ECNU_SUMMA
//                 if (row_comm_rank == owner_A) {
//                     std::cout << "rank : " << rank << " bcast A in round : " << k << std::endl;
//                     print_fmatrix(buff_ptr_A_next, row_A, bcast_size);
//                 }
// #endif // DEBUG_ECNU_SUMMA
                if (ed == A_col_interval[owner_A].second) ++owner_A;
            }
            else {  // 如果当前owner_A中只有部分需广播数据，则先将部分数据发送给下一owner_A，由下一owner_A进行广播
                int part1_col_size = A_col_interval[owner_A].second - st + 1;
                if (row_comm_rank == owner_A) {
                    T* A_local_ptr = A_local + (st - A_col_interval[owner_A].first) * row_A;
                    buff_ptr_A_next = A_local_ptr;
                    MPI_Send(buff_ptr_A_next, row_A * part1_col_size, MPI_DATA_TYPE, owner_A + 1, k, row_comm);
                    buff_ptr_A_next = flag ? buffer_A_0.get() : buffer_A_1.get();
                }
                ++owner_A;
                if (row_comm_rank == owner_A) {
                    MPI_Status s;
                    MPI_Recv(buff_ptr_A_next, row_A * bcast_size, MPI_DATA_TYPE, owner_A - 1, k, row_comm, &s);
                    int part2_col_size = bcast_size - part1_col_size;
                    T* buff_ptr_A_post = buff_ptr_A_next + row_A * part1_col_size;
                    int idx = 0;
                    for (int i = 0; i < row_A * part2_col_size; ++i) {
                        buff_ptr_A_post[idx] = A_local[idx];
                        ++idx;
                    }
                }
                MPI_Ibcast(buff_ptr_A_next, row_A * bcast_size, MPI_DATA_TYPE, owner_A, row_comm, request_A + k);
// #ifdef DEBUG_ECNU_SUMMA
//                 if (row_comm_rank == owner_A) {
//                     std::cout << "rank : " << rank << " bcast A in round : " << k << std::endl;
//                     print_fmatrix(buff_ptr_A_next, row_A, bcast_size);
//                 }
// #endif // DEBUG_ECNU_SUMMA
            }
            // std::cout << "rank " << rank << ": A" << k << " bcast has started." << std::endl;

            if (st >= B_row_interval[owner_B].first && ed <= B_row_interval[owner_B].second) {  // owner_B具有全部需广播的数据
                if (col_comm_rank == owner_B) {
                    T* B_local_ptr = B_local + st - B_row_interval[owner_B].first;
                    int idx = 0;
                    for (int j = 0; j < col_B; ++j) {
                        for (int i = 0; i < bcast_size; ++i) {
                            buff_ptr_B_next[idx++] = B_local_ptr[j * row_B + i];     // 将需广播的B部分装入连续内存
                        }
                    }
                }
                MPI_Ibcast(buff_ptr_B_next, bcast_size * col_B, MPI_DATA_TYPE, owner_B, col_comm, request_B + k);
// #ifdef DEBUG_ECNU_SUMMA
//                 if (col_comm_rank == owner_B) {
//                     std::cout << "rank : " << rank << " bcast B in round : " << k << std::endl;
//                     print_fmatrix(buff_ptr_B_next, bcast_size, col_B);
//                 }
// #endif // DEBUG_ECNU_SUMMA
                if (ed == B_row_interval[owner_B].second) ++owner_B;
            }
            else {
                int part1_row_size = B_row_interval[owner_B].second - st + 1;
                if (col_comm_rank == owner_B) {
                    T* B_local_ptr = B_local + st - B_row_interval[owner_B].first;
                    for (int j = 0; j < col_B; ++j) {
                        for (int i = 0; i < part1_row_size; ++i) {
                            buff_ptr_B_next[j * bcast_size + i] = B_local_ptr[j * row_B + i];     // 将需广播的B部分装入连续内存
                        }
                    }
                    MPI_Send(buff_ptr_B_next, part1_row_size * col_B, MPI_DATA_TYPE, owner_B + 1, k, col_comm);
                }
// #ifdef DEBUG_ECNU_SUMMA
//                 if (col_comm_rank == owner_B) {
//                     std::cout << "rank : " << rank << " send B in round : " << k << std::endl;
//                     print_fmatrix(buff_ptr_B_next, part1_row_size, col_B);
//                 }
// #endif // DEBUG_ECNU_SUMMA
                ++owner_B;
                if (col_comm_rank == owner_B) {
                    MPI_Status s;
                    MPI_Recv(buff_ptr_B_next, part1_row_size * col_B, MPI_DATA_TYPE, owner_B - 1, k, col_comm, &s);
                    int part2_row_size = bcast_size - part1_row_size;
                    T* buff_ptr_B_post = buff_ptr_B_next + part1_row_size;
                    for (int j = 0; j < col_B; ++j) {
                        for (int i = 0; i < part2_row_size; ++i) {
                            buff_ptr_B_post[j * bcast_size + i] = B_local[j * row_B + i];
                        }
                    }
                }
                MPI_Ibcast(buff_ptr_B_next, bcast_size * col_B, MPI_DATA_TYPE, owner_B, col_comm, request_B + k);
// #ifdef DEBUG_ECNU_SUMMA
//                 if (col_comm_rank == owner_B) {
//                     std::cout << "rank : " << rank << " bcast B in round : " << k << std::endl;
//                     print_fmatrix(buff_ptr_B_next, bcast_size, col_B);
//                 }
// #endif // DEBUG_ECNU_SUMMA
            }
            // std::cout << "rank " << rank << ": B" << k << " bcast has started." << std::endl;

            MPI_Status s_A, s_B;
            if (k > 1) MPI_Wait(request_A + k - 1, &s_A);
            if (k > 1) MPI_Wait(request_B + k - 1, &s_B);

#ifdef DEBUG_ECNU_SUMMA
            for (int i = 0; i < size; ++i) {
                MPI_Barrier(comm_grid);
                if (rank == i) {
                    std::cout << "rank : " << rank << " buff_ptr_A in round : " << k << std::endl;
                    print_fmatrix(buff_ptr_A_cur, row_A, calc_size);
                    std::cout << "rank : " << rank << " buff_ptr_B in round : " << k << std::endl;
                    print_fmatrix(buff_ptr_B_cur, calc_size, col_B);
                }
            }
#endif // DEBUG_ECNU_SUMMA
            calc_start = MPI_Wtime();
            // start = athread_time_cycle();
#ifdef use_CPE
            // if (rank == 0) std::cout << "SUMMA round " << k << " ... ";
            // 核组启动从核计算局部矩阵乘法
            // std::cout << "rank : " << rank << " is running scggemm ..." << std::endl;
            scggemm(comm_grid, buff_ptr_A_cur, buff_ptr_B_cur, C_local, row_A, col_B, calc_size);
            // std::cout << "rank : " << rank << " finised scggemm." << std::endl;
            // if (rank == 0) std::cout << "has finished." << std::endl;
#else
            // 主核直接计算局部矩阵乘法
            for (int jj = 0; jj < col_B; ++jj) {
                for (int ii = 0; ii < row_A; ++ii) {
                    for (int kk = 0; kk < calc_size; ++kk) {
                        C_local[jj * row_A + ii] += buff_ptr_A_cur[kk * row_A + ii] * buff_ptr_B_cur[jj * row_B + kk];
                    }
                }
            }
#endif // use_CPE
            // end = athread_time_cycle();
            calc_end = MPI_Wtime();
            // calculation_cycle = end - start;
            calc_time += calc_end - calc_start;
            // if (k == 1 && rank == 0) {
            //     std::cout << "In CGs:\n" << communication_cycle << std::endl;
            //     std::cout << "\tsingle round communication cycle is " << communication_cycle << std::endl;
            //     std::cout << "\tsingle round calculation cycle is " << calculation_cycle << std::endl;
            //     std::cout << "\tcommunication calculation ratio is " << 1.0 * communication_cycle / calculation_cycle << std::endl;
            // }
#ifdef DEBUG_ECNU_SUMMA
            for (int i = 0; i < size; ++i) {
                MPI_Barrier(comm_grid);
                if (rank == i) {
                    std::cout << "rank : " << rank << " C_local in round : " << k << std::endl;
                    print_fmatrix(C_local, row_A, col_B);
                }
            }
#endif // DEBUG_ECNU_SUMMA
            buff_ptr_A_cur = buff_ptr_A_next;
            buff_ptr_B_cur = buff_ptr_B_next;
        }
        calc_size = bcast_size;
        MPI_Status s_A, s_B;
        if (nb_global > 1) MPI_Wait(request_A + nb_global - 1, &s_A);
        if (nb_global > 1) MPI_Wait(request_B + nb_global - 1, &s_B);

#ifdef DEBUG_ECNU_SUMMA
        for (int i = 0; i < size; ++i) {
            MPI_Barrier(comm_grid);
            if (rank == i) {
                std::cout << "rank : " << rank << " buff_ptr_A in round : " << nb_global << std::endl;
                print_fmatrix(buff_ptr_A_cur, row_A, calc_size);
                std::cout << "rank : " << rank << " buff_ptr_B in round : " << nb_global << std::endl;
                print_fmatrix(buff_ptr_B_cur, calc_size, col_B);
            }
        }
#endif // DEBUG_ECNU_SUMMA
        calc_start = MPI_Wtime();
        // start = athread_time_cycle();
#ifdef use_CPE
        // if (rank == 0) std::cout << "SUMMA final round ... ";
        // 启动从核计算局部矩阵乘法
        scggemm(comm_grid, buff_ptr_A_cur, buff_ptr_B_cur, C_local, row_A, col_B, calc_size);
        // if (rank == 0) std::cout << "has finished." << std::endl;
#else
        // 主核直接计算局部矩阵乘法
        if (rank == 0) std::cout << "Using MPE for calculation." << std::endl;
        for (int jj = 0; jj < col_B; ++jj) {
            for (int ii = 0; ii < row_A; ++ii) {
                for (int kk = 0; kk < calc_size; ++kk) {
                    C_local[jj * row_A + ii] += buff_ptr_A_cur[kk * row_A + ii] * buff_ptr_B_cur[jj * row_B + kk];
                    std::cout << buff_ptr_A_cur[kk * row_A + ii] << " * " << buff_ptr_B_cur[jj * row_B + kk] << " = " << C_local[jj * row_A + ii] << std::endl;
                }
            }
        }
#endif // use_CPE
        // end = athread_time_cycle();
        calc_end = MPI_Wtime();
        // calculation_cycle = end - start;
        calc_time += calc_end - calc_start;
        // if (nb_global == 1 && rank == 0) {
        //     std::cout << "In CGs:\n" << std::endl;
        //     std::cout << "\tsingle round communication cycle is " << communication_cycle << std::endl;
        //     std::cout << "\tsingle round calculation cycle is " << calculation_cycle << std::endl;
        //     std::cout << "\tThe communication calculation ratio is " << 1.0 * communication_cycle / calculation_cycle << std::endl;
        // }
#ifdef DEBUG_ECNU_SUMMA
            for (int i = 0; i < size; ++i) {
                MPI_Barrier(comm_grid);
                if (rank == i) {
                    std::cout << "rank : " << rank << " C_local in round : " << nb_global << std::endl;
                    print_fmatrix(C_local, row_A, col_B);
                }
            }
#endif // DEBUG_ECNU_SUMMA
        delete[] request_A;
        delete[] request_B;
    }

#ifdef use_CPE
    athread_halt();
#endif

    double summa_end = MPI_Wtime();
    double summa_time = summa_end - summa_start;
    double max_summa_time = summa_time, max_calc_time = calc_time;
    if (size > 1) MPI_Reduce(&summa_time, &max_summa_time, 1, MPI_DOUBLE, MPI_MAX, 0, comm_grid);
    if (size > 1) MPI_Reduce(&calc_time, &max_calc_time, 1, MPI_DOUBLE, MPI_MAX, 0, comm_grid);
    if (rank == 0) {
        std::cout << "In SUMMA:" << std::endl;
        std::cout << "\tecnu_summa time is " << max_summa_time * 1e3 << " ms" << "\tecnu_summa calculation time is " << max_calc_time * 1e3 << " ms" << std::endl;
        // std::cout << "\tThe proportion of the calculation part to the total time is " << 1.0 * max_calc_time / max_summa_time << std::endl;
    }
}

template void summa<float>(MPI_Comm comm_grid, int Pr, int Pc, const int row_A, const int col_A, const int row_B, const int col_B, 
            const int K, const int K_col_nb, const int K_row_nb, const int block_size,
            float* A_local, float* B_local, float* C_local);

// template void summa<double>(MPI_Comm comm_grid, int Pr, int Pc, const int row_A, const int col_A, const int row_B, const int col_B, 
//             const int K, const int K_col_nb, const int K_row_nb, const int block_size,
//             double* A_local, double* B_local, double* C_local);