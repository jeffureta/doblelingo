#include <gb/gb.h>
#include "gbc/sram_driver.h"
#include "core/save_codec.h"

#define SRAM_BASE_PTR ((volatile uint8_t *)0xA000u)

bool sram_load_progress(PlayerProgress *out_p) {
    uint8_t buf[SAVE_SIZE];
    ENABLE_RAM_MBC5;
    for (uint8_t i = 0u; i < SAVE_SIZE; i++) {
        buf[i] = SRAM_BASE_PTR[i];
    }
    DISABLE_RAM_MBC5;
    return save_decode(buf, out_p);
}

void sram_save_progress(const PlayerProgress *p) {
    uint8_t buf[SAVE_SIZE];
    save_encode(p, buf);
    ENABLE_RAM_MBC5;
    for (uint8_t i = 0u; i < SAVE_SIZE; i++) {
        SRAM_BASE_PTR[i] = buf[i];
    }
    DISABLE_RAM_MBC5;
}
