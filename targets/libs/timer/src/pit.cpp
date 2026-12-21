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
#include <timer/pit.hpp>
void PIT::start() {
    constexpr u16 divisor=11932;
    control.write(0x36);
    channel.write(u8(divisor));
    channel.write(u8(divisor>>8));
}
void PIT::handle(Frame&) {
    __atomic_fetch_add(&count,1,__ATOMIC_RELAXED);
}
