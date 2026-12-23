#!/usr/bin/env bash
set -eu
bash tools/run.sh -display none >build/debug.log &
pid=$!
trap 'kill "$pid" 2>/dev/null || true; wait "$pid" || true' EXIT
for i in {1..450}; do
    if grep -qx "READY 6" build/debug.log; then
        cat build/debug.log
        exit 0
    fi
    sleep 0.1
done
cat build/debug.log
exit 1



