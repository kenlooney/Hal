file(GLOB_RECURSE KERNEL_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.asm)
add_executable(kernel ${KERNEL_SOURCES})
target_include_directories(kernel PRIVATE include)
target_link_libraries(kernel PRIVATE runtime libc)
target_link_options(kernel PRIVATE -T "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")
set_target_properties(kernel PROPERTIES OUTPUT_NAME kernel.elf
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")

elf_target(kernel)

target_link_libraries(kernel PRIVATE 
diagnostics 
display 
routing 
timer 
keyboard 
heap 
paging 
threads 
ata 
filesystem 
ramdisk
storage
privilege
program
)
