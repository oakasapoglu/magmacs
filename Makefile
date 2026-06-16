# =============================================================================
# Magmacs Makefile (Simplified)
# =============================================================================

CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -g -O0
TARGET := build/magmacs

SRCS := src/buffer.c src/command.c src/dispatch.c src/ecl_bridge.c src/input.c src/main.c src/render.c src/terminal.c src/window.c
OBJS := $(patsubst src/%.c,build/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# ncurses dynamic configuration
NCURSES_CFLAGS := $(shell pkg-config --cflags ncurses 2>/dev/null)
NCURSES_LIBS := $(shell pkg-config --libs ncurses 2>/dev/null || echo "-lncurses")

# ECL & bdw-gc integration configurations
ECL_CONFIG ?= ecl-config
GC_INC := $(shell pkg-config --cflags bdw-gc 2>/dev/null || pkg-config --cflags libgc 2>/dev/null || $(ECL_CONFIG) --libs 2>/dev/null | tr ' ' '\n' | grep -E '\-L|\-Wl,-rpath,' | grep -E 'bdw-gc|libgc|gc' | sed -E 's/^-L//; s/^-Wl,-rpath,//; s|/lib/?$$$$|/include|' | sort -u | sed 's/^/-I/')

ECL_CFLAGS := -DWITH_ECL $(GC_INC) $(shell $(ECL_CONFIG) --cflags 2>/dev/null)
ECL_LIBS := $(shell $(ECL_CONFIG) --libs 2>/dev/null)

.PHONY: all basalt lava run clean check-deps check-deps-basalt check-deps-lava

all: basalt

basalt: check-deps-basalt
	@if [ "$$(cat build/.mode 2>/dev/null)" != "basalt" ]; then \
		$(MAKE) clean; \
	fi
	@mkdir -p build
	@echo "basalt" > build/.mode
	@$(MAKE) $(TARGET) MODE_CFLAGS="" MODE_LIBS=""

lava: check-deps-lava
	@if [ "$$(cat build/.mode 2>/dev/null)" != "lava" ]; then \
		$(MAKE) clean; \
	fi
	@mkdir -p build
	@echo "lava" > build/.mode
	@$(MAKE) $(TARGET) MODE_CFLAGS="$(ECL_CFLAGS)" MODE_LIBS="$(ECL_LIBS)"

# Link binary
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(MODE_CFLAGS) $(OBJS) -o $(TARGET) $(NCURSES_LIBS) $(MODE_LIBS)
	@rm -rf $(TARGET).dSYM

# Compile C files with dynamic header dependency generation
build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(MODE_CFLAGS) $(NCURSES_CFLAGS) -MMD -MP -c $< -o $@

run:
	./$(TARGET)

clean:
	rm -rf build

check-deps: check-deps-basalt check-deps-lava

check-deps-basalt:
	@echo "Checking core dependencies (Basalt)..."
	@command -v $(CC) >/dev/null 2>&1 || { echo "Error: Compiler '$(CC)' not found."; exit 1; }
	@echo "int main(void) { return 0; }" | $(CC) $(NCURSES_CFLAGS) -x c - $(NCURSES_LIBS) -o /dev/null >/dev/null 2>&1 || \
		{ echo "Error: ncurses is not installed or not linkable."; exit 1; }
	@echo "  Core dependencies satisfied (Compiler & ncurses found)."

check-deps-lava: check-deps-basalt
	@echo "Checking Lisp integration dependencies (Lava)..."
	@command -v $(ECL_CONFIG) >/dev/null 2>&1 || { echo "Error: ECL/ecl-config not found."; exit 1; }
	@echo "  ECL runtime dependencies satisfied."

-include $(DEPS)
