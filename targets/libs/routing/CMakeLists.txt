file(GLOB_RECURSE ROUTING_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(routing STATIC ${ROUTING_SOURCES})
elf_target(routing)
target_include_directories(routing PUBLIC include)
target_link_libraries(routing PUBLIC interrupts pic)

