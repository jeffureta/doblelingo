#include <gb/gb.h>
#include "gbc/audio.h"

void audio_init(void) {
    NR52_REG = 0x80u; /* Sound master on */
    NR50_REG = 0x77u; /* Max volume L/R */
    NR51_REG = 0xFFu; /* All channels L/R */
}

static void play_tone(uint16_t freq, uint8_t duty_len, uint8_t env) {
    NR21_REG = duty_len;
    NR22_REG = env;
    NR23_REG = (uint8_t)(freq & 0xFFu);
    NR24_REG = (uint8_t)(0x80u | ((freq >> 8) & 0x07u));
}

void audio_sfx_move(void) {
    play_tone(0x06A0u, 0x80u, 0x41u);
}

void audio_sfx_correct(void) {
    NR10_REG = 0x16u; /* Sweep up */
    NR11_REG = 0x80u;
    NR12_REG = 0xA2u;
    NR13_REG = 0x50u;
    NR14_REG = 0x86u;
}

void audio_sfx_wrong(void) {
    NR10_REG = 0x1Eu; /* Sweep down */
    NR11_REG = 0x40u;
    NR12_REG = 0xB3u;
    NR13_REG = 0x60u;
    NR14_REG = 0x84u;
}

void audio_sfx_win(void) {
    play_tone(0x0600u, 0x80u, 0xA3u);
    for (uint8_t i = 0u; i < 6u; i++) wait_vbl_done();
    play_tone(0x06B0u, 0x80u, 0xA3u);
    for (uint8_t i = 0u; i < 6u; i++) wait_vbl_done();
    play_tone(0x0740u, 0x80u, 0xC4u);
}

void audio_sfx_fail(void) {
    play_tone(0x0520u, 0x80u, 0x92u);
    for (uint8_t i = 0u; i < 8u; i++) wait_vbl_done();
    play_tone(0x0480u, 0x80u, 0x94u);
}
