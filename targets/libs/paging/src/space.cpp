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
#include <paging/space.hpp>
#include <string.h>
bool AddressSpace::activate()
{
    u64 old;
    asm volatile("mov %%cr3,%0" : "=r"(old));
    u64 *table[4];
    for (unsigned i = 0; i < 4; ++i)
    {
        table[i] = reinterpret_cast<u64 *>(frames.take());
        if (!table[i])
            return false;
        memset(table[i], 0, 4096);
    }
    memcpy(table[0], reinterpret_cast<void *>(old & ~4095ULL), 4096);
    if (table[0][256] & 1)
        return false;
    for (int i = 0; i < 3; ++i)
        table[i][i == 0 ? 256 : 0] = u64(table[i + 1]) | 7;
    leaves = table[3];
    asm volatile("mov %0,%%cr3" ::"r"(table[0]) : "memory");
    return true;
}
bool AddressSpace::map(unsigned p, u64 frame, u64 flags)
{
    if (!leaves || p >= 512 || leaves[p] || !frame || frame % 4096)
        return false;
    leaves[p] = frame | flags | 1;
    asm volatile("invlpg (%0)" ::"r"(base + p * 4096) : "memory");
    return true;
}

bool AddressSpace::user(u64 code, u64 stack)
{
    u64 cr3;
    asm volatile("mov %%cr3,%0" : "=r"(cr3));
    auto root = reinterpret_cast<u64 *>(cr3 & ~4095ULL);
    auto pdpt = reinterpret_cast<u64 *>(frames.take());
    auto pd = reinterpret_cast<u64 *>(frames.take());
    auto pt = reinterpret_cast<u64 *>(frames.take());
    if (!pdpt || !pd || !pt)
        return false;
    memset(pdpt, 0, 4096);
    memset(pd, 0, 4096);
    memset(pt, 0, 4096);
    pt[0] = code | 5;
    pt[2] = stack | 7;
    pd[0] = u64(pt) | 7;
    pdpt[0] = u64(pd) | 7;
    root[1] = u64(pdpt) | 7;
    asm volatile("mov %0,%%cr3" ::"r"(cr3) : "memory");
    return true;
}
