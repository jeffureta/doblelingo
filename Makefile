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

.PHONY: all test rom verify clean

all: test rom

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(BUILD_DIR)
	$(CC) $(CFLAGS_HOST) $(CORE_SRCS) tests/test_runner.c -o $(TEST_BIN)
	./$(TEST_BIN) $(FILTER)

rom: $(BUILD_DIR)
	$(LCC) $(LCC_FLAGS) -o $(ROM_BIN) $(CORE_SRCS) $(ASSET_SRCS) $(GBC_SRCS)

verify: rom
	python3 scripts/verify_rom.py $(ROM_BIN)

clean:
	rm -rf $(BUILD_DIR)
