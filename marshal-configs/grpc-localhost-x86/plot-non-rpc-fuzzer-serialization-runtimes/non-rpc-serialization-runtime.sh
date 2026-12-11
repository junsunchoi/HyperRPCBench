#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# num accs
# type
build() {
	../../clean-all.sh
	source $SCRIPT_DIR/../../common-top.sh
	BUILD_FLAGS+=" --copt=-D${2}"
	BUILD_FLAGS+=" --copt=-DMAX_ACCS=${1}"
	BUILD_FLAGS+=" --copt=-D${3}"
	BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
	BUILD_FLAGS+=" --copt=-D${4}"
	BUILD_FLAGS+=" --copt=-DRQUEUE_SIZE=${5}"
	BUILD_FLAGS+=" --copt=-D${6}"
	#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
	BAZEL_BUILD_PATH="fleetbench/rpc"
	BAZEL_TARGET=":non_rpc_fuzzer_main"
	BAZEL="bazel $STARTUP_FLAGS"
	$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
	BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
	#export GRPC_VERBOSITY=DEBUG
}

run_save() {
	# run N times to cache things
	AMT_TO_SKIP=2
	# amt of times to run
	AMT_TO_AVG_OVER=5
	# amt of times to fail
	RERUNS=3

	for ((j=0; j<$AMT_TO_SKIP; j++)); do
		for ((i=0; i<$RERUNS; i++)); do
			timeout 60s \
				$BAZEL_BIN/$BAZEL_BUILD_PATH/non_rpc_fuzzer_main --threads ${4}
			[[ $? -eq 0 ]] && break
			echo "Failed, rerunning"
		done
		(($RERUNS == i)) && { echo "Failed $RERUNS times. Returning..."; return 0; }
	done

	OUTPUT_FOLDER=output_pAll_non_rpc_serialization_runtime
	mkdir -p $OUTPUT_FOLDER

	for ((j=0; j<$AMT_TO_AVG_OVER; j++)); do
		for ((i=0; i<$RERUNS; i++)); do
			perf stat -e context-switches \
				timeout 60s \
					$BAZEL_BIN/$BAZEL_BUILD_PATH/non_rpc_fuzzer_main --threads ${4} 2>&1 | tee output.txt
			[[ $? -eq 0 ]] && break
			echo "Failed, rerunning"
		done
		(($RERUNS == i)) && { echo "Failed $RERUNS times. Returning..."; return 0; }
		mv output.txt   $OUTPUT_FOLDER/out-${1}-${2}-${3}-${4}-${5}-${6}-${7}-${j}.txt
		mv sched.txt  $OUTPUT_FOLDER/sched-${1}-${2}-${3}-${4}-${5}-${6}-${7}-${j}.txt
	done
}

do_set() {
	build    ${1} ${2} ${3}     ${4} ${5} ${6}
	run_save ${1} ${2} ${3}   1 ${4} ${5} ${6}
	run_save ${1} ${2} ${3}   2 ${4} ${5} ${6}
	run_save ${1} ${2} ${3}   4 ${4} ${5} ${6}
	run_save ${1} ${2} ${3}   8 ${4} ${5} ${6}
	run_save ${1} ${2} ${3}  16 ${4} ${5} ${6}
	run_save ${1} ${2} ${3}  32 ${4} ${5} ${6}
	run_save ${1} ${2} ${3}  64 ${4} ${5} ${6}
	run_save ${1} ${2} ${3} 128 ${4} ${5} ${6}
	run_save ${1} ${2} ${3} 256 ${4} ${5} ${6}
	run_save ${1} ${2} ${3} 512 ${4} ${5} ${6}
}

do_set 2 "CPU_ONLY" "UNUSED" "UNUSED" 100 "UNUSED"

do_set 2 "UNLIMITED" "UNUSED" "UNUSED" 100 "UNUSED"

# technically this can also be a spinlock (since I don't expect this to wait long but ok for now)
do_set 2 "FCFS_SKIP" "ADAPTIVE_LOCK" "UNUSED" 100 "UNUSED"

