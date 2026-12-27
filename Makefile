GBDK_HOME ?= $(HOME)/gbdk
LCC = $(GBDK_HOME)/bin/lcc
CC = clang

ARM_CC ?= arm-none-eabi-gcc
ARM_OBJCOPY ?= arm-none-eabi-objcopy

CFLAGS_HOST = -std=c11 -Wall -Wextra -Werror -O2 -Isrc
LCC_FLAGS = -Wm-yc -Wm-yt0x1B -Wm-ya1 -Wm-yn"DOBLELINGO" -Isrc

GBA_CFLAGS = -mthumb -mthumb-interwork -mcpu=arm7tdmi -O2 -Wall -Wextra \
             -ffreestanding -nostdlib -Isrc
GBA_LDFLAGS = -T src/gba/gba_cart.ld -nostdlib -nostartfiles

CORE_SRCS = src/core/text_codec.c \
            src/core/curriculum.c \
            src/core/quiz_engine.c \
            src/core/progress.c \
            src/core/mistake_log.c \
            src/core/flashcard.c \
            src/core/title_screen.c \
            src/core/save_codec.c

ASSET_SRCS = src/assets/font_es.c \
             src/assets/mascot_owl.c

GBC_SRCS = src/gbc/sram_driver.c \
           src/gbc/audio.c \
           src/gbc/ui_renderer.c \
           src/gbc/main.c

GBA_ASSET_SRCS = src/assets_gba/font_es_gba.c \
                 src/assets_gba/mascot_owl_gba.c

GBA_SRCS = src/gba/crt0.s \
           src/gba/sram_driver.c \
           src/gba/audio.c \
           src/gba/ui_renderer.c \
           src/gba/main.c

BUILD_DIR = build
TEST_BIN = $(BUILD_DIR)/test_runner
ROM_BIN = $(BUILD_DIR)/doblelingo.gbc
ROM_ZIP = $(BUILD_DIR)/doblelingo.zip
GBA_ELF = $(BUILD_DIR)/doblelingo.elf
GBA_BIN = $(BUILD_DIR)/doblelingo.gba
GBA_ZIP = $(BUILD_DIR)/doblelingo-gba.zip

.PHONY: all test rom zip verify assets-gba rom-gba zip-gba verify-gba all-gba clean

all: test rom zip

all-gba: test assets-gba rom-gba zip-gba verify-gba

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(BUILD_DIR)
	$(CC) $(CFLAGS_HOST) $(CORE_SRCS) tests/test_runner.c -o $(TEST_BIN)
	./$(TEST_BIN) $(FILTER)

rom: $(BUILD_DIR)
	$(LCC) $(LCC_FLAGS) -o $(ROM_BIN) $(CORE_SRCS) $(ASSET_SRCS) $(GBC_SRCS)

zip: rom
	python3 -c 'import zipfile; zf = zipfile.ZipFile("$(ROM_ZIP)", "w", zipfile.ZIP_DEFLATED); zf.write("$(ROM_BIN)", arcname="doblelingo.gbc"); zf.close()'

verify: rom zip
	python3 scripts/verify_rom.py $(ROM_BIN)
	python3 tests/test_rom_packaging.py -v

assets-gba:
	python3 scripts/gen_gba_assets.py

rom-gba: $(BUILD_DIR) assets-gba
	$(ARM_CC) $(GBA_CFLAGS) $(GBA_LDFLAGS) -o $(GBA_ELF) $(GBA_SRCS) $(CORE_SRCS) $(GBA_ASSET_SRCS) -lgcc
	$(ARM_OBJCOPY) -O binary $(GBA_ELF) $(GBA_BIN)
	python3 scripts/verify_gba_rom.py --patch $(GBA_BIN)

zip-gba: rom-gba
	python3 -c 'import zipfile; zf = zipfile.ZipFile("$(GBA_ZIP)", "w", zipfile.ZIP_DEFLATED); zf.write("$(GBA_BIN)", arcname="doblelingo.gba"); zf.close()'

verify-gba: zip-gba
	python3 scripts/verify_gba_rom.py $(GBA_BIN)
	python3 tests/test_gba_packaging.py -v

clean:
	rm -rf $(BUILD_DIR)
