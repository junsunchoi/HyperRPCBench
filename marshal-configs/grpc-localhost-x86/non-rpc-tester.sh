#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

mkdir -p output_pAll_non_rpc

# ../clean-all.sh
# source $SCRIPT_DIR/../common-top.sh
# BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
# BUILD_FLAGS+=" --copt=-DMAX_ACCS=1"
# BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
# #BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":non_rpc_fuzzer_main"
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
# #export GRPC_VERBOSITY=DEBUG

run_save() {
	RERUNS=25
	for ((i=0; i<$RERUNS; i++)); do
		timeout 60s \
			$BAZEL_BIN/$BAZEL_BUILD_PATH/non_rpc_fuzzer_main --inflight_rpcs $1 --connections 8
		[[ $? -eq 0 ]] && break
		echo "Failed, rerunning"
	done
	(($RERUNS == i)) && { echo "Failed $RERUNS times. Returning..."; return 0; }
	mv sched.txt output_pAll_non_rpc/sched_${1}_${2}.txt
}
#
# run_save 8    1
# run_save 16   1
# run_save 32   1
# run_save 64   1
# run_save 96   1
# run_save 128  1
# run_save 192  1

../clean-all.sh
source $SCRIPT_DIR/../common-top.sh
BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
BUILD_FLAGS+=" --copt=-DMAX_ACCS=2"
BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":non_rpc_fuzzer_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#export GRPC_VERBOSITY=DEBUG

run_save 8    2
run_save 16   2
run_save 32   2
run_save 64   2
run_save 96   2
run_save 128  2
run_save 192  2

../clean-all.sh
source $SCRIPT_DIR/../common-top.sh
BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
BUILD_FLAGS+=" --copt=-DMAX_ACCS=3"
BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":non_rpc_fuzzer_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#export GRPC_VERBOSITY=DEBUG

run_save 8    3
run_save 16   3
run_save 32   3
run_save 64   3
run_save 96   3
run_save 128  3
run_save 192  3

../clean-all.sh
source $SCRIPT_DIR/../common-top.sh
BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
BUILD_FLAGS+=" --copt=-DMAX_ACCS=4"
BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":non_rpc_fuzzer_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#export GRPC_VERBOSITY=DEBUG

run_save 8    4
run_save 16   4
run_save 32   4
run_save 64   4
run_save 96   4
run_save 128  4
run_save 192  4

../clean-all.sh
source $SCRIPT_DIR/../common-top.sh
BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
BUILD_FLAGS+=" --copt=-DMAX_ACCS=8"
BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":non_rpc_fuzzer_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#export GRPC_VERBOSITY=DEBUG

run_save 8    8
run_save 16   8
run_save 32   8
run_save 64   8
run_save 96   8
run_save 128  8
run_save 192  8
