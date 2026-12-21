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
#include <elf/loader.hpp>
#include <string.h>

namespace elf
{
    struct Header
    {
        u8 ident[16];
        u16 type, machine;
        u32 version;
        u64 entry, programs, sections;
        u32 flags;
        u16 headerSize, stride, count, sectionStride, sectionCount, names;
    };
    struct Segment
    {
        u32 type, flags;
        u64 offset, virt, phys, fileSize, memorySize, alignment;
    };
    static_assert(sizeof(Header) == 64 && sizeof(Segment) == 56);

    bool Loader::load(const u8 *file, u64 length, u64 &entry) const
    {
        Header h;
        if (length < sizeof h)
            return false;
        memcpy(&h, file, sizeof h);
        constexpr u8 signature[]{0x7f, 'E', 'L', 'F', 2, 1, 1};
        for (unsigned i = 0; i < sizeof signature; ++i)
            if (h.ident[i] != signature[i])
                return false;
        if (h.type != 2 || h.machine != 62 || h.version != 1 || h.headerSize != sizeof h ||
            h.stride != sizeof(Segment) || !h.count || h.count > 32 ||
            h.programs < sizeof h || h.programs > length ||
            h.count > (length - h.programs) / sizeof(Segment))
            return false;

        Segment segments[32];
        memcpy(segments, file + h.programs, h.count * sizeof(Segment));
        bool executable = false;
        for (unsigned i = 0; i < h.count; ++i)
        {
            auto &s = segments[i];
            if (s.type == 2 || s.type == 3)
                return false; // No dynamic linker.
            if (s.type != 1)
                continue;
            if (s.fileSize > s.memorySize || s.offset > length || s.fileSize > length - s.offset)
                return false;
            if (s.phys != s.virt || s.phys < base || s.phys >= limit ||
                s.memorySize > limit - s.phys)
                return false;
            auto a = s.alignment;
            if (a > 1 && ((a & (a - 1)) || s.virt % a != s.offset % a))
                return false;
            for (unsigned j = 0; j < i; ++j)
            {
                auto &prior = segments[j];
                if (prior.type == 1 && s.phys < prior.phys + prior.memorySize &&
                    prior.phys < s.phys + s.memorySize)
                    return false;
            }
            if ((s.flags & 1) && h.entry >= s.virt && h.entry - s.virt < s.fileSize)
                executable = true;
        }
        if (!executable)
            return false;
        for (unsigned i = 0; i < h.count; ++i)
        {
            auto &s = segments[i];
            if (s.type != 1)
                continue;
            auto dest = reinterpret_cast<u8 *>(s.phys);
            memcpy(dest, file + s.offset, s.fileSize);
            memset(dest + s.fileSize, 0, s.memorySize - s.fileSize);
        }
        entry = h.entry;
        return true;
    }
}
