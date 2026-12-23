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

The kernel now loads its own GDT and IDT, enables timer and keyboard interrupts,
and prints the following to both the framebuffer in the QEMU window and QEMU's
debug console (port `0xE9`):

```text
HAL X64
BREAKPOINT
TIMER OK
PAGE OK
THREAD OK
FILE OK
READY 5
```

`BREAKPOINT` confirms that the deliberate `int3` exception was handled and
returned. `TIMER OK` confirms a timer tick, `PAGE OK` confirms a basic
demand-paged heap check, and `THREAD OK` confirms that the worker thread ran
and the kernel thread resumed. `FILE OK` confirms a write and read through a
small in-memory filesystem. The kernel then prints `READY 5`, waits for
interrupts, and prints `KEY` when a nonzero keyboard scan code is dequeued.
Click inside the QEMU window and press A to try it.

When a compatible ATA disk containing the Hal partition is available, the
kernel also reads `welcome.txt` from it and prints `OS DISK OK` before
`FILE OK`. This disk check is skipped if the partition is not found.
There is not yet an interactive shell.

## Repository layout

| Path | Contents |
| --- | --- |
| [targets/boot/](targets/boot) | UEFI bootloader, built as `BOOTX64.EFI` |
| [targets/kernel/](targets/kernel) | Kernel entry code, kernel and linker script |
| [targets/libs/runtime/](targets/libs/runtime) | Shared types, `Boot`, `Guid`, GPT structures and UEFI protocol GUIDs |
| [targets/libs/libc/](targets/libs/libc) | Minimal freestanding C library |
| [targets/libs/elf/](targets/libs/elf) | ELF64 loader used by the bootloader |
| [targets/libs/halfs/](targets/libs/halfs) | Read-only halfs driver used by the bootloader and kernel |
| [targets/libs/abi/](targets/libs/abi) | Minimal kernel C++ ABI support for pure virtual calls |
| [targets/libs/output/](targets/libs/output) | Shared character/line output interface and paired output |
| [targets/libs/diagnostics/](targets/libs/diagnostics) | QEMU debug-console writer |
| [targets/libs/display/](targets/libs/display) | Framebuffer text console |
| [targets/libs/common/](targets/libs/common) | x86 I/O port access |
| [targets/libs/cpu/](targets/libs/cpu) | GDT, IDT and segment-register reload |
| [targets/libs/interrupts/](targets/libs/interrupts) | Interrupt entry stubs, saved frame and exception handler |
| [targets/libs/pic/](targets/libs/pic) | Legacy programmable interrupt controller |
| [targets/libs/timer/](targets/libs/timer) | PIT timer and tick counter |
| [targets/libs/keyboard/](targets/libs/keyboard) | Legacy keyboard scan-code queue |
| [targets/libs/routing/](targets/libs/routing) | IDT setup and exception/timer/keyboard dispatch |
| [targets/libs/physical/](targets/libs/physical) | Physical frame allocation from the UEFI memory map |
| [targets/libs/paging/](targets/libs/paging) | Address space and demand-page handling |
| [targets/libs/heap/](targets/libs/heap) | Basic fixed-size heap |
| [targets/libs/scheduling/](targets/libs/scheduling) | Round-robin scheduling policy |
| [targets/libs/threads/](targets/libs/threads) | Timer-driven thread context switching |
| [targets/libs/block/](targets/libs/block) | Block device interface |
| [targets/libs/ata/](targets/libs/ata) | Legacy ATA sector reader |
| [targets/libs/storage/](targets/libs/storage) | Hal partition lookup |
| [targets/libs/ramdisk/](targets/libs/ramdisk) | In-memory block device |
| [targets/libs/filesystem/](targets/libs/filesystem) | Basic in-memory file interface |
| [tools/halfs/](tools/halfs) | Host tool for creating and inspecting halfs volumes |
| [tools/test-disk/](tools/test-disk) | Host integration tests for booting valid and damaged disk images |
| [build.sh](build.sh) | Configure, build, run, smoke-test and debug helper |
| [tools/image.sh](tools/image.sh) | Builds the bootable disk image |
| [tools/run.sh](tools/run.sh) | Boots the disk image in QEMU |
| [tools/test.sh](tools/test.sh) | Headless boot smoke test |
| [tools/debug.sh](tools/debug.sh) | Starts and stops the VS Code debug QEMU instance |
| [.vscode/](.vscode) | IntelliSense, debugger and task configurations |
| [.github/workflows/release.yml](.github/workflows/release.yml) | Build, smoke-test, package and publish workflow |

