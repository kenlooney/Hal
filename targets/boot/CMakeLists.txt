add_compile_options(--target=x86_64-pc-windows-msvc)
set(CMAKE_CXX_LINK_EXECUTABLE "\"${PE}\" <LINK_FLAGS> /out:<TARGET> <OBJECTS> <LINK_LIBRARIES>")
file(GLOB_RECURSE BOOT_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(boot ${BOOT_SOURCES})
target_include_directories(boot PRIVATE include)
target_link_libraries(boot PRIVATE runtime efi_memory efi_elf efi_halfs)
target_link_options(boot PRIVATE /entry:efi_main /subsystem:efi_application /nodefaultlib)
set_target_properties(boot PROPERTIES OUTPUT_NAME BOOTX64.EFI)

