# Hal

An operating system I am writing from scratch for x86-64 UEFI machines.

Hal currently boots in QEMU with OVMF firmware. It has not been tested on real
hardware yet.

A custom UEFI bootloader finds the kernel on Hal's own filesystem, verifies and
loads it, exits UEFI boot services, and jumps into a freestanding C++ kernel.

## Current status

When Hal boots, it:

1. Starts `BOOTX64.EFI` from the EFI System Partition (ESP).
2. Finds the Hal partition on the same GPT disk.
3. Mounts the read-only **halfs** filesystem and finds `kernel.elf`.
4. Checks the kernel's CRC-32 and loads its ELF segments.
5. Gets the framebuffer, captures the UEFI memory map and exits boot services.
6. Jumps to the kernel with a `Boot` information structure.

The kernel then writes `K` to QEMU's debug console (port `0xE9`), paints the
top-left framebuffer pixel white and halts.

## Repository layout

| Path | Contents |
| --- | --- |
| [targets/boot/](targets/boot) | UEFI bootloader, built as `BOOTX64.EFI` |
| [targets/kernel/](targets/kernel) | Kernel entry code, kernel and linker script |
| [targets/libs/runtime/](targets/libs/runtime) | Shared types, `Boot`, `Guid`, GPT structures and UEFI protocol GUIDs |
| [targets/libs/libc/](targets/libs/libc) | Minimal freestanding C library |
| [targets/libs/elf/](targets/libs/elf) | ELF64 loader used by the bootloader |
| [targets/libs/halfs/](targets/libs/halfs) | Read-only halfs driver used by the bootloader |
| [tools/halfs/](tools/halfs) | Host tool for creating and inspecting halfs volumes |
| [tools/image.sh](tools/image.sh) | Builds the bootable disk image |
| [tools/run.sh](tools/run.sh) | Boots the disk image in QEMU |

## Disk image

The build creates `build/disk.img`, a 96 MiB GPT disk:

| Partition | Type | Location | Contents |
| --- | --- | --- | --- |
| 1 `EFI` | EFI System (`EF00`) | LBA 2048, 64 MiB | FAT32 with `/EFI/BOOT/BOOTX64.EFI` |
| 2 `HAL` | `5407C040-3ADE-4588-903B-24374AE5F16D` | Rest of the disk, about 31 MiB | halfs volume containing `kernel.elf` |

The ESP is first built separately as `build/esp.img`, then copied into the disk
image.

## Bootloader

The bootloader is a freestanding C++20 UEFI application. It does not use a
UEFI SDK; the firmware tables and protocols it needs are declared directly in
[firmware.hpp](targets/boot/include/firmware.hpp).

### Finding the Hal partition

The bootloader finds the disk it was loaded from rather than searching every
disk:

1. Gets its own device path through the Loaded Image protocol.
2. Requires that path to end in GPT partition 1.
3. Looks through all Block I/O handles for partition 2 with the same device-path
   prefix, so it's on the same physical disk.
4. Checks with the Partition Info protocol that the partition is GPT and has the
   Hal type GUID.
5. Requires the media to be present and a logical partition.

If no matching partition is found, or more than one, it stops with an error.
Each sector read through [Partition](targets/boot/src/block.cpp) also requires
512-byte blocks.

### Loading the kernel

[KernelImage](targets/boot/src/kernel_image.cpp) then:

- mounts halfs on the partition;
- finds `kernel.elf` and rejects files larger than 16 MiB;
- reads it into a UEFI pool buffer;
- checks its CRC-32 using the firmware's `CalculateCrc32` service;
- loads it with the ELF loader.

### Firmware handoff

[Firmware](targets/boot/src/firmware.cpp) does the UEFI-specific setup:

- Uses the current Graphics Output Protocol mode. The pixel format must be
  32-bit RGB or BGR.
- Reserves physical memory `0x2000000`–`0x27FFFFF` (8 MiB) as `EfiLoaderData`.
  This holds the kernel image and its stack.
- Captures the memory map into a 128 KiB static buffer and calls
  `ExitBootServices`. If the memory map key is stale, it retries once.

Before boot services exit, errors are printed to both the UEFI text console and
port `0xE9`.

## Kernel

The kernel is a freestanding ELF64 executable linked at `0x2000000`.

[start.asm](targets/kernel/src/start.asm):

1. Disables interrupts and clears the direction flag.
2. Sets the stack pointer to `0x2800000`.
3. Clears `.bss`.
4. Moves the `Boot*` argument from `RCX` (Microsoft x64 calling convention) to
   `RDI` (System V calling convention).
5. Calls `kernel(Boot*)`.
6. Halts forever if `kernel` returns.

The [linker script](targets/kernel/link.ld) requires the kernel image to end below
`0x2700000`, leaving 1 MiB below the stack top.

### Boot information

The bootloader passes this structure from
[boot.hpp](targets/libs/runtime/include/runtime/boot.hpp):

| Field | Description |
| --- | --- |
| `pixels` | Linear framebuffer address |
| `width`, `height` | Visible resolution in pixels |
| `stride` | Pixels per scan line |
| `map` | UEFI memory map |
| `bytes` | Size of the memory map in bytes |
| `step` | Size of one memory map descriptor |

