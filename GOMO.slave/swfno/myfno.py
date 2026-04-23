'''use pytorch1.5'''

import numpy as np
import torch
import torch.nn as nn
import torch.nn.functional as F
from torch.nn.parameter import Parameter
import matplotlib.pyplot as plt

import operator
from functools import reduce
from functools import partial
from timeit import default_timer
from utilities3 import *
import swpex_fft
import time

torch.manual_seed(0)
np.random.seed(0)

plt.rcParams['font.sans-serif'] = ['SimHei']
plt.rcParams['axes.unicode_minus'] = False

def gemm(a, b):
    sizea = a.size()
    sizeb = b.size()
    out = torch.zeros(sizea[0], sizeb[1], sizea[2])
    for i in range(sizea[0]):
        for k in range(sizeb[1]):
            for p in range(sizea[2]):
                tmp=0
                for j in range(sizea[1]):
                    tmp += a[i][j][p] * b[j][k][p]
                out[i][k][p]=tmp
    return out

# Complex multiplication
def compl_mul1d(a, b):
    # (batch, in_channel, x ), (in_channel, out_channel, x) -> (batch, out_channel, x)
    # op = partial(torch.einsum, "bix,iox->box")
    x1=gemm(a[..., 0], b[..., 0]) - gemm(a[..., 1], b[..., 1])
    x2=gemm(a[..., 1], b[..., 0]) + gemm(a[..., 0], b[..., 1])
    return torch.stack([
        x1,
        x2
    ], dim=-1)


