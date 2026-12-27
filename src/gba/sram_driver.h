#ifndef DOBLELINGO_GBA_SRAM_DRIVER_H
#define DOBLELINGO_GBA_SRAM_DRIVER_H

#include <stdbool.h>
#include "core/save_codec.h"

void gba_sram_save(const SaveDataV2 *data);
bool gba_sram_load(SaveDataV2 *out_data);

#endif /* DOBLELINGO_GBA_SRAM_DRIVER_H */
