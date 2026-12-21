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
#include <runtime/gpt.hpp>
#include "checksum.hpp"
#include <utility>
#include "image.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
using namespace std;
constexpr uint64_t block = 512;

struct Superblock {
    char magic[8];
    uint32_t version, blockSize;
    uint64_t sectors;
    uint32_t count;
    char reserved[484];
};
struct Entry {
    char name[32];
    uint64_t start, length;
    uint32_t checksum;
    char reserved[12];
};
static_assert(endian::native == endian::little);
static_assert(sizeof(Superblock) == block && sizeof(Entry) == 64);
using Directory = array<Entry, 8>;

void require(bool ok, const char* message) {
    if (!ok) throw runtime_error(message);
}

void checkName(const string& name) {
    require(!name.empty() && name.size() < 32, "Expected a 1-31 byte name");
    for (unsigned char c : name)
        require(c > 0 && c < 128 && c != '/', "Invalid root filename");
}


uint64_t blocks(uint64_t bytes) {
    return bytes / block + (bytes % block != 0);
}
} // namespace

void Image::readAt(std::uint64_t offset, void* dest, std::size_t size) {
    disk.seekg(offset);
    disk.read(static_cast<char*>(dest), size);
}

Image::Image(const std::filesystem::path& path, bool writable, bool format) {
    namespace fs = std::filesystem;
    require(fs::is_regular_file(fs::symlink_status(path)), "Use a regular disk image");
    const auto diskBytes = fs::file_size(path);
    require(diskBytes % block == 0 && diskBytes / block > 68, "Invalid disk size");
    auto mode = std::ios::binary | std::ios::in;
    if (writable) mode |= std::ios::out;
    disk.exceptions(std::ios::failbit | std::ios::badbit);
    disk.open(path, mode);

    gpt::Header header{};
    readAt(block, &header, sizeof header);
    require(std::memcmp(header.signature, "EFI PART", sizeof header.signature) == 0,
            "Missing GPT");
    require(header.partitionTableLba == 2 && header.partitionCount == 128 &&
            header.entrySize == sizeof(gpt::PartitionEntry), "Unexpected GPT layout");

    const auto partitionTableOffset = header.partitionTableLba * block;
    gpt::PartitionEntry espPartition{}, osPartition{};
    readAt(partitionTableOffset, &espPartition, sizeof espPartition);
    readAt(partitionTableOffset + header.entrySize, &osPartition, sizeof osPartition);
    require(osPartition.partitionTypeGuid == gpt::halPartitionTypeGuid,
            "Wrong OS partition type");

    const auto tableSectors = blocks(header.partitionCount * header.entrySize);
    const auto firstUsableSector = header.partitionTableLba + tableSectors;
    const auto backupTableLba = diskBytes / block - 1 - tableSectors;
    require(osPartition.firstLba >= firstUsableSector &&
            osPartition.firstLba > espPartition.lastLba &&
            osPartition.firstLba <= osPartition.lastLba &&
            osPartition.lastLba < backupTableLba, "Invalid partition bounds");
    base = osPartition.firstLba * block;
    sectors = osPartition.lastLba - osPartition.firstLba + 1;
    require(sectors >= 3, "Partition too small");
    if (!format) load();
}

void Image::load() {
    Superblock header;
    Directory directory;
    readAt(base, &header, sizeof header);
    require(std::memcmp(header.magic, "LANTFS01", 8) == 0 &&
            header.version == 1 && header.blockSize == block &&
            header.sectors == sectors && header.count <= directory.size(),
            "Bad superblock");
    readAt(base + block, directory.data(), sizeof directory);
    std::uint64_t next = 2;
    for (unsigned i = 0; i < header.count; ++i) {
        const Entry& entry = directory[i];
        require(entry.name[31] == 0, "Unterminated filename");
        checkName(entry.name);
        for (const auto& file : files)
            require(file.name != entry.name, "Duplicate filename");
        require(entry.start >= next && entry.start < sectors &&
                entry.length && blocks(entry.length) <= sectors - entry.start,
                "Invalid file extent");
        File file{entry.name, {}};
        file.bytes.resize(entry.length);
        readAt(base + entry.start * block, file.bytes.data(), file.bytes.size());
        require(crc32(file.bytes) == entry.checksum, "File checksum failed");
        files.push_back(std::move(file));
        next = entry.start + blocks(entry.length);
    }
}

void Image::save() {
    Superblock header{};
    std::memcpy(header.magic, "LANTFS01", 8);
    header.version = 1;
    header.blockSize = block;
    header.sectors = sectors;
    header.count = files.size();
    Directory directory{};
    require(files.size() <= directory.size(), "Directory full");
    std::uint64_t next = 2;
    for (std::size_t i = 0; i < files.size(); ++i) {
        const File& file = files[i];
        Entry& entry = directory[i];
        std::memcpy(entry.name, file.name.data(), file.name.size());
        entry.start = next;
        entry.length = file.bytes.size();
        entry.checksum = crc32(file.bytes);
        require(blocks(entry.length) <= sectors - next, "Partition full");
        next += blocks(entry.length);
    }
    disk.seekp(base);
    disk.write(reinterpret_cast<const char*>(&header), sizeof header);
    disk.write(reinterpret_cast<const char*>(directory.data()), sizeof directory);
    const char zeros[block]{};
    for (const auto& file : files) {
        auto length = file.bytes.size();
        disk.write(file.bytes.data(), length);
        disk.write(zeros, blocks(length) * block - length);
    }
    disk.flush();
}

void Image::put(const std::filesystem::path& source, const std::string& name) {
    checkName(name);
    auto length = std::filesystem::file_size(source);
    require(length && blocks(length) <= sectors - 2, "Empty or oversized input");
    std::ifstream in(source, std::ios::binary);
    in.exceptions(std::ios::failbit | std::ios::badbit);
    File incoming{name, {}};
    incoming.bytes.resize(length);
    in.read(incoming.bytes.data(), length);
    auto found = std::find_if(files.begin(), files.end(),
        [&](const File& file) { return file.name == name; });
    if (found == files.end()) files.push_back(std::move(incoming));
    else *found = std::move(incoming);
    save();
}

void Image::list() const {
    for (const auto& file : files)
        std::cout << std::left << std::setw(32) << file.name << " "
                  << std::right << std::setw(8) << file.bytes.size() << " bytes\n";
}

void Image::extract(const std::string& name, const std::filesystem::path& output) const {
    for (const auto& file : files) {
        if (file.name != name) continue;
        auto out = std::fopen(output.c_str(), "wbx");
        require(out != nullptr, "Cannot create output. Choose an unused filename");
        auto written = std::fwrite(file.bytes.data(), 1, file.bytes.size(), out);
        int result = std::fclose(out);
        require(result == 0 && written == file.bytes.size(), "Output write failed");
        return;
    }
    throw std::runtime_error("File not found");
}
