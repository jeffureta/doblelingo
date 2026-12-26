#ifndef DOBLELINGO_CURRICULUM_H
#define DOBLELINGO_CURRICULUM_H

#include "core/types.h"

typedef struct {
    const char *es;
    const char *en;
} Phrase;

typedef struct {
    const char *title;
    uint8_t phrase_count;
    const Phrase *phrases;
} Unit;

uint8_t curriculum_unit_count(void);
const Unit *curriculum_get_unit(uint8_t unit_index);
const Phrase *curriculum_get_phrase(uint8_t unit_index, uint8_t phrase_index);

#endif /* DOBLELINGO_CURRICULUM_H */
