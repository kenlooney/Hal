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

class Frames
{
protected:
    ~Frames() = default;

public:
    virtual u64 take() = 0;
    virtual void release(u64) = 0;
};
class MemoryManager final : public Frames
{
    u64 freeBits[1024]{};
    u64 owned[1024]{};

public:
    explicit MemoryManager(const Boot &);
    u64 take() override;
    void release(u64) override;
};
