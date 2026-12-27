#ifndef DOBLELINGO_FLASHCARD_H
#define DOBLELINGO_FLASHCARD_H

#include "core/types.h"

typedef struct {
    uint8_t unit_index;
    uint8_t phrase_count;
    uint8_t current_index;
    bool show_back; /* false = Spanish front, true = English back */
} FlashcardSession;

void flashcard_start(FlashcardSession *fs, uint8_t unit_index, uint8_t phrase_count);
void flashcard_flip(FlashcardSession *fs);
void flashcard_next(FlashcardSession *fs);
void flashcard_prev(FlashcardSession *fs);

#endif /* DOBLELINGO_FLASHCARD_H */
