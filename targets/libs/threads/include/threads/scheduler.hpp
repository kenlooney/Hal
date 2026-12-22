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
#pragma once
#include <scheduling/round.hpp>
#include <timer/pit.hpp>
class Scheduler final : public Handler
{
    Policy &policy;
    PIT &clock;
    Thread tasks[2]{};
    unsigned current = 0;
    alignas(16) u8 stack[16384]{};

public:
    Scheduler(Policy &, PIT &, void (*)());
    void handle(Frame &) override;
};
