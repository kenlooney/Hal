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
    InterruptManager interrupts(faults,clock,keys);
    clock.start();
    interrupts.start();
    asm volatile("int3");
    while (!clock.ticks()) asm volatile("hlt");
    out.line("TIMER OK");
    out.line("READY 2");
    for (;;) { asm volatile("hlt"); if (keys.pop()) out.line("KEY"); }
}

