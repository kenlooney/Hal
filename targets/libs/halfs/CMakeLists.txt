add_library(halfs_api INTERFACE)
target_include_directories(halfs_api INTERFACE include)
target_link_libraries(halfs_api INTERFACE runtime)

file(GLOB_RECURSE halfs_sources src/*.cpp)
add_library(efi_halfs OBJECT ${halfs_sources})
target_compile_options(efi_halfs PRIVATE --target=x86_64-pc-windows-msvc)
target_link_libraries(efi_halfs PUBLIC halfs_api)
target_include_directories(efi_halfs PRIVATE ../libc/include)
