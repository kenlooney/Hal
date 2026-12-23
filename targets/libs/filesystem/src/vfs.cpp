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
#include <filesystem/vfs.hpp>
#include <string.h>

File VFS::open(u32 id) { return {disk && id < 8 ? id : 0}; }
bool VFS::write(File f, const char *text)
{
    if (!disk || !f.id || f.id >= 8)
        return false;
    Sector s{};
    unsigned n = 0;
    while (text[n])
        if (++n > 510)
            return false;
    s.words[0] = n;
    memcpy(s.words + 1, text, n);
    return disk->write(f.id, s);
}
bool VFS::read(File f, char *dest, unsigned capacity)
{
    Sector s{};
    if (!disk || !f.id || f.id >= 8 || !disk->read(f.id, s))
        return false;
    unsigned n = s.words[0];
    if (n > 510 || n >= capacity)
        return false;
    memcpy(dest, s.words + 1, n);
    dest[n] = 0;
    return true;
}
