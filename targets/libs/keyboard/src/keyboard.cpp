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
#include <keyboard/keyboard.hpp>

void Keyboard::handle(Frame &)
{
    if (!(status.read() & 1))
        return;
    u8 key = data.read(), next = (head + 1) % 32;
    if (key >= 128 || next == tail)
        return;
    queue[head] = key;
    head = next;
}
u8 Keyboard::pop()
{
    asm volatile("cli" ::: "memory");
    u8 result = 0;
    if (tail != head)
    {
        result = queue[tail];
        tail = (tail + 1) % 32;
    }
    asm volatile("sti" ::: "memory");
    return result;
}
