#include "gba/ui_renderer.h"
#include "gba/gba_hw.h"
#include "core/curriculum.h"
#include "core/text_codec.h"
#include "assets_gba/font_es_gba.h"
#include "assets_gba/mascot_owl_gba.h"

#define SCREEN_COLS       30u
#define SCREEN_ROWS       20u
#define MAP_STRIDE        32u
#define MASCOT_TILE_BASE  128u
#define FLAG_TILE_BASE    (MASCOT_TILE_BASE + MASCOT_OWL_GBA_TILE_COUNT)

/* GBA 4bpp Palette Banks */
#define PAL_TEXT_DARK     0u /* White bg, dark charcoal text, light gray border */
#define PAL_BRAND_GREEN   1u /* White bg, Duolingo green wordmark/accents */
#define PAL_BTN_PRIMARY   2u /* Duolingo green fill, white text */
#define PAL_BTN_SECONDARY 3u /* White fill, Duolingo sky-blue text, soft gray border */
#define PAL_SPRITE_ART    4u /* Hero owl & Spanish flag palette */

static void put_tile_pal(uint8_t col, uint8_t row, uint16_t tile, uint8_t pal_bank) {
    if (col < MAP_STRIDE && row < SCREEN_ROWS) {
        SCREENBLOCK_28[row * MAP_STRIDE + col] = (uint16_t)((tile & 0x03FFu) | ((uint16_t)(pal_bank & 0x0Fu) << 12));
    }
}

static void put_tile(uint8_t col, uint8_t row, uint16_t tile) {
    put_tile_pal(col, row, tile, PAL_TEXT_DARK);
}

static void clear_screen(void) {
    for (uint16_t i = 0u; i < 32u * 32u; i++) {
        SCREENBLOCK_28[i] = GLYPH_SPACE;
    }
}

static void draw_text_pal(uint8_t col, uint8_t row, const char *utf8, uint8_t pal_bank) {
    uint8_t glyphs[32];
    uint8_t n = text_encode_utf8(utf8, glyphs, 30u);
    for (uint8_t i = 0u; i < n && (col + i) < SCREEN_COLS; i++) {
        put_tile_pal((uint8_t)(col + i), row, glyphs[i], pal_bank);
    }
}

static void draw_text(uint8_t col, uint8_t row, const char *utf8) {
    draw_text_pal(col, row, utf8, PAL_TEXT_DARK);
}

static void draw_uint(uint8_t col, uint8_t row, uint16_t val) {
    char buf[8];
    uint8_t len = 0u;
    if (val == 0u) {
        buf[len++] = '0';
    } else {
        char tmp[8];
        uint8_t t = 0u;
        while (val > 0u && t < 6u) {
            tmp[t++] = (char)('0' + (val % 10u));
            val /= 10u;
        }
        while (t > 0u) {
            buf[len++] = tmp[--t];
        }
    }
    buf[len] = '\0';
    draw_text(col, row, buf);
}

static void draw_mascot_32(uint8_t col, uint8_t row) {
    for (uint8_t ty = 0u; ty < 4u; ty++) {
        for (uint8_t tx = 0u; tx < 4u; tx++) {
            put_tile_pal((uint8_t)(col + tx), (uint8_t)(row + ty),
                         (uint16_t)(MASCOT_TILE_BASE + ty * 4u + tx), PAL_SPRITE_ART);
        }
    }
}

static void draw_spanish_flag(uint8_t col, uint8_t row) {
    put_tile_pal(col, row, FLAG_TILE_BASE + 0u, PAL_SPRITE_ART);
    put_tile_pal((uint8_t)(col + 1u), row, FLAG_TILE_BASE + 1u, PAL_SPRITE_ART);
}

