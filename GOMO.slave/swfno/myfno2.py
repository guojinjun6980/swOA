# -*- coding: utf-8 -*-
'''use pytorch1.5'''
import os
import argparse
import numpy as np
import pandas as pd
import torch
import torch.nn as nn
import torch.nn.functional as F
from torch.nn.parameter import Parameter
import matplotlib.pyplot as plt
from sklearn import preprocessing
from sklearn.model_selection import train_test_split
import operator
from functools import reduce
from functools import partial
from timeit import default_timer
from utilities3 import *
import swpex_fft
import csv
from collections import Counter
import time
from bisect import  bisect_right
from mpi4py import MPI


comm = MPI.COMM_WORLD
rank = comm.Get_rank()
size = comm.Get_size()


torch.manual_seed(0)
np.random.seed(0)

plt.rcParams['font.sans-serif'] = ['SimHei']
plt.rcParams['axes.unicode_minus'] = False

# 测量原始数据文件夹路径
profiling_data_path = "/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/GOMO.slave/sampling/timer/result"
# df = pd.read_csv('/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/GOMO.slave/sampling/timer/result/64/100.csv', header=None)

# 获取第一列数据并去除重复
# func_list = df.iloc[:, 0].drop_duplicates().tolist()
# func_list=['internal_q_','internal_t_','bcond4_','advct','baropg','external_update_']
func_list=['gomo']
# print("func_list",func_list)

# 模型是否持久化
# 预测时间，最少的的进程和线程

class Predict_pro_pth:
    def __init__(self, df):
        # nproc,nthread,msg_size,elapsed
        # self.dfs = {}
        # unique_values = df['类别'].unique()

        # for value in unique_values:
        #     self.dfs[value] = df[df['类别'] == value]
        #     self.dfs[value] = self.dfs[value]
        #     self.dfs[value] = self.dfs[value].sort_values(by='nproc',  ascending=True).reset_index(drop=True)
        self.time_list = {}
        df = df.set_index(["nproc", "nthread", "msg_size"])
        self.time_list = df["elapsed"].to_dict()

    def predict(self, pro_max, thres, pth_max=64, msg_size=0):
        ti_min = self.time_list[(pro_max, pth_max, msg_size)]
        ti_max = (1 + thres / 100) * ti_min
        pro_min, pth_min, msg_size_min = pro_max, pth_max, msg_size

        for j in [32, 48, 64]:
            temp_pro, temp_pth, temp_masg = pro_max , j, 0
            for i in range(pro_max, 63, -1):
                if ti_max < self.time_list[(i, pth_min, msg_size_min)]:
                    break
                temp_pro = i
            if temp_pro * temp_pth < pro_min * pth_min:
                pro_min, pth_min = temp_pro, temp_pth

        return pro_min, pth_min, msg_size_min

    
