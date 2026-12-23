#!/usr/bin/env bash
set -eu
truncate -s 0 disk.img
truncate -s 96M disk.img
sgdisk -n 1:2048:+64M -t 1:ef00 -c 1:EFI -n 2:0:0 -t 2:5407c040-3ade-4588-903b-24374ae5f16d -c 2:HAL disk.img
truncate -s 0 esp.img
truncate -s 64M esp.img
mkfs.fat -F 32 esp.img
mmd -i esp.img ::EFI ::EFI/BOOT
mcopy -i esp.img BOOTX64.EFI ::EFI/BOOT/
dd if=esp.img of=disk.img bs=1M seek=1 conv=notrunc status=none
"$1" disk.img format kernel.elf
printf 'OS DISK OK' > welcome.txt
"$1" disk.img put welcome.txt


