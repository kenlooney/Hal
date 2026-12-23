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
#include <storage/partition.hpp>
#include <runtime/gpt.hpp>
#include <string.h>

bool DiskPartition::locate()
{
    length = 0;
    Sector sector{};
    if (!disk.read(1, sector))
        return false;
    gpt::Header header{};
    memcpy(&header, &sector, sizeof header);
    constexpr char signature[] = "EFI PART";
    for (unsigned i = 0; i < sizeof header.signature; ++i)
        if (header.signature[i] != signature[i])
            return false;
    if (header.partitionTableLba != 2 || header.partitionCount != 128 ||
        header.entrySize != sizeof(gpt::PartitionEntry))
        return false;

    if (!disk.read(header.partitionTableLba, sector))
        return false;
    gpt::PartitionEntry entries[2]{};
    memcpy(entries, &sector, sizeof entries);
    const auto &espPartition = entries[0];
    const auto &osPartition = entries[1];
    if (osPartition.partitionTypeGuid != gpt::halPartitionTypeGuid)
        return false;
    constexpr u64 lba28Limit = 1ULL << 28;
    if (osPartition.firstLba <= espPartition.lastLba ||
        osPartition.lastLba < osPartition.firstLba ||
        osPartition.lastLba >= lba28Limit)
        return false;
    start = osPartition.firstLba;
    length = osPartition.lastLba - start + 1;
    return true;
}

bool DiskPartition::read(u64 relativeLba, void *destination)
{
    Sector sector{};
    if (relativeLba >= length || !disk.read(start + relativeLba, sector))
        return false;
    memcpy(destination, &sector, sizeof sector);
    return true;
}
