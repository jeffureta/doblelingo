#include "core/quiz_engine.h"

void rng_seed(RngState *rng, uint16_t seed) {
    rng->state = (seed == 0u) ? 0xACE1u : seed;
}

uint16_t rng_next(RngState *rng) {
    uint16_t x = rng->state;
    x ^= (uint16_t)(x << 7);
    x ^= (uint16_t)(x >> 9);
    x ^= (uint16_t)(x << 8);
    rng->state = (x == 0u) ? 0xACE1u : x;
    return rng->state;
}

void quiz_generate_order(uint8_t count, uint8_t *out_order, RngState *rng) {
    uint8_t i;
    for (i = 0u; i < count; i++) {
        out_order[i] = i;
    }
    for (i = count; i > 1u; i--) {
        uint8_t j = (uint8_t)(rng_next(rng) % i);
        uint8_t tmp = out_order[i - 1u];
        out_order[i - 1u] = out_order[j];
        out_order[j] = tmp;
    }
}

static bool contains_index(const uint8_t *arr, uint8_t len, uint8_t val) {
    for (uint8_t i = 0u; i < len; i++) {
        if (arr[i] == val) {
            return true;
        }
    }
    return false;
}

void quiz_build_question(
    uint8_t unit_index,
    uint8_t phrase_index,
    uint8_t phrase_count,
    Direction direction,
    RngState *rng,
    Question *out_question
) {
    out_question->unit_index = unit_index;
    out_question->phrase_index = phrase_index;
    out_question->direction = direction;

    uint8_t used[NUM_CHOICES];
    used[0] = phrase_index;
    uint8_t filled = 1u;

    while (filled < NUM_CHOICES) {
        uint8_t cand = (uint8_t)(rng_next(rng) % phrase_count);
        if (!contains_index(used, filled, cand)) {
            used[filled++] = cand;
        }
    }

    /* Shuffle the 4 choices */
    for (uint8_t i = NUM_CHOICES; i > 1u; i--) {
        uint8_t j = (uint8_t)(rng_next(rng) % i);
        uint8_t tmp = used[i - 1u];
        used[i - 1u] = used[j];
        used[j] = tmp;
    }

    out_question->correct_index = 0u;
    for (uint8_t i = 0u; i < NUM_CHOICES; i++) {
        out_question->choice_indices[i] = used[i];
        if (used[i] == phrase_index) {
            out_question->correct_index = i;
        }
    }
}

bool quiz_check_answer(const Question *q, uint8_t selected_choice) {
    return (q != NULL) && (selected_choice == q->correct_index);
}
