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
#include <runtime/boot.hpp>
struct Thread
{
    u64 stack = 0;
    unsigned weight = 1;
    bool ready = true;
};
class Policy
{
protected:
    ~Policy() = default;

public:
    virtual unsigned next(Thread *, unsigned count, unsigned running) = 0;
};
class RoundRobin final : public Policy
{
    unsigned spent = 0;

public:
    unsigned next(Thread *, unsigned, unsigned) override;
};
