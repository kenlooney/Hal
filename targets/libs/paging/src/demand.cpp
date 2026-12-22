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
#include <paging/demand.hpp>
#include <string.h>
void Demand::handle(Frame& f) {
    if (f.vector==14 && !(f.error&5)) {
        u64 addr;
        asm volatile("mov %%cr2,%0":"=r"(addr));
        if (addr/4096==AddressSpace::base/4096) {
            u64 frame=pool.take();
            if (frame) {
                memset(reinterpret_cast<void*>(frame),0,4096);
                if (space.map(0,frame,2)) return;
                pool.release(frame);
            }
        }
    }
    fallback.handle(f);
}
