file(GLOB_RECURSE TIMER_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(timer STATIC ${TIMER_SOURCES})
elf_target(timer)
target_include_directories(timer PUBLIC include)
target_link_libraries(timer PUBLIC interrupts common)
 
