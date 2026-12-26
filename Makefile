
CC := gcc

C_DEFAULT_FLAGS := -MMD -MP -Wall -Wextra -Wpedantic -lm -std=c11

TARGET_EXEC := simulacijski_stroj

BUILD_DIR := build
BUILD_DEBUG_DIR := $(BUILD_DIR)/debug
BUILD_RELEASE_DIR := $(BUILD_DIR)/release
BUILD_TEST_DIR := $(BUILD_DIR)/tests

# Direktoriji
SRC_DIR := src
INC_DIR := include
TEST_DIR := tests

# Iskanje vseh .c datotek
SRCS := $(wildcard $(SRC_DIR)/*.c)
NO_MAIN_SRCS := $(filter-out $(SRC_DIR)/main.c,$(SRCS))
# Testne datoteke
TEST_SRCS := $(wildcard $(TEST_DIR)/*.c)
TEST_BINS := $(patsubst $(TEST_DIR)/%.c,$(BUILD_TEST_DIR)/%,$(TEST_SRCS))

# Include direktoriji
INC_FLAGS := -I$(INC_DIR)

# Osnovni prevajalni parametri
CFLAGS := $(INC_FLAGS) $(C_DEFAULT_FLAGS)

.PHONY: all run run-debug run-release debug release remake build clean test 

# all
all: debug

# run
run: run-debug

# run-debug
run-debug: debug
	@printf "🚀 Zaganjam projekt\n"
	@./$(BUILD_DEBUG_DIR)/$(TARGET_EXEC)

# run-release
run-release: release
	@printf "🚀 Zaganjam projekt\n"
	@./$(BUILD_RELEASE_DIR)/$(TARGET_EXEC)

# debug
debug:
	@printf "🪳 Začenjam grajenje v debug načinu\n"
	@"$(MAKE)" --no-print-directory BUILD_OUTPUT_DIR=$(BUILD_DEBUG_DIR) \
		CFLAGS="$(CFLAGS) -g -O0" build

# release
release:
	@printf "🌈 Začenjam grajenje v release načinu\n"
	@"$(MAKE)" --no-print-directory BUILD_OUTPUT_DIR=$(BUILD_RELEASE_DIR) \
		CFLAGS="$(CFLAGS) -O3 -DNDEBUG" build

# remake
remake:
	@$(MAKE) clean
	@$(MAKE) debug

# build
build: $(BUILD_OUTPUT_DIR)/$(TARGET_EXEC)

# Objektne datoteke in odvisnosti
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_OUTPUT_DIR)/%.o,$(SRCS))
NO_MAIN_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_OUTPUT_DIR)/%.o,$(NO_MAIN_SRCS))
DEPS = $(OBJS:.o=.d)

# Ustvarjanje direktorija
$(BUILD_OUTPUT_DIR):
	@mkdir -p $@
	@printf "📁 Ustvarjanje direktorija: $@\n"

# Povezovanje programa
$(BUILD_OUTPUT_DIR)/$(TARGET_EXEC): $(OBJS) | $(BUILD_OUTPUT_DIR)
	@printf "🔗 Povezovanje programa\n"
	@$(CC) $(CFLAGS) -o $@ $^
	@printf "✅ Kompilacija uspešna\n"

# Prevajanje .c v .o
$(BUILD_OUTPUT_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_OUTPUT_DIR)
	@printf "🔨 Grajenje datoteke: $<\n"
	@$(CC) $(CFLAGS) -c -o $@ $<

# Vključevanje odvisnosti
-include $(DEPS)

# clean
clean:
	@printf "🗑️ Čiščenje projekta\n"
	@rm -rf $(BUILD_DIR)

# test
test:
	@printf "🧪 Gradim testne datoteke\n"
	@"$(MAKE)" --no-print-directory BUILD_OUTPUT_DIR=$(BUILD_TEST_DIR) \
		CFLAGS="$(CFLAGS) -g -O0" $(TEST_BINS) -Isrc
	@printf "📜  Poganjam teste\n"
	@./tests/pozeni_teste.sh $(TEST_BINS)
# Prevajanje testov
$(BUILD_TEST_DIR)/%: $(TEST_DIR)/%.c $(NO_MAIN_OBJS) | $(BUILD_TEST_DIR)
	@printf "🔨 Prevajanje testa: $<\n"
	@$(CC) $(CFLAGS) -o $@ $< $(NO_MAIN_OBJS)