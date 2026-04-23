#ifndef __SUMMA_H__
#define __SUMMA_H__

#include <vector>
#include <utility>
#include <functional>
#include <mpi.h>

static void MPI_Comm_Deleter(MPI_Comm *comm) {
    MPI_Comm_free(comm);
}

template<typename T>
using deleted_unique_ptr = std::unique_ptr<T, std::function<void(T *)>>;

void calc_interval(std::vector<std::pair<int, int>>& interval, int comm_size, int K_nb, int K);
void calc_interval_balanced(std::vector<std::pair<int, int>>& interval, int comm_size, int K_nb, int K);

template <typename T>
void summa(MPI_Comm comm_grid, int Pr, int Pc, const int row_A, const int col_A, const int row_B, const int col_B, 
            const int K, const int K_col_nb, const int K_row_nb, const int block_size,
            T* A_local, T* B_local, T* C_local);

template <typename T>
void print_fmatrix(const T M[], const int n_row, const int n_col) {
    for (int i = 0; i < n_row; ++i) {
        for (int j = 0; j < n_col; ++j) {
            std::cout << M[j * n_row + i] << '\t';
        }
        std::cout << std::endl;
    }
}

#endif // __SUMMA_H__
