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
#include <runtime/boot.hpp>

// UEFI GUID layout on x86-64. The last eight bytes retain their written order.
struct Guid {
    u32 data1;
    u16 data2;
    u16 data3;
    u8 data4[8];

    constexpr bool operator==(const Guid&) const = default;
};
static_assert(sizeof(Guid) == 16);
