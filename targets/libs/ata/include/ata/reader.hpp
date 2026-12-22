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
#include <block/device.hpp>
#include <common/ports.hpp>

class ATA final : public BlockDevice {
    Port16 data{0x1f0};
    Port8 count{0x1f2},lo{0x1f3},mid{0x1f4},hi{0x1f5},drive{0x1f6},cmd{0x1f7};
public:
    bool read(u32,Sector&) override;
    bool write(u32,const Sector&) override { return false; }
};
