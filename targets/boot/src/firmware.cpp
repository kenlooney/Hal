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
#include "firmware.hpp"
bool Firmware::prepare(Boot& boot) {
    void* raw = nullptr;
    if (api.locate(&uefi::graphicsOutputProtocolGuid,nullptr,&raw)) return false;
    auto& mode = *static_cast<Graphics*>(raw)->mode;
    auto& info = *mode.info;
    if (info.format > 1 || !mode.address) return false;
    boot.pixels = reinterpret_cast<u32*>(mode.address);
    boot.width = info.width;
    boot.height = info.height;
    boot.stride = info.stride;
    u64 base = 0x2000000;
    return api.allocate(2,2,2048,&base)==0;
}
bool Firmware::exit(void* image, Boot& boot) {
    alignas(8) static u8 descriptors[131072];
    boot.map = descriptors;
    for (int attempt=0; attempt<2; ++attempt) {
        boot.bytes = sizeof descriptors;
        u64 key;
        u32 version;
        if (api.map(&boot.bytes,boot.map,&key,&boot.step,&version)) return false;
        if (!api.leave(image,key)) return true;
    }
    return false;
}
