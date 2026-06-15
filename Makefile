CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -g -O0
TARGET := magmacs

.PHONY: all basalt lava run clean check-deps

all: basalt

basalt: check-deps
	$(CC) $(CFLAGS) src/*.c -o $(TARGET) -lncurses

lava:

run: basalt
	./$(TARGET)

clean:
	rm -f $(TARGET)
	rm -rf $(TARGET).dSYM

check-deps:
	@echo "Checking dependencies..."
	@command -v $(CC) >/dev/null 2>&1 || { echo "Error: Compiler '$(CC)' not found."; exit 1; }
	@echo "int main(void) { return 0; }" | $(CC) -x c - -lncurses -o /dev/null >/dev/null 2>&1 || \
		{ echo "Error: ncurses is not installed or not linkable."; exit 1; }
	@command -v ecl-config >/dev/null 2>&1 || \
		{ echo "Warning: ECL/ecl-config not found (required for 'lava' target)."; }
	@echo "All core dependencies satisfied."
