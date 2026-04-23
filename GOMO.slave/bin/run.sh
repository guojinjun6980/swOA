set -x
# time bsub -b  -o ./my_logs/gomo-swoa-8192-host_stack1024-n-16000-iend100.log -I  -J xxx_job -q  q_share -share_size 7000 -host_stack 1024 -n 16000 -cgsp 64 -exclu ./GOMO
time bsub -health 0 -b -p -o ./my_logs/20250401-1600-q_swliuyao-0.log -J hzy_job -q q_swliuyao -share_size 7000 -host_stack 1024 -n 1600 -cgsp 64 -exclu ./GOMO
time bsub -health 0 -b -p -o ./my_logs/20250401-1600-q_swliuyao-1.log -J hzy_job -q q_swliuyao -share_size 7000 -host_stack 1024 -n 1600 -cgsp 64 -exclu ./GOMO
time bsub -health 0 -b -p -o ./my_logs/20250401-1600-q_swliuyao-2.log -J hzy_job -q q_swliuyao -share_size 7000 -host_stack 1024 -n 1600 -cgsp 64 -exclu ./GOMO

# time bsub -b -I  -J xxx_job -q  q_share -share_size 7000 -host_stack 1024 -n 684 -cgsp 56 -exclu ./GOMO
# time bsub -b -I  -J xxx_job -q  q_share -share_size 7000 -host_stack 1024 -n 315 -cgsp 48 -exclu ./GOMO
# time bsub -b -I  -J xxx_job -q  q_share -share_size 7000 -host_stack 1024 -n 779 -cgsp 48 -exclu ./GOMO
# time bsub -b -I  -J xxx_job -q  q_share -share_size 7000 -host_stack 1024 -n 600 -cgsp 48 -exclu ./GOMO