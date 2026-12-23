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
#include <physical/frames.hpp>
class AddressSpace
{
    Frames &frames;
    u64 *leaves = nullptr;

public:
    static constexpr u64 base = 0xffff800000000000ULL;
    explicit AddressSpace(Frames &f) : frames(f) {}
    bool user(u64 code, u64 stack);
    bool activate();
    bool map(unsigned page, u64 frame, u64 flags);
};
