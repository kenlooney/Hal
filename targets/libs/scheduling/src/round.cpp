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

#include <scheduling/round.hpp>
unsigned RoundRobin::next(Thread *tasks, unsigned count, unsigned current)
{
    if (tasks[current].ready && ++spent < tasks[current].weight)
        return current;
    spent = 0;
    for (unsigned i = 1; i <= count; ++i)
    {
        unsigned j = (current + i) % count;
        if (tasks[j].ready)
            return j;
    }
    return current;
}
