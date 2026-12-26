#!/usr/bin/env python3
"""Verifies Game Boy Color ROM header integrity for Delta & hardware compatibility."""
import sys
from pathlib import Path

def main():
    if len(sys.argv) < 2:
        print("Usage: verify_rom.py <path/to/rom.gbc>")
        sys.exit(2)

    path = Path(sys.argv[1])
    if not path.exists():
        print(f"FAIL: ROM not found at {path}")
        sys.exit(1)

    data = path.read_bytes()
    if len(data) < 0x150:
        print(f"FAIL: ROM too small ({len(data)} bytes)")
        sys.exit(1)

    title = data[0x134:0x143].rstrip(b"\x00").decode("ascii", errors="replace")
    cgb_flag = data[0x143]
    cart_type = data[0x147]
    rom_size = data[0x148]
    ram_size = data[0x149]

    # Header checksum: 0x134..0x14C
    chk = 0
    for b in data[0x134:0x14D]:
        chk = (chk - b - 1) & 0xFF
    expected_chk = data[0x14D]

    print(f"ROM: {path.name} ({len(data)} bytes)")
    print(f"  Title:     {title}")
    print(f"  CGB flag:  0x{cgb_flag:02X}")
    print(f"  Cart type: 0x{cart_type:02X} (expect 0x1B MBC5+RAM+BATTERY)")
    print(f"  ROM size:  0x{rom_size:02X}")
    print(f"  RAM size:  0x{ram_size:02X} (expect >= 0x01)")
    print(f"  Checksum:  0x{chk:02X} (header 0x{expected_chk:02X})")

    ok = True
    if cgb_flag not in (0x80, 0xC0):
        print("FAIL: CGB flag not set")
        ok = False
    if cart_type != 0x1B:
        print("FAIL: Cartridge type is not MBC5+RAM+BATTERY (0x1B)")
        ok = False
    if ram_size < 0x01:
        print("FAIL: SRAM size not configured")
        ok = False
    if chk != expected_chk:
        print("FAIL: Header checksum mismatch")
        ok = False

    if not ok:
        sys.exit(1)
    print("PASS: GBC ROM header valid for Delta!")

if __name__ == "__main__":
    main()
