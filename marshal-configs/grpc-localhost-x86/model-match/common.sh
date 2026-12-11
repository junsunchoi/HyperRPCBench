SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

RERUNS=100
STREAM_LENGTH=8
VARIATIONS=5
MAX_THREADS=10
ACCS=1
LIMIT=$(((VARIATIONS * VARIATIONS) - 1))
ARRIVAL_RATES=(1000 2000 4000 6000 8000)
#ARRIVAL_RATES=(1000)
#PROGRAMS=(0 1 2 3 4 5 6 7 8 9)
PROGRAMS=(5)
# 0=SRTF, 1=LRTF, 2=HSF, 3=MTSF
ALGOTYPES=(0 1 2 3)
#ALGOTYPES=(0)

run_save() {
	for ((i=0; i<$RERUNS; i++)); do
		timeout 10s \
			$BAZEL_BIN/$BAZEL_BUILD_PATH/${3} --stream_length $STREAM_LENGTH --avg_time_between_arrivals_ns ${1} --variations $VARIATIONS --heuristic_for_steal ${5} --program ${6} --algotype ${7}
		[[ $? -eq 0 ]] && break
		echo "Failed, rerunning"
	done
	(($RERUNS == i)) && { echo "Failed $RERUNS times. Returning..."; return 0; }
	mv sched.txt ${4}/sched_${1}_${2}_${7}_${5}.txt
	pushd ${4}
	split -l $STREAM_LENGTH -d sched_${1}_${2}_${7}_${5}.txt sched_${1}_${2}_${7}_${5}. --additional-suffix=.txt
	popd
	for i in $(seq 0 $LIMIT); do
	    mv var${i}.txt ${4}/var${i}_${1}_${2}_${7}_${5}.csv
	    mv stats${i}.txt ${4}/stats${i}_${1}_${2}_${7}_${5}.csv
	    mv peridstats${i}.txt ${4}/peridstats${i}_${1}_${2}_${7}_${5}.csv
	done
}

run_save_ttype() {
	for ((i=0; i<$RERUNS; i++)); do
		timeout 10s \
			$BAZEL_BIN/$BAZEL_BUILD_PATH/${3} --stream_length $STREAM_LENGTH --avg_time_between_arrivals_ns ${1} --variations $VARIATIONS --cpuworkthreadtype ${5} --program ${6}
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

run_save_all() {
    # 1-algo, 2-binname, 3-dir, 4-heur, 5-prog, 6-algotype
    for ar in "${ARRIVAL_RATES[@]}"; do
        run_save $ar ${1} ${2} ${3} ${4} ${5} ${6}
    done
}

run_save_all_ttype() {
    # 1-algo, 2-binname, 3-dir, 4-ttype, 5-prog
    for ar in "${ARRIVAL_RATES[@]}"; do
        run_save_ttype $ar ${1} ${2} ${3} ${4} ${5}
    done
}

build() {
    # 1-algo, 2-target/binname, 3-timetostartrunningonacc

    ../../clean-all.sh
	source $SCRIPT_DIR/../../common-top.sh
	set -e
	BUILD_FLAGS+=" --copt=-D${1}"
	BUILD_FLAGS+=" --copt=-DMAX_THREADS_USED=${MAX_THREADS}"
	BUILD_FLAGS+=" --copt=-DMAX_ACCS=${ACCS}"
    #BUILD_FLAGS+=" --copt=-DUSE_FEEDBACK"
    # see CPP code for reasoning (800ish:signal + 3500ish:killcleanup)
    # only used for srtf
	BUILD_FLAGS+=" --copt=-DDELAY_TIME_NS=${3}"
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
}

build_run() {
    # 1-algo, 2-target/binname, 3-dir, 4-timetostartrunningonacc
    build ${1} ${2} ${4}
    for at in "${ALGOTYPES[@]}"; do
        for p in "${PROGRAMS[@]}"; do
            run_save_all ${1} ${2} ${3}-${p}     0 $p $at
            run_save_all ${1} ${2} ${3}-${p} 24000 $p $at
            run_save_all ${1} ${2} ${3}-${p} 48000 $p $at
            run_save_all ${1} ${2} ${3}-${p} 96000 $p $at
        done
   done
}

build_run_sweep() {
    # 1-algo, 2-target/binname, 3-dir
    build ${1} ${2}
    for p in "${PROGRAMS[@]}"; do
        run_save_all_ttype ${1} ${2} ${3}-${p} INLINE $p
        run_save_all_ttype ${1} ${2} ${3}-${p} PRESPAWNEDPOLL $p
#run_save_all_ttype ${1} ${2} ${3} THREADPOOLPOLL
#run_save_all_ttype ${1} ${2} ${3} PRESPAWNEDSIGNAL
#run_save_all_ttype ${1} ${2} ${3} THREADPOOLSIGNAL
    done
}


