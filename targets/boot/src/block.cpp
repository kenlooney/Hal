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
#include "block.hpp"
#include <string.h>

bool Partition::read(u64 lba,void* dest) {
    const auto& m=*io.media;
    if (!m.present || !m.partition || m.size!=512 || m.alignment>4096 ||
        lba>m.last) return false;
    alignas(4096) static u8 buffer[512];
    if (io.read(&io,m.id,lba,sizeof buffer,buffer)) return false;
    memcpy(dest,buffer,sizeof buffer);
    return true;
}

// The COFF C++ ABI references this trap in abstract base vtables.
extern "C" int _purecall() {
    for (;;) asm volatile("cli; hlt");
}
