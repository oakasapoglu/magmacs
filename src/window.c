#include "editor.h"
#include <stdlib.h>

struct Window {
  Buffer *buffer;      // The buffer displayed in this window
  size_t cursor;       // Cursor position in this specific window
  int scroll_row;      // Scroll offset in this specific window
  struct Window *next; // Pointer to the next window in the global list
};

Window *window_create(Buffer *buf) {
    Window *win = malloc(sizeof(Window));
    win->buffer = buf;
    win->cursor = 0;
    win->scroll_row = 0;
    win->next = NULL;
    return win;
}

void window_free(Window *win) {
    free(win);
}
