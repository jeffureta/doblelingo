#include "core/save_codec.h"

static uint16_t compute_checksum(const uint8_t *buf, uint8_t len) {
    uint16_t sum1 = 0x5Au;
    uint16_t sum2 = 0xA5u;
    for (uint8_t i = 0u; i < len; i++) {
        sum1 = (uint16_t)((sum1 + buf[i]) & 0xFFu);
        sum2 = (uint16_t)((sum2 + sum1) & 0xFFu);
    }
    return (uint16_t)((sum2 << 8) | sum1);
}

void save_encode(const PlayerProgress *p, uint8_t out_buf[SAVE_SIZE]) {
    for (uint8_t i = 0u; i < SAVE_SIZE; i++) {
        out_buf[i] = 0u;
    }
    out_buf[0] = (uint8_t)SAVE_MAGIC_0;
    out_buf[1] = (uint8_t)SAVE_MAGIC_1;
    out_buf[2] = (uint8_t)SAVE_MAGIC_2;
    out_buf[3] = (uint8_t)SAVE_MAGIC_3;
    out_buf[4] = SAVE_VERSION;
    out_buf[5] = (uint8_t)(p->total_xp & 0xFFu);
    out_buf[6] = (uint8_t)((p->total_xp >> 8) & 0xFFu);
    out_buf[7] = (uint8_t)(p->streak & 0xFFu);
    out_buf[8] = (uint8_t)((p->streak >> 8) & 0xFFu);
    out_buf[9] = p->unlocked_mask;
    out_buf[10] = p->completed_mask;

    uint16_t csum = compute_checksum(out_buf, 14u);
    out_buf[14] = (uint8_t)(csum & 0xFFu);
    out_buf[15] = (uint8_t)((csum >> 8) & 0xFFu);
}

bool save_decode(const uint8_t buf[SAVE_SIZE], PlayerProgress *out_p) {
    if (buf[0] != (uint8_t)SAVE_MAGIC_0 ||
        buf[1] != (uint8_t)SAVE_MAGIC_1 ||
        buf[2] != (uint8_t)SAVE_MAGIC_2 ||
        buf[3] != (uint8_t)SAVE_MAGIC_3 ||
        buf[4] != SAVE_VERSION) {
        progress_init_default(out_p);
        return false;
    }
    uint16_t expected = compute_checksum(buf, 14u);
    uint16_t actual = (uint16_t)((uint16_t)buf[14] | ((uint16_t)buf[15] << 8));
    if (expected != actual) {
        progress_init_default(out_p);
        return false;
    }
    out_p->total_xp = (uint16_t)((uint16_t)buf[5] | ((uint16_t)buf[6] << 8));
    out_p->streak = (uint16_t)((uint16_t)buf[7] | ((uint16_t)buf[8] << 8));
    out_p->unlocked_mask = (uint8_t)(buf[9] | 0x01u); /* Unit 0 always unlocked */
    out_p->completed_mask = buf[10];
    return true;
}
