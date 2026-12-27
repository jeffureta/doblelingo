#include "core/flashcard.h"

void flashcard_start(FlashcardSession *fs, uint8_t unit_index, uint8_t phrase_count) {
    fs->unit_index = unit_index;
    fs->phrase_count = phrase_count;
    fs->current_index = 0u;
    fs->show_back = false;
}

void flashcard_flip(FlashcardSession *fs) {
    fs->show_back = !fs->show_back;
}

void flashcard_next(FlashcardSession *fs) {
    if (fs->phrase_count == 0u) {
        return;
    }
    fs->current_index = (uint8_t)((fs->current_index + 1u) % fs->phrase_count);
    fs->show_back = false;
}

void flashcard_prev(FlashcardSession *fs) {
    if (fs->phrase_count == 0u) {
        return;
    }
    if (fs->current_index == 0u) {
        fs->current_index = (uint8_t)(fs->phrase_count - 1u);
    } else {
        fs->current_index--;
    }
    fs->show_back = false;
}
