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
#include <pic/pic.hpp>
void PIC::enable()
{
    master.write(0x11);
    slave.write(0x11);
    mask.write(32);
    high.write(40);
    mask.write(4);
    high.write(2);
    mask.write(1);
    high.write(1);
    mask.write(0xfc);
    high.write(0xff);
}
void PIC::acknowledge(u8 irq)
{
    if (irq >= 8)
        slave.write(0x20);
    master.write(0x20);
}
