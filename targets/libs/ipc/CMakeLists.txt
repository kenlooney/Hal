file(GLOB_RECURSE IPC_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(ipc STATIC ${IPC_SOURCES})
elf_target(ipc)
target_include_directories(ipc PUBLIC include)
target_link_libraries(ipc PUBLIC sync output)

