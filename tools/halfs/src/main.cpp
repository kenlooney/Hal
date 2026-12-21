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
#include "image.hpp"
#include <iostream>

int main(int argc, char** argv) {
    try {
        std::string command = argc >= 3 ? argv[2] : "";
        if (command == "ls" && argc == 3) {
            Image(argv[1], false, false).list();
        } else if (command == "get" && argc == 5) {
            Image(argv[1], false, false).extract(argv[3], argv[4]);
        } else if ((command == "put" || command == "format") &&
                   (argc == 4 || argc == 5)) {
            std::filesystem::path source = argv[3];
            Image disk(argv[1], true, command == "format");
            disk.put(source, argc == 5 ? argv[4] : source.filename().string());
        } else {
            std::cerr << "Usage: halfs IMAGE ls | get NAME OUTPUT | "
                         "format SOURCE [NAME] | put SOURCE [NAME]\n";
            return 2;
        }
    } catch (const std::exception& error) {
        std::cerr << "halfs: " << error.what() << '\n';
        return 1;
    }
}
