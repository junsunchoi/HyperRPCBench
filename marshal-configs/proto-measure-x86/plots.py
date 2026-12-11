#!/usr/bin/env python3

import pandas as pd
import matplotlib.pyplot as plt

def process_file(filename):
    """
    Reads the input file and creates a pandas DataFrame.

    Args:
        filename: Path to the input file.

    Returns:
        pandas.DataFrame: The processed data.
    """
    data = []
    with open(filename, 'r') as f:
        while True:
            try:
                first_line = f.readline().strip()
                msg_type = first_line.split(',')[0][:-4]
                all_three = first_line.split(':')[1].strip().split(',')[:3]
                prog_idx = all_three[0]
                msg_idx = all_three[1]
                var_idx = all_three[2]
                second_line = f.readline().strip()
                line = second_line.split(',')[1:]
                row = {
                    'MsgType': msg_type.strip(),
                    'ProgIdx': prog_idx.strip(),
                    'MsgIdx': msg_idx.strip(),
                    'VarIdx': var_idx.strip(),
                    'SerializeMinTime': float(line[0]),
                    'SerializeMaxTime': float(line[1]),
                    'SerializeMeanTime': float(line[2]),
                    'Serialize25': float(line[3]),
                    'Serialize75': float(line[4]),
                    'CompressionMinTime': float(line[5]),
                    'CompressionMaxTime': float(line[6]),
                    'CompressionMeanTime': float(line[7]),
                    'Compression25': float(line[8]),
                    'Compression75': float(line[9]),
                    'DecompressionMinTime': float(line[10]),
                    'DecompressionMaxTime': float(line[11]),
                    'DecompressionMeanTime': float(line[12]),
                    'Decompression25': float(line[13]),
                    'Decompression75': float(line[14]),
                    'DeserializeMinTime': float(line[15]),
                    'DeserializeMaxTime': float(line[16]),
                    'DeserializeMeanTime': float(line[17]),
                    'Deserialize25': float(line[18]),
                    'Deserialize75': float(line[19]),
                    'SerializedLen': int(line[20]),
                    'CompressionLen': int(line[21])
                }
                data.append(row)
            except IndexError as e:
                print(e)
                break  # End of file

    df = pd.DataFrame(data)
    return df

def plot_serializer_tput_triple(df):
    df['SerializeThroughputGbps'] = df['SerializedLen'] / df['SerializeMeanTime']
    adf = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx'])['SerializeThroughputGbps'].mean().reset_index()

    df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx']
    adf['Key'] = adf['MsgType'] + '_' + adf['ProgIdx'].astype(str) + '_' + adf['MsgIdx'].astype(str)

    plt.figure(figsize=(10, 5))
    plt.scatter(df[df["VarIdx"] == '0']['Key'], df[df["VarIdx"] == '0']['SerializeThroughputGbps'], s=10)
    plt.scatter(df[df["VarIdx"] == '1']['Key'], df[df["VarIdx"] == '1']['SerializeThroughputGbps'], s=10)
    plt.scatter(df[df["VarIdx"] == '2']['Key'], df[df["VarIdx"] == '2']['SerializeThroughputGbps'], s=10)
    plt.scatter(df[df["VarIdx"] == '3']['Key'], df[df["VarIdx"] == '3']['SerializeThroughputGbps'], s=10)
    plt.scatter(adf['Key'], adf['SerializeThroughputGbps'], s=10, marker='*')
    plt.xlabel("Message Type, Program Index, Message Index, Variable Index")
    plt.ylabel("Serializer Throughput (GB/s)")
    plt.xticks(rotation=45, ha='right', fontsize=4.2)
    plt.tight_layout()
    plt.savefig("sertput_allvaridxs_triple.png")

