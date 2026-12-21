file(GLOB_RECURSE PIC_SOURCES CONFIGURE_DEPENDS "src/*.cpp" "src/*.asm")
add_library(pic STATIC ${PIC_SOURCES})
elf_target(pic)
target_include_directories(pic PUBLIC include)
target_link_libraries(pic PUBLIC common)

