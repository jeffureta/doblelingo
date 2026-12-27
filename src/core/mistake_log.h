#ifndef DOBLELINGO_MISTAKE_LOG_H
#define DOBLELINGO_MISTAKE_LOG_H

#include "core/types.h"

typedef struct {
    uint8_t unit_index;
    uint8_t phrase_index;
} MistakeEntry;

typedef struct {
    uint8_t count;
    MistakeEntry entries[MAX_MISTAKES];
} MistakeLog;

void mistake_log_init(MistakeLog *log);
void mistake_log_add(MistakeLog *log, uint8_t unit_index, uint8_t phrase_index);
bool mistake_log_remove(MistakeLog *log, uint8_t unit_index, uint8_t phrase_index);
uint8_t mistake_log_count(const MistakeLog *log);
const MistakeEntry *mistake_log_get(const MistakeLog *log, uint8_t index);

#endif /* DOBLELINGO_MISTAKE_LOG_H */