class Predict_time:
    def __init__(self, model=None, mean=None, num=0,  df=None):
        
        self.try_num = 30
        if model is None:
            self.model = []
        else:
            self.model = model
        if mean is None:
            self.mean = []
        else:
            self.mean = mean
        
        self.trains = []
        if df  is None:
           self.trains = []
        else:
            for i in range(num):
                mp = {}
                np = {}
                for index, d in df.iterrows():
                    if d['nproc'] not in mp:
                        mp[  d['nproc'] ] = 0
                        np[  d['nproc'] ] = 0
                    mp[ d['nproc'] ] +=  d['elapsed']
                    np[ d['nproc'] ] += 1            
                for key in mp:
                    mp[ key ] /= np[ key ]
                l = list(mp.items())
                l.sort()
                self.trains.append(l )
        self.num = num

    def add_model(self, model, mean, df):
        self.model.append(model)
        self.mean.append(mean)
        self.num += 1
        mp = {}
        np = {}
        for index, d in df.iterrows():
            if d['nproc'] not in mp:
                mp[ int(d['nproc'] )] = 0
                np[ int(d['nproc']) ] = 0
            mp[ int(d['nproc']) ] +=  d['elapsed']
            np[ int(d['nproc']) ] += 1            
        for key in mp:
            mp[ key ] /= np[ key ]
        l = list(mp.items())
        l.sort()
        self.trains.append(l)

    def check(self, ans_temp, pro, pth, msg_size, index=-1):
        if ans_temp < 0:
            return False
        if ans_temp > 1e15:
            return False
        if np.isnan(ans_temp):
            return False
        if index == -1: return True
    
        std_time = 0
        pos = bisect_right( self.trains[index] , (pro, 1e40))
        if pos > 0: pos -= 1
        std_time = self.trains[index][pos][1]
  
        if 0.02 <= ans_temp /  std_time <= 50:
            return True
        return False



    def time_back(self, pro, pth, msg_size):
        original_input = np.double([pro, pth, msg_size])
        ans = 0
        for i in range(self.num):
            processed_input = original_input.copy()
            mean_x = self.mean[i][0]
            mean_y = self.mean[i][1]
            multiple = 10 ** (np.floor(np.log10(mean_x)) if mean_x > 0 else 1)
            
            processed_input /= multiple
            processed_input = processed_input.reshape(1, 3, 1)
            tensor_input = torch.from_numpy(processed_input).float()

            try_num, ans_temp = self.try_num , 0
            while try_num > 0:  
                try_num -= 1
                self.model[i].eval()
                with torch.no_grad():
                    output = self.model[i](tensor_input) 
                multiple = 10 ** (np.floor(np.log10(mean_y)) if mean_y > 0 else 1)
                ans_temp = output.item() * multiple
                if self.check(ans_temp, pro, pth, msg_size, i):
                    break
                else :
                    ans_temp = 1e40
            ans += ans_temp
        return  (ans, self.try_num-try_num)
        # result = comm.reduce(ans, op=MPI.SUM, root=0)
        # return result 



def compl_mul1d(a, b):
    op = partial(torch.einsum, "bix,iox->box")
    return torch.stack([
        op(a[..., 0], b[..., 0]) - op(a[..., 1], b[..., 1]),
        op(a[..., 1], b[..., 0]) + op(a[..., 0], b[..., 1])
    ], dim=-1)


################################################################
#  1d fourier layer 
################################################################

