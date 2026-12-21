file(GLOB_RECURSE CPU_SOURCES src/*.cpp src/*.asm)
add_library(cpu STATIC ${CPU_SOURCES})
elf_target(cpu)
target_include_directories(cpu PUBLIC include)
target_link_libraries(cpu PUBLIC runtime)

