#include "editor.h"

#include <curses.h>

int dee_input_read(DeeInputEvent *event) {
    int key;

    key = getch();
    if (key == ERR) {
        return -1;
    }

    event->kind = DEE_INPUT_KEY;
    event->key = key;
    return 0;
}
