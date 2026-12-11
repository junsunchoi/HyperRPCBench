#!/bin/bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

BUILD_PATH=../../../firesim-paper-workloads/network-benchmarks/bw-test

pushd $BUILD_PATH
make clean
make
popd

cp -f $BUILD_PATH/client.riscv overlay/root/
cp -f $BUILD_PATH/server.riscv overlay/root/
