# 编译运行说明

## 一、分支说明
### 1. 代码分支：dev/v2.2
```bash
git checkout dev/v2.2
```

## 二、文件夹配置
### 1. 配置路径
#### 修改Jit_Driver.cpp中的算子库路径(修改下述路径)
- pathname << "/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/";
- shfile.open("/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/kernel_folder.slave/1.sh");

## 三、编译
### 1. 清空环境
```bash 
make clean
```

### 2. 编译矩阵乘模块
```bash
cd modules/mat_mult/ && make && cd ../../
```

### 3. 编译基础模块
```
cd modules/basic/ && bash sw_makefile && cd ../../
```

### 4. 编译融合算子
- 注意，fusion-kernels中编译包含所有测试样例的算子，但FusionKernel.hpp中仅注册当前测试所需算子，即不要注册全部算子。
```bash
cd fusion-kernels/ && make -j20 && cd ../
```

### 5. 编译oalib_obj
```bash
rm -rf Operator.o && make oalib_obj -j20
```

### 6. 编译oa_main.F90
```bash
rm -rf manual_main && make manual_main
```

## 四、运行
### 1. 若要生成融合算子，则需`make watch`
### 2. 运行manual_main命令
```bash
make run NCGS=1 NI=32 NJ=32 NK=32 NE=1
```

- NCGS:核组数
- NI,NJ,NK:3D网格规模
- NE:重复迭代次数

## 补充
- 若要调整默认启动线程/从核数，需要执行bsub_warp_openarray.sh脚本，以重新编译oalib_obj
```bash
# 命令
bash bsub_warp_openarray.sh <线程数>
# 样例
bash bsub_warp_openarray.sh 64
```