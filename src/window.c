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

Buffer *window_get_buffer(const Window *win)    { return win ? win->buffer     : NULL; }
size_t  window_get_cursor(const Window *win)    { return win ? win->cursor     : 0;    }
int     window_get_scroll_row(const Window *win){ return win ? win->scroll_row : 0;    }
Window *window_get_next(const Window *win)      { return win ? win->next       : NULL; }

void window_set_buffer(Window *win, Buffer *buf)      { if (win) win->buffer     = buf;        }
void window_set_cursor(Window *win, size_t cursor)    { if (win) win->cursor     = cursor;     }
void window_set_scroll_row(Window *win, int scroll_row){ if (win) win->scroll_row = scroll_row; }
void window_set_next(Window *win, Window *next)       { if (win) win->next       = next;       }
