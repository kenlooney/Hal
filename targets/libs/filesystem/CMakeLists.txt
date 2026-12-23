file(GLOB SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(filesystem STATIC ${SOURCES})
elf_target(filesystem)
target_include_directories(filesystem PUBLIC include)
target_link_libraries(filesystem PUBLIC block libc)

