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
#include <threads/scheduler.hpp>
Scheduler::Scheduler(Policy &p, PIT &c, void (*worker)()) : policy(p), clock(c)
{
    auto top = u64(stack + sizeof stack) - 8;
    auto frame = reinterpret_cast<Frame *>(top - sizeof(Frame));
    *frame = {32, 0, u64(worker), 8, 0x202, top, 16};
    tasks[1].stack = u64(frame) - 120;
}
extern "C"
{
    u64 resumeStack = 0;
}
void Scheduler::handle(Frame &f)
{
    clock.handle(f);
    tasks[current].stack = u64(&f) - 120;
    current = policy.next(tasks, 2, current);
    resumeStack = tasks[current].stack;
}
