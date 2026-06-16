#include "editor.h"
#include <ncurses.h>

void terminal_init(void) {
    initscr();
    raw();
    noecho();
    keypad(stdscr, TRUE);
    terminal_update_size();
}

void terminal_teardown(void) {
    endwin();
}

void terminal_update_size(void) {
    int row, col;
    getmaxyx(stdscr, row, col);
    E.screen_rows = (row > 2) ? (row - 2) : 0;
    E.screen_cols = col;
}
