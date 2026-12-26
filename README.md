# DobleLingo (Game Boy Color)

A Duolingo-inspired **Spanish for English speakers** language-learning game built for **Game Boy Color (`.gbc`)** and playable on **Delta** (iOS/macOS) or real GBC hardware.

## Features (v1.0)
- **4-Choice Multiple Choice Translation** — both **Spanish → English** and **English → Spanish**.
- **4 Themed Units (36 Phrases)** — *Greetings*, *Food & Drink*, *Family*, and *Travel*.
- **Custom 8×8 Spanish Tile Font** — crisp support for `ñ`, `Ñ`, `á`, `é`, `í`, `ó`, `ú`, `¿`, `¡`, plus UI icons.
- **Duolingo Progression Loop** — 3 hearts per lesson, `+10 XP` per correct answer, `+20 XP` lesson completion bonus, streak counter, and sequential unit unlocking.
- **Battery-Backed SRAM Persistence** — saves XP, streak, and unlocked/completed units to `MBC5+RAM+BATTERY` (8KB SRAM, Delta `.sav` compatible) with magic header & checksum verification.
- **GBC Color Palettes & Audio** — Duo-inspired green/white/gold/red palettes, 32×32 pixel-art owl mascot, and chiptune hardware SFX.

## Controls
| Button | Action |
| :--- | :--- |
| **D-Pad Up / Down** | Move cursor |
| **A / Start** | Select / Confirm |
| **B** | Back to Unit Select |

## Playing on Delta
1. Download or build `build/doblelingo.gbc`.
2. Transfer it to your iPhone/iPad/Mac (AirDrop, iCloud Drive, or Files).
3. Open **Delta** → tap `+` → select `doblelingo.gbc`.

## Development & TDD
The core logic (`src/core/`) is portable pure C, unit-tested natively via `clang` in under 200ms using strict **Universal TDD**.

```bash
# Run native C unit tests
make test

# Run a single targeted test
make test FILTER=test_progress_hearts_and_unlock

# Build Game Boy Color ROM (requires GBDK-2020 in ~/gbdk or GBDK_HOME)
make rom

# Verify ROM header for Delta compatibility
make verify
```

## Architecture
- `src/core/` — Pure C domain logic (`text_codec`, `curriculum`, `quiz_engine`, `progress`, `save_codec`).
- `src/assets/` — Generated 2bpp GBC tile data (`font_es`, `mascot_owl`).
- `src/gbc/` — GBDK-2020 hardware layer (`main`, `ui_renderer`, `audio`, `sram_driver`).
- `tests/` — Fast native C unit test suite (`test_runner.c`).
- `scripts/` — Asset generator (`gen_assets.py`) and ROM header verifier (`verify_rom.py`).
