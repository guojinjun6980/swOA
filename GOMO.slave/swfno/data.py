import csv
import math
from random import random
import pandas as pd # 用于数据输出

def process_group(data_group):
    mp = {}
    np = {}
    tree = {}
    profiling = 0
    se = set()

    for row in data_group:
        callee = row[2]
        callers = row[3]
        x = int(float(row[4]))
        calleeTime0 = float(row[5])
        calleeTime1 = float(row[6])

        if callers not in tree:
            tree[callers] = {callee: [x, calleeTime0, calleeTime1]}
        else:
            tree[callers][callee] = [x, calleeTime0, calleeTime1]

        if callee not in mp:
            mp[callee] = calleeTime0
        else:
            mp[callee] += calleeTime0

        profiling += calleeTime1 - calleeTime0

    def f(tree, tr):
        nonlocal mp
        if tr in tree:
            for child in tree[tr]:
                mp[tr] -= tree[tr][child][2]
                if child not in se:
                    f(tree, child)
            se.add(tr)

    f(tree, "main")
    return mp


grouped_data = {}

f_num = {}
# 读取 CSV 文件

with open('input.csv', 'r', encoding='utf-8') as file:
    csv_reader = csv.reader(file)
    # 跳过表头（如果有）
    next(csv_reader, None)
    tp = {}
    tp1 = {}
    for row in csv_reader:
        nProcs = row[0]
        nThreads = row[1]
        group_key = (nProcs, nThreads)
        if group_key not in grouped_data:
            grouped_data[group_key] = []
        grouped_data[group_key].append(row)
        if (row[2], row[3]) not in f_num:
            f_num[(row[2], row[3])] = 1
        else :
            f_num[(row[2], row[3])] += 1
    #     if (row[2], row[3]) == ('MPI_Isend', 'bcond3_v_'):
    #         if (nProcs, nThreads) not in tp:
    #             tp[(nProcs, nThreads)] = 1
    #         else :
    #             tp[(nProcs, nThreads)] += 1
    #
    #     if (row[2], row[3]) == ('gomo','main'):
    #         if (nProcs, nThreads) not in tp1:
    #             tp1[(nProcs, nThreads)] = 1
    #         else :
    #             tp1[(nProcs, nThreads)] += 1
    #
    # print(tp.keys() - tp1.keys())
    # print(tp1.keys() - tp.keys())
    # print(len(tp), len(tp1))

    # for (a, b) in f_num.items():
    #     print(a, b)

    # print(len(f_num.items()))

# e = f_num['gomo', 'main']

np = {}

# 处理每组数据并写入输出文件
with open('train_input11.csv', 'w', encoding='utf-8', newline='') as csvfile:
    csv_writer = csv.writer(csvfile)
    csv_writer.writerow(['func','nproc','nthread','msg_size','elapsed'])
    li = list()
    for (nProcs, nThreads), data_group in grouped_data.items():

        mp = process_group(data_group)

        for key, value in mp.items():
            csv_writer.writerow([key, nProcs, nThreads, 0, value])
