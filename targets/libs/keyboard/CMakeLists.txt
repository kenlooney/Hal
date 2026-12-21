file(GLOB_RECURSE KEYBOARD_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(keyboard STATIC ${KEYBOARD_SOURCES})
elf_target(keyboard)
target_include_directories(keyboard PUBLIC include)
target_link_libraries(keyboard PUBLIC interrupts common)

