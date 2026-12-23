file(GLOB_RECURSE PRIVILEGE_SOURCES src/*.cpp)
add_library(privilege STATIC ${PRIVILEGE_SOURCES})
elf_target(privilege)
target_include_directories(privilege PUBLIC include)
target_link_libraries(privilege PUBLIC cpu libc)

