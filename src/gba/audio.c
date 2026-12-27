#include "gba/audio.h"
#include "gba/gba_hw.h"

static bool s_bgm_enabled = true;

static void play_tone(uint16_t freq_reg, uint16_t env_reg) {
    REG_SOUND1CNT_L = 0x0000u;
    REG_SOUND1CNT_H = env_reg;
    REG_SOUND1CNT_X = (uint16_t)(0x8000u | (freq_reg & 0x07FFu));
}

void audio_init(void) {
    REG_SOUNDCNT_X = 0x0080u; /* master sound enable */
    REG_SOUNDCNT_L = 0x1177u; /* enable ch1 L/R max vol */
    REG_SOUNDCNT_H = 0x0002u; /* PSG 100% volume */
}

void audio_set_bgm_enabled(bool enabled) {
    s_bgm_enabled = enabled;
}

bool audio_is_bgm_enabled(void) {
    return s_bgm_enabled;
}

void audio_sfx_move(void) {
    play_tone(0x0600u, 0x8140u);
}

void audio_sfx_correct(void) {
    play_tone(0x0700u, 0xF280u);
}

void audio_sfx_wrong(void) {
    play_tone(0x0380u, 0xF380u);
}

void audio_sfx_win(void) {
    play_tone(0x0760u, 0xF480u);
}

void audio_sfx_fail(void) {
    play_tone(0x0280u, 0xF580u);
}
