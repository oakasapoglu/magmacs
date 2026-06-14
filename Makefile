CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -g -O0
CPPFLAGS ?= -Isrc
LDFLAGS ?=
LDLIBS ?=
CURSES_LIBS ?= -lncurses

TARGET := deepecl

CORE_SRCS := \
	src/main.c \
	src/app.c \
	src/buffer.c \
	src/command.c \
	src/dispatch.c \
	src/input.c \
	src/minibuffer.c \
	src/render.c \
	src/terminal.c

CORE_OBJS := $(CORE_SRCS:.c=.o)

.PHONY: all clean run ecl-check

all: $(TARGET)

$(TARGET): $(CORE_OBJS)
	$(CC) $(LDFLAGS) -o $@ $(CORE_OBJS) $(LDLIBS) $(CURSES_LIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

run: $(TARGET)
	./$(TARGET)

ecl-check:
	@command -v ecl >/dev/null 2>&1 && ecl --version || \
		{ echo "ECL is not installed; base editor does not require it."; exit 0; }

clean:
	rm -f $(TARGET) $(CORE_OBJS)
