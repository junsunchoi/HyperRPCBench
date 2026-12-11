#!/usr/bin/env python3

import pandas as pd
import numpy as np
import sys

def process_data(filename):
    """
    Processes the CSV file and calculates statistics for GivenAcc == 1.

    Args:
        filename: Path to the CSV file.

    Prints:
        Avg, P90, and P99 values of SchedRuntimeNs and SchedRuntimeNs - OpRuntime.
    """

    try:
        df = pd.read_csv(filename, header=None, names=['GivenAcc', 'AccID', 'SchedRuntimeNs', 'OpRuntime', 'BlockTime'])

        # Filter for GivenAcc == 1
        df_acc = df[df['GivenAcc'] == 1]
        df_cpu = df[df['GivenAcc'] == 0]

        # Calculate SchedRuntimeNs - OpRuntime
        df_acc['SchedOnlyDiffNs'] = df_acc['SchedRuntimeNs'] - df_acc['OpRuntime']
        df_cpu['SchedOnlyDiffNs'] = df_cpu['SchedRuntimeNs'] - df_cpu['OpRuntime']

        for typ, dfi in [("Acc", df_acc), ("CPU", df_cpu)]:
            sched_stats = dfi['SchedRuntimeNs'].describe(percentiles=[0.9, 0.99])
            net_sched_stats = dfi['SchedOnlyDiffNs'].describe(percentiles=[0.9, 0.99])

            print(f"{typ} Runtime:")
            print(f"  Full Runtime (inc. sched):")
            print(f"    Avg: {sched_stats['mean']:.2f}")
            print(f"    P90: {sched_stats['90%']:.2f}")
            print(f"    P99: {sched_stats['99%']:.2f}")
            print(f"  Sched. Only Runtime:")
            print(f"    Avg: {net_sched_stats['mean']:.2f}")
            print(f"    P90: {net_sched_stats['90%']:.2f}")
            print(f"    P99: {net_sched_stats['99%']:.2f}")

    except FileNotFoundError:
        print(f"Error: File '{filename}' not found.")
    except Exception as e:
        print(f"An error occurred: {e}")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python script.py <filename>")
        sys.exit(1)

    filename = sys.argv[1]
    process_data(filename)
