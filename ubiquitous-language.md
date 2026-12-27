# DobleLingo — Ubiquitous Language

Domain terminology shared across `src/core/`, `src/gbc/`, `src/gba/`, `src/assets/`, `src/assets_gba/`, and `tests/`.

| Term | Definition |
| :--- | :--- |
| **Unit** | A themed group of Spanish↔English phrases (*Greetings*, *Food & Drink*, *Family*, *Travel*, *Numbers & Time*, *Daily Routine*, *Home & Places*, *Common Verbs*). `NUM_UNITS = 8`, unlocking sequentially. |
| **Phrase** | A single Spanish/English translation pair with concise strings (≤16 chars each) sized for both 20×18 GBC and 30×20 GBA screens. |
| **Direction** | Translation direction for a question: `DIR_ES_TO_EN` (Spanish prompt, English choices) or `DIR_EN_TO_ES` (English prompt, Spanish choices). |
| **Choice** | One of the 4 multiple-choice options presented for a `Question`. Exactly one choice matches the correct translation; the other 3 are unique distractors from the same `Unit`. |
| **Question** | A generated quiz item containing the `Unit` index, `Phrase` index, `Direction`, 4 `Choice` phrase indices, and the `correct_index` (`0..3`). |
| **Heart** | A life point within a `LessonSession`. Each lesson starts with `3` hearts; a wrong answer decrements by `1`. Reaching `0` ends the lesson in failure. |
| **XP** | Experience points awarded for learning: `+10` per correct answer and `+20` bonus upon completing a lesson. Persisted in SRAM. |
| **Streak** | Consecutive lessons completed (or session counter) persisted in SRAM. |
| **LessonSession** | Active playthrough state of a single `Unit`: shuffled question order, current question index, hearts remaining, correct count, XP earned, and completion/fail status. |
| **FlashcardSession** | Active study state for flipping through a `Unit`'s phrases Spanish ↔ English (`A` to flip, `Left`/`Right` to navigate). |
| **MistakeLog** | Bounded deduplicated queue (`MAX_MISTAKES = 16`) recording `(unit_index, phrase_index)` pairs the player answered incorrectly, enabling targeted **Mistake Review** drills. |
| **AudioConfig** | Sound preferences persisted in v2 save data (`bgm_enabled` flag, toggled with `Select`). |
| **TitleScreenState** | Opening screen state machine managing the 2-button CTA stack (`GET STARTED`/`CONTINUE` and `BGM: ON`/`OFF`), cursor selection, and activation actions. |
| **SaveData** | Persistent player state serialized to battery-backed SRAM (`0xA000` on GBC, `0x0E000000` `SRAM_V113` on GBA) with magic header (`"DBLG"`), format version (`1` for GBC, `2` for GBA), and checksum. |
| **GlyphCode** | Internal single-byte tile index (`0x00–0x7F`) mapping ASCII characters, UI icons, and Spanish characters (`ñ`, `á`, `é`, `í`, `ó`, `ú`, `¿`, `¡`) to the custom 8×8 font. |
