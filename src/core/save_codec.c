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

void save_encode_v2(const SaveDataV2 *data, uint8_t out_buf[SAVE_SIZE_V2]) {
    for (uint8_t i = 0u; i < SAVE_SIZE_V2; i++) {
        out_buf[i] = 0u;
    }
    out_buf[0] = (uint8_t)SAVE_MAGIC_0;
    out_buf[1] = (uint8_t)SAVE_MAGIC_1;
    out_buf[2] = (uint8_t)SAVE_MAGIC_2;
    out_buf[3] = (uint8_t)SAVE_MAGIC_3;
    out_buf[4] = SAVE_VERSION_V2;
    out_buf[5] = (uint8_t)(data->progress.total_xp & 0xFFu);
    out_buf[6] = (uint8_t)((data->progress.total_xp >> 8) & 0xFFu);
    out_buf[7] = (uint8_t)(data->progress.streak & 0xFFu);
    out_buf[8] = (uint8_t)((data->progress.streak >> 8) & 0xFFu);
    out_buf[9] = data->progress.unlocked_mask;
    out_buf[10] = data->progress.completed_mask;
    out_buf[11] = data->bgm_enabled ? 1u : 0u;

    uint8_t mcount = mistake_log_count(&data->mistakes);
    if (mcount > MAX_MISTAKES) {
        mcount = MAX_MISTAKES;
    }
    out_buf[12] = mcount;
    for (uint8_t i = 0u; i < mcount; i++) {
        out_buf[13u + i * 2u] = data->mistakes.entries[i].unit_index;
        out_buf[14u + i * 2u] = data->mistakes.entries[i].phrase_index;
    }

    uint16_t csum = compute_checksum(out_buf, (uint8_t)(SAVE_SIZE_V2 - 2u));
    out_buf[SAVE_SIZE_V2 - 2u] = (uint8_t)(csum & 0xFFu);
    out_buf[SAVE_SIZE_V2 - 1u] = (uint8_t)((csum >> 8) & 0xFFu);
}

bool save_decode_v2(const uint8_t buf[SAVE_SIZE_V2], SaveDataV2 *out_data) {
    if (buf[0] != (uint8_t)SAVE_MAGIC_0 ||
        buf[1] != (uint8_t)SAVE_MAGIC_1 ||
        buf[2] != (uint8_t)SAVE_MAGIC_2 ||
        buf[3] != (uint8_t)SAVE_MAGIC_3 ||
        buf[4] != SAVE_VERSION_V2) {
        progress_init_default(&out_data->progress);
        out_data->bgm_enabled = true;
        mistake_log_init(&out_data->mistakes);
        return false;
    }
    uint16_t expected = compute_checksum(buf, (uint8_t)(SAVE_SIZE_V2 - 2u));
    uint16_t actual = (uint16_t)((uint16_t)buf[SAVE_SIZE_V2 - 2u] |
                                 ((uint16_t)buf[SAVE_SIZE_V2 - 1u] << 8));
    if (expected != actual) {
        progress_init_default(&out_data->progress);
        out_data->bgm_enabled = true;
        mistake_log_init(&out_data->mistakes);
        return false;
    }
    out_data->progress.total_xp = (uint16_t)((uint16_t)buf[5] | ((uint16_t)buf[6] << 8));
    out_data->progress.streak = (uint16_t)((uint16_t)buf[7] | ((uint16_t)buf[8] << 8));
    out_data->progress.unlocked_mask = (uint8_t)(buf[9] | 0x01u);
    out_data->progress.completed_mask = buf[10];
    out_data->bgm_enabled = (buf[11] != 0u);

    mistake_log_init(&out_data->mistakes);
    uint8_t mcount = buf[12];
    if (mcount > MAX_MISTAKES) {
        mcount = MAX_MISTAKES;
    }
    for (uint8_t i = 0u; i < mcount; i++) {
        mistake_log_add(&out_data->mistakes,
                        buf[13u + i * 2u],
                        buf[14u + i * 2u]);
    }
    return true;
}
