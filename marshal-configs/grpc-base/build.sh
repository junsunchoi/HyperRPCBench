#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# test non-accel versions

# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# source $SCRIPT_DIR/../common-bottom.sh
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main overlay/root/rpcperf_main_noaccel

# test accel versions (all sched. vars)

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
source $SCRIPT_DIR/../common-all-accs.sh
BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
source $SCRIPT_DIR/../common-bottom.sh
cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main overlay/root/rpcperf_main_accel_fcfsskip

# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# source $SCRIPT_DIR/../common-all-accs.sh
# BUILD_FLAGS+=" --copt=-DFCFS_BLOCK"
# source $SCRIPT_DIR/../common-bottom.sh
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main overlay/root/rpcperf_main_accel_fcfsblock
#
# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# source $SCRIPT_DIR/../common-all-accs.sh
# BUILD_FLAGS+=" --copt=-DFCFS_BLOCK_QUEUED"
# source $SCRIPT_DIR/../common-bottom.sh
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main overlay/root/rpcperf_main_accel_fcfsblockqueued
#
# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# source $SCRIPT_DIR/../common-all-accs.sh
# BUILD_FLAGS+=" --copt=-DFCFS_RUNTIME_SKIP"
# source $SCRIPT_DIR/../common-bottom.sh
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main overlay/root/rpcperf_main_accel_fcfsruntimeskip
