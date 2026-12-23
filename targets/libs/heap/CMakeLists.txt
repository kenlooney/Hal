file(GLOB_RECURSE HEAP_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(heap STATIC ${HEAP_SOURCES})
elf_target(heap)
target_include_directories(heap PUBLIC include)
target_link_libraries(heap PUBLIC runtime)

