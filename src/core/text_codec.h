#ifndef DOBLELINGO_TEXT_CODEC_H
#define DOBLELINGO_TEXT_CODEC_H

#include "core/types.h"

/*
 * Tile index map for the custom 8x8 Spanish font (0x00..0x7F).
 * 0x00..0x5F: standard printable ASCII offset by 0x20 (space = 0x00)
 * 0x60..0x6F: Spanish glyphs
 * 0x70..0x77: UI icons
 */
#define GLYPH_SPACE          0x00u

#define GLYPH_NTILDE_LOWER   0x60u /* ñ */
#define GLYPH_NTILDE_UPPER   0x61u /* Ñ */
#define GLYPH_A_ACUTE        0x62u /* á */
#define GLYPH_E_ACUTE        0x63u /* é */
#define GLYPH_I_ACUTE        0x64u /* í */
#define GLYPH_O_ACUTE        0x65u /* ó */
#define GLYPH_U_ACUTE        0x66u /* ú */
#define GLYPH_INV_QUESTION   0x67u /* ¿ */
#define GLYPH_INV_EXCLAM     0x68u /* ¡ */

#define GLYPH_HEART_FULL     0x70u
#define GLYPH_HEART_EMPTY    0x71u
#define GLYPH_CURSOR         0x72u
#define GLYPH_CHECK          0x73u
#define GLYPH_STAR           0x74u
#define GLYPH_LOCK           0x75u
#define GLYPH_CROSS          0x76u
#define GLYPH_BAR_FULL       0x77u
#define GLYPH_BAR_EMPTY      0x78u

/* Encodes a UTF-8 string into GlyphCode tile indices.
 * Returns number of glyphs written (excluding NUL if buffer allows). */
uint8_t text_encode_utf8(const char *utf8, uint8_t *out_glyphs, uint8_t max_out);

/* Counts the number of visible glyphs in a UTF-8 string. */
uint8_t text_glyph_len(const char *utf8);

#endif /* DOBLELINGO_TEXT_CODEC_H */
