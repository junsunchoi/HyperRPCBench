#!/usr/bin/env python3

import pandas as pd
import re
import matplotlib.pyplot as plt

def plot_latency_data(df, output_filename="latency_plot.png"):
    """
    Generates a matplotlib plot of latency data based on Inflight RPCs,
    Acc. Type, and Lat. Type.

    Args:
        df: Pandas DataFrame with columns "Inflight RPCs", "Acc. Type",
           "Lat. Type", and "Micro. Latency".
    """

    # Define colors and linestyles for different Acc. Types and Lat. Types
    acc_types = df["Acc. Type"].unique()
    lat_types = df["Lat. Type"].unique()
    colors = ['blue', 'green', 'red', 'black'] # Example colors, expand as needed
    linestyles = ['-', '--', ':'] # Solid, dashed, dotted, etc.

    if len(acc_types) > len(colors):
        raise ValueError("Not enough colors defined for Acc. Types")
    if len(lat_types) > len(linestyles):
        raise ValueError("Not enough linestyles defined for Lat. Types")

    plt.figure(figsize=(10, 6))  # Adjust figure size for better readability

    for i, acc_type in enumerate(acc_types):
        for j, lat_type in enumerate(lat_types):
            # Filter the DataFrame for the current combination
            filtered_df = df[(df["Acc. Type"] == acc_type) & (df["Lat. Type"] == lat_type)]

            # Sort by Inflight RPCs for proper line plotting
            filtered_df = filtered_df.sort_values("Inflight RPCs")

            # Plot the data
            plt.plot(
                filtered_df["Inflight RPCs"],
                filtered_df["Micro. Latency"],
                label=f"{acc_type} - {lat_type}",
                color=colors[i],
                linestyle=linestyles[j],
                marker='o', # Add markers to see individual data points
                markersize=4
            )

    plt.xscale('log', base=2) # Set x-axis to log base 2
    plt.xlabel("Inflight RPCs")
    plt.ylabel("Latency (us)")
    plt.title("Latency vs. Inflight RPCs")
    plt.xticks(sorted(df["Inflight RPCs"].unique())) # Ensure all Inflight RPC values are shown
    plt.legend()
    plt.grid(True, which="both", ls="--", linewidth=0.5) # Add a grid for better readability
    plt.tight_layout() # Adjust layout to prevent labels from overlapping

    plt.savefig(output_filename)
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

    # Extract RPC and Acc. Type from filename
    match = re.match(r"stats-client-(\d+)-(.*)\.txt", filename)
    if not match:
        raise ValueError("Invalid filename format.")
    inflight_rpcs = int(match.group(1))
    acc_type = match.group(2)

    # Extract latency values from lines
    data = []
    avg = 0
    p90 = 0
    p99 = 0
    for line in lines:
        # Extract Avg, P90, and P99 values
        avg_match = re.search(r"Median: (\d+\.\d+us)", line)
        p90_match = re.search(r"P90: (\d+\.\d+us)", line)
        p99_match = re.search(r"P99: (\d+\.\d+us)", line)

        if avg_match:
            avg = float(avg_match.group(1)[:-2])  # Remove 'us'
        if p90_match:
            p90 = float(p90_match.group(1)[:-2])
        if p99_match:
            p99 = float(p99_match.group(1)[:-2])

    data.extend([
        {"Inflight RPCs": inflight_rpcs, "Acc. Type": acc_type, "Lat. Type": "P50", "Micro. Latency": avg},
        {"Inflight RPCs": inflight_rpcs, "Acc. Type": acc_type, "Lat. Type": "P90", "Micro. Latency": p90},
        {"Inflight RPCs": inflight_rpcs, "Acc. Type": acc_type, "Lat. Type": "P99", "Micro. Latency": p99}
    ])

    print(data)
    return data

def create_dataframe_from_files(filenames):
    """
    Creates a pandas DataFrame from a list of stats files.

    Args:
        filenames: A list of filenames for the stats files.

    Returns:
        A pandas DataFrame containing the extracted data.
    """
    data = []
    for filename in filenames:
        data.extend(parse_stats_file(filename))
    return pd.DataFrame(data)

mix = []
for i in [32, 64, 128, 256]:
    for j in ["CPU_ONLY", "UNLIMITED", "FCFS_SKIP", "FCFS_RUNTIME_SKIP"]:
        if j == "CPU_ONLY" or j == "UNLIMITED":
            mix.append((i, j, 512))
        else:
            mix.append((i, j, 2))

filenames = [ f"stats-client-{num_inflight_rpcs}-{typ}-{num_accs}.txt" for num_inflight_rpcs, typ, num_accs in mix ]
df = create_dataframe_from_files(filenames)

print(df)

plot_latency_data(df)
