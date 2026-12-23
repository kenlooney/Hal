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
#include <ramdisk/disk.hpp>
bool DiskManager::read(u32 n, Sector &s)
{
    if (n >= 8)
        return false;
    s = data[n];
    return true;
}
bool DiskManager::write(u32 n, const Sector &s)
{
    if (n >= 8)
        return false;
    data[n] = s;
    return true;
}
