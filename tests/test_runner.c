#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#include "core/types.h"
#include "core/text_codec.h"
#include "core/curriculum.h"
#include "core/quiz_engine.h"
#include "core/progress.h"
#include "core/save_codec.h"

static int g_passed = 0;
static int g_failed = 0;

#define ASSERT_TRUE(cond, msg) do { \
    if (!(cond)) { \
        printf("FAIL: %s (%s:%d)\n", msg, __FILE__, __LINE__); \
        g_failed++; \
        return; \
    } \
} while (0)

#define ASSERT_EQ(a, b, msg) do { \
    if ((a) != (b)) { \
        printf("FAIL: %s (got %ld, expected %ld) (%s:%d)\n", msg, (long)(a), (long)(b), __FILE__, __LINE__); \
        g_failed++; \
        return; \
    } \
} while (0)

static void test_text_codec_ascii_and_spanish(void) {
    uint8_t out[32];
    const char *s = "¿Niño? ¡Sí!";
    uint8_t n = text_encode_utf8(s, out, 32);

    ASSERT_EQ(n, 11, "glyph count for ¿Niño? ¡Sí!");
    ASSERT_EQ(text_glyph_len(s), 11, "text_glyph_len matches encoded count");
    ASSERT_EQ(out[0], GLYPH_INV_QUESTION, "¿ glyph");
    ASSERT_EQ(out[1], (uint8_t)('N' - 0x20), "N glyph");
    ASSERT_EQ(out[2], (uint8_t)('i' - 0x20), "i glyph");
    ASSERT_EQ(out[3], GLYPH_NTILDE_LOWER, "ñ glyph");
    ASSERT_EQ(out[4], (uint8_t)('o' - 0x20), "o glyph");
    ASSERT_EQ(out[5], (uint8_t)('?' - 0x20), "? glyph");
    ASSERT_EQ(out[6], GLYPH_SPACE, "space glyph");
    ASSERT_EQ(out[7], GLYPH_INV_EXCLAM, "¡ glyph");
    ASSERT_EQ(out[8], (uint8_t)('S' - 0x20), "S glyph");
    ASSERT_EQ(out[9], GLYPH_I_ACUTE, "í glyph");
    ASSERT_EQ(out[10], (uint8_t)('!' - 0x20), "! glyph");
    g_passed++;
}

static void test_text_codec_all_accents_and_bounds(void) {
    uint8_t out[4];
    uint8_t n = text_encode_utf8("áéíóúÑ", out, 4);
    ASSERT_EQ(n, 4, "truncates to max_out");
    ASSERT_EQ(out[0], GLYPH_A_ACUTE, "á");
    ASSERT_EQ(out[1], GLYPH_E_ACUTE, "é");
    ASSERT_EQ(out[2], GLYPH_I_ACUTE, "í");
    ASSERT_EQ(out[3], GLYPH_O_ACUTE, "ó");

    uint8_t out2[8];
    uint8_t n2 = text_encode_utf8("úÑ", out2, 8);
    ASSERT_EQ(n2, 2, "2 glyphs");
    ASSERT_EQ(out2[0], GLYPH_U_ACUTE, "ú");
    ASSERT_EQ(out2[1], GLYPH_NTILDE_UPPER, "Ñ");
    g_passed++;
}

static void test_curriculum_integrity(void) {
    ASSERT_EQ(curriculum_unit_count(), NUM_UNITS, "4 units in v1");
    for (uint8_t u = 0; u < curriculum_unit_count(); u++) {
        const Unit *unit = curriculum_get_unit(u);
        ASSERT_TRUE(unit != NULL, "unit not NULL");
        ASSERT_TRUE(unit->phrase_count >= 8 && unit->phrase_count <= MAX_PHRASES_PER_UNIT,
                    "unit has 8..10 phrases");
        for (uint8_t i = 0; i < unit->phrase_count; i++) {
            const Phrase *ph = curriculum_get_phrase(u, i);
            ASSERT_TRUE(ph != NULL && ph->es != NULL && ph->en != NULL, "phrase non-null");
            uint8_t len_es = text_glyph_len(ph->es);
            uint8_t len_en = text_glyph_len(ph->en);
            ASSERT_TRUE(len_es > 0 && len_es <= MAX_PHRASE_LEN, "es length fits screen");
            ASSERT_TRUE(len_en > 0 && len_en <= MAX_PHRASE_LEN, "en length fits screen");
        }
    }
    ASSERT_TRUE(curriculum_get_unit(NUM_UNITS) == NULL, "out-of-range unit returns NULL");
    g_passed++;
}

static void test_quiz_engine_unique_choices(void) {
    RngState rng;
    rng_seed(&rng, 0x1234u);
    for (uint8_t p = 0; p < 9; p++) {
        Question q;
        Direction dir = (p % 2 == 0) ? DIR_ES_TO_EN : DIR_EN_TO_ES;
        quiz_build_question(0, p, 9, dir, &rng, &q);
        ASSERT_TRUE(q.correct_index < NUM_CHOICES, "correct_index in range");
        ASSERT_EQ(q.choice_indices[q.correct_index], p, "correct choice matches phrase");
        ASSERT_TRUE(quiz_check_answer(&q, q.correct_index), "quiz_check_answer true for correct");
        ASSERT_TRUE(!quiz_check_answer(&q, (uint8_t)((q.correct_index + 1u) % NUM_CHOICES)),
                    "quiz_check_answer false for wrong");
        for (uint8_t i = 0; i < NUM_CHOICES; i++) {
            ASSERT_TRUE(q.choice_indices[i] < 9, "choice in phrase range");
            for (uint8_t j = (uint8_t)(i + 1u); j < NUM_CHOICES; j++) {
                ASSERT_TRUE(q.choice_indices[i] != q.choice_indices[j], "choices are unique");
            }
        }
    }
    g_passed++;
}

