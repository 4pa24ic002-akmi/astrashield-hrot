ENTRY(bl1_entry)
MEMORY {
    RAM (rwx) : ORIGIN = 0x04000000, LENGTH = 0x00040000
}
SECTIONS {
    .text : { *(.text.entry) *(.text*) } > RAM
    .rodata : { *(.rodata*) } > RAM
    .data : { *(.data*) } > RAM
    .bss : { __bss_start = .; *(.bss*) *(COMMON); __bss_end = .; } > RAM
    __stack_top = ORIGIN(RAM) + LENGTH(RAM);
}
