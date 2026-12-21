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
#include <routing/manager.hpp>
extern "C" u64 stubs[];
static InterruptManager *active;
extern "C" void dispatch(Frame *f) { active->route(*f); }
void InterruptManager::start()
{
    active = this;
    for (unsigned i = 0; i < 256; ++i)
        idt.install(i, stubs[i]);
    idt.load();
    pic.enable();
    asm volatile("sti" ::: "memory");
}
void InterruptManager::route(Frame &f)
{
    if (f.vector == 32)
        timer.handle(f);
    else if (f.vector == 33)
        keys.handle(f);
    else
        return exception.handle(f);
    pic.acknowledge(f.vector - 32);
}