static void test_progress_hearts_and_unlock(void) {
    PlayerProgress p;
    progress_init_default(&p);
    ASSERT_EQ(p.total_xp, 0, "default XP 0");
    ASSERT_EQ(p.streak, 0, "default streak 0");
    ASSERT_TRUE(progress_is_unit_unlocked(&p, 0), "unit 0 unlocked");
    ASSERT_TRUE(!progress_is_unit_unlocked(&p, 1), "unit 1 locked");

    RngState rng;
    rng_seed(&rng, 0xBEEFu);
    LessonSession s;
    session_start(&s, 0, 8, &rng);
    ASSERT_EQ(s.hearts, STARTING_HEARTS, "starts with 3 hearts");
    ASSERT_EQ(s.status, SESSION_ACTIVE, "active status");

    /* Wrong answer deducts heart */
    uint8_t wrong = (uint8_t)((s.current_question.correct_index + 1u) % NUM_CHOICES);
    ASSERT_TRUE(!session_submit_answer(&s, wrong, &p), "wrong returns false");
    ASSERT_EQ(s.hearts, 2, "heart decremented");

    /* Complete remaining 8 questions correctly */
    for (uint8_t i = 0; i < 8; i++) {
        uint8_t correct = s.current_question.correct_index;
        ASSERT_TRUE(session_submit_answer(&s, correct, &p), "correct returns true");
        session_advance(&s, 8, &rng, &p);
    }
    ASSERT_EQ(s.status, SESSION_WON, "lesson won");
    ASSERT_EQ(p.total_xp, 8 * XP_PER_CORRECT + XP_LESSON_BONUS, "XP awarded");
    ASSERT_EQ(p.streak, 1, "streak incremented");
    ASSERT_TRUE(progress_is_unit_completed(&p, 0), "unit 0 completed");
    ASSERT_TRUE(progress_is_unit_unlocked(&p, 1), "unit 1 unlocked");
    g_passed++;
}

static void test_progress_fail_at_zero_hearts(void) {
    PlayerProgress p;
    progress_init_default(&p);
    RngState rng;
    rng_seed(&rng, 0xCAFEu);
    LessonSession s;
    session_start(&s, 0, 8, &rng);

    for (uint8_t i = 0; i < STARTING_HEARTS; i++) {
        uint8_t wrong = (uint8_t)((s.current_question.correct_index + 1u) % NUM_CHOICES);
        session_submit_answer(&s, wrong, &p);
        session_advance(&s, 8, &rng, &p);
    }
    ASSERT_EQ(s.hearts, 0, "0 hearts remaining");
    ASSERT_EQ(s.status, SESSION_FAILED, "session failed");
    ASSERT_TRUE(!progress_is_unit_unlocked(&p, 1), "unit 1 stays locked on fail");
    g_passed++;
}

static void test_save_codec_roundtrip_and_corruption(void) {
    PlayerProgress src, dst;
    progress_init_default(&src);
    src.total_xp = 340u;
    src.streak = 5u;
    src.unlocked_mask = 0x07u;
    src.completed_mask = 0x03u;

    uint8_t buf[SAVE_SIZE];
    save_encode(&src, buf);
    ASSERT_TRUE(save_decode(buf, &dst), "valid buffer decodes");
    ASSERT_EQ(dst.total_xp, 340u, "total_xp roundtrip");
    ASSERT_EQ(dst.streak, 5u, "streak roundtrip");
    ASSERT_EQ(dst.unlocked_mask, 0x07u, "unlocked_mask roundtrip");
    ASSERT_EQ(dst.completed_mask, 0x03u, "completed_mask roundtrip");

    /* Corrupt a byte */
    buf[6] ^= 0xFFu;
    ASSERT_TRUE(!save_decode(buf, &dst), "corrupt checksum rejected");
    ASSERT_EQ(dst.total_xp, 0u, "falls back to default XP");
    ASSERT_TRUE(progress_is_unit_unlocked(&dst, 0), "falls back to unit 0 unlocked");
    ASSERT_TRUE(!progress_is_unit_unlocked(&dst, 1), "falls back to unit 1 locked");
    g_passed++;
}

typedef struct {
    const char *name;
    void (*fn)(void);
} TestCase;

int main(int argc, char **argv) {
    const char *filter = (argc > 1) ? argv[1] : NULL;
    static const TestCase tests[] = {
        { "test_text_codec_ascii_and_spanish", test_text_codec_ascii_and_spanish },
        { "test_text_codec_all_accents_and_bounds", test_text_codec_all_accents_and_bounds },
        { "test_curriculum_integrity", test_curriculum_integrity },
        { "test_quiz_engine_unique_choices", test_quiz_engine_unique_choices },
        { "test_progress_hearts_and_unlock", test_progress_hearts_and_unlock },
        { "test_progress_fail_at_zero_hearts", test_progress_fail_at_zero_hearts },
        { "test_save_codec_roundtrip_and_corruption", test_save_codec_roundtrip_and_corruption }
    };
    size_t count = sizeof(tests) / sizeof(tests[0]);
    for (size_t i = 0; i < count; i++) {
        if (filter && strstr(tests[i].name, filter) == NULL) {
            continue;
        }
        tests[i].fn();
    }
    printf("Tests: %d passed, %d failed\n", g_passed, g_failed);
    return (g_failed == 0) ? 0 : 1;
}
