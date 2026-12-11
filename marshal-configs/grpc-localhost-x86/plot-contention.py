#!/usr/bin/env python3

import matplotlib.pyplot as plt
import glob
import os
import re
import numpy as np

def extract_data(directory):
    """
    Extracts contention data from files and calculates averages.

    Args:
        directory: The directory containing the data files.

    Returns:
        A dictionary where keys are num_inflight_rpcs and values are average contentions.
        Returns None if no matching files are found.
    """

    data = {}
    file_pattern = re.compile(r"sched-(\d+)-FCFS_SKIP-\d+-(\d+)\.txt")

    files = glob.glob(os.path.join(directory, "sched-*-FCFS_SKIP-*-*.txt"))
    if not files:
        print(f"No matching files found in {directory}")
        return None

    for filename in files:
        match = file_pattern.match(os.path.basename(filename))
        if match:
            num_inflight_rpcs = int(match.group(1))
            try:
                with open(filename, 'r') as f:
                    contentions = 0
                    for line in f:
                        value = int(line.split(',')[0])
                        if value == 0:
                            contentions += 1
                    if num_inflight_rpcs not in data:
                        data[num_inflight_rpcs] = []
                    data[num_inflight_rpcs].append(contentions)
            except FileNotFoundError:
                print(f"Error: File not found: {filename}")
                return None
            except ValueError:
                print(f"Error: Invalid data format in file: {filename}")
                return None

    average_data = {}
    for num_inflight_rpcs, contention_list in data.items():
        average_data[num_inflight_rpcs] = np.mean(contention_list)

    return average_data

def plot_graph(data):
    """Plots the graph using matplotlib."""

    if data is None or not data:
        print("No data to plot.")
        return

    x = sorted(data.keys())
    y = [data[i] for i in x]

    plt.figure(figsize=(10, 6))
    plt.plot(x, y, marker='.')  # Added markers for better visibility
    plt.title('Parallelism impact on accelerator contention (localhost, 2 accs, 8 connections, all programs, avg. over 25 runs)')
    plt.xlabel("Num inflight RPCs")
    plt.ylabel("Contention count (i.e. accs. were unavailable)")
    plt.grid(True) # Add a grid for easier reading
    plt.tight_layout() # Prevent labels from getting cut off
    plt.savefig("contention.png")

if __name__ == "__main__":
    directory = "output_pAll"  # Current directory, change if needed
    data = extract_data(directory)
    plot_graph(data)
