#include "editor.h"

#include <curses.h>

static int curses_enabled;

int dee_terminal_enter(void) {
    if (!initscr()) {
        return -1;
    }

    raw();
    noecho();
    meta(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(1);
    curses_enabled = 1;
    return 0;
}

void dee_terminal_leave(void) {
    if (curses_enabled) {
        endwin();
        curses_enabled = 0;
    }
}
