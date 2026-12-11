#!/usr/bin/env python3

import os
import pandas as pd
import matplotlib.pyplot as plt
import glob
import seaborn as sns
import numpy as np
from process import process_csv

def main():
    stream_length = 8
    variations = 25

    for program in [str(i) for i in range(10)]:
        def dothis(folder, linestyle, prefix=None, override_words=None):
            file_pattern = f"{folder}/sched_*_*.*.txt"
            things_to_delete = len(f"{folder}/sched_")
            inner_data = []

            for file in glob.glob(file_pattern):
                filestr = file[things_to_delete:]
                arrival_time = filestr.split("_")[0]
                algo, iter, txt = filestr[len(arrival_time)+1:].split('.')
                avg, p50, p90, p99, given_acc_pct = process_csv(file)
                #print(filestr, avg, p50, p90, p99, given_acc_pct)
                if override_words != None:
                    for newname, oldname in override_words:
                        algo = algo.replace(oldname, newname)
                if prefix != None:
                    algo = f"{prefix} - {algo}"
                for x in ["INLINE", "PRESPAWNEDPOLL", "PRESPAWNEDSIGNAL", "THREADPOOLPOLL", "THREADPOOLSIGNAL"]:
                    if x in algo:
                        algo = f"""{x} - {algo.replace('_' + x, '')}"""
                        break
                if algo.endswith("000"):
                    algo = algo[:-3] + "K"
                inner_data.append([int(arrival_time), algo, 2, int(iter), float(avg), float(p50), float(p90), float(p99), float(given_acc_pct)*100, linestyle])

            return inner_data

        all_data = []
        all_data = all_data + dothis(f"output-streamprespawned-cpuworkmisc-{program}", "solid", None, [("FIFO", "FCFS_SKIP")])
        all_data = all_data + dothis(f"output-onlysrtf2-streamprespawned-{program}", "dotted", None, [("SRTF - CPUInlineThreshhold:", "FCFS_SKIP_")])

        df = pd.DataFrame(all_data, columns=['arrival_time', 'ALGO', 'num_accs', 'iteration', 'AVG', 'P50', 'P90', 'P99', 'GivenAccPct', 'linestyle'])
        group_df = df.groupby(['arrival_time', 'ALGO', 'num_accs', 'linestyle']).mean().reset_index()

        for remove_me in ['PRESPAWNEDPOLL - CPU_ONLY', 'PRESPAWNEDPOLL - FIFO', 'PRESPAWNEDPOLL - UNLIMITED']:
            group_df = group_df[group_df['ALGO'] != remove_me]
        group_df['ALGO'] = group_df['ALGO'].replace('INLINE - CPU_ONLY', 'CPU_ONLY')
        group_df['ALGO'] = group_df['ALGO'].replace('INLINE - FIFO', 'FIFO')
        group_df['ALGO'] = group_df['ALGO'].replace('INLINE - UNLIMITED', 'UNLIMITED')

        os.makedirs("out", exist_ok=True)
        group_df.to_csv(f'out/df_{program}.csv', index=False)

        types = [
            ['AVG', 'average'],
            ['P90', 'P90'],
            ['P99', 'P99'],
            ['P50', 'P50'],
            ['GivenAccPct', 'Given'],
        ]
        for typ in types:
            plt.figure(figsize=(10, 6))
            sns.lineplot(data=group_df, x="arrival_time", y=typ[0], hue='ALGO', marker='o')
            extra_title = f"(P{program}, {stream_length}L payload stream, {variations} variations)"
            if typ[0] == 'GivenAccPct':
                plt.title(f'Arrival rate impact on accelerators given {extra_title}')
                plt.ylabel(f'Amount of times an accelerator is given (%-age)')
            else:
                plt.title(f'Arrival rate impact on {typ[1]} turnaround time {extra_title}')
                plt.ylabel(f'{typ[1].capitalize()} Turnaround Time (ns)')
            plt.xlabel('Avg. Time Between Arrivals (ns)')
            plt.legend(title='Algorithm')
            plt.grid(True)
            os.makedirs("out", exist_ok=True)
            filename = f"out/{program}_turnaroundtime_{typ[0]}_x86vA.png"
            plt.savefig(filename, dpi=500)
            plt.close()

if __name__ == '__main__':
    main()
