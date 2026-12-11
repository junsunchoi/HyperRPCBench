#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

mkdir -p output_pAll_non_rpc

# num accs
# type
build() {
	../clean-all.sh
	source $SCRIPT_DIR/../common-top.sh
	BUILD_FLAGS+=" --copt=-D${2}"
	BUILD_FLAGS+=" --copt=-DMAX_ACCS=${1}"
	BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
	#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
	BAZEL_BUILD_PATH="fleetbench/rpc"
	BAZEL_TARGET=":non_rpc_fuzzer_main"
	BAZEL="bazel $STARTUP_FLAGS"
	$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
	BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
	#export GRPC_VERBOSITY=DEBUG
}

run_save() {
	# amt of times to run
	AMT_TO_AVG_OVER=3
	# amt of times to fail
	RERUNS=3

	for ((j=0; j<$AMT_TO_AVG_OVER; j++)); do
		for ((i=0; i<$RERUNS; i++)); do
			timeout 60s \
				$BAZEL_BIN/$BAZEL_BUILD_PATH/non_rpc_fuzzer_main --threads $3
			[[ $? -eq 0 ]] && break
			echo "Failed, rerunning"
		done
		(($RERUNS == i)) && { echo "Failed $RERUNS times. Returning..."; return 0; }

		OUTPUT_FOLDER=output_pAll_non_rpc_serialization_runtime
		mkdir -p $OUTPUT_FOLDER
		mv sched.txt  $OUTPUT_FOLDER/sched-${1}-${2}-${3}-${j}.txt
	done
}

do_set() {
	build    ${1} ${2}
	run_save ${1} ${2} 8
	run_save ${1} ${2} 16
	run_save ${1} ${2} 32
	run_save ${1} ${2} 64
	run_save ${1} ${2} 128
	run_save ${1} ${2} 256
	run_save ${1} ${2} 512
}

do_set 2 "CPU_ONLY"
do_set 2 "UNLIMITED"
do_set 2 "FCFS_SKIP"
do_set 2 "FCFS_RUNTIME_SKIP_OPT"

#../clean-all.sh
#source $SCRIPT_DIR/../common-top.sh
#BUILD_FLAGS+=" --copt=-DFCFS_RUNTIME_SKIP_OPT"
#BUILD_FLAGS+=" --copt=-DMAX_ACCS=2"
#BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
##BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
#BAZEL_BUILD_PATH="fleetbench/rpc"
#BAZEL_TARGET=":non_rpc_fuzzer_main"
#BAZEL="bazel $STARTUP_FLAGS"
#$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
#BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#$BAZEL_BIN/$BAZEL_BUILD_PATH/non_rpc_fuzzer_main --threads 64