static void draw_button_box(uint8_t start_col, uint8_t width, uint8_t row,
                            const char *label, uint8_t pal_bank, bool selected) {
    for (uint8_t c = 0u; c < width; c++) {
        put_tile_pal((uint8_t)(start_col + c), row, GLYPH_SPACE, pal_bank);
    }
    uint8_t len = text_glyph_len(label);
    uint8_t text_col = (uint8_t)(start_col + (width > len ? (width - len) / 2u : 0u));
    draw_text_pal(text_col, row, label, pal_bank);

    if (selected) {
        put_tile_pal((uint8_t)(start_col + 1u), row, GLYPH_CURSOR, pal_bank);
    }
    /* Subtle top/bottom border on secondary outlined button */
    if (pal_bank == PAL_BTN_SECONDARY) {
        for (uint8_t c = 0u; c < width; c++) {
            put_tile_pal((uint8_t)(start_col + c), (uint8_t)(row - 1u), GLYPH_UI_BORDER_BOT, pal_bank);
            put_tile_pal((uint8_t)(start_col + c), (uint8_t)(row + 1u), GLYPH_UI_BORDER_TOP, pal_bank);
        }
        put_tile_pal((uint8_t)(start_col - 1u), row, GLYPH_UI_BORDER_RIGHT, pal_bank);
        put_tile_pal((uint8_t)(start_col + width), row, GLYPH_UI_BORDER_LEFT, pal_bank);
    }
}

void ui_init(void) {
    /* Shared white backdrop for Duolingo Light Theme */
    const uint16_t white = rgb15(31, 31, 31);
    const uint16_t charcoal = rgb15(9, 9, 9);
    const uint16_t soft_gray = rgb15(25, 25, 25);
    const uint16_t duo_green = rgb15(11, 25, 0);
    const uint16_t duo_lime = rgb15(18, 28, 8);
    const uint16_t duo_blue = rgb15(3, 21, 30);

    /* Bank 0: Default dark charcoal text on white */
    BG_PALETTE[0] = white;
    BG_PALETTE[1] = charcoal;
    BG_PALETTE[2] = soft_gray;

    /* Bank 1: Brand green wordmark on white */
    BG_PALETTE[16 + 0] = white;
    BG_PALETTE[16 + 1] = duo_green;
    BG_PALETTE[16 + 2] = duo_lime;

    /* Bank 2: Primary CTA (Duolingo green fill, white text) */
    BG_PALETTE[32 + 0] = duo_green;
    BG_PALETTE[32 + 1] = white;
    BG_PALETTE[32 + 2] = duo_lime;

    /* Bank 3: Secondary CTA (white fill, sky-blue text, soft gray border) */
    BG_PALETTE[48 + 0] = white;
    BG_PALETTE[48 + 1] = duo_blue;
    BG_PALETTE[48 + 2] = soft_gray;

    /* Bank 4: 32x32 Hero Owl & Spanish Flag */
    BG_PALETTE[64 + 0] = white;              /* bg */
    BG_PALETTE[64 + 1] = duo_green;          /* owl green */
    BG_PALETTE[64 + 2] = duo_lime;           /* highlight lime */
    BG_PALETTE[64 + 3] = rgb15(31, 31, 31);  /* eye white */
    BG_PALETTE[64 + 4] = rgb15(3, 3, 3);     /* pupil/outline */
    BG_PALETTE[64 + 5] = rgb15(31, 20, 2);   /* beak/feet orange */
    BG_PALETTE[64 + 6] = rgb15(29, 30, 25);  /* belly cream */
    BG_PALETTE[64 + 7] = rgb15(28, 3, 4);    /* flag red */
    BG_PALETTE[64 + 8] = rgb15(31, 24, 2);   /* flag gold */

    /* Load 4bpp font tiles into charblock 0 */
    const uint16_t *font16 = (const uint16_t *)font_es_gba_tiles;
    for (uint16_t i = 0u; i < (FONT_ES_GBA_BYTES / 2u); i++) {
        CHARBLOCK_0[i] = font16[i];
    }

    /* Load 4bpp 32x32 mascot tiles right after font */
    const uint16_t *owl16 = (const uint16_t *)mascot_owl_gba_tiles;
    uint16_t owl_offset = (uint16_t)(FONT_ES_GBA_BYTES / 2u);
    for (uint16_t i = 0u; i < (MASCOT_OWL_GBA_BYTES / 2u); i++) {
        CHARBLOCK_0[owl_offset + i] = owl16[i];
    }

    /* Load 4bpp Spanish flag tiles right after mascot */
    const uint16_t *flag16 = (const uint16_t *)spanish_flag_gba_tiles;
    uint16_t flag_offset = (uint16_t)(owl_offset + (MASCOT_OWL_GBA_BYTES / 2u));
    for (uint16_t i = 0u; i < (SPANISH_FLAG_GBA_BYTES / 2u); i++) {
        CHARBLOCK_0[flag_offset + i] = flag16[i];
    }

    clear_screen();
    REG_BG0CNT = (uint16_t)(28u << 8); /* charblock 0, screenblock 28, 4bpp */
    REG_DISPCNT = DISPCNT_MODE0 | DISPCNT_BG0_ON;
}

