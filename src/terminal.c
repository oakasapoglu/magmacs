#include "editor.h"
#include <ncurses.h>

void terminal_init(void) {
    initscr();
    raw();
    noecho();
}

void terminal_teardown(void) {
    endwin();
}

void terminal_update_size(void) {
}
