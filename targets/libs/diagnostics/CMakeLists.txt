file(GLOB_RECURSE DIAGNOSTICS_SOURCES src/*.cpp)
add_library(diagnostics STATIC ${DIAGNOSTICS_SOURCES})
elf_target(diagnostics)
target_include_directories(diagnostics PUBLIC include)
target_link_libraries(diagnostics PUBLIC output common)

