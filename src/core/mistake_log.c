#include "core/mistake_log.h"

void mistake_log_init(MistakeLog *log) {
    log->count = 0u;
    for (uint8_t i = 0u; i < MAX_MISTAKES; i++) {
        log->entries[i].unit_index = 0u;
        log->entries[i].phrase_index = 0u;
    }
}

void mistake_log_add(MistakeLog *log, uint8_t unit_index, uint8_t phrase_index) {
    /* Deduplicate existing entries */
    for (uint8_t i = 0u; i < log->count; i++) {
        if (log->entries[i].unit_index == unit_index &&
            log->entries[i].phrase_index == phrase_index) {
            return;
        }
    }
    if (log->count < MAX_MISTAKES) {
        log->entries[log->count].unit_index = unit_index;
        log->entries[log->count].phrase_index = phrase_index;
        log->count++;
    } else {
        /* Shift oldest out (FIFO eviction) */
        for (uint8_t i = 1u; i < MAX_MISTAKES; i++) {
            log->entries[i - 1u] = log->entries[i];
        }
        log->entries[MAX_MISTAKES - 1u].unit_index = unit_index;
        log->entries[MAX_MISTAKES - 1u].phrase_index = phrase_index;
    }
}

bool mistake_log_remove(MistakeLog *log, uint8_t unit_index, uint8_t phrase_index) {
    for (uint8_t i = 0u; i < log->count; i++) {
        if (log->entries[i].unit_index == unit_index &&
            log->entries[i].phrase_index == phrase_index) {
            for (uint8_t j = (uint8_t)(i + 1u); j < log->count; j++) {
                log->entries[j - 1u] = log->entries[j];
            }
            log->count--;
            return true;
        }
    }
    return false;
}

uint8_t mistake_log_count(const MistakeLog *log) {
    return log->count;
}

const MistakeEntry *mistake_log_get(const MistakeLog *log, uint8_t index) {
    if (index >= log->count) {
        return NULL;
    }
    return &log->entries[index];
}
