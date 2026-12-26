#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include "gbc/ui_renderer.h"
#include "core/text_codec.h"
#include "core/curriculum.h"
#include "assets/font_es.h"
#include "assets/mascot_owl.h"

#define SCREEN_W 20u
#define SCREEN_H 18u

#define PAL_DEFAULT 0u
#define PAL_HEADER  1u
#define PAL_CORRECT 2u
#define PAL_WRONG   3u
#define PAL_OWL     4u

#define OWL_TILE_BASE 0x80u

static const palette_color_t BG_PALETTES[] = {
    /* PAL 0: Default white card with dark charcoal text */
    RGB_WHITE, RGB8(220, 220, 220), RGB8(100, 100, 100), RGB8(32, 32, 32),
    /* PAL 1: Duo green header with white text */
    RGB8(88, 204, 2), RGB8(70, 163, 2), RGB8(255, 215, 0), RGB_WHITE,
    /* PAL 2: Correct answer green */
    RGB8(215, 255, 184), RGB8(88, 204, 2), RGB8(70, 163, 2), RGB8(32, 96, 0),
    /* PAL 3: Wrong answer red */
    RGB8(255, 223, 224), RGB8(255, 75, 75), RGB8(234, 43, 43), RGB8(130, 0, 0),
    /* PAL 4: Owl mascot (white, lime green, dark green, dark outline) */
    RGB_WHITE, RGB8(88, 204, 2), RGB8(70, 163, 2), RGB8(24, 54, 12),
};

static void set_tile_pal(uint8_t x, uint8_t y, uint8_t tile, uint8_t pal) {
    VBK_REG = 1u;
    set_bkg_tile_xy(x, y, pal);
    VBK_REG = 0u;
    set_bkg_tile_xy(x, y, tile);
}

static void clear_screen(uint8_t pal) {
    for (uint8_t y = 0u; y < SCREEN_H; y++) {
        for (uint8_t x = 0u; x < SCREEN_W; x++) {
            set_tile_pal(x, y, GLYPH_SPACE, pal);
        }
    }
}

static void draw_bar(uint8_t y, uint8_t pal) {
    for (uint8_t x = 0u; x < SCREEN_W; x++) {
        set_tile_pal(x, y, GLYPH_SPACE, pal);
    }
}

static void draw_text_at(uint8_t x, uint8_t y, const char *utf8, uint8_t pal) {
    uint8_t glyphs[SCREEN_W];
    uint8_t len = text_encode_utf8(utf8, glyphs, (uint8_t)(SCREEN_W - x));
    for (uint8_t i = 0u; i < len; i++) {
        set_tile_pal((uint8_t)(x + i), y, glyphs[i], pal);
    }
}

static void draw_uint_at(uint8_t x, uint8_t y, uint16_t val, uint8_t pal) {
    char buf[6];
    uint8_t len = 0u;
    if (val == 0u) {
        buf[0] = '0';
        buf[1] = '\0';
    } else {
        char rev[6];
        uint8_t r = 0u;
        while (val > 0u && r < 5u) {
            rev[r++] = (char)('0' + (val % 10u));
            val /= 10u;
        }
        while (r > 0u) {
            buf[len++] = rev[--r];
        }
        buf[len] = '\0';
    }
    draw_text_at(x, y, buf, pal);
}

static void draw_owl(uint8_t x0, uint8_t y0) {
    uint8_t idx = OWL_TILE_BASE;
    for (uint8_t ty = 0u; ty < 4u; ty++) {
        for (uint8_t tx = 0u; tx < 4u; tx++) {
            set_tile_pal((uint8_t)(x0 + tx), (uint8_t)(y0 + ty), idx++, PAL_OWL);
        }
    }
}

void ui_init(void) {
    DISPLAY_OFF;
    set_bkg_palette(0u, 5u, BG_PALETTES);
    set_bkg_data(0u, FONT_ES_TILE_COUNT, FONT_ES_TILES);
    set_bkg_data(OWL_TILE_BASE, MASCOT_OWL_TILE_COUNT, MASCOT_OWL_TILES);
    SHOW_BKG;
    DISPLAY_ON;
}

void ui_draw_title(void) {
    clear_screen(PAL_DEFAULT);
    draw_bar(0u, PAL_HEADER);
    draw_bar(1u, PAL_HEADER);
    draw_bar(2u, PAL_HEADER);
    draw_text_at(5u, 1u, "DOBLELINGO", PAL_HEADER);

    draw_owl(8u, 5u);

    draw_text_at(2u, 10u, "Spanish for EN", PAL_DEFAULT);
    draw_text_at(4u, 11u, "GBC Edition", PAL_DEFAULT);
    draw_text_at(3u, 14u, "Press START / A", PAL_CORRECT);
    draw_text_at(7u, 16u, "v1.0", PAL_DEFAULT);
}

