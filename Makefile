CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -g -O0
LIBS := -lncurses

TARGET := magmacs
BUILD_DIR := build

SRCS := $(wildcard src/*.c)
OBJS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all basalt lava run clean check-deps

all: basalt

basalt: check-deps
	@if [ "$$(cat $(BUILD_DIR)/.mode 2>/dev/null)" != "basalt" ]; then \
		$(MAKE) clean; \
	fi
	@mkdir -p $(BUILD_DIR)
	@echo "basalt" > $(BUILD_DIR)/.mode
	@$(MAKE) $(TARGET) MODE_CFLAGS="" MODE_LIBS=""

lava: check-deps
	@if [ "$$(cat $(BUILD_DIR)/.mode 2>/dev/null)" != "lava" ]; then \
		$(MAKE) clean; \
	fi
	@if [ "$$(command -v ecl-config)" = "" ]; then \
		echo "Error: ecl-config not found. Cannot build lava target."; \
		exit 1; \
	fi
	@mkdir -p $(BUILD_DIR)
	@echo "lava" > $(BUILD_DIR)/.mode
	@$(MAKE) $(TARGET) \
		MODE_CFLAGS="-DWITH_ECL -I/opt/homebrew/opt/bdw-gc/include $$(ecl-config --cflags)" \
		MODE_LIBS="$$(ecl-config --libs)"


$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(MODE_CFLAGS) $(OBJS) -o $(TARGET) $(LIBS) $(MODE_LIBS)
	@rm -rf $(TARGET).dSYM

$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(MODE_CFLAGS) -c $< -o $@

run:
	./$(TARGET)

clean:
	rm -f $(TARGET)
	rm -rf $(TARGET).dSYM
	rm -rf $(BUILD_DIR)

check-deps:
	@echo "Checking dependencies..."
	@command -v $(CC) >/dev/null 2>&1 || { echo "Error: Compiler '$(CC)' not found."; exit 1; }
	@echo "int main(void) { return 0; }" | $(CC) -x c - -lncurses -o /dev/null >/dev/null 2>&1 || \
		{ echo "Error: ncurses is not installed or not linkable."; exit 1; }
	@command -v ecl-config >/dev/null 2>&1 || \
		{ echo "Warning: ECL/ecl-config not found (required for 'lava' target)."; }
	@echo "All core dependencies satisfied."
