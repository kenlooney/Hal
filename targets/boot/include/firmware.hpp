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
using Status = u64;
#include <runtime/protocols.hpp>
struct ModeInfo
{
    u32 version, width, height, format, masks[4], stride;
};
struct Mode
{
    u32 count, index;
    ModeInfo *info;
    u64 size, address, bytes;
};
struct Graphics
{
    void *functions[3];
    Mode *mode;
};
struct Services
{
    char header[24];
    void *tpl[2];
    Status (*allocate)(u32, u32, u64, u64 *);
    void *freePages;
    Status (*map)(u64 *, void *, u64 *, u64 *, u32 *);
    Status (*pool)(u32, u64, void **);
    Status (*release)(void *);
    void *events[9];
    Status (*protocol)(void *, const Guid *, void **);
    void *middle[9];
    Status (*leave)(void *, u64);
    void *more[9];
    Status (*handles)(u32, const Guid *, void *, u64 *, void ***);
    Status (*locate)(const Guid *, void *, void **);
    void *multiple[2];
    Status (*crc)(void *, u64, u32 *);
};
struct Text
{
    void *reset;
    Status (*print)(Text *, const char16_t *);
};
struct Table
{
    char prefix[64];
    Text *console;
    char rest[24];
    Services *services;
};
class Firmware
{
    Services &api;

public:
    explicit Firmware(Table *table) : api(*table->services) {}
    bool prepare(Boot &boot);
    bool exit(void *image, Boot &boot);
};
