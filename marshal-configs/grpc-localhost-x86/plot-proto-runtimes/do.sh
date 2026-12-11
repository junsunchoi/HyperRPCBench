#!/usr/bin/env bash

set -ex

./build-and-run.sh &> out.log
sed -i '1,/mlockall/d' out.log
sed -i '/munlockall/,$d' out.log
sed -i 's/.*] //g' out.log
./plots.py
rm -rf out.log
