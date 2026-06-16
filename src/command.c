#include "editor.h"
#include <stdio.h>

bool quit_editor = false;

// move

void command_cursor_right(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  if (cursor < buffer_get_size(buf))
    window_set_cursor(win, cursor + 1);
}

void command_cursor_left(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  size_t cursor = window_get_cursor(win);
  if (cursor > 0)
    window_set_cursor(win, cursor - 1);
}

void command_cursor_up(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  size_t cursor_line = buffer_get_line_at_pos(buf, cursor);
  if (cursor_line == 0)
    return;

  size_t col = cursor - buffer_get_line_start(buf, cursor_line);
  size_t target_line = cursor_line - 1;
  size_t target_start = buffer_get_line_start(buf, target_line);
  size_t target_end = buffer_get_line_start(buf, cursor_line);

  // strip trailing newline from target_end
  if (target_end > target_start) {
    char c = buffer_get_char(buf, target_end - 1);
    if (c == '\n' || c == '\r')
      target_end--;
  }

  size_t target_len = target_end - target_start;
  window_set_cursor(win, target_start + (col > target_len ? target_len : col));
}

void command_cursor_down(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  size_t cursor_line = buffer_get_line_at_pos(buf, cursor);
  size_t num_lines = buffer_get_num_lines(buf);
  if (cursor_line >= num_lines - 1)
    return;

  size_t col = cursor - buffer_get_line_start(buf, cursor_line);
  size_t target_line = cursor_line + 1;
  size_t target_start = buffer_get_line_start(buf, target_line);
  size_t target_end = (target_line + 1 < num_lines)
                          ? buffer_get_line_start(buf, target_line + 1)
                          : buffer_get_size(buf);

  // strip trailing newline
  if (target_end > target_start) {
    char c = buffer_get_char(buf, target_end - 1);
    if (c == '\n' || c == '\r')
      target_end--;
  }

  size_t target_len = target_end - target_start;
  window_set_cursor(win, target_start + (col > target_len ? target_len : col));
}

// move advanced

void command_cursor_bol(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  size_t cursor_line = buffer_get_line_at_pos(buf, cursor);
  window_set_cursor(win, buffer_get_line_start(buf, cursor_line));
}

void command_cursor_eol(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  size_t cursor_line = buffer_get_line_at_pos(buf, cursor);
  size_t num_lines = buffer_get_num_lines(buf);
  size_t target_start = buffer_get_line_start(buf, cursor_line);
  size_t target_end = (cursor_line + 1 < num_lines)
                          ? buffer_get_line_start(buf, cursor_line + 1)
                          : buffer_get_size(buf);

  if (target_end > target_start) {
    char c = buffer_get_char(buf, target_end - 1);
    if (c == '\n' || c == '\r')
      target_end--;
  }
  window_set_cursor(win, target_end);
}

void command_cursor_bof(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  window_set_cursor(win, 0);
}

void command_cursor_eof(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  window_set_cursor(win, buffer_get_size(window_get_buffer(win)));
}

// insert and delete

void command_insert_char(char c) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  buffer_move_gap(buf, cursor);
  buffer_insert_char(buf, c);
  window_set_cursor(win, cursor + 1);
}

void command_insert_newline(void) { command_insert_char('\n'); }

void command_delete_back(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  size_t cursor = window_get_cursor(win);
  if (cursor == 0)
    return;
  Buffer *buf = window_get_buffer(win);
  buffer_move_gap(buf, cursor);
  buffer_delete_back(buf);
  window_set_cursor(win, cursor - 1);
}

void command_delete_forward(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  buffer_move_gap(buf, cursor);
  buffer_delete_forward(buf);
}

// some commands

void command_quit(void) { quit_editor = true; }

void command_save_buffer(void) {
  Window *win = E.current_window;
  if (!win)
    return;
  Buffer *buf = window_get_buffer(win);
  if (buffer_save_file(buf)) {
    snprintf(E.message, sizeof(E.message), "Wrote %s",
             buffer_get_filename(buf));
  } else {
    snprintf(E.message, sizeof(E.message),
             "No file name -- use C-x C-w to write to a file");
  }
}

// stubs

void command_execute_extended_command(void) {}

void command_eval_expression(void) {}

void command_eval_last_sexp(void) {}
void command_eval_buffer(void) {}
void command_eval_region(void) {}
void command_switch_to_buffer(void) {}
void command_global_set_key(void) {}
void command_other_window(void) {}
