#ifndef __ARGS_H__
#define __ARGS_H__

typedef struct gemm_args_slave {
    void *sub_A;
    void *sub_B;
    void *sub_C;
    int sub_M;
    int sub_N;
    int sub_K;
    int pad_M;
    int pad_N;
    int pad_K;
    int block_M;
    int block_N;
    int block_K;
    int kernel_type;
    float alpha;
    float beta;
} gemm_args_slave, *gemm_args_slave_t;

#endif // __ARGS_H__
