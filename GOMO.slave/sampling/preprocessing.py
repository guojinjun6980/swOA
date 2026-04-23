import os
import pandas as pd

measuring_folder = 'timer/result/'

if __name__ == '__main__':
    total_df = pd.DataFrame(columns=['nProcs','nThreads','callee','callers','x','calleeTime0','calleeTime1'])
    # find subfolders in measuring_folder
    subfolders = [f.path for f in os.scandir(measuring_folder) if f.is_dir()]
    for subfolder in subfolders:
        nThreadStr = os.path.basename(subfolder)
        if nThreadStr not in ['64']:
            continue
        nThreads = int(os.path.basename(subfolder))
        files = [f.path for f in os.scandir(subfolder) if f.is_file()]
        for file in files:
            nProcs = int(os.path.basename(file).replace(".csv",""))
            # read csv file
            df = pd.read_csv(file,header=None)
            df.columns = ['callee', 'callers', 'x', 'calleeTime0', 'calleeTime1']
            df.insert(0, 'nProcs', nProcs)
            df.insert(1, 'nThreads', nThreads)
            total_df = pd.concat([total_df, df], ignore_index=True)
            # print(total_df.head)
    # total_df.to_csv('timer/preprocess_data_64.csv', index=False)	# gjj
    total_df.to_csv('../swfno/input.csv', index=False)	# hzy
