#!/usr/bin/env python3

import pandas as pd
import matplotlib.pyplot as plt
import glob
import numpy as np

def process_csv(file_path):
    df = pd.read_csv(file_path, header=None, names=['GivenAcc', 'AccID', 'SchedRuntimeNs', 'OpRuntime', 'BlockTime'])
    avg = df['SchedRuntimeNs'].quantile(0.5)
    p90 = df['SchedRuntimeNs'].quantile(0.9)
    p99 = df['SchedRuntimeNs'].quantile(0.99)
    return avg, p90, p99

def main():
    file_pattern = "output/sched-*-*-*-*.txt"
    all_data = []

    for file in glob.glob(file_pattern):
        num_inflight_rpcs, typ, num_accs, iteration = file.split("-")[1:]
        iteration = iteration[:-4]
        avg, p90, p99 = process_csv(file)
        all_data.append([int(num_inflight_rpcs), typ, int(num_accs), int(iteration), float(avg), float(p90), float(p99)])

    df = pd.DataFrame(all_data, columns=['num_inflight_RPCs', 'typ', 'num_accs', 'iteration', 'avg', 'p90', 'p99'])

    print(df.to_string())

    # Average across iterations for each combination of num_inflight_RPCs, typ, and num_accs
    df_grouped = df.groupby(['num_inflight_RPCs', 'typ', 'num_accs']).mean().reset_index()

    print(df_grouped.to_string())

    df_grouped = df_grouped.drop(columns=['iteration'])
    df_grouped = df_grouped.sort_values("num_inflight_RPCs")

    colors = ['blue', 'green', 'red', 'black'] # Example colors, expand as needed

    # Plotting
    plt.figure(figsize=(10, 6))
    i = 0
    for (typ, num_accs), group in df_grouped.groupby(['typ', 'num_accs']):
        plt.plot(group['num_inflight_RPCs'], group['avg'], color=colors[i], label=f'{typ} - P50', linestyle='solid', marker='o', markersize=4)
        plt.plot(group['num_inflight_RPCs'], group['p90'], color=colors[i], label=f'{typ} - P90', linestyle='dashed', marker='o', markersize=4)
        plt.plot(group['num_inflight_RPCs'], group['p99'], color=colors[i], label=f'{typ} - P99', linestyle='dotted', marker='o', markersize=4)
        i = i + 1

    plt.xlabel('Inflight RPCs')
    plt.ylabel('Operation Latency (ns)')
    plt.xscale('log', base=2) # Set x-axis to log base 2
    plt.title('Operation Latency vs. Inflight RPCs')
    plt.legend()
    plt.grid(True, which="both", ls="--", linewidth=0.5) # Add a grid for better readability
    plt.savefig('operation_runtime.png')
    plt.show()

if __name__ == '__main__':
    main()
