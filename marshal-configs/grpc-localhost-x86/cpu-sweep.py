#!/usr/bin/env python3

import pandas as pd
import glob
import re
import matplotlib.pyplot as plt
import numpy as np

def plot_latency_data(df, output_filename="cpu_sweep.png"):
    # Calculate the average e2e_lat_ns for each group of iters
    df['avg_e2e_lat_ns'] = df.groupby(['inflight_rpcs', 'num_connections', 'lat_type'])['e2e_lat_ns'].transform('mean')
    # Drop the 'iter' column
    df = df.drop(columns=['iter'])
    #print(df)

    # Define colors and linestyles for different num_connectionss and lat_types
    num_connections = sorted(df["num_connections"].unique())
    lat_types = df["lat_type"].unique()
    colors = ['blue', 'green', 'red', 'black', 'orange'] # Example colors, expand as needed
    linestyles = ['-', '--', ':'] # Solid, dashed, dotted, etc.

    if len(num_connections) > len(colors):
        raise ValueError("Not enough colors defined for num_connectionss")
    if len(lat_types) > len(linestyles):
        raise ValueError("Not enough linestyles defined for lat_types")

    plt.figure(figsize=(10, 6))  # Adjust figure size for better readability

    for i, num_connect in enumerate(num_connections):
        for j, lat_type in enumerate(lat_types):
            # Filter the DataFrame for the current combination
            filtered_df = df[(df["num_connections"] == num_connect) & (df["lat_type"] == lat_type)]

            # Sort by inflight_rpcs for proper line plotting
            filtered_df = filtered_df.sort_values("inflight_rpcs")

            # Plot the data
            plt.plot(
                filtered_df["inflight_rpcs"],
                filtered_df["avg_e2e_lat_ns"],
                label=f"{num_connect} connections - {lat_type}",
                color=colors[i],
                linestyle=linestyles[j],
                marker='o', # Add markers to see individual data points
                markersize=4
            )

    plt.xscale('log', base=2) # Set x-axis to log base 2
    plt.xlabel('# of inflight RPCs per connection')
    plt.ylabel('RPC e2e latency (us)')
    plt.title('# of connections impact on RPC e2e latency (localhost, CPU only, program 0, avg. over 25 runs)')
    plt.xticks(sorted(df["inflight_rpcs"].unique())) # Ensure all Inflight RPC values are shown
    plt.legend()
    plt.grid(True, which="both", ls="--", linewidth=0.5) # Add a grid for better readability
    plt.tight_layout() # Adjust layout to prevent labels from overlapping

    plt.savefig(output_filename)
    print(f"Output file: {output_filename}")
    plt.close()

def parse_stats_file(filename):
    """
    Parses a stats-client-RPC-TYPE.txt file and extracts relevant data.

    Args:
        filename: The name of the stats file.

    Returns:
        A list of dictionaries, each representing a row in the DataFrame.
    """
    print(f"Processing {filename}")
    with open(filename, 'r') as f:
        lines = f.readlines()

    # Extract RPC and num_connections from filename
    match = re.match(r".*/stats-client-(\d+)-(\d+)-(\d+)\.txt", filename)
    if not match:
        raise ValueError("Invalid filename format.")
    inflight_rpcs = int(match.group(1))
    num_connections = int(match.group(2))
    iter = int(match.group(3))

    # Extract latency values from lines
    data = []
    p50 = 0
    p90 = 0
    p99 = 0
    for line in lines:
        # Extract p50, P90, and P99 values
        p50_match = re.search(r"Median: (\d+\.\d+us)", line)
        p90_match = re.search(r"P90: (\d+\.\d+us)", line)
        p99_match = re.search(r"P99: (\d+\.\d+us)", line)

        if p50_match:
            p50 = float(p50_match.group(1)[:-2])  # Remove 'us'
        if p90_match:
            p90 = float(p90_match.group(1)[:-2])
        if p99_match:
            p99 = float(p99_match.group(1)[:-2])

    data.extend([
        {"inflight_rpcs": inflight_rpcs, "iter": iter, "num_connections": num_connections, "lat_type": "P50", "e2e_lat_ns": p50},
        {"inflight_rpcs": inflight_rpcs, "iter": iter, "num_connections": num_connections, "lat_type": "P90", "e2e_lat_ns": p90},
        {"inflight_rpcs": inflight_rpcs, "iter": iter, "num_connections": num_connections, "lat_type": "P99", "e2e_lat_ns": p99}
    ])

    #print(data)
    return data

file_pattern = "output-sweep-connections/stats-client-*-*-*.txt"
all_data = []
for file in glob.glob(file_pattern):
    num_inflight_rpcs, num_connections, iteration = file.split("-")[4:]
    iteration = iteration[:-4]
    if num_inflight_rpcs == "2048" or num_inflight_rpcs == 2048:
        continue
    all_data.extend(parse_stats_file(file))
df = pd.DataFrame(all_data)

plot_latency_data(df)
