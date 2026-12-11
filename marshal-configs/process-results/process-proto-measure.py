#!/usr/bin/env python3

import sys
import pandas
import matplotlib.pyplot as plt
import numpy as np

def plot_stats(input):
    # client
    y_coords_recv = []
    y_coords_send = []

    # all in ns, sizes in bytes
    data = pandas.read_csv(input, index_col=False, names=["minser", "maxser", "avgser", "mincomp", "maxcomp", "avgcomp", "mindecomp", "maxdecomp", "avgdecomp", "mindeser", "maxdeser", "avgdeser", "serlen", "complen"])
    print(data.head())

    data["ser_gbps"] = (data["serlen"] * 8) / data["avgser"] # since gb p s you don't need to div by 1e9
    data["deser_gbps"] = (data["serlen"] * 8) / data["avgdeser"] # since gb p s you don't need to div by 1e9
    data["comp_gbps"] = (data["serlen"] * 8) / data["avgcomp"] # since gb p s you don't need to div by 1e9
    data["decomp_gbps"] = (data["serlen"] * 8) / data["avgdecomp"] # since gb p s you don't need to div by 1e9
    print(data.head())

    def split_list(lst, n):
      if len(lst) % n != 0:
        raise ValueError("List length must be divisible by n")

      chunk_size = len(lst) // n
      return [lst[i:i+chunk_size] for i in range(0, len(lst), chunk_size)]

    def compdo(df, name, thing):
        plt.clf()

        # split into 12 to color per program

        y = df[thing].tolist()
        x = (df["serlen"] / df["complen"]).tolist()

        amt = len(y) // 12
        print(amt)

        split_x = split_list(x, amt)
        split_y = split_list(y, amt)

        idx = 0
        for x, y in zip(split_x, split_y):
            plt.scatter(x, y, marker='o', label=f"P{idx}")
            idx = idx + 1

        plt.xlabel('Compression Ratio (Length % Compressed Length)')
        plt.ylabel('Throughput (Gb/s)')
        plt.title(f'{name} Accelerator Payload Throughput')

        plt.tight_layout()

        plt.savefig(f"acctput{name}.svg")

        return

    compdo(data, "Compress", "comp_gbps")
    compdo(data, "Decompress", "decomp_gbps")

    data = data.groupby(np.arange(len(data)) // 4).mean()
    print(data.head())

    middle_idx = len(data) // 2
    requests = data.iloc[:middle_idx]
    responses = data.iloc[middle_idx:]

    print(f"{len(requests)} {len(responses)}")
    # 12 programs (0-9, Fleet, Minimal) with each holding 3 messages variations (averaged the fills at this point)

    # drop minimal
    requests = requests[:-3]
    responses = responses[:-3]

    def do(df, name):
        progs = list(range(0, len(df)))
        xlabels = [f"P{x // 3},M{x % 3}" for x in progs]
        xlabels = xlabels[:-3] # remove fleet
        xlabels = xlabels + ["F,M0", "F,M1", "F,M2"]

        assert len(xlabels) == len(df)

        print(df.head())

        plt.clf()

        barw = 0.35

        print(xlabels)
        y = df["ser_gbps"].tolist()
        x = np.arange(len(df))
        plt.bar(x, y, width=barw, label="Serialization")

        y = df["deser_gbps"].tolist()
        x = np.arange(len(df))
        plt.bar(x + barw, y, width=barw, label="Deserialization")

        plt.xlabel('Program and Message Combination')
        plt.ylabel('Throughput (Gb/s)')
        plt.title("{De}" + f'serialization Accelerator {name} Payload Throughput')

        plt.xticks(x + barw / 2, xlabels, rotation=90)
        plt.tight_layout()

        plt.legend()
        plt.savefig(f"acctput{name}.svg")

    do(requests, "Request")
    do(responses, "Response")

    return

plot_stats(sys.argv[1])
