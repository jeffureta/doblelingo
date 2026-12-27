#ifndef DOBLELINGO_SAVE_CODEC_H
#define DOBLELINGO_SAVE_CODEC_H

#include "core/types.h"
#include "core/progress.h"
#include "core/mistake_log.h"

#define SAVE_MAGIC_0    'D'
#define SAVE_MAGIC_1    'B'
#define SAVE_MAGIC_2    'L'
#define SAVE_MAGIC_3    'G'
#define SAVE_VERSION    1u
#define SAVE_VERSION_V2 2u
#define SAVE_SIZE       16u
#define SAVE_SIZE_V2    64u

typedef struct {
    PlayerProgress progress;
    bool bgm_enabled;
    MistakeLog mistakes;
} SaveDataV2;

/* Serializes PlayerProgress into a SAVE_SIZE-byte buffer with magic + checksum. */
void save_encode(const PlayerProgress *p, uint8_t out_buf[SAVE_SIZE]);

/* Deserializes buffer into PlayerProgress.
 * Returns true if valid; on invalid/corrupt data initializes defaults and returns false. */
bool save_decode(const uint8_t buf[SAVE_SIZE], PlayerProgress *out_p);

/* v2 (GBA) 64-byte save format: PlayerProgress + BGM toggle + MistakeLog + checksum. */
void save_encode_v2(const SaveDataV2 *data, uint8_t out_buf[SAVE_SIZE_V2]);
bool save_decode_v2(const uint8_t buf[SAVE_SIZE_V2], SaveDataV2 *out_data);

#endif /* DOBLELINGO_SAVE_CODEC_H */
