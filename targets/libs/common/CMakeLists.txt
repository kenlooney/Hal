file(GLOB_RECURSE COMMON_SOURCES src/*.cpp)
add_library(common STATIC ${COMMON_SOURCES})
elf_target(common)
target_include_directories(common PUBLIC include)
target_link_libraries(common PUBLIC runtime)

