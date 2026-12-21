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
#include "kernel_image.hpp"

static Status fail(Table *table, const char *reason)
{
    char16_t message[80]{};
    unsigned i = 0;
    while (reason[i] && i < 77)
    {
        message[i] = reason[i];
        asm volatile("outb %0, $0xe9" ::"a"(reason[i]));
        ++i;
    }
    asm volatile("outb %0, $0xe9" ::"a"('\n'));
    message[i++] = '\r';
    message[i] = '\n';
    if (table->console)
        table->console->print(table->console, message);
    return 0x8000000000000001ULL;
}

extern "C" Status efi_main(void *image, Table *table)
{
    static Boot boot;
    BootVolume volume(*table->services);
    auto disk = volume.find(image);
    if (!disk)
        return fail(table, "NO OS PARTITION ON BOOT DISK");
    Firmware firmware(table);
    if (!firmware.prepare(boot))
        return fail(table, "GRAPHICS OR RAM UNAVAILABLE");
    Partition partition(*disk);
    KernelImage kernel(*table->services, partition);
    u64 entry = 0;
    if (auto error = kernel.load(entry))
        return fail(table, error);
    if (!firmware.exit(image, boot))
        return 0x8000000000000002ULL;
    reinterpret_cast<void (*)(Boot *)>(entry)(&boot);
    for (;;)
        asm volatile("hlt");
}