void ui_draw_title(const TitleScreenState *state) {
    clear_screen();

    /* Brand header wordmark */
    draw_text_pal(10u, 1u, "doblelingo", PAL_BRAND_GREEN);

    /* Centered 32x32 hero owl mascot (4x4 tiles) */
    draw_mascot_32(13u, 3u);

    /* Tagline */
    draw_text_pal(1u, 8u, "The fun way to learn Spanish!", PAL_TEXT_DARK);

    /* Smart 2-button CTA stack */
    draw_button_box(5u, 20u, 11u,
                    title_screen_primary_label(state),
                    PAL_BTN_PRIMARY,
                    state->selected_button == (uint8_t)TITLE_BTN_PRIMARY);

    draw_button_box(5u, 20u, 15u,
                    title_screen_secondary_label(state),
                    PAL_BTN_SECONDARY,
                    state->selected_button == (uint8_t)TITLE_BTN_SECONDARY);

    /* Focused Spanish Footer Bar */
    for (uint8_t c = 0u; c < SCREEN_COLS; c++) {
        put_tile_pal(c, 18u, GLYPH_UI_DIVIDER, PAL_TEXT_DARK);
    }
    draw_spanish_flag(2u, 19u);
    draw_text_pal(5u, 19u, "SPANISH", PAL_TEXT_DARK);
    draw_text_pal(20u, 19u, "A:SELECT", PAL_TEXT_DARK);
}

void ui_draw_unit_select(const PlayerProgress *p, uint8_t selected_unit, uint8_t mistake_count) {
    clear_screen();
    draw_text_pal(1u, 1u, "SELECT UNIT", PAL_BRAND_GREEN);
    draw_text(15u, 1u, "XP:");
    draw_uint(19u, 1u, p->total_xp);

    uint8_t count = curriculum_unit_count();
    for (uint8_t i = 0u; i < count && i < 8u; i++) {
        const Unit *u = curriculum_get_unit(i);
        uint8_t row = (uint8_t)(3u + i * 2u);
        put_tile_pal(1u, row, (i == selected_unit) ? GLYPH_CURSOR : GLYPH_SPACE,
                     (i == selected_unit) ? PAL_BRAND_GREEN : PAL_TEXT_DARK);
        if (progress_is_unit_completed(p, i)) {
            put_tile_pal(2u, row, GLYPH_STAR, PAL_BRAND_GREEN);
        } else if (!progress_is_unit_unlocked(p, i)) {
            put_tile(2u, row, GLYPH_LOCK);
        }
        draw_text(4u, row, u->title);
    }

    draw_text(1u, 18u, "A:QUIZ L:CARDS R:FIX(");
    draw_uint(22u, 18u, mistake_count);
    draw_text(24u, 18u, ")");
}

