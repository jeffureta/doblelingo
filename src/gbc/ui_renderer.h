#ifndef DOBLELINGO_UI_RENDERER_H
#define DOBLELINGO_UI_RENDERER_H

#include "core/types.h"
#include "core/progress.h"

void ui_init(void);
void ui_draw_title(void);
void ui_draw_unit_select(const PlayerProgress *p, uint8_t selected_unit);
void ui_draw_lesson(const LessonSession *s, uint8_t cursor, int8_t feedback_state);
void ui_draw_result(const LessonSession *s, const PlayerProgress *p);

#endif /* DOBLELINGO_UI_RENDERER_H */
