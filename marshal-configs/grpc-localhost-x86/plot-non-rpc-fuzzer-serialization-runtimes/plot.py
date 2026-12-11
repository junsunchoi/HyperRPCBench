#!/usr/bin/env python3

import pandas as pd
import matplotlib.pyplot as plt
import glob
import numpy as np
import matplotlib.markers as mmarkers

def process_csv(file_path):
    df = pd.read_csv(file_path, header=None, names=['GivenAcc', 'AccID', 'SchedRuntimeNs', 'OpRuntime', 'QueueMaxSize', 'BlockTime'], dtype=float)
    avg = df['SchedRuntimeNs'].mean()
    p50 = df['SchedRuntimeNs'].quantile(0.5)
    p90 = df['SchedRuntimeNs'].quantile(0.9)
    p99 = df['SchedRuntimeNs'].quantile(0.99)
    p99 = df['SchedRuntimeNs'].quantile(0.99)
    pctaccgrabbed = (df['GivenAcc'].sum() / len(df)) * 100
    return [float(avg), float(p50), float(p90), float(p99), len(df), pctaccgrabbed], ['avg', 'p50', 'p90', 'p99', 'count', 'pct_contention']

def process_perf_stats(file_path):
    data = []
    datalabels = []
    with open(file_path, 'r') as f:
        for l in f:
            if 'cache-misses' in l:
                cache_misses = int(l.split()[0].replace(',', ''))
                data.append(cache_misses)
                datalabels.append('cache_misses')
            if 'context-switches' in l:
                context_switches = int(l.split()[0].replace(',', ''))
                data.append(context_switches)
                datalabels.append('context_switches')

    if 'cache_misses' not in datalabels:
        data.append(0)
        datalabels.append('cache_misses')
    if 'context_switches' not in datalabels:
        data.append(0)
        datalabels.append('context_switches')
    return data, datalabels

def get_cmap(n, name='hsv'):
    '''Returns a function that maps each index in 0, 1, ..., n-1 to a distinct
    RGB color; the keyword argument name must be a standard mpl colormap name.'''
    return plt.get_cmap(name, n)

def main():
    all_data = []

    file_pattern = "output_pAll_non_rpc_serialization_runtime/sched-*.txt"
    datalabels = set()
    for file in glob.glob(file_pattern):
        num_accs, typ, lock_type, threads, queue_select, queue_sz, wait_type, iteration = file[:-4].split("-")[1:]
        datal, labell = process_csv(file)
        datal2, labell2 = process_perf_stats(file.replace("sched", "out"))
        datalabels.update(labell)
        datalabels.update(labell2)
        all_data.append([int(num_accs), typ, lock_type, int(threads), queue_select, int(queue_sz), wait_type, int(iteration)] + datal + datal2)
    df = pd.DataFrame(all_data, columns=['num_accs', 'sched_policy', 'lock_type', 'threads', 'queue_select', 'queue_sz', 'wait_type', 'iteration'] + labell + labell2)
    df = df.sort_values(['num_accs', 'sched_policy', 'lock_type', 'threads', 'queue_select', 'queue_sz', 'wait_type', 'iteration'])
    print(df.to_string())

    # average across iterations
    df = df.drop(columns=['iteration'])
    cols = df.columns.tolist()
    for e in datalabels:
        cols.remove(e)
    df_grouped = df.groupby(cols).mean().reset_index()

    df_grouped = df_grouped.sort_values(['sched_policy', "num_accs", 'threads'])

    group_cols = df_grouped.columns.tolist()
    group_cols.remove('threads')
    for e in datalabels:
        group_cols.remove(e)
    df_grouped_graph = df_grouped.groupby(group_cols)

    cmap = get_cmap(len(df_grouped_graph))
    def get_color(i):
        return cmap(i)

    markers = ['.', 'v', '^', 's', 'P', 'x', 'D', '1', '*', '<', '>', '+', 'h', '|']

    def unpack_cols(cols):
        return {
            'num_accs': cols[0],
            'sched_policy': cols[1],
            'lock_type': cols[2],
            'queue_select': cols[3],
            'queue_sz': cols[4],
            'wait_type': cols[5],
        }

    def get_label(colsd):
        if colsd['sched_policy'] == "CPU_ONLY" or colsd['sched_policy'] == "UNLIMITED":
            return colsd['sched_policy']
        elif colsd['sched_policy'] == "FCFS_SKIP" or colsd['sched_policy'] == "FCFS_RUNTIME_SKIP_OPT":
            return f"""{colsd['sched_policy']} - {colsd['lock_type']}"""
        elif colsd['sched_policy'] == "FCFS_BLOCK_MUTEX":
            return f"""{colsd['sched_policy']} - {colsd['lock_type']} - {colsd['queue_select']} - {colsd['wait_type']}"""
        elif colsd['sched_policy'] == "FCFS_BLOCK_SPINLOCK":
            return f"""{colsd['sched_policy']} - {colsd['queue_select']} - QSZ:{colsd['queue_sz']}"""
        return f'SOMETHING OFF'

    def skip_plot(colsd, skips):
        for s in skips:
            if colsd['sched_policy'] == s:
                return True
        return False

    def plot_val(y_axis_val='p50', y_axis_label='Ser. time (ns)', title='P50 serialization latency', skips=[]):
        plt.figure(figsize=(10, 10))
        i = 0
        for cols, group in df_grouped_graph:
            label = get_label(unpack_cols(cols))
            if skip_plot(unpack_cols(cols), skips):
                continue
            plt.plot(group['threads'], group[y_axis_val], color=get_color(i), label=label, linestyle='solid', marker=markers[i], markersize=4)
            i = i + 1

        plt.xlabel('# of threads')
        plt.xscale('log', base=2) # Set x-axis to log base 2
        plt.ylabel(y_axis_label)
        plt.title(f'Scheduler impact on {title} (localhost, program 5 protos, avg. over multiple runs, 2 accs)')
        plt.legend()
        plt.grid(True, which="both", ls="--", linewidth=0.5) # Add a grid for better readability
        filename = f'plot_more_accs_{y_axis_val}.png'
        plt.legend(loc='upper left', bbox_to_anchor=(1, 1))
        plt.savefig(filename, bbox_inches='tight')
        print(f"Output: {filename}")

    plot_val('p50', 'Ser. time (ns)', 'P50 serialization latency')
    plot_val('p90', 'Ser. time (ns)', 'P90 serialization latency')
    plot_val('p99', 'Ser. time (ns)', 'P99 serialization latency')
    plot_val('avg', 'Ser. time (ns)', 'avg. serialization latency')
    plot_val('count', 'Sers. completed in runtime', 'serializations completed')
    plot_val('cache_misses', 'Cache misses in runtime', 'cache misses')
    plot_val('context_switches', 'Context switches in runtime', 'context switches')
    plot_val('pct_contention', 'Contention (%) (0-100% acquired accelerator(s))', 'accelerator contention', ['CPU_ONLY', 'UNLIMITED'])

if __name__ == '__main__':
    main()
