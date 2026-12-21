file(GLOB_RECURSE INTERRUPTS_SOURCES CONFIGURE_DEPENDS "src/*.cpp" "src/*.asm")
add_library(interrupts STATIC ${INTERRUPTS_SOURCES})
elf_target(interrupts)
target_include_directories(interrupts PUBLIC include)
target_link_libraries(interrupts PUBLIC cpu output)
 
