import pandas as pd

def process_csv(file_path):
    df = pd.read_csv(file_path, header=None, names=['GivenAcc', 'AccID', 'SchedRuntimeNs', 'OpRuntime', 'BlockTime'])
    avg = sum(df['SchedRuntimeNs']) / len(df['SchedRuntimeNs'])
    p50 = df['SchedRuntimeNs'].quantile(0.5)
    p90 = df['SchedRuntimeNs'].quantile(0.9)
    p99 = df['SchedRuntimeNs'].quantile(0.99)
    return avg, p50, p90, p99
