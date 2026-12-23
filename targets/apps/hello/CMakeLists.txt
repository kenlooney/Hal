add_executable(hello src/main.asm)
elf_target(hello)
target_link_options(hello PRIVATE -Ttext=0x8000000000 --entry=_start -z max-page-size=4096)
set_target_properties(hello PROPERTIES LINKER_LANGUAGE CXX OUTPUT_NAME hello.elf)
