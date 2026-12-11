#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# creates number array
IFS=',' read -r -a numbers <<< "32,64,128,256,512,1024,2048"
IFS=',' read -r -a connections <<< "1,2,4,8,16"

../clean-all.sh
source $SCRIPT_DIR/../common-top.sh
BUILD_FLAGS+=" --copt=-DCPU_ONLY"
#BUILD_FLAGS+="  --copt=-DKEEP_ASSERTS"
source $SCRIPT_DIR/../common-bottom.sh

for CONNECT in "${connections[@]}"; do
	for RPCS_PER_CONNECTION in "${numbers[@]}"; do
		AMT_TO_AVG_OVER=25
		for ((j=0; j<$AMT_TO_AVG_OVER; j++)); do
			echo "Testing $RPCS_PER_CONNECTION RPCs on $CONNECT connections"
			RERUNS=50
			for ((i=0; i<$RERUNS; i++)); do
				timeout 20s $BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main \
					--program 0 \
					--max_outstanding_rpcs $RPCS_PER_CONNECTION \
					--noskip_loopback \
					--peers "localhost:20000" \
					--connections_per_peer $CONNECT \
					--logstats \
					--logstats_output_path $PWD \
					--seconds_to_run 10
				[[ $? -eq 0 ]] && break
				echo "Failed, rerunning"
			done
			(($RERUNS == i)) && { echo "Failed $RERUNS times. Exiting..."; exit 1; }

			OUTPUT_FOLDER=output-sweep-connections
			mkdir -p $OUTPUT_FOLDER
			mv sched.txt  $OUTPUT_FOLDER/sched-$RPCS_PER_CONNECTION-${CONNECT}-${j}.txt
			mv client.txt $OUTPUT_FOLDER/client-$RPCS_PER_CONNECTION-${CONNECT}-${j}.txt
			mv server.txt $OUTPUT_FOLDER/server-$RPCS_PER_CONNECTION-${CONNECT}-${j}.txt
			./process-client-or-server-txt.py $OUTPUT_FOLDER/client-$RPCS_PER_CONNECTION-${CONNECT}-${j}.txt > $OUTPUT_FOLDER/stats-client-$RPCS_PER_CONNECTION-${CONNECT}-${j}.txt
			./process-client-or-server-txt.py $OUTPUT_FOLDER/server-$RPCS_PER_CONNECTION-${CONNECT}-${j}.txt > $OUTPUT_FOLDER/stats-server-$RPCS_PER_CONNECTION-${CONNECT}-${j}.txt
		done
	done
done
