#ifndef DOBLELINGO_SRAM_DRIVER_H
#define DOBLELINGO_SRAM_DRIVER_H

#include "core/progress.h"

bool sram_load_progress(PlayerProgress *out_p);
void sram_save_progress(const PlayerProgress *p);

#endif /* DOBLELINGO_SRAM_DRIVER_H */