################################################################
#  1d fourier layer
################################################################
class SpectralConv1d(nn.Module):
    def __init__(self, in_channels, out_channels, modes1):
        super(SpectralConv1d, self).__init__()

        """
        1D Fourier layer. It does FFT, linear transform, and Inverse FFT.    
        """

        self.in_channels = in_channels
        self.out_channels = out_channels
        self.modes1 = modes1  # Number of Fourier modes to multiply, at most floor(N/2) + 1

        self.scale = (1 / (in_channels * out_channels))
        self.weights1 = nn.Parameter(self.scale * torch.rand(in_channels, out_channels, self.modes1, 2))



    def forward(self, x):
        x_ft = swpex_fft.rfft(x, 1, False, True)
        batchsize = x.shape[0]
        # Compute Fourier coeffcients up to factor of e^(- something constant)
        # x_ft = torch.rfft(x, 1, normalized=True, onesided=True)
        # print("x: ",x.shape)
        st=time.time()
        outx=x

        # print("x_ft", x_ft.shape)
        ed=time.time()
        # print('fft_time',ed-st)
        # Multiply relevant Fourier modes
        out_ft = torch.zeros(batchsize, self.out_channels, x.size(-1) // 2 + 1, 2, device=x.device)
        out_ft[:, :, :self.modes1] = compl_mul1d(x_ft[:, :, :self.modes1], self.weights1)

        # Return to physical space
        # x = torch.irfft(out_ft, 1, normalized=True, onesided=True, signal_sizes=(x.size(-1),))
        sig_sizes = (x.size(-1),)
        # print('sig_sizes',sig_sizes)
        sig_sizes = torch.Size(sig_sizes)
        # print('ifft start')
        st=time.time()
        # print("x_ft", x_ft.shape)
        x = swpex_fft.irfft(x_ft,1, False, True, sig_sizes)
        ed=time.time()
        # print('ifft_time',ed-st)

        # print("x",x.shape)
        return outx


class SimpleBlock1d(nn.Module):
    def __init__(self, modes, width):
        super(SimpleBlock1d, self).__init__()

        """
        The overall network. It contains 4 layers of the Fourier layer.
        1. Lift the input to the desire channel dimension by self.fc0 .
        2. 4 layers of the integral operators u' = (W + K)(u).
            W defined by self.w; K defined by self.conv .
        3. Project from the channel space to the output space by self.fc1 and self.fc2 .

        input: the solution of the initial condition and location (a(x), x)
        input shape: (batchsize, x=s, c=2)
        output: the solution of a later timestep
        output shape: (batchsize, x=s, c=1)
        """

        self.modes1 = modes
        self.width = width
        self.fc0 = nn.Linear(3, self.width)  # input channel is 2: (a(x), x)
        self.padding = 32  # pad the domain if input is non-periodic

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

    def forward(self, x):
        # print(x.shape)
        x = self.fc0(x)
        # print(x.shape)
        x = x.permute(0, 2, 1)  # 交换1、2维
        x = F.pad(x, [0, self.padding])  # pad the domain if input is non-periodic
        # print(x.shape)

        x1 = self.conv0(x)
        x2 = self.w0(x)
        x = x1 + x2
        x = F.relu(x)
        # print(x.shape)

        # x1 = self.conv1(x)
        # x2 = self.w1(x)
        # x = x1 + x2
        # x = F.relu(x)

        # x1 = self.conv2(x)
        # x2 = self.w2(x)
        # x = x1 + x2
        # x = F.relu(x)

        x1 = self.conv3(x)
        x2 = self.w3(x)
        x = x1 + x2

        x = x[..., :-self.padding]  # pad the domain if input is non-periodic
        x = x.permute(0, 2, 1)
        x = self.fc1(x)
        x = F.relu(x)
        x = self.fc2(x)
        return x


class Net1d(nn.Module):
    def __init__(self, modes, width):
        super(Net1d, self).__init__()

        """
        A wrapper function
        """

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
        gridx = torch.tensor(np.linspace(0, 1, size_x), dtype=torch.float)
        gridx = gridx.reshape(1, size_x, 1).repeat([batchsize, 1, 1])
        return gridx.to(device)


def run_train(epochs, model, optimizer, scheduler, ntrain, ntest, s):
    in_x = np.double([1024, 64, 
                      1600, 64, 
                      3200, 64, 
                      4800, 64, 
                      6400, 64,
                      8000, 64, 
                      9600, 64, 
                      11200, 64, 
                      12800, 64, 
                      14400, 64,
                      16000,64])
    # GOMO
    # in_y = np.double([5395333,4716991,236241,1596831,1357986,1357310,1313236,1442689,1429354,1488076,1319399])
    
    # internal_q
    in_y = np.double([1693234,1104075,594556,384840,291855,
                      232317,192901,169519,150877,135593,121733])

    in_y /= 10000
    x_train = in_x[:ntrain * s, np.newaxis]
    y_train = in_y[:ntrain, np.newaxis]
    x_test = in_x[ntrain * s:, np.newaxis]
    y_test = in_y[ntrain:, np.newaxis]

    x_train = torch.from_numpy(x_train).float()
    y_train = torch.from_numpy(y_train).float()
    x_test = torch.from_numpy(x_test).float()
    y_test = torch.from_numpy(y_test).float()

    x_train = x_train.reshape(ntrain, 1, s)
    x_test = x_test.reshape(ntest, 1, s)

    # cat the locations information
    # grid = np.linspace(0, 2 * np.pi, 1).reshape(1, 1, 1)
    # grid = torch.tensor(grid, dtype=torch.float)
    # x_train = torch.cat([x_train.reshape(ntrain, 1, 1), grid.repeat(ntrain, 1, 1)], dim=2)
    # x_test = torch.cat([x_test.reshape(ntest, 1, 1), grid.repeat(ntest, 1, 1)], dim=2)

    train_loader = torch.utils.data.DataLoader(torch.utils.data.TensorDataset(x_train, y_train), batch_size=ntrain,
                                               shuffle=True)
    test_loader = torch.utils.data.DataLoader(torch.utils.data.TensorDataset(x_test, y_test), batch_size=ntest,
                                              shuffle=False)

    myloss = LpLoss(size_average=False)
    for ep in range(epochs):
        print(ep)
        model.train()
        t1 = default_timer()
        train_mse = 0
        train_l2 = 0
        for x, y in train_loader:
            optimizer.zero_grad()
            out = model(x)
            # print(out.view(ntrain,-1))
            mse = F.mse_loss(out.view(ntrain, -1), y.view(ntrain, -1), reduction='mean')
            # mse = F.mse_loss(out, y, reduction='mean')
            # mse.backward()
            l2 = myloss(out.view(ntrain, -1), y.view(ntrain, -1))
            l2.backward()  # use the l2 relative loss

            optimizer.step()
            train_mse += mse.item()
            train_l2 += l2.item()
            scheduler.step()
            print("train done.")

            model.eval()
            test_l2 = 0.0
            with torch.no_grad():
                for x, y in test_loader:
                    x, y = x, y
                    out = model(x)
                    test_l2 += myloss(out.view(ntest, -1), y.view(ntest, -1)).item()

            train_mse /= len(train_loader)
            train_l2 /= ntrain
            test_l2 /= ntest
            print("eval done.")

            t2 = default_timer()
            print(ep, t2 - t1, train_mse, train_l2, test_l2)

    with torch.no_grad():
        for x, y in train_loader:
            out = model(x).view(-1).numpy()
            y = y.view(-1).numpy()
            print("TrainSet Relative Error:", (np.fabs(y - out) / y))

        for x, y in test_loader:
            out = model(x).view(-1).numpy()
            y = y.view(-1).numpy()
            print("TestSet Relative Error:", (np.fabs(y - out) / y))


def main():
    print('hello')
    ntrain = 8
    ntest = 3

    s = 2
    learning_rate = 0.003

    epochs = 1
    step_size = 100
    gamma = 0.5
    modes = 4
    width = 32
    print("model define")
    model = Net1d(modes, width)
    print("model")
    optimizer = torch.optim.Adam(model.parameters(), lr=learning_rate, weight_decay=1e-4)
    scheduler = torch.optim.lr_scheduler.StepLR(optimizer, step_size=step_size, gamma=gamma)

    # print(model.count_params())
    print("run train...")
    st=time.time()
    run_train(epochs, model, optimizer, scheduler, ntrain, ntest, s)
    ed=time.time()
    print("run train time=",ed-st)

if __name__ == "__main__":
    main()
