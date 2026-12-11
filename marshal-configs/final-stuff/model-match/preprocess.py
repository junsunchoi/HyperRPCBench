#!/usr/bin/env python3

from process import process_file
import pandas as pd

df = process_file("uartlog.acc.nodecomp")

grouped_df = df.groupby(["MsgType","ProgIdx","MsgIdx","VarIdx"]).mean().reset_index()
grouped_df.to_csv("accdata.csv", index=False)
