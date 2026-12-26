#include "core/text_codec.h"

static uint8_t decode_utf8_glyph(const char *p, uint8_t *consumed) {
    uint8_t b0 = (uint8_t)p[0];
    if (b0 < 0x80u) {
        *consumed = 1u;
        if (b0 >= 0x20u && b0 <= 0x7Eu) {
            return (uint8_t)(b0 - 0x20u);
        }
        return GLYPH_SPACE;
    }

    /* 2-byte UTF-8 Latin-1 Supplement (U+00A0..U+00FF => 0xC2/0xC3 xx) */
    uint8_t b1 = (uint8_t)p[1];
    if (b0 == 0xC2u && b1 != 0u) {
        *consumed = 2u;
        if (b1 == 0xA1u) return GLYPH_INV_EXCLAM;   /* ¡ */
        if (b1 == 0xBFu) return GLYPH_INV_QUESTION; /* ¿ */
        return GLYPH_SPACE;
    }
    if (b0 == 0xC3u && b1 != 0u) {
        *consumed = 2u;
        switch (b1) {
            case 0xA1u: case 0x81u: return GLYPH_A_ACUTE;      /* á / Á */
            case 0xA9u: case 0x89u: return GLYPH_E_ACUTE;      /* é / É */
            case 0xADu: case 0x8Du: return GLYPH_I_ACUTE;      /* í / Í */
            case 0xB3u: case 0x93u: return GLYPH_O_ACUTE;      /* ó / Ó */
            case 0xBAu: case 0x9Au: return GLYPH_U_ACUTE;      /* ú / Ú */
            case 0xB1u: return GLYPH_NTILDE_LOWER;             /* ñ */
            case 0x91u: return GLYPH_NTILDE_UPPER;             /* Ñ */
            default: return GLYPH_SPACE;
        }
    }

    *consumed = 1u;
    return GLYPH_SPACE;
}

uint8_t text_encode_utf8(const char *utf8, uint8_t *out_glyphs, uint8_t max_out) {
    uint8_t count = 0u;
    const char *p = utf8;
    if (!utf8 || !out_glyphs) {
        return 0u;
    }
    while (*p != '\0' && count < max_out) {
        uint8_t consumed = 1u;
        out_glyphs[count++] = decode_utf8_glyph(p, &consumed);
        p += consumed;
    }
    return count;
}

uint8_t text_glyph_len(const char *utf8) {
    uint8_t count = 0u;
    const char *p = utf8;
    if (!utf8) {
        return 0u;
    }
    while (*p != '\0') {
        uint8_t consumed = 1u;
        (void)decode_utf8_glyph(p, &consumed);
        p += consumed;
        count++;
    }
    return count;
}
