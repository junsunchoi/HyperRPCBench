#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

MAX_THREADS=10
ACCS=1
build() {
    # 1-algo, 2-target/binname

    ../../clean-all.sh
	source $SCRIPT_DIR/../../common-top.sh
	source $SCRIPT_DIR/../../common-on-riscv.sh
	set -e
    # algo
	BUILD_FLAGS+=" --copt=-D${1}"
	BUILD_FLAGS+=" --copt=-DMAX_THREADS_USED=${MAX_THREADS}"
	BUILD_FLAGS+=" --copt=-DMAX_ACCS=${ACCS}"
	BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
    #BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
    # see CPP code for reasoning
	BUILD_FLAGS+=" --copt=-DDELAY_TIME_NS=8000"
	#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
	#BUILD_FLAGS+="  --copt=-DUSE_PRINTS"
    BUILD_FLAGS+="  --copt=-DDETAILED_STATS"
	#BUILD_FLAGS+="  --compilation_mode=dbg"
	BAZEL_BUILD_PATH="fleetbench/rpc"
	BAZEL_TARGET=":${2}"
	BAZEL="bazel $STARTUP_FLAGS"
	$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
	BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
	set +e
	cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/${2} overlay/root/${2}_${1}
}
build "FCFS_SKIP" modeling_poc_onlysrtf2_streamprespawned
build "FCFS_SKIP" modeling_poc_streamprespawned_cpuworkmisc
build "CPU_ONLY" modeling_poc_streamprespawned_cpuworkmisc
build "UNLIMITED" modeling_poc_streamprespawned_cpuworkmisc

./preprocess.py
cp accdata.csv overlay/root/

#build "UNUSED" simple_compress_test
