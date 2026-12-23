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
#include <ipc/pipe.hpp>
void Pipe::put(char c)
{
    if (!mutex.lock())
        return;
    unsigned next = (head + 1) % 64;
    if (next != tail)
    {
        bytes[head] = c;
        head = next;
    }
    mutex.unlock();
}
bool Pipe::get(char &c)
{
    if (!mutex.lock())
        return false;
    bool ok = head != tail;
    if (ok)
    {
        c = bytes[tail];
        tail = (tail + 1) % 64;
    }
    mutex.unlock();
    return ok;
}
