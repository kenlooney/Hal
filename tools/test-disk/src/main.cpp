#include "guest.hpp"
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

struct Lab {
    fs::path path;
    Lab() {
        char name[] = "/tmp/hal-XXXXXX";
        if (!mkdtemp(name)) throw std::runtime_error("Cannot create temporary lab");
        path = name;
    }
    Lab(const Lab&) = delete;
    ~Lab() {
        std::error_code ignored;
        fs::remove_all(path, ignored);
    }
};

static std::string contents(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error("Cannot open " + path.string());
    return {std::istreambuf_iterator<char>(file), {}};
}

static void patch(const fs::path& path, std::uint64_t offset, const std::string& data) {
    std::fstream file(path, std::ios::binary | std::ios::in | std::ios::out);
    file.exceptions(std::ios::failbit | std::ios::badbit);
    file.seekp(offset);
    file.write(data.data(), data.size());
    file.close();
}

int main() {
    try {
        static_assert(std::endian::native == std::endian::little);
        Lab lab;
        fs::create_directory(lab.path / "build");
        fs::create_directory(lab.path / "tools");
        fs::copy_file("tools/run.sh", lab.path / "tools/run.sh");
        auto original = fs::absolute("build/disk.img");
        auto disk = lab.path / "build/disk.img";
        if (!fs::is_regular_file(fs::symlink_status(original)))
            throw std::runtime_error("Expected a regular image");
        fs::copy_file(original, disk);

        // GPT table at LBA 2, second 128-byte entry, first LBA at byte 32.
        std::uint64_t first;
        std::ifstream image(disk, std::ios::binary);
        image.seekg(2 * 512 + 128 + 32);
        if (!image.read(reinterpret_cast<char*>(&first), sizeof first) ||
            first < 34 || first >= fs::file_size(disk) / 512 - 2)
            throw std::runtime_error("Invalid partition start");
        auto base = first * 512;
        auto kernel = contents("build/kernel.elf");
        auto copy = lab.path / "copy.elf";
        run({"build/halfs", disk, "get", "kernel.elf", copy});
        if (kernel.size() < 64 || contents(copy) != kernel ||
            contents("build/BOOTX64.EFI").find(kernel) != std::string::npos)
            throw std::runtime_error("Check separate kernel and loader");

        boot(lab.path, "READY ");
        auto note = lab.path / "note.txt";
        std::ofstream(note) << std::string(1025, 'A');
        run({"build/halfs", disk, "format", note});
        boot(lab.path, "KERNEL FILE MISSING");

        run({"build/halfs", disk, "format", copy, "kernel.elf"});
        patch(disk, base + 1024, "!");
        boot(lab.path, "KERNEL CRC FAILED");

        patch(copy, 24, std::string(8, '\0'));
        run({"build/halfs", disk, "format", copy, "kernel.elf"});
        boot(lab.path, "INVALID KERNEL ELF");
        patch(disk, base + 512 + 32, std::string(8, '\xff'));
        boot(lab.path, "INVALID OS FILESYSTEM");

        run({"build/halfs", disk, "format", note});
        run({"build/halfs", disk, "put", "build/kernel.elf"});
        boot(lab.path, "READY ");
        run({"sgdisk", "-t", "2:8300", disk});
        boot(lab.path, "NO OS PARTITION ON BOOT DISK", original);
    } catch (const std::exception& error) {
        std::cerr << "test-disk: " << error.what() << '\n';
        return 1;
    }
}
