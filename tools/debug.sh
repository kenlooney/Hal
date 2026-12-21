#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."

stop_qemu() {
    [[ -f build/qemu.pid ]] || return 0
    local pid
    pid=$(cat build/qemu.pid)
    if [[ ! $pid =~ ^[0-9]+$ ]] || (( pid <= 1 )); then
        echo "Invalid QEMU PID in build/qemu.pid" >&2
        return 1
    fi
    kill -0 "$pid" 2>/dev/null || return 0
    if [[ $(readlink "/proc/$pid/exe") != */qemu-system-x86_64 ]] ||
        ! readlink /proc/"$pid"/fd/* 2>/dev/null | grep -Fxq "$PWD/build/qemu.pid"; then
        echo "Refusing to stop PID $pid: it is not this workspace's debug QEMU" >&2
        return 1
    fi
    kill "$pid"
    for ((attempt = 0; attempt < 50; ++attempt)); do
        if [[ $(readlink "/proc/$pid/exe") != */qemu-system-x86_64 ]]; then
            return 0
        fi
        sleep 0.1
    done
    echo "QEMU did not stop within 5 seconds" >&2
    return 1
}

case ${1:-} in
    start)
        stop_qemu
        bash build.sh build
        TRACE=file:debug.log bash tools/run.sh -display none -S -gdb tcp:127.0.0.1:1234 -pidfile qemu.pid -daemonize
        ;;
    stop) stop_qemu ;;
    *) echo "Usage: bash tools/debug.sh start|stop" >&2; exit 2 ;;
esac