## Disk image

The build creates `build/disk.img`, a 96 MiB GPT disk:

| Partition | Type | Location | Contents |
| --- | --- | --- | --- |
| 1 `EFI` | EFI System (`EF00`) | LBA 2048, 64 MiB | FAT32 with `/EFI/BOOT/BOOTX64.EFI` |
| 2 `HAL` | `5407C040-3ADE-4588-903B-24374AE5F16D` | Rest of the disk, about 31 MiB | halfs volume containing `kernel.elf` and `welcome.txt` |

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

## Exceptions and hardware interrupts

The kernel installs a GDT with kernel code and data segments, then fills all
256 IDT entries with the assembly stubs from
[entry.asm](targets/libs/interrupts/src/entry.asm). The stubs save general-purpose
registers, pass a `Frame` to C++ `dispatch`, restore registers and return with
`iretq`.

[InterruptManager](targets/libs/routing/src/manager.cpp) loads the IDT, remaps
the legacy PIC and enables interrupts with `sti`. It routes:

| Vector | Handler |
| --- | --- |
| 3 | `ExceptionHandler`: prints `BREAKPOINT` and returns |
| 14 | `Demand`: maps the heap page on an eligible page fault |
| 32 (IRQ0) | `Scheduler`: advances the PIT tick counter and selects a thread |
| 33 (IRQ1) | `Keyboard`: queues keyboard scan codes |
| Other or unhandled exceptions | `ExceptionHandler`: prints `EXCEPTION`, disables interrupts and halts |

The [PIC](targets/libs/pic/src/pic.cpp) maps master IRQs to vectors 32–39 and
slave IRQs to 40–47, away from CPU exception vectors. Only timer and keyboard
IRQs are unmasked. The manager acknowledges handled hardware IRQs with an
end-of-interrupt command.

The [PIT](targets/libs/timer/src/pit.cpp) uses channel 0 in square-wave mode with
divisor 11932, giving approximately 100 ticks per second. The kernel waits for
at least one tick before announcing `TIMER OK`.

The [keyboard driver](targets/libs/keyboard/src/keyboard.cpp) reads legacy
controller ports `0x60` and `0x64`. It queues up to 31 scan-code bytes in a
32-slot ring buffer, drops bytes at or above `0x80` and drops input when full.
It does not translate scan codes into characters or implement a full keyboard
protocol. `KEY` indicates dequeued input, not specifically the letter A.

This is basic interrupt handling, not a complete exception recovery system.
There is no APIC support or dedicated double-fault stack yet.

## Threads

The [scheduler](targets/libs/threads/src/scheduler.cpp) uses timer interrupts
and a [round-robin policy](targets/libs/scheduling/src/round.cpp) to switch
between the kernel's main thread and one worker with its own stack. The
[interrupt entry code](targets/libs/interrupts/src/entry.asm) saves and restores
their register state. The worker sets a flag, and the main thread prints
`THREAD OK` once it observes that flag.

This is an early, fixed two-thread demonstration, not yet a general-purpose
thread creation or process system.

## Text and diagnostic output

The kernel uses a small output layer shared by two writers:

- [Writer](targets/libs/output/include/output/writer.hpp) defines character output
  with `put()` and newline-terminated strings with `line()`.
