#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <athread.h>
#include <math.h>
#include <ctime>
#include "kernel_sw_Tfunc.hpp"

extern "C" {
    void SLAVE_FUN(kernel_vexp)();
    void SLAVE_FUN(kernel_vsqrt)();
}

namespace oa {
    namespace sw {
        template <typename T>
        void buffer_exp_sw(T *output, T *input, int len)
        {   
            // std::cout << "Host is running buffer_exp_sw..." << std::endl;
            T_func_args arg;
            arg.len = len / 8 * 8;
            double *input_double, *output_double;
            if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
                input_double = (double *)libc_aligned_malloc(len * sizeof(double));
                if (input_double == nullptr) {
                    printf("host report : input_double molloc error!\n");
                    return;
                }
                output_double = (double *)libc_aligned_malloc(len * sizeof(double));
                if (output_double == nullptr) {
                    printf("host report : output_double molloc error!\n");
                    libc_aligned_free(input_double);
                    return;
                }
                for (int i = 0; i < len; ++i) {
                    input_double[i] = static_cast<double>(input[i]);
                }
                arg.input = input_double + len % 8;
                arg.output = output_double + len % 8;
            }
            else if (std::is_same<T, double>::value) {
                arg.input = input + len % 8;
                arg.output = output + len % 8;
            }
            athread_spawn(slave_kernel_vexp, &arg);
            if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
                for (int i = 0; i < len % 8; ++i) {
                    output_double[i] = exp(input_double[i]);
                }
            }
            else {
                for (int i = 0; i < len % 8; ++i) {
                    output[i] = exp(input[i]);
                }
            }
            athread_join();
            if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
                for (int i = 0; i < len; ++i) {
                    output[i] = static_cast<T>(output_double[i]);
                }
                libc_aligned_free(input_double);
                libc_aligned_free(output_double);
            }
            // std::cout << "Host is out buffer_exp_sw..." << std::endl;
        }
        template void buffer_exp_sw(int *output, int *input, int len);
        template void buffer_exp_sw(float *output, float *input, int len);
        template void buffer_exp_sw(double *output, double *input, int len);

        template <typename T>
        void buffer_sqrt_sw(T *output, T *input, int len)
        {   
            T_func_args arg;
            std::cout << "len = " << len << std::endl;
            arg.len = len / 8 * 8;
            double *input_double, *output_double;
            if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
                input_double = (double *)libc_aligned_malloc(len * sizeof(double));
                if (input_double == nullptr) {
                    printf("host report : input_double molloc error!\n");
                    return;
                }
                output_double = (double *)libc_aligned_malloc(len * sizeof(double));
                if (output_double == nullptr) {
                    printf("host report : output_double molloc error!\n");
                    libc_aligned_free(input_double);
                    return;
                }
                for (int i = 0; i < len; ++i) {
                    input_double[i] = static_cast<double>(input[i]);
                }
                arg.input = input_double + len % 8;
                arg.output = output_double + len % 8;
            }
            else if (std::is_same<T, double>::value) {
                arg.input = input + len % 8;
                arg.output = output + len % 8;
            }
            athread_spawn(slave_kernel_vsqrt, &arg);
            if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
                for (int i = 0; i < len % 8; ++i) {
                    output_double[i] = sqrt(input_double[i]);
                }
            }
            else {
                for (int i = 0; i < len % 8; ++i) {
                    output[i] = sqrt(input[i]);
                }
            }
            athread_join();
            if (std::is_same<T, int>::value || std::is_same<T, float>::value) {
                for (int i = 0; i < len; ++i) {
                    output[i] = static_cast<T>(output_double[i]);
                }
                libc_aligned_free(input_double);
                libc_aligned_free(output_double);
            }
        }
        template void buffer_sqrt_sw(int *output, int *input, int len);
        template void buffer_sqrt_sw(float *output, float *input, int len);
        template void buffer_sqrt_sw(double *output, double *input, int len);
    }
}
