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
#include <interrupts/handler.hpp>
#include <output/writer.hpp>
extern "C" u8 app[], appEnd[];
extern "C" void enter();
class Services final : public Handler
{
    Handler &next;
    Writer &out;

public:
    Services(Handler &h, Writer &w) : next(h), out(w) {}
    void handle(Frame &) override;
};
