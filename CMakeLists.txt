cmake_minimum_required(VERSION 3.22)
project(hal VERSION 0.12.0 LANGUAGES NONE)
find_program(CMAKE_CXX_COMPILER clang++ REQUIRED)
find_program(PE lld-link REQUIRED)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
enable_language(CXX)
add_subdirectory(tools)
add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-std=c++20;-ffreestanding;-fno-exceptions;-fno-rtti;-fno-stack-protector;-mno-red-zone;-mgeneral-regs-only;-Wall;-g>")
find_program(ELF ld.lld REQUIRED)
set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64)
enable_language(ASM_NASM)
set(CMAKE_CXX_LINK_EXECUTABLE "\"${ELF}\" <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
function(elf_target name)
    target_compile_options(${name} PRIVATE
        "$<$<COMPILE_LANGUAGE:ASM_NASM>:-g;-F;dwarf>"
        "$<$<COMPILE_LANGUAGE:CXX>:--target=x86_64-none-elf;-fno-pic;-fno-threadsafe-statics>")
endfunction()
add_subdirectory(targets/apps)
add_subdirectory(targets/libs)
add_subdirectory(targets/kernel)
add_subdirectory(targets/boot)
add_custom_command(OUTPUT disk.img BYPRODUCTS esp.img
    COMMAND bash "${CMAKE_SOURCE_DIR}/tools/image.sh" "$<TARGET_FILE:halfs_tool>"
    DEPENDS boot kernel halfs_tool tools/image.sh VERBATIM)
add_custom_target(image ALL DEPENDS disk.img)

set(CHANNEL stable CACHE STRING "stable or dev")
set(BUILD_NUMBER "" CACHE STRING "Optional development build number")
set(stem "hal-v${PROJECT_VERSION}")
if(CHANNEL STREQUAL "dev")
    set(stem "hal-dev-v${PROJECT_VERSION}")
    if(NOT BUILD_NUMBER STREQUAL "")
        if(NOT BUILD_NUMBER MATCHES "^[0-9]+(\\.attempt-[0-9]+)?$")
            message(FATAL_ERROR "Invalid development build number")
        endif()
        string(APPEND stem ".build-${BUILD_NUMBER}")
    endif()
elseif(NOT CHANNEL STREQUAL "stable")
    message(FATAL_ERROR "Unknown channel")
endif()
install(FILES "${CMAKE_BINARY_DIR}/disk.img" DESTINATION . RENAME "${stem}.img")
set(CPACK_GENERATOR ZIP)
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY OFF)
set(CPACK_PACKAGE_FILE_NAME "${stem}")
include(CPack)







