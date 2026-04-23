source ./swptenv.sh
source $SWPYTORCH_DIR/setenv-swpython
source $SWPYTORCH_DIR/setenv-swpytorch

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/home/export/online1/mdt00/shisuan/swliuyao/jiangyq/swpex_fft/swops
export STASK_MALLOC_CROSS=1

export SWDNN=ON

bsub -I -p -akernel -shared -b -q q_sw_expr -n 1 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000 -mpecg 6 python3 myfno2.py infer --model-path ./model/test_gomo --test-path ./test_proc_thread.csv
