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
#include <halfs/volume.hpp>

class DiskPartition final : public halfs::Device
{
    BlockDevice &disk;
    u64 start = 0, length = 0;

public:
    explicit DiskPartition(BlockDevice &d) : disk(d) {}
    bool locate();
    u64 sectors() const override { return length; }
    bool read(u64 lba, void *dest) override;
};
