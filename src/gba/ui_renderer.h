#ifndef DOBLELINGO_GBA_UI_RENDERER_H
#define DOBLELINGO_GBA_UI_RENDERER_H

#include <stdint.h>
#include <stdbool.h>
#include "core/progress.h"
#include "core/flashcard.h"
#include "core/mistake_log.h"
#include "core/title_screen.h"

void ui_init(void);
void ui_draw_title(const TitleScreenState *state);
void ui_draw_unit_select(const PlayerProgress *p, uint8_t selected_unit, uint8_t mistake_count);
void ui_draw_lesson(const LessonSession *s, uint8_t cursor, int8_t feedback_state);
void ui_draw_flashcard(const FlashcardSession *fs);
void ui_draw_result(const LessonSession *s, const PlayerProgress *p);

#endif /* DOBLELINGO_GBA_UI_RENDERER_H */
