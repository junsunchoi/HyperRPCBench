#!/bin/bash

set -ex

for file in client-*.txt; do
	./process-client-or-server-txt.py $file > stats-$file
done

for file in server-*.txt; do
	./process-client-or-server-txt.py $file > stats-$file
done
