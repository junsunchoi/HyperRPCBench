#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# $1 is the string to give for scheduler (i.e. CPUONLY, FCFS_SKIP)
# $2 is comma deliminated list of outstanding rpcs (i.e. 1,2,4,8,16,32)
# connections is fixed to 8
# seconds is fixed to 10s

# creates number array
IFS=',' read -r -a numbers <<< "${2}"

AMT_TO_AVG_OVER=25
RERUNS=25

../clean-all.sh
for RPCS_PER_CONNECTION in "${numbers[@]}"; do
	source $SCRIPT_DIR/../common-top.sh
	BUILD_FLAGS+=" --copt=-D${1}"
	BUILD_FLAGS+=" --copt=-DMAX_ACCS=${3}"
	BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
	#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
	source $SCRIPT_DIR/../common-bottom.sh
	#export GRPC_VERBOSITY=DEBUG

	PROG=${4}
	for ((j=0; j<$AMT_TO_AVG_OVER; j++)); do
		echo "Testing $RPCS_PER_CONNECTION"
		for ((i=0; i<$RERUNS; i++)); do
			timeout 20s \
				$BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main \
				--program $PROG \
				--max_outstanding_rpcs $RPCS_PER_CONNECTION \
				--noskip_loopback \
				--peers "localhost:20000" \
				--connections_per_peer 8 \
				--logstats \
				--logstats_output_path $PWD \
				--seconds_to_run 10
			[[ $? -eq 0 ]] && break
			echo "Failed, rerunning"
		done
		(($RERUNS == i)) && { echo "Failed $RERUNS times. Exiting..."; exit 1; }

		OUTPUT_FOLDER=output_p$PROG
		mkdir -p $OUTPUT_FOLDER
		mv sched.txt  $OUTPUT_FOLDER/sched-$RPCS_PER_CONNECTION-${1}-${3}-${j}.txt
		mv client.txt $OUTPUT_FOLDER/client-$RPCS_PER_CONNECTION-${1}-${3}-${j}.txt
		mv server.txt $OUTPUT_FOLDER/server-$RPCS_PER_CONNECTION-${1}-${3}-${j}.txt
		./process-client-or-server-txt.py $OUTPUT_FOLDER/client-$RPCS_PER_CONNECTION-${1}-${3}-${j}.txt > $OUTPUT_FOLDER/stats-client-$RPCS_PER_CONNECTION-${1}-${3}-${j}.txt
		./process-client-or-server-txt.py $OUTPUT_FOLDER/server-$RPCS_PER_CONNECTION-${1}-${3}-${j}.txt > $OUTPUT_FOLDER/stats-server-$RPCS_PER_CONNECTION-${1}-${3}-${j}.txt
	done
done
