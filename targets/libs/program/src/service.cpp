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
#include <program/service.hpp>
extern "C" void leave_user();
void Services::handle(Frame &f)
{
    if (f.vector != 128 || (f.cs & 3) != 3)
        return next.handle(f);
    auto saved = reinterpret_cast<u64 *>(&f);
    if (saved[-1] == 1)
    {
        out.put(char(saved[-6]));
        return;
    }
    f.rip = u64(leave_user);
    f.cs = 8;
    f.ss = 16;
    f.rsp = u64(&f) + sizeof(Frame);
}