void ui_draw_unit_select(const PlayerProgress *p, uint8_t selected_unit) {
    clear_screen(PAL_DEFAULT);
    draw_bar(0u, PAL_HEADER);
    draw_text_at(1u, 0u, "XP:", PAL_HEADER);
    draw_uint_at(4u, 0u, p->total_xp, PAL_HEADER);
    draw_text_at(11u, 0u, "STK:", PAL_HEADER);
    draw_uint_at(15u, 0u, p->streak, PAL_HEADER);

    draw_text_at(3u, 2u, "Choose a Unit:", PAL_DEFAULT);

    for (uint8_t i = 0u; i < curriculum_unit_count(); i++) {
        uint8_t y = (uint8_t)(5u + i * 2u);
        const Unit *u = curriculum_get_unit(i);
        bool unlocked = progress_is_unit_unlocked(p, i);
        bool completed = progress_is_unit_completed(p, i);
        uint8_t pal = (i == selected_unit) ? PAL_CORRECT : PAL_DEFAULT;

        draw_bar(y, pal);
        if (i == selected_unit) {
            set_tile_pal(1u, y, GLYPH_CURSOR, pal);
        }
        draw_text_at(3u, y, u->title, pal);
        if (completed) {
            set_tile_pal(17u, y, GLYPH_STAR, pal);
        } else if (!unlocked) {
            set_tile_pal(17u, y, GLYPH_LOCK, pal);
        }
    }

    draw_text_at(2u, 15u, "UP/DN:Move A:Play", PAL_DEFAULT);
}

void ui_draw_lesson(const LessonSession *s, uint8_t cursor, int8_t feedback_state) {
    clear_screen(PAL_DEFAULT);

    /* Top HUD: progress bar + hearts */
    draw_bar(0u, PAL_HEADER);
    for (uint8_t i = 0u; i < 8u; i++) {
        uint8_t filled = (uint8_t)((uint16_t)s->current_index * 8u / s->total_questions);
        uint8_t tile = (i < filled) ? GLYPH_BAR_FULL : GLYPH_BAR_EMPTY;
        set_tile_pal((uint8_t)(1u + i), 0u, tile, PAL_HEADER);
    }
    for (uint8_t h = 0u; h < STARTING_HEARTS; h++) {
        uint8_t tile = (h < s->hearts) ? GLYPH_HEART_FULL : GLYPH_HEART_EMPTY;
        uint8_t hpal = (h < s->hearts) ? PAL_WRONG : PAL_HEADER;
        set_tile_pal((uint8_t)(15u + h), 0u, tile, hpal);
    }

    const Question *q = &s->current_question;
    const Phrase *prompt_ph = curriculum_get_phrase(q->unit_index, q->phrase_index);
    const char *dir_label = (q->direction == DIR_ES_TO_EN)
        ? "ES -> EN:"
        : "EN -> ES:";
    const char *prompt_txt = (q->direction == DIR_ES_TO_EN)
        ? prompt_ph->es
        : prompt_ph->en;

    draw_text_at(2u, 2u, dir_label, PAL_DEFAULT);
    draw_text_at(2u, 4u, prompt_txt, PAL_CORRECT);

    for (uint8_t i = 0u; i < NUM_CHOICES; i++) {
        uint8_t y = (uint8_t)(7u + i * 2u);
        const Phrase *cph = curriculum_get_phrase(q->unit_index, q->choice_indices[i]);
        const char *ctxt = (q->direction == DIR_ES_TO_EN) ? cph->en : cph->es;
        uint8_t pal = PAL_DEFAULT;

        if (feedback_state != 0) {
            if (i == q->correct_index) {
                pal = PAL_CORRECT;
            } else if (i == cursor && feedback_state < 0) {
                pal = PAL_WRONG;
            }
        } else if (i == cursor) {
            pal = PAL_CORRECT;
        }

        draw_bar(y, pal);
        if (i == cursor) {
            set_tile_pal(1u, y, GLYPH_CURSOR, pal);
        }
        draw_text_at(3u, y, ctxt, pal);
    }

    if (feedback_state > 0) {
        draw_bar(16u, PAL_CORRECT);
        draw_text_at(2u, 16u, "Correct! +10 XP", PAL_CORRECT);
    } else if (feedback_state < 0) {
        draw_bar(16u, PAL_WRONG);
        draw_text_at(2u, 16u, "Oops! -1 Heart", PAL_WRONG);
    } else {
        draw_text_at(2u, 16u, "A:Select  B:Back", PAL_DEFAULT);
    }
}

void ui_draw_result(const LessonSession *s, const PlayerProgress *p) {
    bool won = (s->status == SESSION_WON);
    clear_screen(PAL_DEFAULT);
    draw_bar(0u, won ? PAL_HEADER : PAL_WRONG);
    draw_text_at(won ? 3u : 4u, 0u, won ? "LESSON CLEAR!" : "OUT OF HEARTS", won ? PAL_HEADER : PAL_WRONG);

    draw_owl(8u, 3u);

    draw_text_at(3u, 9u,  "Earned XP:", PAL_DEFAULT);
    draw_uint_at(14u, 9u, s->xp_earned, PAL_CORRECT);
    draw_text_at(3u, 11u, "Total XP:", PAL_DEFAULT);
    draw_uint_at(14u, 11u, p->total_xp, PAL_DEFAULT);
    draw_text_at(3u, 13u, "Streak:", PAL_DEFAULT);
    draw_uint_at(14u, 13u, p->streak, PAL_DEFAULT);

    draw_text_at(3u, 16u, "Press A / START", PAL_CORRECT);
}
