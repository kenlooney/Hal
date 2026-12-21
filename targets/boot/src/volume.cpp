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
#include <runtime/gpt.hpp>
#include "volume.hpp"
#include "block.hpp"

namespace
{
    struct LoadedImage
    {
        u32 revision;
        void *parent, *system, *device;
    };
    struct PartitionInfo
    {
        u32 revision, type;
        u8 system, reserved[7];
        Guid partitionTypeGuid;
    };

    bool same(const void *a, const void *b, unsigned size)
    {
        auto left = static_cast<const u8 *>(a);
        auto right = static_cast<const u8 *>(b);
        for (unsigned i = 0; i < size; ++i)
            if (left[i] != right[i])
                return false;
        return true;
    }

    // Match every hardware and messaging node before the final GPT partition.
    class Path
    {
        const u8 *bytes;
        unsigned prefix = 0;

    public:
        explicit Path(void *path) : bytes(static_cast<const u8 *>(path)) {}
        bool partition(u8 number)
        {
            if (!bytes)
                return false;
            while (prefix < 4096)
            {
                auto p = bytes + prefix;
                unsigned size = p[2] + 256u * p[3];
                if (size < 4 || size > 4096 - prefix || p[0] == 0x7f)
                    return false;
                if (p[0] == 4 && p[1] == 1)
                {
                    return prefix && size == 42 && p[40] == 2 && p[41] == 2 &&
                           p[4] == number && !p[5] && !p[6] && !p[7] &&
                           p[42] == 0x7f && p[43] == 0xff && p[44] == 4 && !p[45];
                }
                prefix += size;
            }
            return false;
        }
        bool sibling(const Path &other) const
        {
            return prefix == other.prefix && same(bytes, other.bytes, prefix);
        }
    };
}

void *BootVolume::protocol(void *handle, const Guid &protocolGuid)
{
    void *ptr = nullptr;
    return api.protocol(handle, &protocolGuid, &ptr) ? nullptr : ptr;
}
BlockIO *BootVolume::find(void *image)
{
    auto loaded = static_cast<LoadedImage *>(protocol(image, uefi::loadedImageProtocolGuid));
    if (!loaded)
        return nullptr;
    Path esp(protocol(loaded->device, uefi::devicePathProtocolGuid));
    if (!esp.partition(1))
        return nullptr;
    void **handles = nullptr;
    u64 count = 0;
    if (api.handles(2, &uefi::blockIoProtocolGuid, nullptr, &count, &handles))
        return nullptr;
    BlockIO *found = nullptr;
    for (u64 i = 0; i < count; ++i)
    {
        Path candidate(protocol(handles[i], uefi::devicePathProtocolGuid));
        if (!candidate.partition(2) || !esp.sibling(candidate))
            continue;
        auto info = static_cast<PartitionInfo *>(protocol(handles[i], uefi::partitionInfoProtocolGuid));
        constexpr u32 gptPartitionScheme = 2;
        if (!info || info->type != gptPartitionScheme)
            continue;
        if (info->partitionTypeGuid != gpt::halPartitionTypeGuid)
            continue;
        auto io = static_cast<BlockIO *>(protocol(handles[i], uefi::blockIoProtocolGuid));
        if (!io || !io->media->present || !io->media->partition)
            continue;
        if (found)
        {
            found = nullptr;
            break;
        }
        found = io;
    }
    api.release(handles);
    return found;
}
