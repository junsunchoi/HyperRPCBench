#!/bin/bash

set -x

RERUNS=5
STREAM_LENGTH=8
VARIATIONS=3
MAX_THREADS=10
ACCS=1
LIMIT=$(((VARIATIONS * VARIATIONS) - 1))

cd /root
ls -alh

run_save_ttype() {
	for ((i=0; i<$RERUNS; i++)); do
		timeout 60s \
			${3} --stream_length $STREAM_LENGTH --avg_time_between_arrivals_ns ${1} --variations $VARIATIONS --cpuworkthreadtype ${5}
		[[ $? -eq 0 ]] && break
		echo "Failed, rerunning"
	done
	(($RERUNS == i)) && { echo "Failed $RERUNS times. Returning..."; return 0; }
	mv sched.txt ${4}/sched_${1}_${2}_${5}.txt
	pushd ${4}
	split -l $STREAM_LENGTH -d sched_${1}_${2}_${5}.txt sched_${1}_${2}_${5}. --additional-suffix=.txt
	popd
	for i in $(seq 0 $LIMIT); do
	    mv var${i}.txt ${4}/var${i}_${1}_${2}_${5}.csv
	    mv stats${i}.txt ${4}/stats${i}_${1}_${2}_${5}.csv
	done
}

run_save_all_ttype() {
    # 1-algo, 2-binname, 3-dir, 4-ttype
	run_save_ttype 8000 ${1} ${2} ${3} ${4}
	run_save_ttype 4000 ${1} ${2} ${3} ${4}
	run_save_ttype 2000 ${1} ${2} ${3} ${4}
	run_save_ttype 1000 ${1} ${2} ${3} ${4}
	run_save_ttype 500  ${1} ${2} ${3} ${4}
	run_save_ttype 250  ${1} ${2} ${3} ${4}
	run_save_ttype 125  ${1} ${2} ${3} ${4}
	run_save_ttype 60   ${1} ${2} ${3} ${4}
	run_save_ttype 20   ${1} ${2} ${3} ${4}
}

rm -rf output
mkdir -p output
run_save_all_ttype "UNLIMITED" ./modeling_poc_streamprespawned_cpuworkmisc_UNLIMITED output INLINE
