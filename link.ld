MEMORY {
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 64K
    RAM   (rwx) : ORIGIN = 0x00010000, LENGTH = 32K
}

SECTIONS {
    .text : {
        *(.text)
    } > FLASH

    .data : {
        *(.data)
    } > RAM

    .bss : {
        *(.bss)
    } > RAM
}
