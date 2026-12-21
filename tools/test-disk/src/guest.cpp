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
#include "guest.hpp"
#include <cerrno>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <sys/wait.h>
#include <unistd.h>

namespace fs = std::filesystem;

static pid_t start(const std::vector<std::string>& args) {
    std::vector<char*> argv;
    for (const auto& arg : args) argv.push_back(const_cast<char*>(arg.c_str()));
    argv.push_back(nullptr);
    pid_t child = fork();
    if (child < 0) throw std::runtime_error("fork failed");
    if (child == 0) {
        execvp(argv[0], argv.data());
        _exit(127);
    }
    return child;
}

static pid_t waitFor(pid_t pid, int& status, int options) {
    pid_t result;
    do {
        result = waitpid(pid, &status, options);
    } while (result < 0 && errno == EINTR);
    return result;
}

void run(const std::vector<std::string>& args) {
    int status;
    if (waitFor(start(args), status, 0) < 0 ||
        !WIFEXITED(status) || WEXITSTATUS(status) != 0)
        throw std::runtime_error(args.front() + " failed");
}

Guest::Guest(const fs::path& lab, const fs::path& extra) {
    std::vector<std::string> args{"bash", lab / "tools/run.sh", "-display", "none"};
    if (!extra.empty()) {
        args.push_back("-drive");
        args.push_back("file=" + extra.string() + ",format=raw,if=ide,index=0,snapshot=on");
    }
    pid = start(args);
}

bool Guest::running() {
    int status;
    if (waitFor(pid, status, WNOHANG) == 0) return true;
    pid = -1;
    return false;
}

Guest::~Guest() {
    if (pid > 0) {
        kill(pid, SIGTERM);
        int status;
        waitFor(pid, status, 0);
    }
}

void boot(const fs::path& lab, const std::string& expected, const fs::path& extra) {
    auto trace = lab / "trace";
    std::ofstream(trace).close();
    auto output = "file:" + trace.string();
    if (setenv("TRACE", output.c_str(), 1)) throw std::runtime_error("TRACE failed");
    Guest guest(lab, extra);
    using namespace std::chrono_literals;
    for (int attempt = 0; attempt < 450; ++attempt) {
        std::ifstream log(trace);
        std::string line;
        while (std::getline(log, line)) {
            if (line.starts_with(expected)) {
                std::cout << line << std::endl;
                return;
            }
            if (line.starts_with("READY ")) throw std::runtime_error("Unexpected boot");
        }
        if (!guest.running()) break;
        std::this_thread::sleep_for(100ms);
    }
    throw std::runtime_error("Expected " + expected);
}
