file(GLOB_RECURSE PAGING_SOURCE CONFIGURE_DEPENDS "src/*.cpp" "src/*.asm")
add_library(paging STATIC ${PAGING_SOURCE})
elf_target(paging)
target_include_directories(paging PUBLIC include)
target_link_libraries(paging PUBLIC physical libc interrupts)

