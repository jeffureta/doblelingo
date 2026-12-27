#!/usr/bin/env python3
"""Verifies (and optionally patches) a Game Boy Advance ROM header for Delta & hardware."""
from pathlib import Path
import sys

GBA_HEADER_SIZE = 0xC0
GBA_FIXED_VALUE = 0x96


def compute_header_checksum(rom: bytes) -> int:
    chk = 0
    for b in rom[0xA0:0xBD]:
        chk = (chk - b) & 0xFF
    return (chk - 0x19) & 0xFF


def main() -> None:
    args = sys.argv[1:]
    patch = False
    if "--patch" in args:
        patch = True
        args.remove("--patch")

    if len(args) != 1:
        print("Usage: verify_gba_rom.py [--patch] <path/to/rom.gba>")
        sys.exit(2)

    path = Path(args[0])
    if not path.exists():
        print(f"FAIL: GBA ROM not found at {path}")
        sys.exit(1)

    data = bytearray(path.read_bytes())
    if len(data) < GBA_HEADER_SIZE:
        print(f"FAIL: GBA ROM too small ({len(data)} bytes)")
        sys.exit(1)

    expected_chk = compute_header_checksum(data)
    if patch:
        data[0xB2] = GBA_FIXED_VALUE
        data[0xBD] = expected_chk
        path.write_bytes(data)

    title = data[0xA0:0xAC].rstrip(b"\x00").decode("ascii", errors="replace")
    game_code = data[0xAC:0xB0].decode("ascii", errors="replace")
    maker_code = data[0xB0:0xB2].decode("ascii", errors="replace")
    fixed_val = data[0xB2]
    header_chk = data[0xBD]

    print(f"GBA ROM: {path.name} ({len(data)} bytes)")
    print(f"  Title:      {title}")
    print(f"  Game code:  {game_code}")
    print(f"  Maker code: {maker_code}")
    print(f"  Fixed 0xB2: 0x{fixed_val:02X} (expect 0x96)")
    print(f"  Checksum:   0x{expected_chk:02X} (header 0x{header_chk:02X})")

    ok = True
    if fixed_val != GBA_FIXED_VALUE:
        print("FAIL: Fixed value at 0xB2 is not 0x96")
        ok = False
    if header_chk != expected_chk:
        print("FAIL: Header checksum mismatch at 0xBD")
        ok = False

    if not ok:
        sys.exit(1)
    print("PASS: GBA ROM header valid!")


if __name__ == "__main__":
    main()
