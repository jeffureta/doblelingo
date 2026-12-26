#ifndef DOBLELINGO_QUIZ_ENGINE_H
#define DOBLELINGO_QUIZ_ENGINE_H

#include "core/types.h"

typedef enum {
    DIR_ES_TO_EN = 0,
    DIR_EN_TO_ES = 1
} Direction;

typedef struct {
    uint8_t unit_index;
    uint8_t phrase_index;
    Direction direction;
    uint8_t choice_indices[NUM_CHOICES];
    uint8_t correct_index; /* 0..3 index into choice_indices */
} Question;

typedef struct {
    uint16_t state;
} RngState;

void rng_seed(RngState *rng, uint16_t seed);
uint16_t rng_next(RngState *rng);

void quiz_generate_order(uint8_t count, uint8_t *out_order, RngState *rng);
void quiz_build_question(
    uint8_t unit_index,
    uint8_t phrase_index,
    uint8_t phrase_count,
    Direction direction,
    RngState *rng,
    Question *out_question
);
bool quiz_check_answer(const Question *q, uint8_t selected_choice);

#endif /* DOBLELINGO_QUIZ_ENGINE_H */
