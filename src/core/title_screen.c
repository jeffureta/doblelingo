#include "core/title_screen.h"

void title_screen_init(TitleScreenState *state, bool has_save, bool bgm_enabled) {
    state->selected_button = (uint8_t)TITLE_BTN_PRIMARY;
    state->has_save = has_save;
    state->bgm_enabled = bgm_enabled;
}

void title_screen_move_up(TitleScreenState *state) {
    state->selected_button = (state->selected_button == (uint8_t)TITLE_BTN_PRIMARY)
        ? (uint8_t)TITLE_BTN_SECONDARY
        : (uint8_t)TITLE_BTN_PRIMARY;
}

void title_screen_move_down(TitleScreenState *state) {
    state->selected_button = (state->selected_button == (uint8_t)TITLE_BTN_SECONDARY)
        ? (uint8_t)TITLE_BTN_PRIMARY
        : (uint8_t)TITLE_BTN_SECONDARY;
}

TitleAction title_screen_activate(TitleScreenState *state) {
    if (state->selected_button == (uint8_t)TITLE_BTN_PRIMARY) {
        return TITLE_ACTION_START;
    }
    state->bgm_enabled = !state->bgm_enabled;
    return TITLE_ACTION_TOGGLE_BGM;
}

void title_screen_toggle_bgm(TitleScreenState *state) {
    state->bgm_enabled = !state->bgm_enabled;
}

const char *title_screen_primary_label(const TitleScreenState *state) {
    return state->has_save ? "CONTINUE" : "GET STARTED";
}

const char *title_screen_secondary_label(const TitleScreenState *state) {
    return state->bgm_enabled ? "BGM: ON" : "BGM: OFF";
}
