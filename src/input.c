#include "editor.h"
#include <ncurses.h>
#include <string.h>

int input_read_key(void) { return getch(); }

char *read_from_minibuffer(const char *prompt) {
  char buf[256];
  int len = 0;
  buf[0] = '\0';

  while (1) {
    // Clear the echo area row first
    for (int x = 0; x < E.screen_cols; x++) {
      mvaddch(E.screen_rows + 1, x, ' ');
    }
    // Draw prompt and current input
    mvprintw(E.screen_rows + 1, 0, "%s%s", prompt, buf);
    // Move physical cursor to the end of the input in the minibuffer
    wmove(stdscr, E.screen_rows + 1, strlen(prompt) + len);
    wrefresh(stdscr);

    int key = input_read_key();
    if (key == '\r' || key == '\n') {
      break;
    } else if (key == 27 || key == 7) { // Escape or Ctrl-g
      // Clear the minibuffer line
      for (int x = 0; x < E.screen_cols; x++) {
        mvaddch(E.screen_rows + 1, x, ' ');
      }
      wrefresh(stdscr);
      return NULL;
    } else if (key == 127 || key == 8 || key == 263) { // Backspace
      if (len > 0) {
        len--;
        buf[len] = '\0';
      }
    } else if (key >= 32 && key <= 126) {
      if (len < (int)sizeof(buf) - 1) {
        buf[len++] = (char)key;
        buf[len] = '\0';
      }
    }
  }

  // Clear minibuffer row on exit
  for (int x = 0; x < E.screen_cols; x++) {
    mvaddch(E.screen_rows + 1, x, ' ');
  }
  wrefresh(stdscr);

  return strdup(buf);
}
