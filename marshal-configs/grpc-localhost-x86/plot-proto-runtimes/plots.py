#!/usr/bin/env python3

import pandas as pd
import matplotlib.pyplot as plt

def process_file(filename):
    with open(filename, 'r') as f:
        prog_idx = ""
        msg_idx = 0
        var_idx = 0
        msg_type = ""
        total_iters = 0
        ser_l = 0
        comp_l= 0
        enc_l = 0
        ser_data = []
        comp_data = []
        enc_data = []
        dec_data = []
        decomp_data= []
        deser_data = []

        rows = []

        i = 0
        for l in f:
            if i == 0:
                data = l.split(',')
                prog_idx = data[0]
                msg_idx = int(data[1])
                var_idx = int(data[2])
                msg_type = data[3]
                total_iters = int(data[4])
                ser_l = int(data[5])
                comp_l = int(data[6])
                enc_l = int(data[7]) # might differ by 16B
            else:
                data = l[:-2].split(',')
                converted_data = []
                for d in data:
                    converted_data.append(int(d))
                if i == 1:
                    ser_data = converted_data
                elif i == 2:
                    comp_data = converted_data
                elif i == 3:
                    enc_data = converted_data
                elif i == 4:
                    dec_data = converted_data
                elif i == 5:
                    decomp_data = converted_data
                elif i == 6:
                    deser_data = converted_data
                assert(len(converted_data) == total_iters)

            i += 1

            if i == 7:
                all_runtimes = zip(ser_data, comp_data, enc_data, dec_data, decomp_data, deser_data)
                for j, (ser, comp, enc, dec, decomp, deser) in enumerate(all_runtimes):
                    rows.append({
                        'MsgType': msg_type,
                        'ProgIdx': prog_idx,
                        'MsgIdx': msg_idx,
                        'VarIdx': var_idx,
                        'Iter': j,
                        'SerLen': ser_l,
                        'CompLen': comp_l,
                        'EncLen': enc_l,
                        'SerRuntime': ser,
                        'CompRuntime': comp,
                        'EncRuntime': enc,
                        'DecRuntime': dec,
                        'DecompRuntime': decomp,
                        'DeserRuntime': deser,
                    })

            i = i % 7

        df = pd.DataFrame(rows)
        df = df.sort_values(by=["MsgType", "ProgIdx", "MsgIdx", "VarIdx"])

        df['SerThroughputGbps'] = df['SerLen'] / df['SerRuntime']
        df['CompThroughputGbps'] = df['SerLen'] / df['CompRuntime']
        df['EncThroughputGbps'] = df['CompLen'] / df['EncRuntime']
        df['DecThroughputGbps'] = df['EncLen'] / df['DecRuntime']
        df['DecompThroughputGbps'] = df['CompLen'] / df['DecompRuntime']
        df['DeserThroughputGbps'] = df['SerLen'] / df['DeserRuntime']

        df['SerCompThroughputRatio'] = df['SerThroughputGbps'] / df['CompThroughputGbps']
        df['CompEncThroughputRatio'] = df['CompThroughputGbps'] / df['EncThroughputGbps']
        df['DecDecompThroughputRatio'] = df['DecThroughputGbps'] / df['DecompThroughputGbps']
        df['DecompDeserThroughputRatio'] = df['DecompThroughputGbps'] / df['DeserThroughputGbps']
        return df

def plot_value(df, valuekey='SerRuntime', ylabel='Serializer Runtime (ns)', ratioline=False):
    adf = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx'])[valuekey].mean().reset_index()
    df = df.groupby(['MsgType', 'ProgIdx', 'MsgIdx', 'VarIdx']).mean().reset_index()
    df['Key'] = df['MsgType'] + '_' + df['ProgIdx'].astype(str) + '_' + df['MsgIdx'].astype(str)
    adf['Key'] = adf['MsgType'] + '_' + adf['ProgIdx'].astype(str) + '_' + adf['MsgIdx'].astype(str)

    plt.figure(figsize=(10, 5))
    plt.scatter(df[df["VarIdx"] == 0]['Key'], df[df["VarIdx"] == 0][valuekey], s=10, label='Message fill 0')
    plt.scatter(df[df["VarIdx"] == 1]['Key'], df[df["VarIdx"] == 1][valuekey], s=10, label='Message fill 1')
    plt.scatter(df[df["VarIdx"] == 2]['Key'], df[df["VarIdx"] == 2][valuekey], s=10, label='Message fill 2')
    plt.scatter(df[df["VarIdx"] == 3]['Key'], df[df["VarIdx"] == 3][valuekey], s=10, label='Message fill 3')
    plt.scatter(adf['Key'], adf[valuekey], s=10, marker='^', label='Avg. of all message fills')
    if ratioline:
        plt.axhline(y=1, color='red', linestyle='--')
    plt.xlabel("Message Type, Program, Message Index")
    plt.ylabel(ylabel)
    plt.xticks(rotation=45, ha='right', fontsize=4.2)
    plt.legend()
    plt.tight_layout()
    plt.savefig(f"{valuekey}_allvaridxs_triple.png")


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
    #filename = "out.log"  # Replace with the actual filename
    filename = "uartlog.noacc"  # Replace with the actual filename
    df = process_file(filename)

    plot_value(df.copy(), 'SerRuntime', 'Serializer Runtime (ns)')
    plot_value(df.copy(), 'CompRuntime', 'Compressor Runtime (ns)')
    plot_value(df.copy(), 'EncRuntime', 'Encryption Runtime (ns)')
    plot_value(df.copy(), 'DecRuntime', 'Decryption Runtime (ns)')
    plot_value(df.copy(), 'DecompRuntime', 'Decompressor Runtime (ns)')
    plot_value(df.copy(), 'DeserRuntime', 'Deserializer Runtime (ns)')

    plot_value(df.copy(), 'SerThroughputGbps', 'Serializer Throughput (GB/s)')
    plot_value(df.copy(), 'CompThroughputGbps', 'Compressor Throughput (GB/s)')
    plot_value(df.copy(), 'EncThroughputGbps', 'Encryption Throughput (GB/s)')
    plot_value(df.copy(), 'DecThroughputGbps', 'Decryption Throughput (GB/s)')
    plot_value(df.copy(), 'DecompThroughputGbps', 'Decompressor Throughput (GB/s)')
    plot_value(df.copy(), 'DeserThroughputGbps', 'Deserializer Throughput (GB/s)')

    plot_value(df.copy(), 'SerCompThroughputRatio', 'Serialize/Compress Throughput Ratio', True)
    plot_value(df.copy(), 'CompEncThroughputRatio', 'Compress/Encrypt Throughput Ratio', True)
    plot_value(df.copy(), 'DecDecompThroughputRatio', 'Decrypt/Decompress Throughput Ratio', True)
    plot_value(df.copy(), 'DecompDeserThroughputRatio', 'Decompress/Deserialize Throughput Ratio', True)

    # plot_serializer_throughput(df.copy())
    # plot_serializer_time(df.copy())
    # plot_serializer_groupby_plot(df.copy())
    # plot_serializer_time_boxplot(df.copy())

    #plot_serializer_time_triple_new(df.copy())
    #plot_serializer_time_triple(df.copy())
    #plot_serializer_tput_triple(df.copy())

    # plot_comp_time_triple(df.copy())
    # plot_comp_tput_triple(df.copy())

    print("Success")
