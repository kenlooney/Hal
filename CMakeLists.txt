cmake_minimum_required(VERSION 3.22)
project(hal VERSION 0.1.0 LANGUAGES NONE)
find_program(CMAKE_CXX_COMPILER clang++ REQUIRED)
find_program(PE lld-link REQUIRED)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
enable_language(CXX)
add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-std=c++20;-ffreestanding;-fno-exceptions;-fno-rtti;-fno-stack-protector;-mno-red-zone;-mgeneral-regs-only;-Wall;-g>")
add_subdirectory(targets/boot)
add_custom_command(OUTPUT disk.img BYPRODUCTS esp.img
    COMMAND bash "${CMAKE_SOURCE_DIR}/tools/image.sh"
    DEPENDS boot tools/image.sh VERBATIM)
add_custom_target(image ALL DEPENDS disk.img)

