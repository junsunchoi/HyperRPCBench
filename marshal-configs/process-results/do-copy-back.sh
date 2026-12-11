#!/usr/bin/env bash

set -ex

BIN_NAME=rpcperf_main_noaccel
FM_NAME=grpc-two-node-experiments-client-grpc-noaccel-grpc-two-node-experiments-client-grpc-noaccel
SIM_SLOT=sim_slot_1

: ${FS_HOST:?set FS_HOST to the FireSim run host}
: ${FS_RUNS_DIR:?set FS_RUNS_DIR to FireSim runs dir on FS_HOST}
SIM_SLOT_DIR=${FS_RUNS_DIR}
ssh ${FS_HOST} << EOF
	cd ${SIM_SLOT_DIR}
	cd ${SIM_SLOT}
	sudo /usr/local/bin/firesim-mount-with-uid-gid ${FM_NAME}.img mountpoint/ \$(id -u) \$(id -g)
	cp -r mountpoint/root/results/${BIN_NAME}/client/client.txt .
	sudo /usr/local/bin/firesim-unmount mountpoint/
EOF
mkdir -p ${BIN_NAME}
sftp ${FS_HOST}:${SIM_SLOT_DIR}/${SIM_SLOT}/client.txt ${BIN_NAME}/
