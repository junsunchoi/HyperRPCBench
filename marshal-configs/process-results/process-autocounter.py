#!/usr/bin/env python3

# process *.txt file

import sys
import pandas
import matplotlib.pyplot as plt

def plot_stats(input):
    # client
    y_coords_recv = []
    y_coords_send = []

    data = pandas.read_csv(input, skiprows=7)
    data.columns = ["base_cycle", "actual_cycle", "recv", "send", "cntrlrecv", "cntrlsend"]
    print(data.head())

    data["diff actual_cycle"] = data["actual_cycle"].diff()
    data["diff recv"] = data["recv"].diff()
    data["diff send"] = data["recv"].diff()
    data["diff recv b"] = data["diff recv"] * 64
    data["diff send b"] = data["diff send"] * 64
    data["recv Gb/s"] = ((3e9 / 1e9) * data["diff recv b"]) / data["diff actual_cycle"]
    data["send Gb/s"] = ((3e9 / 1e9) * data["diff send b"]) / data["diff actual_cycle"]

    plt.plot(data["recv Gb/s"].tolist(), label='Recv. BW')
    plt.plot(data["send Gb/s"].tolist(), label='Send. BW')
    plt.xlabel('Time (10K Cycles)')
    plt.ylabel('Throughput (Gb/s)')
    plt.title('Client Baremetal Throughput - 4c Rocket - No Accel - 4B Payload')
    plt.legend()
    plt.savefig("temp.svg")

    return

plot_stats(sys.argv[1])
