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
#include <privilege/tss.hpp>
#include <string.h>
void TSS::attach(u64 *slots)
{
    u64 top = u64(stack + sizeof stack), a = u64(bytes);
    memcpy(bytes + 4, &top, 8);
    bytes[102] = 104;
    slots[5] = 103 | ((a & 0xffffff) << 16) | (0x89ULL << 40) | ((a & 0xff000000) << 32);
    slots[6] = a >> 32;
    asm volatile("ltr %0" ::"r"(u16(40)) : "memory");
}
