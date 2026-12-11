#!/usr/bin/env python3

import matplotlib.pyplot as plt
import glob
import os
import re

def plot_contention(data_dir):
    """
    Plots contention vs. number of inflight RPCs for different number of accelerators.

    Args:
        data_dir: The directory containing the data files.
    """

    # Dictionary to store data for each number of accelerators
    data = {}

    # Find all data files
    files = glob.glob(os.path.join(data_dir, "sched_*_*.txt"))

    if not files:
        print(f"No data files found in {data_dir}. Files should be named sched_X_Y.txt")
        return

    for file_path in files:
        # Extract X (inflight RPCs) and Y (accelerators) from filename
        match = re.search(r"sched_(\d+)_(\d+)\.txt", file_path)
        if match:
            inflight_rpcs = int(match.group(1))
            accelerators = int(match.group(2))
        else:
            print(f"Skipping file with incorrect name: {file_path}")
            continue

        # Initialize data list for this number of accelerators if not already present
        if accelerators not in data:
            data[accelerators] = {"x": [], "y": []}

        contention_count = 0
        try:
            with open(file_path, "r") as f:
                for line in f:
                    try:
                        value = int(line.split(",")[0])
                        if value == 0:
                            contention_count += 1
                    except (ValueError, IndexError):
                        print(f"Skipping malformed line in {file_path}: {line.strip()}")
        except FileNotFoundError:
            print(f"File not found: {file_path}")
            continue

        print(f"Adding rpcs:{inflight_rpcs} contcount:{contention_count} for accs:{accelerators}")
        data[accelerators]["x"].append(inflight_rpcs)
        data[accelerators]["y"].append(contention_count)

    # Plot the data
    plt.figure(figsize=(10, 6))  # Adjust figure size for better readability

    for accelerators in sorted(data.keys()):
        if accelerators == 1:
            continue
        values = data[accelerators]
        # Sort data points by x-value for proper line plotting
        sorted_indices = sorted(range(len(values["x"])), key=lambda k: values["x"][k])
        sorted_x = [values["x"][i] for i in sorted_indices]
        sorted_y = [values["y"][i] for i in sorted_indices]
        plt.plot(sorted_x, sorted_y, marker='o', label=f"{accelerators} Accelerators")

    plt.title('Parallelism impact on accelerator contention (custom non-rpc, 8*numRPC threads, all programs)')
    plt.xlabel("Num inflight RPCs")
    plt.ylabel("Contention count (i.e. accs. were unavailable)")
    plt.legend()
    plt.grid(True) # Add a grid for better readability
    plt.tight_layout() # Prevents labels from being cut off
    plt.savefig("contention_non_rpc.png")

if __name__ == "__main__":
    data_directory = "output_pAll_non_rpc" # Replace with the actual path to your data directory
    plot_contention(data_directory)
