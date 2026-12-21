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
#include <filesystem>
#include <string>
#include <vector>
#include <sys/types.h>

// Only the parent owns the child process. Never copy its PID into a second owner.
class Guest {
    pid_t pid;
public:
    Guest(const std::filesystem::path& lab, const std::filesystem::path& extra);
    Guest(const Guest&) = delete;
    Guest& operator=(const Guest&) = delete;
    ~Guest();
    bool running();
};

void run(const std::vector<std::string>& args);
void boot(const std::filesystem::path& lab, const std::string& expected,
          const std::filesystem::path& extra = {});
