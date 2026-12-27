#!/usr/bin/env python3
"""TDD tests for GBA ROM header integrity and Delta iPadOS ZIP packaging."""
from pathlib import Path
import unittest
import zipfile

REPO_ROOT = Path(__file__).resolve().parent.parent
BUILD_DIR = REPO_ROOT / "build"
ROM_PATH = BUILD_DIR / "doblelingo.gba"
ZIP_PATH = BUILD_DIR / "doblelingo-gba.zip"


def compute_header_checksum(rom: bytes) -> int:
    chk = 0
    for b in rom[0xA0:0xBD]:
        chk = (chk - b) & 0xFF
    return (chk - 0x19) & 0xFF


class TestGbaRomAndZipPackaging(unittest.TestCase):
    def test_rom_exists_and_header_valid(self):
        self.assertTrue(ROM_PATH.exists(), f"Missing GBA ROM at {ROM_PATH}")
        data = ROM_PATH.read_bytes()
        self.assertGreaterEqual(len(data), 0xC0, "GBA ROM must be at least 192 bytes")
        self.assertEqual(data[0xB2], 0x96, "GBA fixed value at 0xB2 must be 0x96")
        self.assertEqual(
            data[0xBD],
            compute_header_checksum(data),
            "GBA header checksum mismatch at 0xBD",
        )

    def test_zip_exists_and_matches_rom(self):
        self.assertTrue(ZIP_PATH.exists(), f"Missing GBA ZIP archive at {ZIP_PATH}")
        self.assertTrue(zipfile.is_zipfile(ZIP_PATH), f"{ZIP_PATH} is not a valid ZIP archive")
        with zipfile.ZipFile(ZIP_PATH, "r") as zf:
            names = zf.namelist()
            self.assertEqual(names, ["doblelingo.gba"], f"Unexpected ZIP contents: {names}")
            self.assertFalse(any("__MACOSX" in n or ".DS_Store" in n for n in names))
            self.assertEqual(zf.read("doblelingo.gba"), ROM_PATH.read_bytes())

    def test_gba_assets_non_blank_and_32x32_owl(self):
        font_src = (REPO_ROOT / "src" / "assets_gba" / "font_es_gba.c").read_text()
        # Blank font would only contain 0x00 bytes
        self.assertIn("0x01", font_src, "GBA 4bpp font must contain non-zero glyph pixels")
        owl_hdr = (REPO_ROOT / "src" / "assets_gba" / "mascot_owl_gba.h").read_text()
        self.assertIn("MASCOT_OWL_GBA_TILE_COUNT 16u", owl_hdr, "Hero owl must be 32x32 (16 tiles)")
        self.assertIn("SPANISH_FLAG_GBA_TILE_COUNT 2u", owl_hdr, "Spanish flag must be 2 tiles")


if __name__ == "__main__":
    unittest.main()
