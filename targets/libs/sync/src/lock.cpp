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
#include <sync/lock.hpp>
bool Semaphore::take() {
    unsigned n=__atomic_load_n(&count,__ATOMIC_RELAXED);
    while (n) if (__atomic_compare_exchange_n(&count,&n,n-1,false,
        __ATOMIC_ACQUIRE,__ATOMIC_RELAXED)) return true;
    return false;
}
void Semaphore::give() {
    __atomic_fetch_add(&count,1,__ATOMIC_RELEASE);
}
