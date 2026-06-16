#include "editor.h"

#include <ncurses.h>
#include <stdio.h>
#include <string.h>

void render_refresh_screen(void) {
  // Clear timed-out message
  if (E.message[0] != '\0' && E.message_time > 0) {
    if (difftime(time(NULL), E.message_time) >= E.message_timeout) {
      E.message[0] = '\0';
      E.message_time = 0;
    }
  }

  // 1. Sync terminal dimensions
  terminal_update_size();

  Window *win = E.current_window;
  if (!win)
    return;

  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);

  // 2. Figure out which line the cursor is on
  size_t cursor_line = buffer_get_line_at_pos(buf, cursor);

  // 3. Adjust scroll so cursor stays in view
  int scroll = window_get_scroll_row(win);
  if ((int)cursor_line < scroll)
    scroll = (int)cursor_line;
  if ((int)cursor_line >= scroll + E.screen_rows)
    scroll = (int)cursor_line - E.screen_rows + 1;
  if (scroll < 0)
    scroll = 0;
  window_set_scroll_row(win, scroll);

  // 4. Erase and redraw buffer lines
  erase();

  for (int y = 0; y < E.screen_rows; y++) {
    int buf_line = scroll + y;

    if (buf_line < (int)buffer_get_num_lines(buf)) {
      // Draw characters on this line
      size_t line_start = buffer_get_line_start(buf, buf_line);
      size_t line_end = buffer_get_line_start(buf, buf_line + 1);
      int screen_x = 0;

      for (size_t pos = line_start; pos < line_end && screen_x < E.screen_cols;
           pos++) {
        char c = buffer_get_char(buf, pos);
        if (c == '\n' || c == '\r')
          break;
        mvaddch(y, screen_x++, c);
      }
    } else {
      // Past end of file
      if (E.opt_vim_tildes)
        mvaddch(y, 0, '~');
      // Emacs-style: just leave the line blank
    }
  }

  // 5. Draw the modeline / status bar (inverted)
  attron(A_REVERSE);

  size_t col_num = cursor - buffer_get_line_start(buf, cursor_line);
  int row = E.screen_rows; // modeline row

  if (E.opt_emacs_modeline) {
    // Fill with dashes first
    for (int x = 0; x < E.screen_cols; x++)
      mvaddch(row, x, '-');

    // Overlay the mode-line text
    const char *dirty = buffer_is_dirty(buf) ? "**" : "--";
    const char *name = buffer_get_name(buf);
    char ml[256];
    int len = snprintf(ml, sizeof(ml), "-Uu:%s-  %s  (Fundamental)----L%d--C%d",
                       dirty, name ? name : "*scratch*", (int)cursor_line + 1,
                       (int)col_num);
    mvaddnstr(row, 0, ml, len < E.screen_cols ? len : E.screen_cols);
  } else {
    // Vim-style: space-filled status bar
    for (int x = 0; x < E.screen_cols; x++)
      mvaddch(row, x, ' ');

    const char *name = buffer_get_name(buf);
    const char *filename = buffer_get_filename(buf);
    char sl[256];
    snprintf(sl, sizeof(sl), " %s %s | Line %d, Col %d ",
             name ? name : "*scratch*", filename ? filename : "",
             (int)cursor_line + 1, (int)col_num + 1);
    mvaddnstr(row, 0, sl, E.screen_cols);
  }

  attroff(A_REVERSE);

  // 6. Echo area (message bar)
  for (int x = 0; x < E.screen_cols; x++)
    mvaddch(E.screen_rows + 1, x, ' ');
  mvprintw(E.screen_rows + 1, 0, "%s", E.message);

  // 7. Position the physical cursor
  size_t line_start = buffer_get_line_start(buf, cursor_line);
  int cur_row = (int)cursor_line - scroll;
  int cur_col = (int)(cursor - line_start);

  if (cur_row >= 0 && cur_row < E.screen_rows && cur_col >= 0 &&
      cur_col < E.screen_cols)
    wmove(stdscr, cur_row, cur_col);

  // 8. Flush
  wrefresh(stdscr);
}

void editor_print(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  vsnprintf(E.message, sizeof(E.message), fmt, args);
  va_end(args);
  E.message_time = time(NULL);
}
