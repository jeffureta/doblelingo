#ifndef DOBLELINGO_FONT_ES_GBA_H
#define DOBLELINGO_FONT_ES_GBA_H

#include <stdint.h>

#define FONT_ES_GBA_TILE_COUNT 128u
#define FONT_ES_GBA_BYTES      4096u

#define GLYPH_UI_DIVIDER       0x79u
#define GLYPH_UI_BORDER_TOP    0x7Au
#define GLYPH_UI_BORDER_BOT    0x7Bu
#define GLYPH_UI_BORDER_LEFT   0x7Cu
#define GLYPH_UI_BORDER_RIGHT  0x7Du

extern const uint8_t font_es_gba_tiles[FONT_ES_GBA_BYTES];

#endif /* DOBLELINGO_FONT_ES_GBA_H */
