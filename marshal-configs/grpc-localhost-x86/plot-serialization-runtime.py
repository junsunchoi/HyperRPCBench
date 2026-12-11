#!/usr/bin/env python3

import pandas as pd
import matplotlib.pyplot as plt
import glob
import numpy as np

def process_csv(file_path):
    df = pd.read_csv(file_path, header=None, names=['GivenAcc', 'AccID', 'SchedRuntimeNs', 'OpRuntime', 'BlockTime'])
    p50 = df['SchedRuntimeNs'].quantile(0.5)
    p90 = df['SchedRuntimeNs'].quantile(0.9)
    p99 = df['SchedRuntimeNs'].quantile(0.99)
    return p50, p90, p99

def calculate_percent_difference(df):
    try:
        # Create a copy to avoid modifying the original DataFrame
        df_new = df.copy()
        df_new["Percent Difference P50"] = np.nan  # Initialize the new column with NaN
        df_new["Percent Difference P90"] = np.nan  # Initialize the new column with NaN
        df_new["Percent Difference P99"] = np.nan  # Initialize the new column with NaN

        for index, row in df.iterrows():
            if row["typ"] != "CPU_ONLY":
                #print(f"Looking at {row}")
                cpu_row = df[
                    (df["num_inflight_RPCs"] == row["num_inflight_RPCs"])
                    & (df["typ"] == "CPU_ONLY")
                ]

                if not cpu_row.empty:
                    cpu_latency = cpu_row["p50"].values[0]
                    current_latency = row["p50"]
                    percent_diff = ((current_latency - cpu_latency) / cpu_latency) * 100
                    df_new.loc[index, "Percent Difference P50"] = percent_diff
                    cpu_latency = cpu_row["p90"].values[0]
                    current_latency = row["p90"]
                    percent_diff = ((current_latency - cpu_latency) / cpu_latency) * 100
                    df_new.loc[index, "Percent Difference P90"] = percent_diff
                    cpu_latency = cpu_row["p99"].values[0]
                    current_latency = row["p99"]
                    percent_diff = ((current_latency - cpu_latency) / cpu_latency) * 100
                    df_new.loc[index, "Percent Difference P99"] = percent_diff
                else:
                    print(f"Warning: No matching CPU_ONLY row found for index {index}")
        return df_new
    except Exception as e:
        print(f"An error occurred: {e}")
        return None

def get_cmap(n, name='hsv'):
    '''Returns a function that maps each index in 0, 1, ..., n-1 to a distinct
    RGB color; the keyword argument name must be a standard mpl colormap name.'''
    return plt.cm.get_cmap(name, n)

def main():
    file_pattern = "output_p5/sched-*-*-*-*.txt"
    all_data = []

    for file in glob.glob(file_pattern):
        num_inflight_rpcs, typ, num_accs, iteration = file.split("-")[1:]
        iteration = iteration[:-4]
        p50, p90, p99 = process_csv(file)
        all_data.append([int(num_inflight_rpcs), typ, int(num_accs), int(iteration), float(p50), float(p90), float(p99)])

    df = pd.DataFrame(all_data, columns=['num_inflight_RPCs', 'typ', 'num_accs', 'iteration', 'p50', 'p90', 'p99'])

    # Average across iterations for each combination of num_inflight_RPCs, typ, and num_accs
    df_grouped = df.groupby(['num_inflight_RPCs', 'typ', 'num_accs']).mean().reset_index()

    # 'num_inflight_RPCs', 'typ', 'num_accs', 'p50'
    df_grouped = df_grouped.drop(columns=['iteration'])
    df_grouped = df_grouped.drop(columns=['p90', 'p99'])
    df_grouped = df_grouped.sort_values("num_accs")
    df_grouped = df_grouped[df_grouped["typ"] != "FCFS_RUNTIME_SKIP"]

    # df_grouped = calculate_percent_difference(df_grouped)
    # df_grouped = df_grouped[~df_grouped["typ"].str.contains("CPU")]

    print(df_grouped.to_string())
    #exit(1)

    colors = ['blue', 'green', 'red', 'black', 'orange', 'yellow', 'blue', 'purple', 'brown'] # Example colors, expand as needed

    # Plotting
    plt.figure(figsize=(10, 6))
    cmap = get_cmap(len(df_grouped.groupby(['typ', 'num_accs'])))
    i = 0
    for (typ, num_accs), group in df_grouped.groupby(['typ', 'num_accs']):
        print(f"Plotting {i} {typ} {num_accs}")
        plt.plot(group['num_inflight_RPCs'], group['p50'], color=cmap(i), label=f'{typ} - {num_accs}', linestyle='solid', marker='o', markersize=4)
        i = i + 1

    plt.xlabel('# of inflight RPCs per connection')
    plt.xscale('log', base=2) # Set x-axis to log base 2
    plt.ylabel('Ser. time (ns)')
    plt.title('Amount of accelerators impact on serialization latency (localhost, 8 connections, program 0, avg. over 25 runs)')
    plt.legend()
    plt.grid(True, which="both", ls="--", linewidth=0.5) # Add a grid for better readability
    filename = 'plot_more_accs_opt.png'
    plt.savefig(filename)
    print(f"Output: {filename}")
    plt.show()

if __name__ == '__main__':
    main()
