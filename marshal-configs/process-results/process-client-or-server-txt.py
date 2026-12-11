#!/usr/bin/env python3

# process *.txt file

import sys
import re

def print_stats(in_f):
    with open(in_f, 'r') as f:
        lines = f.readlines()
        regex = re.compile(".*: (.*)$")
        total_client_rpcs = int(regex.search(lines[0]).group(1))
        total_client_errs = int(regex.search(lines[1]).group(1))
        latencies_str = regex.search(lines[2]).group(1)
        if latencies_str != "":
            sampled_client_latencies = [float(e) for e in latencies_str.split(',')]
        else:
            sampled_client_latencies = []
        sampled_client_latencies.sort() # in ascending order
        total_server_queries = int(regex.search(lines[3]).group(1))

        if total_client_rpcs != 0:
            print(f"Total Client RPCs: {total_client_rpcs}")
        if total_client_errs != 0:
            print(f"Total Client Errors: {total_client_errs}")
        if total_server_queries != 0:
            print(f"Total Server RPCs: {total_server_queries}")
        if len(sampled_client_latencies) != 0:
            print("Client Latencies: ")
            print(f"     Avg: {sum(sampled_client_latencies)/len(sampled_client_latencies):.2f}us")
            print(f"  Median: {sampled_client_latencies[int(len(sampled_client_latencies) * 0.5)]:.2f}us")
            print(f"     P90: {sampled_client_latencies[int(len(sampled_client_latencies) * 0.9)]:.2f}us")
            print(f"     P99: {sampled_client_latencies[int(len(sampled_client_latencies) * 0.99)]:.2f}us")

print_stats(sys.argv[1])
