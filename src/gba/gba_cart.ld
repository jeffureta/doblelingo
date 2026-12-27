/* Minimal GBA cartridge ROM linker script for DobleLingo v2 */
OUTPUT_FORMAT("elf32-littlearm", "elf32-bigarm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY {
    rom   (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
    ewram (rwx) : ORIGIN = 0x02000000, LENGTH = 256K
    iwram (rwx) : ORIGIN = 0x03000000, LENGTH = 32K
}

SECTIONS {
    .text : {
        KEEP(*(.crt0))
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > rom

    _sidata = LOADADDR(.data);

    .data : {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > iwram AT > rom

    .bss (NOLOAD) : {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > iwram

    __sp_usr = ORIGIN(iwram) + LENGTH(iwram) - 0x100;
    __sp_irq = ORIGIN(iwram) + LENGTH(iwram) - 0x040;
}
