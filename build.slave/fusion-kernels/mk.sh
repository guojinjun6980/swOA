sw5cc -host main.c -c
sw5cc -O0   kernel_slave_13527600874346049264.c  -slave -c
sw5cc -O0   kernel_host_13527600874346049264.c  -host -c
sw5cc -O0 main.o  kernel_host_13527600874346049264.o kernel_slave_13527600874346049264.o -hybrid