- [Trace](targets/libs/diagnostics/src/trace.cpp) sends characters to port `0xE9`.
- [Console](targets/libs/display/src/console.cpp) draws text directly into the
  framebuffer supplied by the bootloader.
- [Pair](targets/libs/output/include/output/pair.hpp) sends each character to
  both writers, so the current startup messages appear on screen and in the
  debug trace.

The console uses a built-in 3-by-5 bitmap font scaled four times in 16-by-24-pixel
cells. It supports letters and digits, converts lowercase letters to uppercase,
and renders other characters as blank cells. Text is white on a dark background.
Newlines and line wrapping move the cursor; reaching the bottom wraps back to
the top rather than scrolling. This is basic text output, not a full terminal
or GUI.

The [ABI library](targets/libs/abi/src/trap.cpp) provides `__cxa_pure_virtual`,
which disables interrupts and halts if an invalid pure virtual call occurs.
It is not a full C++ runtime.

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

The [halfs driver](targets/libs/halfs/src/volume.cpp) is read-only. The
[host tool](tools/halfs/src/image.cpp) can create and modify volumes.
Separately, the kernel's basic [VFS](targets/libs/filesystem/src/vfs.cpp)
stores the `FILE OK` test in a RAM disk; it does not write to halfs and its
contents do not persist.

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
- GDB at `/usr/bin/gdb` and the Microsoft C/C++ extension for VS Code debugging
- CPack (included with CMake) for ZIP packaging

### Build

From the repository root:

```bash
bash build.sh build
```

This configures a Debug build and builds all default targets. The equivalent
commands are:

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
| `build/test-disk` | Disk/boot integration test executable |
| `build/esp.img` | Temporary FAT32 ESP image |
| `build/disk.img` | Bootable GPT disk image |

### Run

```bash
bash build.sh
```

With no argument, the helper builds and starts QEMU. To run an already-built
image without rebuilding, use `bash tools/run.sh`. It boots `disk.img` as a USB
storage device on an xHCI controller in QEMU with 256 MiB RAM.

- The kernel writes its startup text to both the QEMU window and port `0xE9`;
  the port output normally appears in the terminal.
- Set `TRACE=file:trace.log` to redirect the debug console to `build/trace.log`.
  This does not disable framebuffer output.
- The disk uses `snapshot=on`, so writes during a run are discarded.
- Extra arguments are passed to QEMU, for example:

  ```bash
  bash tools/run.sh -display none
  ```

To also exercise the kernel's ATA disk read, attach the same image as an IDE
disk while keeping the default USB boot device:

```bash
bash build.sh build
bash tools/run.sh -drive file=disk.img,format=raw,if=ide,index=0,snapshot=on
```

This should additionally print `OS DISK OK`. The ATA disk is a separate
attachment of the image, not the USB device used to boot.

### Automated tests

Run commands from the repository root.

```bash
bash build.sh test
```

This builds the project, boots headless QEMU, and waits up to about 45 seconds
for an exact `READY 5` line in `build/debug.log`. It reports failure if that
marker never appears and stops its QEMU process when finished.
The current startup reaches that marker after handling `int3`, observing a
timer tick, checking the heap page, observing the worker thread, and checking
the RAM-disk file. The default smoke test does not attach an IDE disk or verify
`OS DISK OK`, and it does not inject keyboard input; test `KEY` manually in
the QEMU window.

For the disk/boot integration tests:

```bash
bash build.sh build
build/test-disk
```

The tests work on temporary copies of the image and check:

- a byte-for-byte kernel extraction round trip and that the full kernel file
  is not embedded in `BOOTX64.EFI`;
- successful boot with the normal image;
- a missing kernel file;
- a kernel with a bad CRC;
- an invalid ELF entry point;
- an out-of-bounds filesystem extent;
- successful boot when another file precedes `kernel.elf` in the directory;
- rejection of a wrong partition type on the boot disk even when another
  attached disk contains a valid Hal partition.

