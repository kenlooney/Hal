file(GLOB_RECURSE RAMDISK_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(ramdisk STATIC ${RAMDISK_SOURCES})
elf_target(ramdisk)
target_include_directories(ramdisk PUBLIC include)
target_link_libraries(ramdisk PUBLIC block)

