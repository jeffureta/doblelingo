#!/usr/bin/env python3
"""TDD tests for GBC ROM header integrity and Delta iPadOS ZIP packaging."""
from pathlib import Path
import struct
import unittest
import zipfile

REPO_ROOT = Path(__file__).resolve().parent.parent
BUILD_DIR = REPO_ROOT / "build"
ROM_PATH = BUILD_DIR / "doblelingo.gbc"
ZIP_PATH = BUILD_DIR / "doblelingo.zip"

NINTENDO_LOGO = bytes([
    0xCE, 0xED, 0x66, 0x66, 0xCC, 0x0D, 0x00, 0x0B,
    0x03, 0x73, 0x00, 0x83, 0x00, 0x0C, 0x00, 0x0D,
    0x00, 0x08, 0x11, 0x1F, 0x88, 0x89, 0x00, 0x0E,
    0xDC, 0xCC, 0x6E, 0xE6, 0xDD, 0xDD, 0xD9, 0x99,
    0xBB, 0xBB, 0x67, 0x63, 0x6E, 0x0E, 0xEC, 0xCC,
    0xDD, 0xDC, 0x99, 0x9F, 0xBB, 0xB9, 0x33, 0x3E,
])


def compute_header_checksum(rom: bytes) -> int:
    chk = 0
    for b in rom[0x0134:0x014D]:
        chk = (chk - b - 1) & 0xFF
    return chk


def compute_global_checksum(rom: bytes) -> int:
    return (sum(rom[:0x014E]) + sum(rom[0x0150:])) & 0xFFFF


class TestRomAndZipPackaging(unittest.TestCase):
    def test_rom_exists_and_header_valid(self):
        self.assertTrue(ROM_PATH.exists(), f"Missing ROM at {ROM_PATH}")
        data = ROM_PATH.read_bytes()
        self.assertGreaterEqual(len(data), 32768, "ROM must be at least 32 KB")
        self.assertEqual(len(data) % 32768, 0, "ROM size must be a multiple of 32 KB")
        self.assertEqual(data[0x0104:0x0134], NINTENDO_LOGO, "Nintendo logo mismatch")
        self.assertIn(data[0x0143], (0x80, 0xC0), "CGB flag must be 0x80 or 0xC0")
        self.assertEqual(data[0x0147], 0x1B, "Cartridge type must be MBC5+RAM+BATTERY (0x1B)")
        self.assertGreaterEqual(data[0x0149], 0x01, "SRAM size must be >= 0x01")
        self.assertEqual(
            data[0x014D],
            compute_header_checksum(data),
            "Header checksum mismatch at 0x014D",
        )
        expected_global = struct.unpack(">H", data[0x014E:0x0150])[0]
        self.assertEqual(
            expected_global,
            compute_global_checksum(data),
            "Global checksum mismatch at 0x014E-0x014F",
        )

    def test_zip_exists_and_matches_rom(self):
        self.assertTrue(ZIP_PATH.exists(), f"Missing Delta ZIP archive at {ZIP_PATH}")
        self.assertTrue(zipfile.is_zipfile(ZIP_PATH), f"{ZIP_PATH} is not a valid ZIP archive")
        with zipfile.ZipFile(ZIP_PATH, "r") as zf:
            names = zf.namelist()
            self.assertEqual(names, ["doblelingo.gbc"], f"Unexpected ZIP contents: {names}")
            self.assertFalse(any("__MACOSX" in n or ".DS_Store" in n for n in names))
            self.assertEqual(zf.read("doblelingo.gbc"), ROM_PATH.read_bytes())


if __name__ == "__main__":
    unittest.main()
