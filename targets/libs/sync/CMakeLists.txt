file(GLOB_RECURSE SYNC_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(sync STATIC ${SYNC_SOURCES})
elf_target(sync)
target_include_directories(sync PUBLIC include)
target_link_libraries(sync PUBLIC runtime)

