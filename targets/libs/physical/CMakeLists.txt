file(GLOB_RECURSE PHYSICAL_SOURCE CONFIGURE_DEPENDS  "src/*.cpp" "src/*.asm")
add_library(physical STATIC ${PHYSICAL_SOURCE})
elf_target(physical)
target_include_directories(physical PUBLIC include)
target_link_libraries(physical PUBLIC runtime)

