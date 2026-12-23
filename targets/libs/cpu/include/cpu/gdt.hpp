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
#pragma once
#include <cpu/pointer.hpp>
class GDT
{
    u64 slots[7]{
        0, // Null descriptor
        0x00af9a000000ffff, // Code segment
        0x00cf92000000ffff, // Data segment
        0x00cff2000000ffff, // Stack segment
        0x00affa000000ffff, // TLS segment
        0, // TSS low
        0  // TSS high
    };

public:
    u64 *entries() { return slots; }
    void load();
};
