/*
 * Copyright (C) 2026 Kenneth Looney
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include <output/pair.hpp>
#include <diagnostics/trace.hpp>
#include <display/console.hpp>
#include <cpu/gdt.hpp>
#include <interrupts/exception.hpp>
#include <timer/pit.hpp>
#include <keyboard/keyboard.hpp>
#include <routing/manager.hpp>
#include <heap/pool.hpp>
#include <paging/demand.hpp>
#include <threads/scheduler.hpp>
#include <worker.hpp>
#include <filesystem/vfs.hpp>
#include <ata/reader.hpp>
#include <storage/partition.hpp>
#include <halfs/volume.hpp>
#include <ramdisk/disk.hpp>
#include <privilege/tss.hpp>
#include <program/loader.hpp>
#include <program/service.hpp>

extern "C" void kernel(Boot* boot) {
    Trace trace;
    Console console(*boot);
    Pair out(console,trace);
    out.line("HAL X64");
    GDT gdt;
    gdt.load();
    ExceptionHandler faults(out);
    PIT clock;
    Keyboard keys;
    MemoryManager frames(*boot);
    AddressSpace space(frames);
    if (!space.activate()) return;
    Demand demand(faults,frames,space);
    RoundRobin policy;
    Scheduler scheduler(policy,clock,worker);
    TSS tss;
    tss.attach(gdt.entries());
    Services service(demand,out);
    InterruptManager interrupts(service,scheduler,keys);
    clock.start();
    interrupts.start();
    asm volatile("int3");
    while (!clock.ticks()) asm volatile("hlt");
    out.line("TIMER OK");
    Heap heap(AddressSpace::base);
    auto p=static_cast<volatile u64*>(heap.kmalloc(8));
    if (!p) return;
    *p=42;
    if (*p!=42 || !heap.free(const_cast<u64*>(p))) return;
    out.line("PAGE OK");
    while (!observed()) asm volatile("hlt");
    out.line("THREAD OK");
    ATA ata;
    DiskPartition disk(ata);
    if (disk.locate()) {
        halfs::Volume system(disk);
        if (!system.mount()) return;
        auto welcome=system.find("welcome.txt");
        char message[64]{};
        if (!welcome || !system.read(*welcome,message,sizeof message-1)) return;
        out.line(message);
    }
    DiskManager ram;
    VFS fs;
    fs.mount(ram);
    auto note=fs.open(1);
    char text[32];
    if (!fs.write(note,"FILE OK") || !fs.read(note,text,sizeof text)) return;
    fs.close(note);
    out.line(text);
    ProgramLoader loader;
    if (!loader.load(frames,space,app,u64(appEnd)-u64(app))) return;
    enter();
    out.line("SER OK");
    out.line("READY 6");
    for (;;) { asm volatile("hlt"); if (keys.pop()) out.line("KEY"); }
}




