# -*- coding: utf-8 -*-
import os
import re


def extract_zzzall_total(log_file_path):
    zzzall_totals = []
    with open(log_file_path, 'r') as file:
        for line in file:
            if 'zzzall' in line:
                parts = line.split()
                if len(parts) >= 5:
                    try:
                        total = float(parts[4])
                        zzzall_totals.append(total)
                    except ValueError:
                        continue
    return zzzall_totals[2] if len(zzzall_totals) > 2 else None


if __name__ == '__main__':
    
    # 运行GOMO，百万核扩展
    scaling_cgs = 16000 # 核组数
    scaling_log_path = "./my_logs/scaling.log"  # 日志路径
    # 删除旧日志
    os.system("rm -rf {}".format(scaling_log_path))
    # 提交作业
    os.system("bsub -b -o {} -I -J xxx_job -q q_swliuyao -share_size 7000 -host_stack 1024 -n {} -cgsp 64 -exclu ./GOMO".format(scaling_log_path,scaling_cgs))
    
    # 运行GOMO，基准
    baseline_cgs = 1024 # 核组数
    baseline_log_path = "./my_logs/baseline.log"    # 日志路径
    # 删除旧日志
    os.system("rm -rf {}".format(baseline_log_path))
    # 提交作业
    os.system("bsub -b -o {} -I -J xxx_job -q q_swliuyao -share_size 7000 -host_stack 1024 -n {} -cgsp 64 -exclu ./GOMO".format(baseline_log_path,baseline_cgs))

    # 从日志抽取GOMO迭代步运行时间
    baseline_elapse = extract_zzzall_total(baseline_log_path)
    scaling_elapse = extract_zzzall_total(scaling_log_path)
    
    # 计算并行效率
    speedup = baseline_elapse / scaling_elapse
    parallel_efficiency = speedup / scaling_cgs * baseline_cgs
    
    # 打印测试结果
    print("基准       {:6d} 核组（{:8d}核）, 耗时: {:8.2f}s".format(baseline_cgs,baseline_cgs*65,baseline_elapse))
    print("百万核扩展 {:6d} 核组（{:8d}核）, 耗时: {:8.2f}s".format(scaling_cgs,scaling_cgs*65,scaling_elapse))
    print("并行效率：{:.2f}%".format(100*parallel_efficiency))
