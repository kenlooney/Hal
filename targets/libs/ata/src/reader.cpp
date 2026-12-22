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
#include <ata/reader.hpp>
bool ATA::read(u32 n, Sector &s)
{
    if (n >= 1u << 28)
        return false;
    drive.write(0xe0 | (n >> 24));
    count.write(1);
    lo.write(n);
    mid.write(n >> 8);
    hi.write(n >> 16);
    cmd.write(0x20);
    for (int i = 0; i < 100000; ++i)
    {
        u8 status = cmd.read();
        if (status & 128)
            continue;
        if (status & 0x21)
            return false;
        if (!(status & 8))
            continue;
        for (auto &word : s.words)
            word = data.read();
        return true;
    }
    return false;
}
