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

#include <halfs/volume.hpp>
#include <string.h>

namespace halfs
{
    struct Superblock
    {
        char magic[8];
        u32 version, blockSize;
        u64 sectors;
        u32 count;
        u8 reserved[484];
    };
    static_assert(sizeof(Superblock) == 512);

    static bool equal(const char *a, const char *b)
    {
        for (unsigned i = 0; i < 32; ++i)
        {
            if (a[i] != b[i])
                return false;
            if (!a[i])
                return true;
        }
        return false;
    }

    bool Volume::mount()
    {
        count = 0;
        Superblock s;
        if (!device.read(0, &s))
            return false;
        for (unsigned i = 0; i < 8; ++i)
            if (s.magic[i] != "LANTFS01"[i])
                return false;
        if (s.version != 1 || s.blockSize != 512 || s.sectors != device.sectors() ||
            s.sectors < 3 || s.count > 8 || !device.read(1, directory))
            return false;

        u64 next = 2;
        for (unsigned i = 0; i < s.count; ++i)
        {
            auto &e = directory[i];
            if (!e.name[0] || e.name[31] || !e.bytes || e.start < next ||
                e.start >= s.sectors)
                return false;
            u64 blocks = 1 + (e.bytes - 1) / 512;
            if (blocks > s.sectors - e.start)
                return false;
            for (unsigned j = 0; j < i; ++j)
                if (equal(e.name, directory[j].name))
                    return false;
            next = e.start + blocks;
        }
        count = s.count;
        return true;
    }

    const Entry *Volume::find(const char *name) const
    {
        for (unsigned i = 0; i < count; ++i)
            if (equal(directory[i].name, name))
                return &directory[i];
        return nullptr;
    }

    bool Volume::read(const Entry &e, void *dest, u64 capacity)
    {
        if (e.bytes > capacity)
            return false;
        auto p = static_cast<u8 *>(dest);
        u8 last[512];
        u64 lba = e.start, remaining = e.bytes;
        while (remaining >= 512)
        {
            if (!device.read(lba++, p))
                return false;
            p += 512;
            remaining -= 512;
        }
        if (remaining)
        {
            if (!device.read(lba, last))
                return false;
            memcpy(p, last, remaining);
        }
        return true;
    }
}
