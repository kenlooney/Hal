ENTRY(start)
SECTIONS {
    . = 0x2000000;
    .text : { KEEP(*(.entry)) *(.text*) }
    .rodata : { *(.rodata*) }
    .data : { *(.data*) }
    .bss : { zero_begin = .; *(.bss*) *(COMMON) zero_end = .; }
    ASSERT(. < 0x2700000, "Kernel overlaps stack")
}
