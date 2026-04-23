# 运行说明
## 一、分支说明
### 1. 代码分支 dev/v2.2
```bash
git checkout dev/v2.2                   
```

## 二、文件夹配置
### 1. 修改makefile的计算库路径(修改下述路径)
- OPEN_ARRAY=/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/build.slave/
###  2. 配置输入网格数据大小与路径
- 修改config.txt的网格大小与数据文件。其中，数据文件以软链接的方式给到。

## 三、GOMO编译与运行
### 编译
```bash
make clean && make -j20
```
### 确认配置
```bash
cd bin
```
确认config.txt的数据规模大小
- Line4-6的im,jm,jk
- Line39的problem

### 运行
```bash
bash run.sh
```
- 结果日志覆盖保存到my_logs文件夹下

## 四、GOMO性能测量

### 1. 性能测量文件夹配置
```bash
cd sampling
```

#### 修改文件夹重OpenArray及GOMO路径为自己的文件夹路径
例，替换其中`/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/GOMO.slave/`为自己对应项目路径

### 2. 启动python环境
```bash
source /usr/sw/swpython/use-swpython # 之后按推荐选1即可
```

### 3. 确认性能测量脚本配置（run.py）
Line105：CASERUN=True表示开启测量，否则表示不测量
Line107-113：表示待测量的进程规模（虽然是列表，但建议单个测试）
注意，运行前先执行`qload -w`查看q_share可用进程（主核MPE）数量，超过则报错。

### 4. 确认GOMO输入数据规模
GOMO.slave/bin/config.txt
- 性能测量建模调优，以1024 x 1024 x50 为基准。
- 百万核可扩展性实验，以8192 x 8192 x 50为基准。

### 5. 运行性能测量脚本（run.py）
```bash
python run.py
```
## 六、GOMO性能建模
### 1. 进入性能建模文件夹
```bash
cd swfno
```

### 2. 配置信息
swfno/myswfno2.py:29-312
测量数据文件路径，需要建模的函数列表。
其中，测量数据文件按 \<线程数\>/\<进程数\>.csv的格式组织。目前测量的是1024 x 1024 x 50网格规模的程序数据。
```python
profiling_data_path = "/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/GOMO.slave/sampling/timer/result"
# func_list = ["internal_u_","internal_q_"]
func_list = ["internal_u_"]
```

### 3. 运行程序
```bash
bash run.sh
```

### 4. 运行结果
```log
[swliuyao@sw_hpc_103 swfno]$ bash run.sh 
Job <6586977> has been submitted to queue <q_sw_expr>
waiting for dispatch ...
dispatching ...
[6586977 ## mn337: 31888 ## 2024-12-12/17:48:06] cnodenum= 1, job-resource-list: 21545[mpemap:0x1][spemap:0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF]
[6586977 ## mn337: 31888 ## 2024-12-12/17:48:06] control node is: mn337.
[6586977 ## mn337: 31888 ## 2024-12-12/17:48:06] sub control node number is 1, list: mn062.
hello
model define
model
run train...
0
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
train done.
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
eval done.
0 95.437262800056487 452844.625 3.7467548847198486 7.1582914988199873
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
TrainSet Relative Error: [0.71190846 0.83213574 2.7880566  4.8404174  0.10882134 5.1917043
 1.4306086  3.720358  ]
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
run _fft
_fft_sw run_fft begin! 
_fft_sw run_fft end! 
double_scale: 1
_fft_sw run_fft begin! 
irfft idist 17 33
_fft_sw run_fft end! 
double_scale: 0.030303
TestSet Relative Error: [6.132989  6.7001595 8.641726 ]
run train time= 158.35207414627075
[6586977 ## mn337: 31888 ## 2024-12-12/17:52:15] job_finished. use-time: 248.571790 (secs)
Job 6586977 has been finished.
```

## Todo
- [x] 创建新工作分支及远程分支（不要push到此dev/v2.0原分支）
- [x] 性能测量自动化
    - 脚本中提交作业命令，sampling/run.py:10
        - 其中线程参数`-cgsp`是写死状态
    - 注意，.h文件修改后，make或跳过编译。需参照手册clean/rm掉部分目标文件，再make
    - **目标**
        1. 实现套壳作业提交自定义脚本，脚本流程大致为：
            - 获取启动的进程、线程数量
            - 根据线程数量，自动替换../build.slave/fusion-kernels/common.h:11的SLAVES宏数值为实际启动线程数
            - 重编译oalib_obj(参照../build.slave/ECNU_README.md的编译过程，需要先clean部分内容)
            - 重新编译GOMO（参照ECNU_README.md编译GOMO过程，要先clean）
            - 执行bsub命令
        2. 修改提交作业命令，接入上述套壳作业提交自定义脚本
        3. 修改上下文代码，注意考虑不同计算网格数、进程数、线程数的csv文件保存（避免当前同进程数量，但不同线程数量的csv会覆盖）
- [x] 性能建模自动化
    - 性能测量中，运行run.py后，对应测量数据生成在sampling/timer/result/<进程数>.csv中，时间单位进9位到秒（例如gomo,main, 1, 539533344130, 539533344315中，即表示539.533344315秒）
    - 性能建模部分，输入数据数据编辑：swfno/myfno2.py:202-204
        - in_x为输入数据（样本0进程数，样本0线程数，样本1进程数，样本1线程数...）
        - in_y为输出数据（样本0运行时间，样本0运行时间。。。）
    - 目前数据为手动粘入，先需要编写脚本，实现自动数据从sampling/timer/result/<进程数>.csv到swfno/myfno2.py的装载
        - 注意，路径需要命令行pwd得到，不可从vscode的copy path得到。否则报错
        - 需要考虑灵活性，即不一定是main，可能需要灵活读取其他函数的运行时间数据。
    - **目标**
        1. 实现性能测量数据自动读取方法，可从直接从性能测量结果自动读取装载数据
        2. 方法可选择csv中不同函数的时间数据（即对不同函数建模）
        3. *补充预测方法
        4. *实现模型保存、加载方法。注意命名合理性（不同计算网格大小对应不同模型）
- [x] 性能建模优化 @GDF
    - **目标**
        1. 训练模型，让Test Err看起来合理
- [ ] 性能调优自动化 @LLL
    - **目标**
        1. 实现自动调优方法，利用性能建模工具，搜索<进程数，线程数>配置空间，给出最优<进程数，线程数>
        2. 方法可自圆其说（运行时间、机时费。。。）
    - **要求**
        1. 算法可自圆其说
        2. 进程线程数量不低于最低阈值（对于1024 x 1024 x 50的网格而言，进程线程数量不低于<1024,64>）
- [ ] *编写自动替换OpenArray、GOMO路径字符串为当前项目路径的自动脚本