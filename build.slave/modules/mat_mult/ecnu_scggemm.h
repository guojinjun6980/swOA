#ifndef __SCGGEMM_H__
#define __SCGGEMM_H__

template <typename T>
void transpose(const T* src, T* dest, int row, int col);

template <typename T>
void mpe_matrix_multipilication(const T* A, const T* B, T* C, int M, int N, int K);

template <typename T>
void padding_zero(const T* src, T* dest, int M, int N, int newM, int newN, int use_master);

template <typename T>
void padding_restore(const T* src, T* dest, int M, int N, int newM, int newN, int use_master);

template <typename T>
void f_padding_zero(const T* src, T* dest, int M, int N, int newM, int newN, int use_master);

template <typename T>
void f_padding_restore(const T* src, T* dest, int M, int N, int newM, int newN, int use_master);

void get_block_size(int *blockSize, int len);

void get_kernel_type(int *kerneltype, int block_K);

void get_padding_size(int *newLen, int blockSize, int len);

template <typename T>
void scggemm(MPI_Comm comm, T* A_f, T* B_f, T* C_f, int M, int N, int K);

#endif // __SCGGEMM_H__
