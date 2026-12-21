#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/../build"
cp /usr/share/OVMF/OVMF_VARS_4M.fd vars.fd
exec qemu-system-x86_64 -m 256 -no-reboot -no-shutdown \
  -drive if=pflash,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd \
  -drive if=pflash,format=raw,file=vars.fd \
  -device qemu-xhci -drive file=disk.img,format=raw,if=none,id=stick,snapshot=on \
  -device usb-storage,drive=stick,bootindex=1 -debugcon "${TRACE:-stdio}" "$@"
