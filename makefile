#Project Configuration
TARGET  = nine-months-to-winter
CC      = clang
SRC_DIR = ./src
INC_DIR = ./inc
OBJ_DIR = ./obj
BIN_DIR = ./bin

#Parallel jobs: try nproc, then getconf, then /dev/cpu count (Linux), then default to 1
NPROC     := $(shell nproc 2>/dev/null || getconf _NPROCESSORS_ONLN || ls /dev/cpu/ | wc -l || echo 1)
MAKEFLAGS += -j$(NPROC) --output-sync=target

#Find all files matching a pattern recursively: $(call rwildcard,<dir>,<pattern>)
rwildcard = $(foreach d,$(wildcard $(addsuffix /*,$1)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

#File Discovery
SRCS = $(call rwildcard,$(SRC_DIR),*.c)

#Per-build object lists (each build has its own subdirectory)
DEBUG_OBJS   = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/debug/%.o,$(SRCS))
RELEASE_OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/release/%.o,$(SRCS))
NATIVE_OBJS  = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/native/%.o,$(SRCS))

#Compiler Flags
INCLUDE_FLAGS    = -I$(abspath $(INC_DIR))
LINK_FLAGS       = -lSDL3
DEPENDENCY_FLAGS = -MMD -MP
WARN_FLAGS       = -Wall -Wextra -Wpedantic -fdiagnostics-color=always
DEBUG_FLAGS      = -Og -ggdb3 -DDEBUG
RELEASE_FLAGS    = -O3 -flto -mtune=generic
NATIVE_FLAGS     = -O3 -flto -march=native
USE_FLAGS        =

#Use flags
ifdef USE_MIMALLOC
	LINK_FLAGS += -lmimalloc
	USE_FLAGS    += -DUSE_MIMALLOC
endif

#Strict errors
ifdef WERROR
	WARN_FLAGS += -Werror
endif

#Sanitizers
ifdef MSAN
	DEBUG_FLAGS += -fsanitize=memory,undefined
else ifdef TSAN
	DEBUG_FLAGS += -fsanitize=thread,undefined
else ifdef ASAN
	DEBUG_FLAGS += -fsanitize=address,undefined,leak   #default
else ifdef NOSAN
else
	DEBUG_FLAGS += -fsanitize=address,undefined,leak   #default
endif

CFLAGS = $(INCLUDE_FLAGS) $(DEPENDENCY_FLAGS) $(WARN_FLAGS) $(USE_FLAGS)
#Debug build
debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(BIN_DIR)/$(TARGET)-debug

#Release build
release: CFLAGS += $(RELEASE_FLAGS)
release: $(BIN_DIR)/$(TARGET)-release

#Native build
native: CFLAGS += $(NATIVE_FLAGS)
native: $(BIN_DIR)/$(TARGET)-native

#Compile objects - auto-generate dependency files with -MMD -MP
$(OBJ_DIR)/debug/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MF $(@:.o=.d) -c $< -o $@

$(OBJ_DIR)/release/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MF $(@:.o=.d) -c $< -o $@

$(OBJ_DIR)/native/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MF $(@:.o=.d) -c $< -o $@

#Main targets
$(BIN_DIR):
	@mkdir -p $@

$(BIN_DIR)/$(TARGET)-debug: $(DEBUG_OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LINK_FLAGS)

$(BIN_DIR)/$(TARGET)-release: $(RELEASE_OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LINK_FLAGS)

$(BIN_DIR)/$(TARGET)-native: $(NATIVE_OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LINK_FLAGS)

#Include auto-generated header dependency files
-include $(DEBUG_OBJS:.o=.d)
-include $(RELEASE_OBJS:.o=.d)
-include $(NATIVE_OBJS:.o=.d)

#Use flags - Gentoo represent
use:
	@echo "Use Flags"
	@echo "Enable use flag \"USE_FLAG\" by appending \"USE_FLAG=1\" to make"
	@echo "  USE_MIMALLOC: Use the Mimalloc allocator if available"
	@echo "  WERROR      : Treat all warnings as errors"
	@echo "  MSAN        : Enable Memory Sanitizer for debug builds instead of Address Sanitizer. Can't be used with TSAN"
	@echo "  TSAN        : Enable Thread Sanitizer for debug builds instead of Address Sanitizer. Can't be used with MSAN"

init:
	mkdir -p $(SRC_DIR) $(INC_DIR)

#Clean build artifacts
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

#Initialise .clangd to see `./inc/`
clangd:
	@echo "CompileFlags:" > .clangd
	@echo "  Add:" >> .clangd
	@for flag in $(INCLUDE_FLAGS); do echo "    - $$flag" >> .clangd; done
	@for flag in $(WARN_FLAGS);    do echo "    - $$flag" >> .clangd; done
	@for flag in $(USE_FLAGS);     do echo "    - $$flag" >> .clangd; done

#Help message
help:
	@echo "Available targets:"
	@echo "  init     : Initialises Source and Include directories"
	@echo "  debug    : Build debug version"
	@echo "  release  : Build release version"
	@echo "  native   : Build with native CPU optimizations"
	@echo "  use      : Shows use flags"
	@echo "  assets   : Compile raw assets to useable resources"
	@echo "  clean    : Remove all build artifacts"
	@echo "  clangd   : Initialises .clangd file"
	@echo "  help     : Show this help message"
	@echo ""
	@echo "Binaries output to: $(BIN_DIR)"
	@echo "Objects output to: $(OBJ_DIR)"

.PHONY: init debug release native use clean clangd help
