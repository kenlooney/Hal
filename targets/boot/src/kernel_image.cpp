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
#include "kernel_image.hpp"
#include <elf/loader.hpp>

const char *KernelImage::load(u64 &entry)
{
    halfs::Volume volume(disk);
    if (!volume.mount())
        return "INVALID OS FILESYSTEM";
    auto kernel = volume.find("kernel.elf");
    if (!kernel)
        return "KERNEL FILE MISSING";
    if (kernel->bytes > 16 * 1024 * 1024)
        return "INVALID KERNEL SIZE";

    void *buffer = nullptr;
    if (api.pool(2, kernel->bytes, &buffer))
        return "NO FILE BUFFER";
    const char *error = nullptr;
    u32 crc = 0;
    if (!volume.read(*kernel, buffer, kernel->bytes))
        error = "KERNEL READ FAILED";
    else if (api.crc(buffer, kernel->bytes, &crc) || crc != kernel->checksum)
        error = "KERNEL CRC FAILED";
    else if (!elf::Loader{}.load(static_cast<const u8 *>(buffer), kernel->bytes, entry))
        error = "INVALID KERNEL ELF";
    api.release(buffer);
    return error;
}
