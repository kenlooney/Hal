file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(threads STATIC ${SOURCES})
elf_target(threads)
target_include_directories(threads PUBLIC include)
target_link_libraries(threads PUBLIC scheduling timer)
 
