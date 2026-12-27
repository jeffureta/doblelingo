#ifndef DOBLELINGO_GBA_AUDIO_H
#define DOBLELINGO_GBA_AUDIO_H

#include <stdbool.h>

void audio_init(void);
void audio_set_bgm_enabled(bool enabled);
bool audio_is_bgm_enabled(void);
void audio_sfx_move(void);
void audio_sfx_correct(void);
void audio_sfx_wrong(void);
void audio_sfx_win(void);
void audio_sfx_fail(void);

#endif /* DOBLELINGO_GBA_AUDIO_H */