def plot_serializer_time_triple(df):
    adf = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx'])['SerializeMeanTime'].mean().reset_index()
    df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx']
    adf['Key'] = adf['MsgType'] + '_' + adf['ProgIdx'].astype(str) + '_' + adf['MsgIdx'].astype(str)

    plt.figure(figsize=(10, 5))
    plt.scatter(df[df["VarIdx"] == '0']['Key'], df[df["VarIdx"] == '0']['SerializeMeanTime'], s=10)
    plt.scatter(df[df["VarIdx"] == '1']['Key'], df[df["VarIdx"] == '1']['SerializeMeanTime'], s=10)
    plt.scatter(df[df["VarIdx"] == '2']['Key'], df[df["VarIdx"] == '2']['SerializeMeanTime'], s=10)
    plt.scatter(df[df["VarIdx"] == '3']['Key'], df[df["VarIdx"] == '3']['SerializeMeanTime'], s=10)
    plt.scatter(adf['Key'], adf['SerializeMeanTime'], s=10, marker='*')
    plt.xlabel("Message Type, Program Index, Message Index, Variable Index")
    plt.ylabel("Serializer Time (ns)")
    plt.xticks(rotation=45, ha='right', fontsize=4.2)
    plt.tight_layout()
    plt.savefig("serlatency_allvaridxs_triple.png")

def plot_comp_tput_triple(df):
    df['CompThroughputGbps'] = df['CompressionLen'] / df['CompressionMeanTime']
    adf = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx'])['CompThroughputGbps'].mean().reset_index()

    df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx']
    adf['Key'] = adf['MsgType'] + '_' + adf['ProgIdx'].astype(str) + '_' + adf['MsgIdx'].astype(str)

    plt.figure(figsize=(10, 5))
    plt.scatter(df[df["VarIdx"] == '0']['Key'], df[df["VarIdx"] == '0']['CompThroughputGbps'], s=10)
    plt.scatter(df[df["VarIdx"] == '1']['Key'], df[df["VarIdx"] == '1']['CompThroughputGbps'], s=10)
    plt.scatter(df[df["VarIdx"] == '2']['Key'], df[df["VarIdx"] == '2']['CompThroughputGbps'], s=10)
    plt.scatter(df[df["VarIdx"] == '3']['Key'], df[df["VarIdx"] == '3']['CompThroughputGbps'], s=10)
    plt.scatter(adf['Key'], adf['CompThroughputGbps'], s=10, marker='*')
    plt.xlabel("Message Type, Program Index, Message Index, Variable Index")
    plt.ylabel("Compressor Throughput (GB/s)")
    plt.xticks(rotation=45, ha='right', fontsize=4.2)
    plt.tight_layout()
    plt.savefig("comptput_allvaridxs_triple.png")

def plot_comp_time_triple(df):
    adf = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx'])['CompressionMeanTime'].mean().reset_index()
    df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx']
    adf['Key'] = adf['MsgType'] + '_' + adf['ProgIdx'].astype(str) + '_' + adf['MsgIdx'].astype(str)

    plt.figure(figsize=(10, 5))
    plt.scatter(df[df["VarIdx"] == '0']['Key'], df[df["VarIdx"] == '0']['CompressionMeanTime'], s=10)
    plt.scatter(df[df["VarIdx"] == '1']['Key'], df[df["VarIdx"] == '1']['CompressionMeanTime'], s=10)
    plt.scatter(df[df["VarIdx"] == '2']['Key'], df[df["VarIdx"] == '2']['CompressionMeanTime'], s=10)
    plt.scatter(df[df["VarIdx"] == '3']['Key'], df[df["VarIdx"] == '3']['CompressionMeanTime'], s=10)
    plt.scatter(adf['Key'], adf['CompressionMeanTime'], s=10, marker='*')
    plt.xlabel("Message Type, Program Index, Message Index, Variable Index")
    plt.ylabel("Compressor Time (ns)")
    plt.xticks(rotation=45, ha='right', fontsize=4.2)
    plt.tight_layout()
    plt.savefig("complatency_allvaridxs_triple.png")

