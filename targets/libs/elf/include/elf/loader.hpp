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

namespace elf {
class Loader {
public:
    static constexpr u64 base=0x2000000;
    static constexpr u64 limit=0x2700000;
    // The caller already owns [base,limit) and the source is outside it.
    bool load(const u8* file,u64 length,u64& entry) const;
};
}
