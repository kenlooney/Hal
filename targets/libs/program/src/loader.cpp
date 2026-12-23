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
#include <program/loader.hpp>
#include <string.h>
static u64 field(const u8 *p, int size)
{
    u64 x = 0;
    memcpy(&x, p, size);
    return x;
}
bool ProgramLoader::load(Frames &pool, AddressSpace &space, const u8 *b, u64 n)
{
    if (n < 64 || field(b, 4) != 0x464c457f || b[4] != 2 || b[5] != 1 ||
        field(b + 18, 2) != 62 || field(b + 24, 8) != 0x8000000000 || field(b + 54, 2) != 56)
        return false;
    u64 at = field(b + 32, 8);
    for (unsigned i = 0; i < field(b + 56, 2); ++i, at += 56)
    {
        if (at > n - 56)
            return false;
        auto h = b + at;
        if (field(h, 4) != 1 || field(h + 4, 4) != 5)
            continue;
        u64 offset = field(h + 8, 8), size = field(h + 32, 8);
        if (field(h + 16, 8) != 0x8000000000 || !size || size > 4096 ||
            offset > n || size > n - offset || field(h + 40, 8) != size)
            return false;
        u64 code = pool.take(), stack = pool.take();
        if (!code || !stack)
            return false;
        memset((void *)code, 0, 4096);
        memset((void *)stack, 0, 4096);
        memcpy((void *)code, b + offset, size);
        return space.user(code, stack);
    }
    return false;
}
