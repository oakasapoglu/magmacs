#include "editor.h"
#include <ncurses.h>
#include <stdio.h>
#include <string.h>

#ifdef WITH_ECL
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <ecl/ecl.h>
#pragma GCC diagnostic pop
#endif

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

void command_print_expression(void) {
  char *input = read_from_minibuffer("Print: ");
  if (!input)
    return;
  snprintf(E.message, sizeof(E.message), "%s", input);
  free(input);
}

static void eval_and_print_lisp(const char *input) {
#ifdef WITH_ECL
  cl_object lisp_pkg = cl_core.lisp_package;
  cl_object user_pkg = cl_core.user_package;

  cl_object handler_case_sym = _ecl_intern("HANDLER-CASE", lisp_pkg);
  cl_object write_to_string_sym = _ecl_intern("WRITE-TO-STRING", lisp_pkg);
  cl_object eval_sym = _ecl_intern("EVAL", lisp_pkg);
  cl_object read_from_string_sym = _ecl_intern("READ-FROM-STRING", lisp_pkg);
  cl_object error_sym = _ecl_intern("ERROR", lisp_pkg);
  cl_object format_sym = _ecl_intern("FORMAT", lisp_pkg);
  cl_object c_sym = _ecl_intern("C", user_pkg);

  cl_object input_str = ecl_make_simple_base_string(input, -1);
  cl_object format_str = ecl_make_simple_base_string("Error: ~A", -1);

  // 1. (read-from-string input)
  cl_object read_form =
      ecl_cons(read_from_string_sym, ecl_cons(input_str, ECL_NIL));

  // 2. (eval (read-from-string input))
  cl_object eval_form = ecl_cons(eval_sym, ecl_cons(read_form, ECL_NIL));

  // 3. (write-to-string (eval (read-from-string input)))
  cl_object write_form =
      ecl_cons(write_to_string_sym, ecl_cons(eval_form, ECL_NIL));

  // 4. (format nil "Error: ~A" c)
  cl_object format_form = ecl_cons(
      format_sym,
      ecl_cons(ECL_NIL, ecl_cons(format_str, ecl_cons(c_sym, ECL_NIL))));

  // 5. Clause: (error (c) (format nil "Error: ~A" c))
  cl_object error_clause =
      ecl_cons(error_sym, ecl_cons(ecl_cons(c_sym, ECL_NIL),
                                   ecl_cons(format_form, ECL_NIL)));

  // 6. (handler-case (write-to-string (eval (read-from-string input)))
  //      (error (c) (format nil "Error: ~A" c)))
  cl_object handler_form = ecl_cons(
      handler_case_sym, ecl_cons(write_form, ecl_cons(error_clause, ECL_NIL)));

  cl_object result = cl_safe_eval(handler_form, ECL_NIL, ECL_NIL);
  cl_object base_result_str = si_copy_to_simple_base_string(result);

  editor_print("%s", ecl_base_string_pointer_safe(base_result_str));
#else
  (void)input;
  editor_print("Lisp evaluation requires ECL support");
#endif
}

void command_eval_expression(void) {
  char *input = read_from_minibuffer("Eval: ");
  if (!input)
    return;
  eval_and_print_lisp(input);
  free(input);
}

static char *extract_last_sexp(void) {
  Window *win = E.current_window;
  if (!win)
    return NULL;
  Buffer *buf = window_get_buffer(win);
  size_t cursor = window_get_cursor(win);
  if (cursor == 0)
    return NULL;

  size_t end = cursor;
  // 1. Skip trailing whitespace
  while (end > 0) {
    char c = buffer_get_char(buf, end - 1);
    if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
      break;
    }
    end--;
  }
  if (end == 0)
    return NULL;

  size_t start = end;
  char last_c = buffer_get_char(buf, end - 1);
  if (last_c == ')') {
    int depth = 0;
    while (start > 0) {
      char c = buffer_get_char(buf, start - 1);
      if (c == ')') {
        depth++;
      } else if (c == '(') {
        depth--;
      }
      start--;
      if (depth == 0) {
        break;
      }
    }
    if (depth != 0) {
      return NULL;
    }
  } else {
    while (start > 0) {
      char c = buffer_get_char(buf, start - 1);
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '(' ||
          c == ')') {
        break;
      }
      start--;
    }
  }

  if (start == end)
    return NULL;

  size_t len = end - start;
  char *str = malloc(len + 1);
  for (size_t i = 0; i < len; i++) {
    str[i] = buffer_get_char(buf, start + i);
  }
  str[len] = '\0';
  return str;
}

void command_eval_last_sexp(void) {
  char *input = extract_last_sexp();
  if (!input) {
    editor_print("No S-expression found before cursor");
    return;
  }
  eval_and_print_lisp(input);
  free(input);
}

void command_eval_buffer(void) {}
void command_eval_region(void) {}
void command_switch_to_buffer(void) {}
void command_global_set_key(void) {}
void command_other_window(void) {}
