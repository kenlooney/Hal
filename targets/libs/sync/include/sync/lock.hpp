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
class Semaphore {
    unsigned count;
public:
    explicit Semaphore(unsigned n):count(n){}
    bool take();
    void give();
};
class Mutex {
    Semaphore gate{1};
public:
    bool lock() { return gate.take(); }
    void unlock() { gate.give(); }
};
