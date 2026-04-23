#include <slave.h>
#include <math_cxl_9cg.h>
#include <stdio.h>
#include <math.h>
#include "../../fusion-kernels/common.h"
#define thread_num SLAVES

typedef struct T_func_args
{
	void *input;
    void *output;
    int len;
}T_func_args, *T_func_args_t;

void kernel_vexp(T_func_args_t para){
    int myid = _MYID;
    // printf("Slave %d is running kernel_vexp\n", myid);
    void *input = para->input;
    void *output = para->output;
    int len = para->len;
    int task_total = len / 8;
    int task_sigle = task_total / thread_num;
    int task_rest = task_total % thread_num;
    int task_actual = task_sigle + (myid < task_rest ? 1 : 0);
    int start = myid * task_sigle * 8 + (myid < task_rest ? myid * 8 : task_rest * 8);
    int local_len = task_actual * 8;
    int size_byte;
    // void *input_ldm, *output_ldm;
    double input_ldm[8192], output_ldm[8192];
    int max_len = 8192;
    if (local_len > max_len) {    //受LDM大小限制
        int max_byte = max_len * sizeof(double);
        // input_ldm = ldm_malloc(max_byte);
        // if (input_ldm == NULL) {
        //     printf("Input_ldm molloc error!\n");
        //     return;
        // }
        // output_ldm = ldm_malloc(max_byte);
        // if (output_ldm == NULL) {
        //     printf("Output_ldm molloc error!\n");
        //     ldm_free(input_ldm, max_byte);
        //     return;
        // }
        int round = local_len / max_len + (local_len % max_len == 0 ? 0 : 1);
        int i;
        for (i = 0; i < round - 1; ++i) {
            athread_dma_get(input_ldm, (double *)input + start + i * max_len, max_byte);
            vexp((double *)input_ldm, (double *)output_ldm, max_len);
            athread_dma_put((double *)output + start + i * max_len, output_ldm, max_byte);
        }
        int rest_len = local_len - i * max_len;
        int rest_byte = rest_len * sizeof(double);
        athread_dma_get(input_ldm, (double *)input + start + i * max_len, rest_byte);
        vexp((double *)input_ldm, (double *)output_ldm, rest_len);
        athread_dma_put((double *)output + start + i * max_len, output_ldm, rest_byte);
        // ldm_free(input_ldm, max_byte);
        // ldm_free(output_ldm, max_byte);
    }
    else {
        // printf("slave %d report : local_len is %d\n", myid, local_len);
        size_byte = local_len * sizeof(double);
        // input_ldm = ldm_malloc(size_byte);
        // if (input_ldm == NULL && local_len != 0) {
        //     printf("slave %d report : Input_ldm molloc error!\n", myid);
        //     return;
        // }
        // output_ldm = ldm_malloc(size_byte);
        // if (output_ldm == NULL && local_len != 0) {
        //     printf("slave %d report : Output_ldm molloc error!\n", myid);
        //     ldm_free(input_ldm, size_byte);
        //     return;
        // }
        athread_dma_get(input_ldm, (double *)input + start, size_byte);
        vexp((double *)input_ldm, (double *)output_ldm, local_len);
        athread_dma_put((double *)output + start, output_ldm, size_byte);
        // ldm_free(input_ldm, size_byte);
        // ldm_free(output_ldm, size_byte);
    }
    // printf("Slave %d is out kernel_vexp\n", myid);
}

void kernel_vsqrt(T_func_args_t para){
    int myid = _MYID;
    double* input = para->input;
    double* output = para->output;
    int len = para->len;
    int task_total = len / 8;
    int task_sigle = task_total / thread_num;
    int task_rest = task_total % thread_num;
    int task_actual = task_sigle + (myid < task_rest ? 1 : 0);
    int start = myid * task_sigle * 8 + (myid < task_rest ? myid * 8 : task_rest * 8);
    int local_len = task_actual * 8;
    int size_byte;
    double input_ldm[8192], output_ldm[8192];
    int max_len = 8192;
    if (local_len > max_len) {    //受LDM大小限制
        int max_byte = max_len * sizeof(double);
        int round = local_len / max_len + (local_len % max_len == 0 ? 0 : 1);
        int i;
        for (i = 0; i < round - 1; ++i) {
            athread_dma_get(input_ldm, input + start + i * max_len, max_byte);
            vsqrt(input_ldm, output_ldm, max_len);
            athread_dma_put(output + start + i * max_len, output_ldm, max_byte);
        }
        int rest_len = local_len - i * max_len;
        int rest_byte = rest_len * sizeof(double);
        athread_dma_get(input_ldm, input + start + i * max_len, rest_byte);
        vsqrt(input_ldm, output_ldm, rest_len);
        athread_dma_put(output + start + i * max_len, output_ldm, rest_byte);
    }
    else {
        size_byte = local_len * sizeof(double);
        athread_dma_get(input_ldm, input + start, size_byte);
        vsqrt(input_ldm, output_ldm, local_len);
        athread_dma_put(output + start, output_ldm, size_byte);
    }
}
