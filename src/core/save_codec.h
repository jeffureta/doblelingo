#ifndef DOBLELINGO_SAVE_CODEC_H
#define DOBLELINGO_SAVE_CODEC_H

#include "core/types.h"
#include "core/progress.h"

#define SAVE_MAGIC_0 'D'
#define SAVE_MAGIC_1 'B'
#define SAVE_MAGIC_2 'L'
#define SAVE_MAGIC_3 'G'
#define SAVE_VERSION 1u
#define SAVE_SIZE    16u

/* Serializes PlayerProgress into a SAVE_SIZE-byte buffer with magic + checksum. */
void save_encode(const PlayerProgress *p, uint8_t out_buf[SAVE_SIZE]);

/* Deserializes buffer into PlayerProgress.
 * Returns true if valid; on invalid/corrupt data initializes defaults and returns false. */
bool save_decode(const uint8_t buf[SAVE_SIZE], PlayerProgress *out_p);

#endif /* DOBLELINGO_SAVE_CODEC_H */
