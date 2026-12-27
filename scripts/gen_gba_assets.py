#!/usr/bin/env python3
"""Generates GBA 4bpp tile assets (Spanish 8x8 font, 32x32 owl mascot, and Spanish flag) in src/assets_gba/.

Reuses the 8x8 glyph bitmaps from scripts/gen_assets.py so GBC and GBA share the
exact same Spanish font glyph indices defined in src/core/text_codec.h.
"""
from pathlib import Path
import sys

REPO_ROOT = Path(__file__).resolve().parent.parent
OUT_DIR = REPO_ROOT / "src" / "assets_gba"

sys.path.insert(0, str(REPO_ROOT / "scripts"))
import gen_assets  # noqa: E402


def encode_tile_4bpp_from_strings(rows: list[str], color_map: dict[str, int]) -> list[int]:
    """Converts 8 strings of length 8 into 32 bytes of GBA 4bpp."""
    out: list[int] = []
    for row in rows:
        for col_pair in range(0, 8, 2):
            p0 = color_map.get(row[col_pair], 0)
            p1 = color_map.get(row[col_pair + 1], 0)
            out.append((p0 & 0x0F) | ((p1 & 0x0F) << 4))
    return out


def format_c_array(data: list[int], indent: str = "    ", per_line: int = 16) -> str:
    lines = []
    for i in range(0, len(data), per_line):
        chunk = ", ".join(f"0x{b:02X}" for b in data[i : i + per_line])
        lines.append(f"{indent}{chunk},")
    return "\n".join(lines)


# Extra UI border/divider tiles (0x79..0x7F)
EXTRA_UI_GLYPHS = {
    0x79: ["........", "........", "........", "++++++++", "........", "........", "........", "........"],  # Divider
    0x7A: ["++++++++", "........", "........", "........", "........", "........", "........", "........"],  # Top border
    0x7B: ["........", "........", "........", "........", "........", "........", "........", "++++++++"],  # Bottom border
    0x7C: ["+.......", "+.......", "+.......", "+.......", "+.......", "+.......", "+.......", "+......."],  # Left border
    0x7D: [".......+", ".......+", ".......+", ".......+", ".......+", ".......+", ".......+", ".......+"],  # Right border
    0x7E: ["########", "########", "########", "########", "########", "########", "########", "########"],  # Solid fill
    0x7F: ["........", "........", "........", "........", "........", "........", "........", "........"],  # Blank
}


def generate_font() -> None:
    tile_count = 128
    cmap = {".": 0, " ": 0, "#": 1, "X": 1, "o": 1, "+": 2}
    tiles: list[int] = []
    blank = ["........"] * 8

    for idx in range(tile_count):
        if idx < 0x60:
            ch = chr(idx + 0x20)
            rows = gen_assets.FONT_8X8.get(ch, blank)
        elif idx in gen_assets.SPANISH_GLYPHS:
            rows = gen_assets.SPANISH_GLYPHS[idx]
        elif idx in gen_assets.UI_GLYPHS:
            rows = gen_assets.UI_GLYPHS[idx]
        elif idx in EXTRA_UI_GLYPHS:
            rows = EXTRA_UI_GLYPHS[idx]
        else:
            rows = blank
        tiles.extend(encode_tile_4bpp_from_strings(rows, cmap))

    header = f"""#ifndef DOBLELINGO_FONT_ES_GBA_H
#define DOBLELINGO_FONT_ES_GBA_H

#include <stdint.h>

#define FONT_ES_GBA_TILE_COUNT {tile_count}u
#define FONT_ES_GBA_BYTES      {len(tiles)}u

#define GLYPH_UI_DIVIDER       0x79u
#define GLYPH_UI_BORDER_TOP    0x7Au
#define GLYPH_UI_BORDER_BOT    0x7Bu
#define GLYPH_UI_BORDER_LEFT   0x7Cu
#define GLYPH_UI_BORDER_RIGHT  0x7Du

extern const uint8_t font_es_gba_tiles[FONT_ES_GBA_BYTES];

#endif /* DOBLELINGO_FONT_ES_GBA_H */
"""

    source = f"""#include "assets_gba/font_es_gba.h"

const uint8_t font_es_gba_tiles[FONT_ES_GBA_BYTES] = {{
{format_c_array(tiles)}
}};
"""

    (OUT_DIR / "font_es_gba.h").write_text(header)
    (OUT_DIR / "font_es_gba.c").write_text(source)


