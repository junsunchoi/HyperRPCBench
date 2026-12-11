#!/usr/bin/env python3

# process *.txt file

import sys
import re

def print_stats(in_f):
    sampled_client_latencies = []
    with open(in_f, 'r') as f:
        lines = f.readlines()
        stats_regex = re.compile("^(.*),(.*),(.*)$")
        for l in lines:
            m = stats_regex.search(l)
            if m:
                total_client_rpcs = int(m.group(1))
                total_client_errs = int(m.group(2))
                total_server_queries = int(m.group(3))
            else:
                sampled_client_latencies.append(float(l))
        sampled_client_latencies.sort() # in ascending order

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
