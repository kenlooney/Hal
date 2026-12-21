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
#include <runtime/guid.hpp>

namespace gpt
{

    // Matches the type assigned by sgdisk -t 2:5407c040-3ade-4588-903b-24374ae5f16d
    inline constexpr Guid halPartitionTypeGuid{
        0x5407c040, 0x3ade, 0x4588, {0x90, 0x3b, 0x24, 0x37, 0x4a, 0xe5, 0xf1, 0x6d}};

    // The GPT header starts at LBA 1. Read the entire 512-byte sector.
    struct Header
    {
        char signature[8];
        u32 revision;
        u32 headerSize;
        u32 headerCrc;
        u32 reserved;
        u64 currentLba;
        u64 backupLba;
        u64 firstUsableLba;
        u64 lastUsableLba;
        Guid diskGuid;
        u64 partitionTableLba;
        u32 partitionCount;
        u32 entrySize;
        u32 partitionTableCrc;
        u8 padding[420];
    };
    static_assert(sizeof(Header) == 512);

    struct PartitionEntry
    {
        Guid partitionTypeGuid;
        Guid uniquePartitionGuid;
        u64 firstLba;
        u64 lastLba;
        u64 attributes;
        char16_t name[36];
    };
    static_assert(sizeof(PartitionEntry) == 128);
}
