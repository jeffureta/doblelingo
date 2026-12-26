#include <gb/gb.h>
#include <stdint.h>
#include <stdbool.h>
#include "core/types.h"
#include "core/curriculum.h"
#include "core/quiz_engine.h"
#include "core/progress.h"
#include "gbc/sram_driver.h"
#include "gbc/audio.h"
#include "gbc/ui_renderer.h"

typedef enum {
    SCREEN_TITLE = 0,
    SCREEN_UNITS = 1,
    SCREEN_LESSON = 2,
    SCREEN_RESULT = 3
} GameScreen;

static uint8_t prev_joy = 0u;

static uint8_t read_joy_pressed(void) {
    uint8_t cur = joypad();
    uint8_t pressed = (uint8_t)(cur & (uint8_t)(~prev_joy));
    prev_joy = cur;
    return pressed;
}

int main(void) {
    PlayerProgress progress;
    LessonSession session;
    RngState rng;
    GameScreen screen = SCREEN_TITLE;
    uint8_t selected_unit = 0u;
    uint8_t cursor = 0u;
    uint16_t frame_counter = 0x1337u;
    int8_t feedback_state = 0; /* 0 = answering, 1 = correct, -1 = wrong */

    audio_init();
    ui_init();
    (void)sram_load_progress(&progress);
    rng_seed(&rng, frame_counter);

    ui_draw_title();

    while (1) {
        wait_vbl_done();
        frame_counter++;
        uint8_t pressed = read_joy_pressed();
        if (pressed == 0u) {
            continue;
        }

        switch (screen) {
            case SCREEN_TITLE:
                if (pressed & (J_START | J_A)) {
                    rng_seed(&rng, frame_counter);
                    audio_sfx_correct();
                    screen = SCREEN_UNITS;
                    ui_draw_unit_select(&progress, selected_unit);
                }
                break;

            case SCREEN_UNITS:
                if (pressed & J_UP) {
                    selected_unit = (selected_unit == 0u)
                        ? (uint8_t)(curriculum_unit_count() - 1u)
                        : (uint8_t)(selected_unit - 1u);
                    audio_sfx_move();
                    ui_draw_unit_select(&progress, selected_unit);
                } else if (pressed & J_DOWN) {
                    selected_unit = (uint8_t)((selected_unit + 1u) % curriculum_unit_count());
                    audio_sfx_move();
                    ui_draw_unit_select(&progress, selected_unit);
                } else if (pressed & (J_A | J_START)) {
                    if (progress_is_unit_unlocked(&progress, selected_unit)) {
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
                }
                break;

            case SCREEN_LESSON:
                if (feedback_state != 0) {
                    if (pressed & (J_A | J_START | J_B)) {
                        const Unit *u = curriculum_get_unit(selected_unit);
                        bool has_next = session_advance(&session, u->phrase_count, &rng, &progress);
                        feedback_state = 0;
                        cursor = 0u;
                        if (has_next) {
                            ui_draw_lesson(&session, cursor, feedback_state);
                        } else {
                            sram_save_progress(&progress);
                            if (session.status == SESSION_WON) {
                                audio_sfx_win();
                            } else {
                                audio_sfx_fail();
                            }
                            screen = SCREEN_RESULT;
                            ui_draw_result(&session, &progress);
                        }
                    }
                } else {
                    if (pressed & J_UP) {
                        cursor = (cursor == 0u) ? (uint8_t)(NUM_CHOICES - 1u) : (uint8_t)(cursor - 1u);
                        audio_sfx_move();
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else if (pressed & J_DOWN) {
                        cursor = (uint8_t)((cursor + 1u) % NUM_CHOICES);
                        audio_sfx_move();
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else if (pressed & J_A) {
                        bool ok = session_submit_answer(&session, cursor, &progress);
                        feedback_state = ok ? 1 : -1;
                        if (ok) {
                            audio_sfx_correct();
                        } else {
                            audio_sfx_wrong();
                        }
                        ui_draw_lesson(&session, cursor, feedback_state);
                    } else if (pressed & J_B) {
                        screen = SCREEN_UNITS;
                        audio_sfx_move();
                        ui_draw_unit_select(&progress, selected_unit);
                    }
                }
                break;

            case SCREEN_RESULT:
                if (pressed & (J_A | J_START | J_B)) {
                    screen = SCREEN_UNITS;
                    audio_sfx_move();
                    ui_draw_unit_select(&progress, selected_unit);
                }
                break;
        }
    }
}
