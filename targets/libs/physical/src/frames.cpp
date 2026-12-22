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
#include <physical/frames.hpp>
struct Region
{
    u32 type, pad;
    u64 base, virt, count;
};
MemoryManager::MemoryManager(const Boot &b)
{
    if (b.step < sizeof(Region))
        return;
    for (u64 i = 0; i + b.step <= b.bytes; i += b.step)
    {
        auto &r = *reinterpret_cast<Region *>(u64(b.map) + i);
        if (r.type != 7)
            continue;
        for (u64 j = 0; j < r.count; ++j)
        {
            u64 p = r.base / 4096 + j;
            if (p >= 256 && p < 65536)
                freeBits[p / 64] |= 1ULL << (p % 64);
        }
    }
}
u64 MemoryManager::take()
{
    for (unsigned i = 0; i < 1024; ++i)
        if (freeBits[i])
        {
            unsigned bit = __builtin_ctzll(freeBits[i]);
            freeBits[i] &= ~(1ULL << bit);
            owned[i] |= 1ULL << bit;
            return (64 * i + bit) * 4096ULL;
        }
    return 0;
}
void MemoryManager::release(u64 a)
{
    u64 p = a / 4096, mask = 1ULL << (p % 64);
    if (a % 4096 || p >= 65536 || !(owned[p / 64] & mask))
        return;
    owned[p / 64] &= ~mask;
    freeBits[p / 64] |= mask;
}
