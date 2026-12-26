#include "core/progress.h"

void progress_init_default(PlayerProgress *p) {
    p->total_xp = 0u;
    p->streak = 0u;
    p->unlocked_mask = 0x01u; /* Unit 0 unlocked by default */
    p->completed_mask = 0x00u;
}

bool progress_is_unit_unlocked(const PlayerProgress *p, uint8_t unit_index) {
    if (unit_index >= NUM_UNITS) {
        return false;
    }
    return (p->unlocked_mask & (uint8_t)(1u << unit_index)) != 0u;
}

bool progress_is_unit_completed(const PlayerProgress *p, uint8_t unit_index) {
    if (unit_index >= NUM_UNITS) {
        return false;
    }
    return (p->completed_mask & (uint8_t)(1u << unit_index)) != 0u;
}

static void load_current_question(LessonSession *s, uint8_t phrase_count, RngState *rng) {
    Direction dir = (s->current_index % 2u == 0u) ? DIR_ES_TO_EN : DIR_EN_TO_ES;
    quiz_build_question(
        s->unit_index,
        s->order[s->current_index],
        phrase_count,
        dir,
        rng,
        &s->current_question
    );
}

void session_start(
    LessonSession *s,
    uint8_t unit_index,
    uint8_t phrase_count,
    RngState *rng
) {
    if (phrase_count > MAX_PHRASES_PER_UNIT) {
        phrase_count = MAX_PHRASES_PER_UNIT;
    }
    s->unit_index = unit_index;
    s->total_questions = phrase_count;
    s->current_index = 0u;
    s->hearts = STARTING_HEARTS;
    s->correct_count = 0u;
    s->xp_earned = 0u;
    s->status = SESSION_ACTIVE;

    quiz_generate_order(phrase_count, s->order, rng);
    load_current_question(s, phrase_count, rng);
}

bool session_submit_answer(
    LessonSession *s,
    uint8_t selected_choice,
    PlayerProgress *p
) {
    if (s->status != SESSION_ACTIVE) {
        return false;
    }
    if (quiz_check_answer(&s->current_question, selected_choice)) {
        s->correct_count++;
        s->xp_earned = (uint16_t)(s->xp_earned + XP_PER_CORRECT);
        p->total_xp = (uint16_t)(p->total_xp + XP_PER_CORRECT);
        return true;
    }
    if (s->hearts > 0u) {
        s->hearts--;
    }
    if (s->hearts == 0u) {
        s->status = SESSION_FAILED;
    }
    return false;
}

bool session_advance(
    LessonSession *s,
    uint8_t phrase_count,
    RngState *rng,
    PlayerProgress *p
) {
    if (s->status != SESSION_ACTIVE) {
        return false;
    }
    s->current_index++;
    if (s->current_index >= s->total_questions) {
        s->status = SESSION_WON;
        s->xp_earned = (uint16_t)(s->xp_earned + XP_LESSON_BONUS);
        p->total_xp = (uint16_t)(p->total_xp + XP_LESSON_BONUS);
        p->streak = (uint16_t)(p->streak + 1u);
        p->completed_mask |= (uint8_t)(1u << s->unit_index);
        if ((uint8_t)(s->unit_index + 1u) < NUM_UNITS) {
            p->unlocked_mask |= (uint8_t)(1u << (s->unit_index + 1u));
        }
        return false;
    }
    load_current_question(s, phrase_count, rng);
    return true;
}
