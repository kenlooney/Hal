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
#include <display/console.hpp>
void Console::put(char c) {
    if (c=='\n' || x+16>b.width) { x=0; y+=24; }
    if (y+24>b.height) y=0;
    if (c=='\n') return;
    if (c>='a' && c<='z') c-=32;
    static constexpr u16 font[] = {025755, 065656, 034443, 065556, 074647, 074644
        , 034553, 055755, 072227, 011152, 055655, 044447
        , 057755, 057775, 025552, 065644, 025573, 065655
        , 034216, 072222, 055557, 055552, 055775, 055255
        , 055222, 071247, 075557, 026227, 071247, 071217
        , 055711, 074617, 064757, 071222, 075757, 075713
        , 000000};
    int index = c>='A' && c<='Z' ? c-'A' : c>='0' && c<='9' ? c-'0'+26 : 36;
    u16 bits = font[index];
    for (unsigned row=0; row<24; ++row)
        for (unsigned col=0; col<16; ++col) {
            bool on = row<20 && col<12 && (bits & (1 << (14-(row/4)*3-col/4)));
            b.pixels[(y+row)*b.stride+x+col] = on ? 0xffffff : 0x181818;
        }
    x+=16;
}
