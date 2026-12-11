#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# usage: SERVER_HOST=<host> SERVER_DIR=<dir on host> ./copy-to-remote.sh
: ${SERVER_HOST:?set SERVER_HOST to the server machine}
: ${SERVER_DIR:?set SERVER_DIR to a directory on the server}
rsync -t ./rpcperf_main ./run-server.sh ${SERVER_HOST}:${SERVER_DIR}/
