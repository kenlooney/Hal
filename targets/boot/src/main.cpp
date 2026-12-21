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
struct Text {
    void* reset;
    unsigned long long (*print)(Text*, const char16_t*);
};
struct Table {
    char prefix[64];
    Text* output;
};
extern "C" unsigned long long efi_main(void*, Table* table) {
    auto* console = table->output;
    console->print(console, u"WELCOME! HAL IS ONLINE\r\n");
    for (;;) asm volatile("pause");
}
