#ifndef DOBLELINGO_TITLE_SCREEN_H
#define DOBLELINGO_TITLE_SCREEN_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    TITLE_BTN_PRIMARY = 0,
    TITLE_BTN_SECONDARY = 1
} TitleButton;

typedef enum {
    TITLE_ACTION_NONE = 0,
    TITLE_ACTION_START = 1,
    TITLE_ACTION_TOGGLE_BGM = 2
} TitleAction;

typedef struct {
    uint8_t selected_button;
    bool has_save;
    bool bgm_enabled;
} TitleScreenState;

void title_screen_init(TitleScreenState *state, bool has_save, bool bgm_enabled);
void title_screen_move_up(TitleScreenState *state);
void title_screen_move_down(TitleScreenState *state);
TitleAction title_screen_activate(TitleScreenState *state);
void title_screen_toggle_bgm(TitleScreenState *state);
const char *title_screen_primary_label(const TitleScreenState *state);
const char *title_screen_secondary_label(const TitleScreenState *state);

#endif /* DOBLELINGO_TITLE_SCREEN_H */