## ELF loader

The [ELF loader](targets/libs/elf/src/loader.cpp) accepts only:

- 64-bit little-endian x86-64 `ET_EXEC` files;
- 1–32 program headers;
- `PT_LOAD` segments where physical address equals virtual address, inside
  `0x2000000`–`0x26FFFFF`;
- segments with valid power-of-two alignment that don't overlap;
- an entry point inside an executable loadable segment.

It rejects dynamic executables with `PT_DYNAMIC` or `PT_INTERP`. It copies each
segment's file data and zeroes the remaining memory.

## halfs filesystem

halfs is a simple contiguous filesystem with 512-byte blocks.

| Sector | Contents |
| --- | --- |
| 0 | Superblock: magic `LANTFS01`, version `1`, block size `512`, partition sector count and file count |
| 1 | Directory of up to 8 entries, 64 bytes each |
| 2+ | File data, stored contiguously and in directory order |

Each directory entry contains:

- a NUL-terminated name of 1–31 bytes;
- its starting sector;
- its length in bytes;
- a CRC-32 checksum.

Filenames cannot contain `/`; halfs has only a root directory. File extents must
be in order and must not overlap.

The [bootloader driver](targets/libs/halfs/src/volume.cpp) is read-only. The
[host tool](tools/halfs/src/image.cpp) can create and modify volumes.

### halfs host tool

```text
halfs IMAGE ls
halfs IMAGE get NAME OUTPUT
halfs IMAGE format SOURCE [NAME]
halfs IMAGE put SOURCE [NAME]
```

- `ls` lists files and sizes.
- `get` extracts a file. It will not overwrite an existing output file.
- `format` creates a new halfs volume containing one file.
- `put` adds a file, or replaces a file with the same name.

The tool reads the GPT and requires partition 2 to have the Hal type GUID. It
verifies every file's CRC-32 when loading an existing volume.

## Minimal libc

The freestanding libc provides `memset` and `memcpy`. CMake builds it twice:

- `libc`: a static ELF library linked into the kernel;
- `efi_memory`: an EFI object library linked into the bootloader.

## Building

### Requirements

- CMake 3.22 or newer
- Ninja
- Clang/LLVM, including `clang++`, `ld.lld` and `lld-link`
- NASM
- `sgdisk` from gdisk
- `mkfs.fat` from dosfstools
- mtools
- QEMU for x86-64
- OVMF 4M firmware in `/usr/share/OVMF/`

### Build

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Build outputs:

| File | Description |
| --- | --- |
| `build/BOOTX64.EFI` | UEFI bootloader |
| `build/kernel.elf` | Kernel |
| `build/halfs` | Host filesystem tool |
| `build/esp.img` | Temporary FAT32 ESP image |
| `build/disk.img` | Bootable GPT disk image |

### Run

```bash
tools/run.sh
```

This boots `disk.img` as a USB storage device on an xHCI controller in QEMU with
256 MiB RAM.

- Port `0xE9` output appears in the terminal, not in the QEMU window.
- The disk uses `snapshot=on`, so writes during a run are discarded.
- Extra arguments are passed to QEMU, for example:

  ```bash
  tools/run.sh -display none
  ```

### Debug the kernel in VS Code

Install the Microsoft C/C++ extension and GDB (`/usr/bin/gdb`). Set a breakpoint
on an executable kernel source line, select **Hal | Debug kernel** in Run and
Debug, and press F5.

The **Hal start** task builds the image and starts headless QEMU, paused until
GDB connects to `127.0.0.1:1234`. It stops any previous debug QEMU belonging to
this workspace before restarting. **Hal stop** stops that instance when the
debug session ends. Debug-console output goes to `build/debug.log`.

The configuration uses hardware breakpoints because the bootloader copies the
kernel into RAM after GDB connects; that copy would overwrite software
breakpoints set before loading. Up to four hardware breakpoints can be active.

### Inspect the disk image

```bash
sgdisk -i 2 build/disk.img
mdir -i build/esp.img ::/EFI/BOOT
build/halfs build/disk.img ls

mkdir -p build/check
rm -f build/check/copy.elf
build/halfs build/disk.img get kernel.elf build/check/copy.elf
cmp build/kernel.elf build/check/copy.elf && echo "kernel.elf round-trip OK"
```

`sgdisk` prints "The kernel is still using the old partition table" while
building `disk.img`. This is expected, because `disk.img` is a regular file
rather than a disk used by the host.

## Not implemented yet

Hal does not yet have:

- its own GDT, IDT, interrupt handlers or exception handlers;
- its own page tables; the kernel still uses UEFI's mappings;
- physical memory management; the memory map is passed to the kernel but not used;
- on-screen text output;
- serial output; only QEMU's debug console is used;
- keyboard input;
- scheduling, processes or user mode;
- write support for halfs inside the OS;
- Secure Boot support; `BOOTX64.EFI` is unsigned.

## License

Hal is licensed under the [GNU General Public License v3.0 or later](LICENSE).
