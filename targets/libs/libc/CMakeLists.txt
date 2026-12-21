file(GLOB_RECURSE LIBC_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(libc STATIC ${LIBC_SOURCES})
target_include_directories(libc PUBLIC include)
set_target_properties(libc PROPERTIES OUTPUT_NAME c)
install(DIRECTORY include/ DESTINATION include COMPONENT libc-headers EXCLUDE_FROM_ALL)
elf_target(libc)

add_library(efi_memory OBJECT ${LIBC_SOURCES})
target_include_directories(efi_memory PUBLIC include)
target_compile_options(efi_memory PRIVATE --target=x86_64-pc-windows-msvc)

