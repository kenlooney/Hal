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
#include <common/ports.hpp>
u8 Port8::read() const {
    u8 value;
    asm volatile("inb %1, %0" : "=a"(value) : "Nd"(address) : "memory");
    return value;
}
void Port8::write(u8 value) const {
    asm volatile("outb %0, %1" :: "a"(value), "Nd"(address) : "memory");
}
u16 Port16::read() const {
    u16 value;
    asm volatile("inw %1, %0" : "=a"(value) : "Nd"(address) : "memory");
    return value;
}
void Port16::write(u16 value) const {
    asm volatile("outw %0, %1" :: "a"(value), "Nd"(address) : "memory");
}
u32 Port32::read() const {
    u32 value;
    asm volatile("inl %1, %0" : "=a"(value) : "Nd"(address) : "memory");
    return value;
}
void Port32::write(u32 value) const {
    asm volatile("outl %0, %1" :: "a"(value), "Nd"(address) : "memory");
}
