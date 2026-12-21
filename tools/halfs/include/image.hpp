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
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

struct File {
    std::string name;
    std::vector<char> bytes;
};

class Image {
    std::fstream disk;
    std::uint64_t base = 0, sectors = 0;
    std::vector<File> files;

    void readAt(std::uint64_t offset, void* dest, std::size_t size);
    void load();
    void save();

public:
    Image(const std::filesystem::path& path, bool writable, bool format);
    void list() const;
    void extract(const std::string& name, const std::filesystem::path& output) const;
    void put(const std::filesystem::path& source, const std::string& name);
};
