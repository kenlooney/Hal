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
#include "firmware.hpp"

struct Media
{
    u32 id;
    u8 removable, present, partition, readonly, cache;
    u32 size, alignment;
    u64 last;
};
struct BlockIO
{
    u64 revision;
    Media *media;
    void *reset;
    Status (*read)(BlockIO *, u32, u64, u64, void *);
};

#include <halfs/volume.hpp>
class Partition final : public halfs::Device
{
    BlockIO &io;

public:
    explicit Partition(BlockIO &device) : io(device) {}
    u64 sectors() const override { return io.media->last + 1; }
    bool read(u64 lba, void *dest) override;
};
