#ifndef __KERNEL_SW_TFUNC_HPP__
#define __KERNEL_SW_TFUNC_HPP__

namespace oa {
    namespace sw {
        typedef struct T_func_args
        {
            void *input;
            void *output;
            int len;
        }T_func_args, *T_func_args_t;

        template <typename T>
        void buffer_exp_sw(T *output, T *input, int len);

        template <typename T>
        void buffer_sqrt_sw(T *output, T *input, int len);
    }
}

#endif