#include "editor.h"
#include <ncurses.h>

int input_read_key(void) {
    return getch();
}
