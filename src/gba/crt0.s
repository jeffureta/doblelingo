/* Minimal ARM7TDMI GBA ROM header and C runtime startup for DobleLingo v2 */
    .section .crt0, "ax"
    .arm
    .align 2
    .global _start

_start:
    b       rom_init

    /* 156-byte Nintendo Logo area (0x04..0x9F) - padded for open-source build */
    .space  156, 0x00

    /* Game Title (0xA0..0xAB, 12 bytes) */
    .ascii  "DOBLELINGO\0\0"
    /* Game Code (0xAC..0xAF, 4 bytes) */
    .ascii  "ADBE"
    /* Maker Code (0xB0..0xB1, 2 bytes) */
    .ascii  "01"
    /* Fixed value (0xB2) */
    .byte   0x96
    /* Main unit code (0xB3), Device type (0xB4) */
    .byte   0x00, 0x00
    /* Reserved area (0xB5..0xBB, 7 bytes) */
    .space  7, 0x00
    /* Software version (0xBC) */
    .byte   0x00
    /* Header complement check (0xBD) - patched by verify_gba_rom.py --patch */
    .byte   0x00
    /* Reserved area (0xBE..0xBF, 2 bytes) */
    .space  2, 0x00

    .align 2
rom_init:
    /* Set IRQ stack */
    mov     r0, #0x12
    msr     cpsr_c, r0
    ldr     sp, =__sp_irq

    /* Set System stack */
    mov     r0, #0x1F
    msr     cpsr_c, r0
    ldr     sp, =__sp_usr

    /* Copy .data from ROM (_sidata) to IWRAM (_sdata.._edata) */
    ldr     r0, =_sidata
    ldr     r1, =_sdata
    ldr     r2, =_edata
copy_data_loop:
    cmp     r1, r2
    bge     copy_data_done
    ldr     r3, [r0], #4
    str     r3, [r1], #4
    b       copy_data_loop
copy_data_done:

    /* Zero .bss (_sbss.._ebss) */
    ldr     r1, =_sbss
    ldr     r2, =_ebss
    mov     r3, #0
zero_bss_loop:
    cmp     r1, r2
    bge     zero_bss_done
    str     r3, [r1], #4
    b       zero_bss_loop
zero_bss_done:

    /* Jump to main (Thumb/ARM interwork safe) */
    ldr     r0, =main
    bx      r0

hang:
    b       hang
