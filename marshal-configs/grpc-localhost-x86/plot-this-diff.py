#!/usr/bin/env python3

import pandas as pd
import re
import matplotlib.pyplot as plt
import numpy as np

def calculate_percent_difference(df):
    """
    Calculates the percent difference of Micro. Latency compared to CPU_ONLY-512.

    Args:
        df: Pandas DataFrame with columns "Inflight RPCs", "Acc. Type",
           "Lat. Type", and "Micro. Latency".

    Returns:
        A new DataFrame with an additional "Percent Difference" column, or None if an error occurs.
    """

    try:
        # Create a copy to avoid modifying the original DataFrame
        df_new = df.copy()
        df_new["Percent Difference"] = np.nan  # Initialize the new column with NaN

        for index, row in df.iterrows():
            if row["Acc. Type"] != "CPU_ONLY":
                cpu_row = df[
                    (df["Inflight RPCs"] == row["Inflight RPCs"])
                    & (df["Lat. Type"] == row["Lat. Type"])
                    & (df["Acc. Type"] == "CPU_ONLY")
                ]

                if not cpu_row.empty:
                    cpu_latency = cpu_row["Avg. Micro. Latency"].values[0]
                    current_latency = row["Avg. Micro. Latency"]
                    percent_diff = ((current_latency - cpu_latency) / cpu_latency) * 100
                    df_new.loc[index, "Percent Difference"] = percent_diff
                else:
                    print(f"Warning: No matching CPU_ONLY row found for index {index}")
        return df_new
    except Exception as e:
        print(f"An error occurred: {e}")
        return None

def plot_latency_data(df, output_filename="diff_plot_latency_opt.png"):
    """
    Generates a matplotlib plot of latency data based on Inflight RPCs,
    Acc. Type, and Lat. Type.

    Args:
        df: Pandas DataFrame with columns "Inflight RPCs", "Acc. Type",
           "Lat. Type", and "Micro. Latency".
    """

    # Calculate the average Micro. Latency for each group
    df['Avg. Micro. Latency'] = df.groupby(['Inflight RPCs', 'Acc. Type', 'Lat. Type'])['Micro. Latency'].transform('mean')
    # Drop the 'Iter' column
    df = df.drop(columns=['Iter'])
    #print(df)
    df = calculate_percent_difference(df)
    df = df[~df["Acc. Type"].str.contains("CPU")]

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
                filtered_df["Percent Difference"],
                label=f"{acc_type} - {lat_type}",
                color=colors[i],
                linestyle=linestyles[j],
                marker='o', # Add markers to see individual data points
                markersize=4
            )

    plt.xscale('log', base=2) # Set x-axis to log base 2
    plt.xlabel('# of inflight RPCs per connection')
    plt.ylabel('RPC e2e latency %-age diff. compared to CPU only')
    plt.title('Impact on RPC e2e latency (localhost, 8 connections, program 0, avg. over 25 runs)')
    plt.xticks(sorted(df["Inflight RPCs"].unique())) # Ensure all Inflight RPC values are shown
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

    # Extract RPC and Acc. Type from filename
    match = re.match(r".*/stats-client-(\d+)-(.*)-(\d+)-(\d+)\.txt", filename)
    if not match:
        raise ValueError("Invalid filename format.")
    inflight_rpcs = int(match.group(1))
    acc_type = match.group(2)
    num_accs = match.group(3)
    iter = match.group(4)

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
        {"Inflight RPCs": inflight_rpcs, "Iter": iter, "Acc. Type": acc_type, "Lat. Type": "P50", "Micro. Latency": avg},
        {"Inflight RPCs": inflight_rpcs, "Iter": iter, "Acc. Type": acc_type, "Lat. Type": "P90", "Micro. Latency": p90},
        {"Inflight RPCs": inflight_rpcs, "Iter": iter, "Acc. Type": acc_type, "Lat. Type": "P99", "Micro. Latency": p99}
    ])

    #print(data)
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

#for j in ["CPU_ONLY", "UNLIMITED", "FCFS_SKIP", "FCFS_RUNTIME_SKIP"]:
mix = []
for i in [32, 64, 128, 256, 512, 1024]:
    for j in ["CPU_ONLY", "UNLIMITED", "FCFS_SKIP", "FCFS_RUNTIME_SKIP_OPT"]:
        for k in range(25):
            if j == "CPU_ONLY" or j == "UNLIMITED":
                mix.append((i, j, 512, k))
            else:
                mix.append((i, j, 2, k))

filenames = [ f"output_p5/stats-client-{num_inflight_rpcs}-{typ}-{num_accs}-{iter}.txt" for num_inflight_rpcs, typ, num_accs, iter in mix ]
df = create_dataframe_from_files(filenames)

#print(df)

plot_latency_data(df)
