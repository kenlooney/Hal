#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
case ${1:-run} in
 run) exec bash tools/run.sh ;;
 test) exec bash tools/test.sh ;;
 debug) exec bash tools/run.sh -display none -S -gdb tcp:127.0.0.1:1234 ;;
 build) ;;
 *) echo "Choose build, run, debug or test"; exit 2 ;;
esac
