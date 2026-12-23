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
#include <cpu/idt.hpp>
void IDT::install(u8 v, u64 a)
{
    gates[v] = {u16(a), 8, 0, u8(v == 128 ? 0xee : 0x8e), u16(a >> 16), u32(a >> 32), 0};
}
void IDT::load()
{
    TablePointer p{sizeof gates - 1, u64(gates)};
    asm volatile("lidt %0" ::"m"(p) : "memory");
}
