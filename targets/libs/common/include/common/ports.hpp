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
class Port {
protected:
    const u16 address;
    explicit constexpr Port(u16 number) : address(number) {}
};
class Port8 final : public Port {
public:
    explicit constexpr Port8(u16 number) : Port(number) {}
    u8 read() const;
    void write(u8 value) const;
};
class Port16 final : public Port {
public:
    explicit constexpr Port16(u16 number) : Port(number) {}
    u16 read() const;
    void write(u16 value) const;
};
class Port32 final : public Port {
public:
    explicit constexpr Port32(u16 number) : Port(number) {}
    u32 read() const;
    void write(u32 value) const;
};
