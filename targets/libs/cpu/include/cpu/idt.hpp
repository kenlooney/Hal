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
struct [[gnu::packed]] Gate
{
    u16 lo, selector;
    u8 stack, flags;
    u16 mid;
    u32 hi, reserved;
};
static_assert(sizeof(Gate) == 16);
class IDT
{
    Gate gates[256]{};

public:
    void install(u8 vector, u64 address);
    void load();
};
