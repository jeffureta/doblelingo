#ifndef DOBLELINGO_PROGRESS_H
#define DOBLELINGO_PROGRESS_H

#include "core/types.h"
#include "core/quiz_engine.h"

typedef enum {
    SESSION_ACTIVE = 0,
    SESSION_WON    = 1,
    SESSION_FAILED = 2
} SessionStatus;

typedef struct {
    uint16_t total_xp;
    uint16_t streak;
    uint8_t unlocked_mask;  /* bit i = unit i unlocked */
    uint8_t completed_mask; /* bit i = unit i completed */
} PlayerProgress;

typedef struct {
    uint8_t unit_index;
    uint8_t total_questions;
    uint8_t current_index;
    uint8_t hearts;
    uint8_t correct_count;
    uint16_t xp_earned;
    SessionStatus status;
    uint8_t order[MAX_PHRASES_PER_UNIT];
    Question current_question;
} LessonSession;

void progress_init_default(PlayerProgress *p);
bool progress_is_unit_unlocked(const PlayerProgress *p, uint8_t unit_index);
bool progress_is_unit_completed(const PlayerProgress *p, uint8_t unit_index);

void session_start(
    LessonSession *s,
    uint8_t unit_index,
    uint8_t phrase_count,
    RngState *rng
);

/* Submits an answer for the current question.
 * Returns true if correct, false if wrong. */
bool session_submit_answer(
    LessonSession *s,
    uint8_t selected_choice,
    PlayerProgress *p
);

/* Advances to the next question or finalizes the session.
 * Returns true if another question was loaded, false if session ended. */
bool session_advance(
    LessonSession *s,
    uint8_t phrase_count,
    RngState *rng,
    PlayerProgress *p
);

#endif /* DOBLELINGO_PROGRESS_H */