def generate_mascot_and_flag() -> None:
    # 32x32 (4x4 tiles = 16 tiles) hero owl in 4bpp using palette bank 4:
    # 0=white bg, 1=owl green, 2=lime highlight, 3=eye white,
    # 4=pupil/outline black, 5=beak/feet orange, 6=belly cream, 7=flag red, 8=flag gold
    owl_rows = [
        "00001110000000000000000001110000",
        "00012221100111111110011112221000",
        "00122222211222222221122222222100",
        "00122222222222222222222222222100",
        "01222333332222222222223333322210",
        "01223333333222222222233333332210",
        "01223344333222222222233344332210",
        "01223344333222222222233344332210",
        "01223333333222555522233333332210",
        "01222333332225555552223333322210",
        "01222233322222555522222333222210",
        "01222222222222255222222222222210",
        "01122222222222222222222222222110",
        "01112222266666666666662222221110",
        "01112226666666666666666622221110",
        "01112266666666666666666662221110",
        "01122266666666666666666662222110",
        "01122266666226666662266662222110",
        "01122266666666666666666662222110",
        "01122266666666666666666662222110",
        "01122266666666666666666662222110",
        "00112226666666666666666622221100",
        "00111222666666666666666222211100",
        "00011122266666666666662222111000",
        "00001112222222222222222221110000",
        "00000111111222222222211111100000",
        "00000001155551100115555110000000",
        "00000005555555000055555550000000",
        "00000055555555000055555555000000",
        "00000000000000000000000000000000",
        "00000000000000000000000000000000",
        "00000000000000000000000000000000",
    ]
    tiles: list[int] = []
    for ty in range(4):
        for tx in range(4):
            for r in range(8):
                row_str = owl_rows[ty * 8 + r][tx * 8 : tx * 8 + 8]
                for c in range(0, 8, 2):
                    p0 = int(row_str[c])
                    p1 = int(row_str[c + 1])
                    tiles.append((p0 & 0x0F) | ((p1 & 0x0F) << 4))

    # 16x8 (2 tiles = 64 bytes) Spanish flag: 2px red, 4px gold, 2px red
    flag_rows = [
        "7777777777777777",
        "7777777777777777",
        "8888888888888888",
        "8887788888888888",
        "8887788888888888",
        "8888888888888888",
        "7777777777777777",
        "7777777777777777",
    ]
    flag_tiles: list[int] = []
    for tx in range(2):
        for r in range(8):
            row_str = flag_rows[r][tx * 8 : tx * 8 + 8]
            for c in range(0, 8, 2):
                p0 = int(row_str[c])
                p1 = int(row_str[c + 1])
                flag_tiles.append((p0 & 0x0F) | ((p1 & 0x0F) << 4))

    header = f"""#ifndef DOBLELINGO_MASCOT_OWL_GBA_H
#define DOBLELINGO_MASCOT_OWL_GBA_H

#include <stdint.h>

#define MASCOT_OWL_GBA_TILE_COUNT 16u
#define MASCOT_OWL_GBA_BYTES      {len(tiles)}u

#define SPANISH_FLAG_GBA_TILE_COUNT 2u
#define SPANISH_FLAG_GBA_BYTES      {len(flag_tiles)}u

extern const uint8_t mascot_owl_gba_tiles[MASCOT_OWL_GBA_BYTES];
extern const uint8_t spanish_flag_gba_tiles[SPANISH_FLAG_GBA_BYTES];

#endif /* DOBLELINGO_MASCOT_OWL_GBA_H */
"""

    source = f"""#include "assets_gba/mascot_owl_gba.h"

const uint8_t mascot_owl_gba_tiles[MASCOT_OWL_GBA_BYTES] = {{
{format_c_array(tiles)}
}};

const uint8_t spanish_flag_gba_tiles[SPANISH_FLAG_GBA_BYTES] = {{
{format_c_array(flag_tiles)}
}};
"""

    (OUT_DIR / "mascot_owl_gba.h").write_text(header)
    (OUT_DIR / "mascot_owl_gba.c").write_text(source)


def main() -> None:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    generate_font()
    generate_mascot_and_flag()
    print(f"Generated GBA assets in {OUT_DIR}")


if __name__ == "__main__":
    main()