Expected failures are matched against the bootloader's debug-console messages.
The disk tests are run separately; `bash build.sh test` runs only the smoke test.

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

For a manual GDB session, `bash build.sh debug` builds the image and starts
headless QEMU paused on the same port. Use this instead of, not alongside, the
VS Code launch configuration.

### Packaging and publishing

CMake defines two package channels: `stable` (the default) and `dev`.
For example, to create a stable ZIP:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCHANNEL=stable
cmake --build build
(cd build && cpack)
```

For the current project version, this produces `build/hal-v0.5.0.zip` containing
`hal-v0.5.0.img`. Use `-DCHANNEL=dev -DBUILD_NUMBER=7` to produce
`hal-dev-v0.5.0.build-7.zip` containing `hal-dev-v0.5.0.build-7.img`.
Omitting the build number preserves the unnumbered development package name.
Packages contain the bootable image, not the host tools or
kernel debugging symbols. The channel selects naming; it does not change the
build type.

The [Publish Hal workflow](.github/workflows/release.yml) is configured to run on
pushes to `dev` and `main`. It installs the build dependencies on Ubuntu 24.04,
runs the build and smoke test, packages the image, and publishes a GitHub release
using the package name as its tag. `dev` releases are marked as prereleases.
After each successful publish, the workflow retains the newest 15 development
releases and 5 stable releases, for at most 20 published Hal releases in total.
Cleanup checks both channels on every publish and includes development releases
with the older unnumbered tags. Drafts and releases with unrelated tag names are
left untouched.
Development package and tag names include GitHub's workflow run number, so
every `dev` push gets a unique name without bumping CMake's project version.
The number increases across the workflow's runs, including runs on `main`;
it does not reset when the project version changes. Reruns append an attempt
suffix, for example `hal-dev-v0.5.0.build-7.attempt-2`, to avoid reusing a tag.
Stable tags remain version-only, so bump the project version before publishing
another stable release.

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

## Real-hardware testing

Real USB boot has not been verified yet. Use the complete `disk.img` (or the
extracted release `.img`), not just `BOOTX64.EFI` or `esp.img`: the bootloader
needs both the EFI partition and the Hal partition on the same disk.

Writing a raw image to a USB drive destroys its existing contents. Back up the
drive and verify the target device before using an image-writing tool.

Current hardware requirements and limitations include:

- x86-64 UEFI boot; the EFI application is unsigned, so Secure Boot must be
  disabled for this image.
- Firmware-provided Block I/O with 512-byte blocks and an RGB/BGR GOP framebuffer.
- Available memory at the fixed kernel/stack allocation address.
- Legacy PIC/PIT support for the current interrupt and timer implementation.
- A legacy PS/2-compatible keyboard interface for `KEY`. The kernel has no USB
  keyboard driver; a USB keyboard working in firmware does not guarantee it
  continues to work after `ExitBootServices`.

The kernel's ATA reader probes the primary legacy ATA drive, not the USB boot
device. `OS DISK OK` is therefore not expected from USB boot alone; reaching
`READY 5` does not confirm that the kernel can read the USB drive.

Use the framebuffer to observe startup on hardware. Port `0xE9` is a QEMU debug
facility, not a physical serial console. Passing QEMU tests does not establish
real-hardware compatibility.

## Not implemented yet

Hal does not yet have:

- APIC support, dedicated exception stacks or general exception recovery;
- general-purpose virtual and physical memory management;
- a full terminal, Unicode text rendering or a GUI;
- serial output; only QEMU's debug console is used;
- keyboard character translation, USB keyboard drivers or general USB support;
- audio, speech output, voice input or touch input;
- general-purpose thread creation, processes or user mode;
- write support for halfs inside the OS;
- Secure Boot support; `BOOTX64.EFI` is unsigned.

## License

Hal is licensed under the [GNU General Public License v3.0 or later](LICENSE).
