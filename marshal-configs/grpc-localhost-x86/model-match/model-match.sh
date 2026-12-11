#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

source $SCRIPT_DIR/common.sh

for p in "${PROGRAMS[@]}"; do
    rm -rf justcsv_$p
    rm -rf justcsv_${p}.tar.gz
    mkdir -p justcsv_$p
done

# prespawnedthread impl
DIR=output-onlysrtf2-streamprespawned
for p in "${PROGRAMS[@]}"; do
    rm -rf ${DIR}-${p}
    mkdir -p ${DIR}-${p}
done
build_run "FCFS_SKIP" modeling_poc_onlysrtf2_streamprespawned ${DIR} 21000
set +x
for p in "${PROGRAMS[@]}"; do
cp ${DIR}-${p}/*.csv justcsv_$p
done
set -x

exit 11

# "exception-like" impl
DIR=output-onlysrtf3-streamprespawned
for p in "${PROGRAMS[@]}"; do
    rm -rf ${DIR}-${p}
    mkdir -p ${DIR}-${p}
done
build_run "FCFS_SKIP" modeling_poc_onlysrtf3_streamprespawned ${DIR} 8500
set +x
for p in "${PROGRAMS[@]}"; do
cp ${DIR}-${p}/*.csv justcsv_$p
done
set -x

DIR=output-streamprespawned-cpuworkmisc
for p in "${PROGRAMS[@]}"; do
    rm -rf ${DIR}-${p}
    mkdir -p ${DIR}-${p}
done
build_run_sweep "FCFS_SKIP" modeling_poc_streamprespawned_cpuworkmisc ${DIR}
build_run_sweep "CPU_ONLY" modeling_poc_streamprespawned_cpuworkmisc ${DIR}
build_run_sweep "UNLIMITED" modeling_poc_streamprespawned_cpuworkmisc ${DIR}
set +x
for p in "${PROGRAMS[@]}"; do
cp ${DIR}-${p}/*.csv justcsv_$p
done
set -x

set +x
for p in "${PROGRAMS[@]}"; do
    tar cvfz justcsv_${p}.tar.gz justcsv_$p
done
set -x
