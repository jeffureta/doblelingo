GBDK_HOME ?= $(HOME)/gbdk
LCC = $(GBDK_HOME)/bin/lcc
CC = clang

CFLAGS_HOST = -std=c11 -Wall -Wextra -Werror -O2 -Isrc
LCC_FLAGS = -Wm-yc -Wm-yt0x1B -Wm-ya1 -Wm-yn"DOBLELINGO" -Isrc

CORE_SRCS = src/core/text_codec.c \
            src/core/curriculum.c \
            src/core/quiz_engine.c \
            src/core/progress.c \
            src/core/save_codec.c

ASSET_SRCS = src/assets/font_es.c \
             src/assets/mascot_owl.c

GBC_SRCS = src/gbc/sram_driver.c \
           src/gbc/audio.c \
           src/gbc/ui_renderer.c \
           src/gbc/main.c

BUILD_DIR = build
TEST_BIN = $(BUILD_DIR)/test_runner
ROM_BIN = $(BUILD_DIR)/doblelingo.gbc
ROM_ZIP = $(BUILD_DIR)/doblelingo.zip

.PHONY: all test rom zip verify clean

all: test rom zip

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

clean:
	rm -rf $(BUILD_DIR)
