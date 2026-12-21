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

namespace halfs
{
    class Device
    {
    protected:
        ~Device() = default;

    public:
        virtual u64 sectors() const = 0;
        virtual bool read(u64 lba, void *sector) = 0;
    };

    struct Entry
    {
        char name[32];
        u64 start, bytes;
        u32 checksum;
        u8 reserved[12];
    };
    static_assert(sizeof(Entry) == 64);

    class Volume
    {
        Device &device;
        Entry directory[8]{};
        u32 count = 0;

    public:
        explicit Volume(Device &d) : device(d) {}
        bool mount();
        const Entry *find(const char *name) const;
        bool read(const Entry &, void *dest, u64 capacity);
    };
}
