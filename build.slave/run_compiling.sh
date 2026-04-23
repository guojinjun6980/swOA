#!/bin/bash
make clean
cd modules/mat_mult/ && make && cd ../../
cd modules/basic/ && bash sw_makefile && cd ../../
cd fusion-kernels/ && make -j20 && cd ../
rm -rf Operator.o && make oalib_obj -j20