class SpectralConv1d(nn.Module):
    def __init__(self, in_channels, out_channels, modes1):
        super(SpectralConv1d, self).__init__()
        self.in_channels = in_channels
        self.out_channels = out_channels
        self.modes1 = modes1
        self.scale = (1 / (in_channels * out_channels))
        self.weights1 = nn.Parameter(self.scale * torch.rand(in_channels, out_channels, self.modes1, 2))

    def forward(self, x): 
        batchsize = x.shape[0]
        x_ft = swpex_fft.rfft(x, 1, False, True)
        out_ft = torch.zeros(batchsize, self.out_channels, x.size(-1) // 2 + 1, 2, device=x.device)
        out_ft[:, :, :self.modes1] = compl_mul1d(x_ft[:, :, :self.modes1], self.weights1)
        sig_sizes = (x.size(-1),)
        sig_sizes = torch.Size(sig_sizes)
        x = swpex_fft.irfft(out_ft, 1, False, True, sig_sizes)
        return x


class SimpleBlock1d(nn.Module):
    def __init__(self, modes, width):
        super(SimpleBlock1d, self).__init__()
        self.modes1 = modes
        self.width = width
        self.fc0 = nn.Linear(2, self.width)
        self.padding = 63
        self.conv0 = SpectralConv1d(self.width, self.width, self.modes1)
        self.conv1 = SpectralConv1d(self.width, self.width, self.modes1)
        self.conv2 = SpectralConv1d(self.width, self.width, self.modes1)
        self.conv3 = SpectralConv1d(self.width, self.width, self.modes1)
        
        self.w0 = nn.Conv1d(self.width, self.width, 1)
        self.w1 = nn.Conv1d(self.width, self.width, 1)
        self.w2 = nn.Conv1d(self.width, self.width, 1)
        self.w3 = nn.Conv1d(self.width, self.width, 1)

        self.fc1 = nn.Linear(self.width, 128)
        self.fc2 = nn.Linear(128, 1)
        self.fc3 = nn.Linear(3, 1)  # 修改为3维输入

    def forward(self, x):
        x = self.fc0(x)
        x = x.permute(0, 2, 1) 
        
        x1 = self.conv0(x)
        x2 = self.w0(x)
        x = x1 + x2
        x = F.relu(x)

        x1 = self.conv1(x)
        x2 = self.w1(x)
        x = x1 + x2
        x = F.relu(x)

        x1 = self.conv2(x)
        x2 = self.w2(x)
        x = x1 + x2
        x = F.relu(x)

        x1 = self.conv3(x)
        x2 = self.w3(x)
        x = x1 + x2

        x = x.permute(0, 2, 1)
        x = self.fc1(x)
        x = F.relu(x)
        x = self.fc2(x)
        x = torch.squeeze(x)
        x = self.fc3(x)
        return x



class Net1d(nn.Module):
    def __init__(self, modes, width):
        super(Net1d, self).__init__()
        self.conv1 = SimpleBlock1d(modes, width)

    def forward(self, x):
        grid = self.get_grid(x.shape, x.device)
        x = torch.cat((x, grid), dim=-1)
        x = self.conv1(x)
        return x

    def count_params(self):
        c = 0
        for p in self.parameters():
            c += reduce(operator.mul, list(p.size()))
        return c

    def get_grid(self, shape, device):
        batchsize, size_x = shape[0], shape[1]
        gridx = torch.tensor(np.linspace(0, 2, size_x), dtype=torch.float)
        gridx = gridx.reshape(1, size_x, 1).repeat([batchsize, 1, 1])
        return gridx.to(device)

def run_eval(epochs, model, optimizer, scheduler,s,df,pro, mean_tuple):
    file_path = 'evaluation_results2.txt'
    
    
    b_array = df['nproc'].to_numpy(dtype=np.double)
    c_array = df['nthread'].to_numpy(dtype=np.double)
    d_array = df['msg_max'].to_numpy(dtype=np.double)
    
    interleaved_array = np.empty((b_array.size + c_array.size + d_array.size,), dtype=np.double)
    interleaved_array[0::3] = b_array
    interleaved_array[1::3] = c_array
    interleaved_array[2::3] = d_array  # 新增参数位置

    in_x = interleaved_array
    in_y = df["elapsed"].to_numpy(dtype=np.double)

    num = len(in_y)
    ntrain = int(pro*num)
    ntest = num - ntrain
    
    in_x = in_x.reshape(ntrain + ntest, s)
    in_y = in_y.reshape(ntrain + ntest, 1)
    
    # normalize
    mean = mean_tuple[1]
    multiple = 1
    multiple = 10 ** (np.floor(np.log10(mean)) if mean > 0 else 1)
    in_y /= multiple

    mean_x =  mean_tuple[0]
    multiple_x = 1
    multiple_x = 10 ** (np.floor(np.log10(mean_x)) if mean_x > 0 else 1)
    in_x /= multiple_x

    x_train, x_test, y_train, y_test = train_test_split(in_x, in_y, train_size=ntrain, random_state=42)
    x_test = torch.from_numpy(x_test).float()
    y_test = torch.from_numpy(y_test).float()
    x_test = x_test.reshape(ntest, s, 1)
    y_test = y_test.reshape(ntest, 1, 1)

    test_loader = torch.utils.data.DataLoader(torch.utils.data.TensorDataset(x_test, y_test), batch_size=ntest,
                                              shuffle=False)

    with open(file_path, 'a') as file:
        with torch.no_grad():
            for x, y in test_loader:
                test_out = model(x).view(-1).numpy()
                test_y = y.view(-1).numpy()
                test_mae = np.fabs((test_y - test_out) / test_y)
                print(df.iloc[0][0], "TestSet Relative Error:", np.average(test_mae), max(test_mae), min(test_mae))
                file.write(df.iloc[0][0] + " TestSet Relative Error: " + str(np.average(test_mae)) + ", " + str(max(test_mae)) + ", " + str(min(test_mae)) + "\n")
        
    
def run_train(epochs, model, optimizer, scheduler, s, df, pro):
    file_path = 'evaluation_results.txt'
    
    b_array = df['nproc'].to_numpy(dtype=np.double)
   
    c_array = df['nthread'].to_numpy(dtype=np.double)
    d_array = df['msg_size'].to_numpy(dtype=np.double) 
  
    interleaved_array = np.empty((b_array.size + c_array.size + d_array.size,), dtype=np.double)
    interleaved_array[0::3] = b_array
    interleaved_array[1::3] = c_array
    interleaved_array[2::3] = d_array
    
    in_x = interleaved_array
    in_y = df["elapsed"].to_numpy(dtype=np.double)
    
    num = len(in_y)
    ntrain = int(pro * num)
    ntest = num - ntrain
    
  
    in_x = in_x.reshape(num, 3)  
    in_y = in_y.reshape(num, 1)

    mean_tuple = (np.mean(in_x), np.mean(in_y))

    mean = np.mean(in_y)
    multiple = 1
    multiple = 10 ** (np.floor(np.log10(mean)) if mean > 0 else 1)
    in_y /= multiple

    mean_x = np.mean(in_x)
    multiple_x = 1
    multiple_x = 10 ** (np.floor(np.log10(mean_x)) if mean_x > 0 else 1)
    in_x /= multiple_x
    

    x_train, x_test, y_train, y_test = train_test_split(
        in_x, in_y, 
        train_size=ntrain, 
        random_state=42
    )

    # 训练集
    x_train = torch.from_numpy(x_train).float().reshape(ntrain, s, 1) 
    y_train = torch.from_numpy(y_train).float().reshape(ntrain, 1, 1)
    # 测试集
    x_test = torch.from_numpy(x_test).float().reshape(ntest, s, 1)    
    y_test = torch.from_numpy(y_test).float().reshape(ntest, 1, 1)

    train_loader = torch.utils.data.DataLoader(
        torch.utils.data.TensorDataset(x_train, y_train),
        batch_size=ntrain,
        shuffle=True
    )
    test_loader = torch.utils.data.DataLoader(
        torch.utils.data.TensorDataset(x_test, y_test),
        batch_size=ntest,
        shuffle=False
    )
    
    myloss = LpLoss(size_average=False)
    columns = ['Epoch', 'Time (s)', 'Train MSE', 'Train L2', 'Test L2']
    results_df = pd.DataFrame(columns=columns)
   
    best_model = Net1d(2,  128)
    best_mse = 1e15
    for ep in range(epochs):
        model.train()
        t1 = default_timer()
        train_mse = 0
        train_l2 = 0
        # 批次训练
        for x, y in train_loader:
            optimizer.zero_grad()
            out = model(x) 
            mse = F.mse_loss(out.view(ntrain, -1), y.view(ntrain, -1), reduction='mean')
            l2 = myloss(out.view(ntrain, -1), y.view(ntrain, -1))
            l2.backward()
            optimizer.step()
            # train_mse += mse.item()
            # train_l2 += l2.item()
            
        scheduler.step()
        
        model.eval()
        test_l2 = 0.0
        with torch.no_grad():
            for x, y in test_loader:
                out = model(x)
                test_l2 += myloss(out.view(ntest, -1), y.view(ntest, -1)).item()
        if test_l2 < best_mse:
            best_mse = test_l2
            best_model.load_state_dict(model.state_dict())


    model.load_state_dict(best_model.state_dict())

    with open(file_path, 'a') as file:
        model.eval()
        with torch.no_grad():
            train_out = model(x_train).view(-1).numpy()
            train_y = y_train.view(-1).numpy()
            train_mae = np.fabs((train_y - train_out) / (train_y + 1e-8))  
            file.write(f"{df.iloc[0][0]} TrainSet Relative Error: "
                      f"avg={np.average(train_mae):.4f}, "
                      f"max={max(train_mae):.4f}, "
                      f"min={min(train_mae):.4f}\n")
            
            test_out = model(x_test).view(-1).numpy()
            test_y = y_test.view(-1).numpy()
            test_mae = np.fabs((test_y - test_out) / (test_y + 1e-8))
            file.write(f"{df.iloc[0][0]} TestSet Relative Error: "
                      f"avg={np.average(test_mae):.4f}, "
                      f"max={max(test_mae):.4f}, "
                      f"min={min(test_mae):.4f}\n")
    return mean_tuple, best_mse
    

def load_data(profiling_data_path):
    tmp_df = pd.read_csv(profiling_data_path)
    func_list = list(set(tmp_df["func"]))
    func_list.sort()
    total = len(func_list)
    chunk_size = total // size  # 基础分块大小
    remainder = total % size    # 无法均分的余数
    start = rank * chunk_size + min(rank, remainder)
    end = start + chunk_size + (1 if rank < remainder else 0)
    func_list = func_list[start:end]

    for func in func_list:
        result = tmp_df[tmp_df["func"] == func]
        if not result.empty:
            yield  result 
        else:
            print("Err!", func, "no such record!")

def main():
    s = 3
    learning_rate = 0.01
    epochs = 400
    step_size = 100
    gamma = 0.9
    modes = 2
    width = 128

    # 创建 ArgumentParser 对象
    parser = argparse.ArgumentParser(description="训练或推理模式的选择")
    
    # 添加命令行参数
    parser.add_argument('mode', type=str, choices=['train', 'infer','eval'], help="选择运行模式：'train' 或 'infer'")
    parser.add_argument('--model-path', type=str, default='./model', help="模型文件路径 (仅用于推理)")
    parser.add_argument('--infer-path', type=str, default='./test_pro_pth.csv', help="自动调优测试 (仅用于测试)")
    parser.add_argument('--data-path', type=str, default='./data_path.csv', help="加载训练和测试数据 (用于训练和测试)")
    parser.add_argument('--elapsed-list', type=str, default='./elapsed_time_list.csv', help="加载配置预测时间表")
    
    # 解析命令行参数
    args = parser.parse_args()

    
    if args.mode == 'train':
        with open(args.model_path+'/__fun_temp'+str(rank)+'.csv', 'w', encoding='utf-8', newline='') as csvfile:
            csv_writer = csv.writer(csvfile)
            csv_writer.writerow(["func", "nproc",  "nthread", 'msg_size', "elapsed", "epochs"])         
            for df in load_data(args.data_path):
                Ma = 0
                predict_time = Predict_time()
                Ma = max(Ma, max(df["nproc"]))
                print(df.iloc[0][0], "Model init ...")
                best_model = Net1d(modes, width)
                print(df.iloc[0][0],"run train...")
                best_mse = 1e15
                for gamma in range(9, 10):
                    gamma /= 10
                    df_deep_copy = df.copy()
                    model = Net1d(modes, width)
                    optimizer = torch.optim.AdamW(model.parameters(), lr=learning_rate, weight_decay=1e-4)
                    scheduler = torch.optim.lr_scheduler.StepLR(optimizer, step_size=step_size, gamma=gamma)
                    mean_tuple, mse = run_train(epochs, model, optimizer, scheduler, s, df_deep_copy, 0.7)
                    if best_mse > mse:
                        best_mse = mse
                        best_model.load_state_dict(model.state_dict())
                    break

                # # # 保存模型
                torch.save({
                    'func' : df.iloc[0][0],
                    'epoch': epochs,
                    'model_state_dict': best_model.state_dict(),
                    #'optimizer_state_dict': optimizer.state_dict(),
                    'mean_tuple': mean_tuple 
                    #'loss': loss,
                    }, args.model_path+"/"+df.iloc[0][0])
                
                # model = Net1d(modes, width)
                # checkpoint = torch.load(args.model_path+'/'+df.iloc[0][0])
                # model.load_state_dict(checkpoint['model_state_dict'])
                # mean_tuple = checkpoint['mean_tuple']
                
                predict_time.add_model(model, mean_tuple, df)
               
            
                npnt = [(i, j)  for i in range(64, Ma+1, 1) for j in [32, 48, 64]]
                error = []
                data = {}                         
                for (i, j) in npnt:
                    ti = predict_time.time_back(i, j, 0)
                    if predict_time.check(ti[0], i, j, 0):
                        csv_writer.writerow([df.iloc[0][0], i, j, 0, ti[0], ti[1]])
                        data[(i, j)] = ti[0]
                    else:
                        error.append((i, j))
                error_ti = []
                for (np, nt) in error:
                    t1,  t2 = np - 1, np + 1 
                    while  (t1,nt) not in data:
                        t1 -= 1
                        if t1 < 64:
                            break  
                    while  (t2, nt) not in data:
                        t2 += 1
                        if t2 > Ma:
                            break 
                    if t1 < 64:
                        error_ti.append( data[(t2, nt)] )
                    elif t2 > Ma:    
                        error_ti.append( data[(t1, nt)] )
                    else :
                        error_ti.append( ( data[(t2, nt)] * data[(t1, nt)]) ** 0.5 )
                
                for i in range(len(error)):
                    csv_writer.writerow([df.iloc[0][0], error[i][0],error[i][1], 0, error_ti[i], 999999999999999999])  
                  
                with open(args.model_path+"/__error"+str(rank)+".txt", 'a') as file:
                    for item in error:
                        file.write(df.iloc[0][0] + " :  "+ str(item) + '\n')

        print("Complete train!")
        comm.Barrier()
        if rank == 0:
            print("merge !!! ")
            result_dict = {}
            for i in range(size):
                tmp_df = pd.read_csv(args.model_path+'/__fun_temp'+str(i)+'.csv')
                grouped = tmp_df.groupby('func')
                for func, group in  grouped:
                    group = group.set_index(["nproc",  "nthread", "msg_size"])
                    result_dict_temp = group["elapsed"].to_dict()
                    counter1 = Counter(result_dict)
                    counter2 = Counter(result_dict_temp)
                    result_dict  = dict(counter1 + counter2) # 统计该配置下耗时
                    os.remove(args.model_path+'/__fun_temp'+str(i)+'.csv')

            with open(args.model_path +'/__elapsed_time_list.csv', 'w', encoding='utf-8', newline='') as csvfile:
                writer = csv.writer(csvfile)
                writer.writerow(["nproc",  "nthread", 'msg_size', "elapsed"]) 
                for (key, val) in result_dict.items():
                    writer.writerow([key[0], key[1], key[2], val])

    
        
    elif args.mode == 'infer':

        if rank == 0:  print("infer ...")
        df = pd.read_csv(args.elapsed_list)

        predict_pro_pth = Predict_pro_pth(df)
        df = pd.read_csv(args.infer_path)
        
        # answer = [(i, k) for i in range(64, 2049) for k in [5, 10, 15]]
        # df = pd.DataFrame(answer, columns=["nproc", "thres"])
        answer = list()
        # 遍历每一行
        for index, row in df.iterrows():
            print(f"infer data:  nproc {row['nproc']},  thres {row['thres']}")
            temp = predict_pro_pth.predict(row['nproc'], row['thres'])
            answer.append(temp)
            print(f"answer data:  nproc {temp[0]},  nthread {temp[1]}, msg_size {temp[2]}")

        # import numpy as np
        # opt1 = []
        # opt2 = []
        # for index, row in df.iterrows():
        #     opt1.append((row['nproc'] - answer[index][0]) / row['nproc'])
        #     opt2.append((row['nproc'] - answer[index][0]) * (64 - answer[index][1]) / (row['nproc'] * 64))
        # print(np.mean(opt1)*100)
        # print(np.mean(opt2) * 100)

        # df = pd.DataFrame(answer, columns=["nproc", "nthread", "msg_size"])
        # # 写入 CSV 文件
        # df.to_csv('infer_answer.csv', index=False, encoding='utf-8')
        # print("complete, results load infer_answe.csv")
            
        return 
 
    # elif args.mode == 'eval':
    #     print("Data loading ...")
        # for df in load_data(args.data_path):
        #     func = df.iloc[0][0] 
        #     print(func, " Model loading ...")
        #     model = Net1d(modes, width)
        #     checkpoint = torch.load(args.model_path+'/'+func)
        #     model.load_state_dict(checkpoint['model_state_dict'])
        #     mean_tuple = checkpoint['mean_tuple']
        #     print(func, " run eval...")
        #     run_eval(epochs, model, optimizer, scheduler, s,df,0.7, mean_tuple)
    
if __name__ == "__main__":
    main()