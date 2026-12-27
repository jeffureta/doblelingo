#include "gba/sram_driver.h"
#include "gba/gba_hw.h"

void *memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0u; i < n; i++) {
        d[i] = s[i];
    }
    return dst;
}

void gba_sram_save(const SaveDataV2 *data) {
    uint8_t buf[SAVE_SIZE_V2];
    save_encode_v2(data, buf);
    for (uint8_t i = 0u; i < SAVE_SIZE_V2; i++) {
        GBA_SRAM[i] = buf[i];
    }
}

bool gba_sram_load(SaveDataV2 *out_data) {
    uint8_t buf[SAVE_SIZE_V2];
    for (uint8_t i = 0u; i < SAVE_SIZE_V2; i++) {
        buf[i] = GBA_SRAM[i];
    }
    return save_decode_v2(buf, out_data);
}
