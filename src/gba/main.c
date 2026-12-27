#include <stdint.h>
#include <stdbool.h>
#include "core/types.h"
#include "core/curriculum.h"
#include "core/quiz_engine.h"
#include "core/progress.h"
#include "core/flashcard.h"
#include "core/mistake_log.h"
#include "core/title_screen.h"
#include "core/save_codec.h"
#include "gba/gba_hw.h"
#include "gba/sram_driver.h"
#include "gba/audio.h"
#include "gba/ui_renderer.h"

typedef enum {
    SCREEN_TITLE = 0,
    SCREEN_UNITS = 1,
    SCREEN_LESSON = 2,
    SCREEN_FLASHCARDS = 3,
    SCREEN_RESULT = 4
} GameScreen;

static uint16_t prev_keys = 0u;

static uint16_t read_keys_pressed(void) {
    uint16_t cur = (uint16_t)(~REG_KEYINPUT & 0x03FFu);
    uint16_t pressed = (uint16_t)(cur & (uint16_t)(~prev_keys));
    prev_keys = cur;
    return pressed;
}

int main(void) {
    SaveDataV2 save;
    LessonSession session;
    FlashcardSession flashcards;
    TitleScreenState title_state;
    RngState rng;
    GameScreen screen = SCREEN_TITLE;
    uint8_t selected_unit = 0u;
    uint8_t cursor = 0u;
    uint16_t frame_counter = 0x1337u;
    int8_t feedback_state = 0;

    audio_init();
    ui_init();
    if (!gba_sram_load(&save)) {
        progress_init_default(&save.progress);
        save.bgm_enabled = true;
        mistake_log_init(&save.mistakes);
    }
    audio_set_bgm_enabled(save.bgm_enabled);
    rng_seed(&rng, frame_counter);
    bool has_save = (save.progress.total_xp > 0u) || (save.progress.completed_mask != 0u);
    title_screen_init(&title_state, has_save, save.bgm_enabled);

    ui_draw_title(&title_state);

    while (1) {
        gba_wait_vblank();
        frame_counter++;
        uint16_t pressed = read_keys_pressed();
        if (pressed == 0u) {
            continue;
        }

        switch (screen) {
            case SCREEN_TITLE:
                if (pressed & KEY_UP) {
                    title_screen_move_up(&title_state);
                    audio_sfx_move();
                    ui_draw_title(&title_state);
                } else if (pressed & KEY_DOWN) {
                    title_screen_move_down(&title_state);
                    audio_sfx_move();
                    ui_draw_title(&title_state);
                } else if (pressed & KEY_SELECT) {
                    title_screen_toggle_bgm(&title_state);
                    save.bgm_enabled = title_state.bgm_enabled;
                    audio_set_bgm_enabled(save.bgm_enabled);
                    audio_sfx_move();
                    ui_draw_title(&title_state);
                } else if (pressed & KEY_START) {
                    rng_seed(&rng, frame_counter);
                    audio_sfx_correct();
                    screen = SCREEN_UNITS;
                    ui_draw_unit_select(&save.progress, selected_unit, mistake_log_count(&save.mistakes));
                } else if (pressed & KEY_A) {
                    TitleAction action = title_screen_activate(&title_state);
                    if (action == TITLE_ACTION_START) {
                        rng_seed(&rng, frame_counter);
                        audio_sfx_correct();
                        screen = SCREEN_UNITS;
                        ui_draw_unit_select(&save.progress, selected_unit, mistake_log_count(&save.mistakes));
                    } else if (action == TITLE_ACTION_TOGGLE_BGM) {
                        save.bgm_enabled = title_state.bgm_enabled;
                        audio_set_bgm_enabled(save.bgm_enabled);
                        audio_sfx_move();
                        ui_draw_title(&title_state);
                    }
                }
                break;

            case SCREEN_UNITS:
                if (pressed & KEY_UP) {
                    selected_unit = (selected_unit == 0u)
                        ? (uint8_t)(curriculum_unit_count() - 1u)
                        : (uint8_t)(selected_unit - 1u);
                    audio_sfx_move();
                    ui_draw_unit_select(&save.progress, selected_unit, mistake_log_count(&save.mistakes));
                } else if (pressed & KEY_DOWN) {
                    selected_unit = (uint8_t)((selected_unit + 1u) % curriculum_unit_count());
                    audio_sfx_move();
                    ui_draw_unit_select(&save.progress, selected_unit, mistake_log_count(&save.mistakes));
                } else if (pressed & KEY_L) {
                    const Unit *u = curriculum_get_unit(selected_unit);
                    flashcard_start(&flashcards, selected_unit, u->phrase_count);
                    screen = SCREEN_FLASHCARDS;
                    audio_sfx_move();
                    ui_draw_flashcard(&flashcards);
                } else if (pressed & KEY_R) {
                    if (mistake_log_count(&save.mistakes) > 0u) {
                        const MistakeEntry *m = mistake_log_get(&save.mistakes, 0u);
                        const Unit *u = curriculum_get_unit(m->unit_index);
                        selected_unit = m->unit_index;
                        cursor = 0u;
                        feedback_state = 0;
                        session_start(&session, m->unit_index, u->phrase_count, &rng);
                        screen = SCREEN_LESSON;
                        audio_sfx_move();
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else {
                        audio_sfx_wrong();
                    }
                } else if (pressed & (KEY_A | KEY_START)) {
                    if (progress_is_unit_unlocked(&save.progress, selected_unit)) {
                        const Unit *u = curriculum_get_unit(selected_unit);
                        cursor = 0u;
                        feedback_state = 0;
                        session_start(&session, selected_unit, u->phrase_count, &rng);
                        screen = SCREEN_LESSON;
                        audio_sfx_move();
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else {
                        audio_sfx_wrong();
                    }
                } else if (pressed & KEY_B) {
                    bool has_save_now = (save.progress.total_xp > 0u) || (save.progress.completed_mask != 0u);
                    title_screen_init(&title_state, has_save_now, save.bgm_enabled);
                    screen = SCREEN_TITLE;
                    ui_draw_title(&title_state);
                }
                break;

            case SCREEN_FLASHCARDS:
                if (pressed & KEY_A) {
                    flashcard_flip(&flashcards);
                    audio_sfx_move();
                    ui_draw_flashcard(&flashcards);
                } else if (pressed & (KEY_RIGHT | KEY_R)) {
                    flashcard_next(&flashcards);
                    audio_sfx_move();
                    ui_draw_flashcard(&flashcards);
                } else if (pressed & (KEY_LEFT | KEY_L)) {
                    flashcard_prev(&flashcards);
                    audio_sfx_move();
                    ui_draw_flashcard(&flashcards);
                } else if (pressed & KEY_B) {
                    screen = SCREEN_UNITS;
                    audio_sfx_move();
                    ui_draw_unit_select(&save.progress, selected_unit, mistake_log_count(&save.mistakes));
                }
                break;

            case SCREEN_LESSON:
                if (feedback_state != 0) {
                    if (pressed & (KEY_A | KEY_START | KEY_B)) {
                        const Unit *u = curriculum_get_unit(selected_unit);
                        bool has_next = session_advance(&session, u->phrase_count, &rng, &save.progress);
                        feedback_state = 0;
                        cursor = 0u;
                        if (has_next) {
                            ui_draw_lesson(&session, cursor, feedback_state);
                        } else {
                            gba_sram_save(&save);
                            if (session.status == SESSION_WON) {
                                audio_sfx_win();
                            } else {
                                audio_sfx_fail();
                            }
                            screen = SCREEN_RESULT;
                            ui_draw_result(&session, &save.progress);
                        }
                    }
                } else {
                    if (pressed & KEY_UP) {
                        cursor = (cursor == 0u) ? (uint8_t)(NUM_CHOICES - 1u) : (uint8_t)(cursor - 1u);
                        audio_sfx_move();
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else if (pressed & KEY_DOWN) {
                        cursor = (uint8_t)((cursor + 1u) % NUM_CHOICES);
                        audio_sfx_move();
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else if (pressed & KEY_A) {
                        bool ok = session_submit_answer(&session, cursor, &save.progress);
                        if (ok) {
                            mistake_log_remove(&save.mistakes, session.current_question.unit_index, session.current_question.phrase_index);
                            audio_sfx_correct();
                        } else {
                            mistake_log_add(&save.mistakes, session.current_question.unit_index, session.current_question.phrase_index);
                            audio_sfx_wrong();
                        }
                        feedback_state = ok ? 1 : -1;
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else if (pressed & KEY_B) {
                        screen = SCREEN_UNITS;
                        audio_sfx_move();
                        ui_draw_unit_select(&save.progress, selected_unit, mistake_log_count(&save.mistakes));
                    }
                }
                break;

            case SCREEN_RESULT:
                if (pressed & (KEY_A | KEY_START | KEY_B)) {
                    screen = SCREEN_UNITS;
                    audio_sfx_move();
                    ui_draw_unit_select(&save.progress, selected_unit, mistake_log_count(&save.mistakes));
                }
                break;
        }
    }
}
