source ./swptenv.sh
source $SWPYTORCH_DIR/setenv-swpython
source $SWPYTORCH_DIR/setenv-swpytorch

# source /usr/sw/swpython/setenv-swpython
# source /usr/sw/swpython/setenv-torch

# source /home/export/online1/mdt00/shisuan/swliuyao/SWPyTorch_inst/setenv-swpython
# source /home/export/online1/mdt00/shisuan/swliuyao/SWPyTorch_inst/setenv-swpytorch
# export SPAWN_MODE=auto

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/home/export/online1/mdt00/shisuan/swliuyao/jiangyq/swpex_fft/swops
export STASK_MALLOC_CROSS=1

export SWDNN=ON
# bsub  -I -p -akernel -shared -b -q q_share -n 1 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000 -mpecg 6 python3 data.py
bsub  -I -p -akernel -shared -b -q q_share -n 60 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000 -mpecg 6 python3 myfno2.py train --model-path ./model --data-path ./train_input.csv
# bsub -I -p -akernel -shared -b -q q_sw_expr -n 1 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000 -mpecg 6 python3 myfno2.py eval --model-path ./model --data-path ./output.csv
# bsub -I -p -akernel -shared -b -q q_share -n 1 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000 -mpecg 6 python3 myfno2.py infer  --infer-path ./test_proc_thread.csv --elapsed-list ./elapsed_time_list.csv

# bsub -I -p -akernel -b -q q_sw_expr -N 1 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000 -mpecg 6 python3 myfno.py
# bsub -I -p -akernel -b -q q_sw_expr -N 1 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000  python3 $1

#bsub -I -p -akernel -shared -b -q q_sw_expr -n 6 -cgsp 64 -host_stack 1024 -ro_size 256 -share_size 1600 -cross_size 60000 -mpecg 6  python3 myfno2copy2.py train --model-path ./new10 --data-path ./train_input.csv