void ui_draw_lesson(const LessonSession *s, uint8_t cursor, int8_t feedback_state) {
    clear_screen();

    /* Hearts & progress bar */
    for (uint8_t h = 0u; h < STARTING_HEARTS; h++) {
        put_tile_pal((uint8_t)(1u + h), 1u,
                     (h < s->hearts) ? GLYPH_HEART_FULL : GLYPH_HEART_EMPTY,
                     PAL_BRAND_GREEN);
    }
    draw_text(10u, 1u, "Q");
    draw_uint(12u, 1u, (uint16_t)(s->current_index + 1u));
    draw_text(14u, 1u, "/");
    draw_uint(15u, 1u, s->total_questions);

    const Question *q = &s->current_question;
    const Phrase *prompt = curriculum_get_phrase(q->unit_index, q->phrase_index);
    draw_text(2u, 4u, (q->direction == DIR_ES_TO_EN) ? "TRANSLATE ES->EN:" : "TRANSLATE EN->ES:");
    draw_text_pal(2u, 6u, (q->direction == DIR_ES_TO_EN) ? prompt->es : prompt->en, PAL_BRAND_GREEN);

    for (uint8_t c = 0u; c < NUM_CHOICES; c++) {
        const Phrase *ch = curriculum_get_phrase(q->unit_index, q->choice_indices[c]);
        uint8_t row = (uint8_t)(9u + c * 2u);
        put_tile_pal(2u, row, (c == cursor) ? GLYPH_CURSOR : GLYPH_SPACE,
                     (c == cursor) ? PAL_BRAND_GREEN : PAL_TEXT_DARK);
        draw_text(4u, row, (q->direction == DIR_ES_TO_EN) ? ch->en : ch->es);
    }

    if (feedback_state > 0) {
        draw_text_pal(2u, 18u, "CORRECT! PRESS A", PAL_BRAND_GREEN);
    } else if (feedback_state < 0) {
        draw_text(2u, 18u, "WRONG! PRESS A");
    } else {
        draw_text(2u, 18u, "A:ANSWER B:BACK");
    }
}

void ui_draw_flashcard(const FlashcardSession *fs) {
    clear_screen();
    const Unit *u = curriculum_get_unit(fs->unit_index);
    const Phrase *ph = curriculum_get_phrase(fs->unit_index, fs->current_index);

    draw_text_pal(2u, 2u, "FLASHCARDS", PAL_BRAND_GREEN);
    draw_text(2u, 4u, u->title);
    draw_text(2u, 8u, fs->show_back ? "ENGLISH:" : "SPANISH:");
    draw_text(2u, 10u, fs->show_back ? ph->en : ph->es);

    draw_text(2u, 15u, "CARD ");
    draw_uint(7u, 15u, (uint16_t)(fs->current_index + 1u));
    draw_text(9u, 15u, "/");
    draw_uint(10u, 15u, fs->phrase_count);

    draw_text(2u, 18u, "A:FLIP L/R:MOVE B:EXIT");
}

void ui_draw_result(const LessonSession *s, const PlayerProgress *p) {
    clear_screen();
    draw_mascot_32(13u, 2u);
    draw_text_pal(7u, 7u, (s->status == SESSION_WON) ? "LESSON COMPLETE!" : "OUT OF HEARTS!",
                  (s->status == SESSION_WON) ? PAL_BRAND_GREEN : PAL_TEXT_DARK);
    draw_text(7u, 10u, "XP EARNED: ");
    draw_uint(18u, 10u, s->xp_earned);
    draw_text(7u, 12u, "TOTAL XP:  ");
    draw_uint(18u, 12u, p->total_xp);
    draw_text(7u, 14u, "STREAK:    ");
    draw_uint(18u, 14u, p->streak);
    draw_text_pal(6u, 18u, "PRESS A TO CONTINUE", PAL_BRAND_GREEN);
}