# def plot_serializer_groupby_plot(df):
#     df['SerializeThroughputGbps'] = df['SerializedLen'] / df['SerializeMeanTime']
#     df = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx'])['SerializeThroughputGbps'].mean().reset_index()
#     df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx'].astype(str)
#
#     plt.figure(figsize=(10, 5))
#     plt.scatter(df['Key'], df['SerializeThroughputGbps'], s=10)
#     plt.xlabel("Message Type, Program Index, Message Index")
#     plt.ylabel("Serializer Throughput (GB/s)")
#     plt.xticks(rotation=45, ha='right', fontsize=4.2)
#     plt.savefig("sertput_avgvaridxs.png")
#
# def plot_serializer_time(df):
#     # Create a unique identifier for each data point
#     df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx'] + '_' + df['VarIdx'].astype(str)
#
#     plt.figure(figsize=(10, 5))
#     plt.scatter(df['Key'], df['SerializeMeanTime'], s=10)
#     plt.xlabel("Message Type, Program Index, Message Index, Variable Index")
#     plt.ylabel("Serializer Time (ns)")
#     plt.xticks(rotation=45, ha='right', fontsize=4.2)
#     plt.savefig("serlatency_allvaridxs.png")



# def plot_serializer_groupby_plot(df):
#     df = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx'])['SerializeMeanTime'].mean().reset_index()
#     df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx'].astype(str)
#     df = df[df['MsgType'] != 'Req']
#
#     plt.figure(figsize=(10, 5))
#     plt.scatter(df['Key'], df['SerializeMeanTime'], s=10)
#     plt.xlabel("Message Type, Program Index, Message Index")
#     plt.ylabel("Serializer Time (ns)")
#     plt.xticks(rotation=45, ha='right', fontsize=4.2)
#     plt.savefig("serlatency_avgvaridxs.png")

# def plot_serializer_time_boxplot(df):
#     # generate a boxplot of serializer time across varidxs
#     # each x-axis value is msgtype_progidx_msgidx
#     # each y-axis value is the serializer time in a boxplot (min, max, mean, 25th, 75th percentile)
#
#     fig, axes = plt.subplots(figsize=(10, 5))
#
#     # Create a unique identifier for each group
#     df['Group'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx'].astype(str)
#     df = df[df['MsgType'] != 'Req']
#
#     # Create the boxplot
#     df.boxplot(column='SerializeMeanTime', by='Group', ax=axes)
#     fig.suptitle("")
#
#      # Customize the plot
#     axes.set_xlabel("Message Type, Program Index, Message Index")
#     axes.set_ylabel("Serializer Mean Time (ns)")
#     axes.set_xticklabels(axes.get_xticklabels(), rotation=45, ha='right', fontsize=4.2)
#     axes.set_title("")
#
#     # Save the plot
#     plt.tight_layout()
#     plt.savefig("serlatency_boxplot.png")
# def plot_serializer_throughput(df):
#     """
#     Creates a point graph of serializer throughput.
#
#     Args:
#         df: pandas.DataFrame containing the data.
#     """
#     df['SerializeThroughputGbps'] = df['SerializedLen'] / df['SerializeMeanTime']
#
#     # Create a unique identifier for each data point
#     df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx'] + '_' + df['VarIdx'].astype(str)
#     plt.figure(figsize=(10, 5))
#     plt.scatter(df['Key'], df['SerializeThroughputGbps'], s=10)
#     plt.xlabel("Message Type, Program Index, Message Index, Variable Index")
#     plt.ylabel("Serializer Throughput (GB/s)")
#     plt.xticks(rotation=45, ha='right', fontsize=4.2)
#     plt.savefig("sertput_allvaridxs.png")


if __name__ == "__main__":
    filename = "out.log"  # Replace with the actual filename
    df = process_file(filename)
    # plot_serializer_throughput(df.copy())
    # plot_serializer_time(df.copy())
    # plot_serializer_groupby_plot(df.copy())
    # plot_serializer_time_boxplot(df.copy())
    plot_serializer_time_triple(df.copy())
    plot_serializer_tput_triple(df.copy())
    plot_comp_time_triple(df.copy())
    plot_comp_tput_triple(df.copy())
    print("Success")
