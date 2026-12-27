#ifndef DOBLELINGO_GBA_HW_H
#define DOBLELINGO_GBA_HW_H

#include <stdint.h>

/* Display MMIO */
#define REG_DISPCNT     (*(volatile uint32_t *)0x04000000u)
#define REG_DISPSTAT    (*(volatile uint16_t *)0x04000004u)
#define REG_VCOUNT      (*(volatile uint16_t *)0x04000006u)
#define REG_BG0CNT      (*(volatile uint16_t *)0x04000008u)

#define DISPCNT_MODE0   0x0000u
#define DISPCNT_BG0_ON  0x0100u

/* Palette & VRAM */
#define BG_PALETTE      ((volatile uint16_t *)0x05000000u)
#define VRAM_BASE       ((volatile uint16_t *)0x06000000u)
#define CHARBLOCK_0     ((volatile uint16_t *)0x06000000u)
#define SCREENBLOCK_28  ((volatile uint16_t *)0x0600E000u)

/* Keypad MMIO (active low) */
#define REG_KEYINPUT    (*(volatile uint16_t *)0x04000130u)

#define KEY_A           (1u << 0)
#define KEY_B           (1u << 1)
#define KEY_SELECT      (1u << 2)
#define KEY_START       (1u << 3)
#define KEY_RIGHT       (1u << 4)
#define KEY_LEFT        (1u << 5)
#define KEY_UP          (1u << 6)
#define KEY_DOWN        (1u << 7)
#define KEY_R           (1u << 8)
#define KEY_L           (1u << 9)

/* Sound (PSG) MMIO */
#define REG_SOUNDCNT_L  (*(volatile uint16_t *)0x04000080u)
#define REG_SOUNDCNT_H  (*(volatile uint16_t *)0x04000082u)
#define REG_SOUNDCNT_X  (*(volatile uint16_t *)0x04000084u)
#define REG_SOUND1CNT_L (*(volatile uint16_t *)0x04000060u)
#define REG_SOUND1CNT_H (*(volatile uint16_t *)0x04000062u)
#define REG_SOUND1CNT_X (*(volatile uint16_t *)0x04000064u)

/* SRAM (8-bit bus at 0x0E000000) */
#define GBA_SRAM        ((volatile uint8_t *)0x0E000000u)

static inline uint16_t rgb15(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)((r & 0x1Fu) | ((g & 0x1Fu) << 5) | ((b & 0x1Fu) << 10));
}

static inline void gba_wait_vblank(void) {
    while (REG_VCOUNT >= 160u) { }
    while (REG_VCOUNT < 160u) { }
}

#endif /* DOBLELINGO_GBA_HW_H */
