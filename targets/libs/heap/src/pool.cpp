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
#include <heap/pool.hpp>
void* Heap::kmalloc(unsigned bytes) {
    if (!bytes || bytes>64 || !freeBits) return nullptr;
    unsigned i=__builtin_ctzll(freeBits);
    freeBits&=~(1ULL<<i);
    return reinterpret_cast<void*>(base+64*i);
}
bool Heap::free(void* p) {
    u64 offset=u64(p)-base;
    if (offset>=4096 || offset%64) return false;
    u64 mask=1ULL<<(offset/64);
    if (freeBits&mask) return false;
    freeBits|=mask;
    return true;
}
