#!/bin/bash
cd ../
make clean
bash bsub_warp_gomo.sh 64
cd ./bin