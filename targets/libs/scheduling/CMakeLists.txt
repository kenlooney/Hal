file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(scheduling STATIC ${SOURCES})
elf_target(scheduling)
target_include_directories(scheduling PUBLIC include)
target_link_libraries(scheduling PUBLIC runtime)
 