do_set 2 "FCFS_RUNTIME_SKIP_OPT" "ADAPTIVE_LOCK" "UNUSED" 100 "UNUSED"

# handroll queue impl. can context switch
do_set 2 "FCFS_BLOCK_MUTEX" "ADAPTIVE_LOCK" "USE_PREDICTIVE_SELECT" 100 "SIMPLE_WAIT"
do_set 2 "FCFS_BLOCK_MUTEX" "ADAPTIVE_LOCK" "USE_MIN_SELECT" 100 "SIMPLE_WAIT"
do_set 2 "FCFS_BLOCK_MUTEX" "ADAPTIVE_LOCK" "USE_PREDICTIVE_SELECT" 100 "COMPLEX_WAIT"
do_set 2 "FCFS_BLOCK_MUTEX" "ADAPTIVE_LOCK" "USE_MIN_SELECT" 100 "COMPLEX_WAIT"

# handroll queue impl. spinlocking over all queue accesses
# do_set 2 "FCFS_BLOCK_SPINLOCK" "UNUSED" "USE_PREDICTIVE_SELECT" 8 "UNUSED"
# do_set 2 "FCFS_BLOCK_SPINLOCK" "UNUSED" "USE_PREDICTIVE_SELECT" 16 "UNUSED"
# do_set 2 "FCFS_BLOCK_SPINLOCK" "UNUSED" "USE_PREDICTIVE_SELECT" 32 "UNUSED"
do_set 2 "FCFS_BLOCK_SPINLOCK" "UNUSED" "USE_MIN_SELECT" 8 "UNUSED"
do_set 2 "FCFS_BLOCK_SPINLOCK" "UNUSED" "USE_MIN_SELECT" 16 "UNUSED"
do_set 2 "FCFS_BLOCK_SPINLOCK" "UNUSED" "USE_MIN_SELECT" 32 "UNUSED"

# # lockfree hacked queue impl.
# do_set 2 "FCFS_BLOCK_LOCKFREE" "UNUSED" "USE_PREDICTIVE_SELECT" 8
# do_set 2 "FCFS_BLOCK_LOCKFREE" "UNUSED" "USE_PREDICTIVE_SELECT" 16
# do_set 2 "FCFS_BLOCK_LOCKFREE" "UNUSED" "USE_PREDICTIVE_SELECT" 32
# do_set 2 "FCFS_BLOCK_LOCKFREE" "UNUSED" "USE_MIN_SELECT" 8
# do_set 2 "FCFS_BLOCK_LOCKFREE" "UNUSED" "USE_MIN_SELECT" 16
# do_set 2 "FCFS_BLOCK_LOCKFREE" "UNUSED" "USE_MIN_SELECT" 32

#../../clean-all.sh
#source $SCRIPT_DIR/../../common-top.sh
#BUILD_FLAGS+=" --copt=-DADAPTIVE_LOCK"
#BUILD_FLAGS+=" --copt=-DMAX_ACCS=2"
#BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
##BUILD_FLAGS+=" --copt=-DKEEP_ASSERTS"
#BUILD_FLAGS+=" --copt=-DUSE_PRINTS"
#BUILD_FLAGS+=" --copt=-DFCFS_BLOCK_SPINLOCK"
#BUILD_FLAGS+=" --copt=-DUSE_MIN_SELECT"
#BUILD_FLAGS+=" --copt=-DCOMPLEX_WAIT"
#BUILD_FLAGS+=" --copt=-DRQUEUE_SIZE=10"
##BUILD_FLAGS+=" --strip=never"
##BUILD_FLAGS+=" --compilation_mode=dbg"
#BAZEL_BUILD_PATH="fleetbench/rpc"
#BAZEL_TARGET=":non_rpc_fuzzer_main"
#BAZEL="bazel $STARTUP_FLAGS"
#$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
#BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#perf stat -e cache-misses \
#	timeout 60s \
#		$BAZEL_BIN/$BAZEL_BUILD_PATH/non_rpc_fuzzer_main --threads 64 2>&1 | tee output.txt
