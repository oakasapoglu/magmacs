#ifndef EDITOR_H
#define EDITOR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <time.h>

/* =============================================================================
 * 1. Data Structures & Types
 * ========================================================================== */

// Represents an open buffer (opaque type)
typedef struct Buffer Buffer;
// --- buffer.c (Gap Buffer Logic) ---
Buffer *buffer_create(const char *name, const char *filename);
void buffer_free(Buffer *buf);
bool buffer_load_file(Buffer *buf, const char *filename);
bool buffer_save_file(Buffer *buf);
const char *buffer_get_name(const Buffer *buf);
const char *buffer_get_filename(const Buffer *buf);
bool buffer_is_dirty(const Buffer *buf);
char buffer_get_char(const Buffer *buf, size_t pos);
size_t buffer_get_size(const Buffer *buf);
size_t buffer_get_num_lines(const Buffer *buf);
size_t buffer_get_line_start(const Buffer *buf, size_t line_idx);
size_t buffer_get_line_at_pos(const Buffer *buf, size_t pos);
void buffer_insert_char(Buffer *buf, char c);
void buffer_delete_back(Buffer *buf);
void buffer_delete_forward(Buffer *buf);
void buffer_move_gap(Buffer *buf, size_t pos);

// Represents a viewport displaying a buffer
typedef struct Window Window;
// --- window.c (Window viewport logic) ---
Window *window_create(Buffer *buf);
void window_free(Window *win);
Buffer *window_get_buffer(const Window *win);
size_t window_get_cursor(const Window *win);
int window_get_scroll_row(const Window *win);
Window *window_get_next(const Window *win);
void window_set_buffer(Window *win, Buffer *buf);
void window_set_cursor(Window *win, size_t cursor);
void window_set_scroll_row(Window *win, int scroll_row);
void window_set_next(Window *win, Window *next);

// Represents the global editor state
typedef struct {
  Buffer *buffers;        // Head of the linked list of open buffers
  Window *windows;        // Head of the linked list of open windows
  Window *current_window; // Pointer to the active window/viewport

  int screen_rows;     // Screen text height (excluding status and minibuffer)
  int screen_cols;     // Screen text width
  char message[128];   // Minibuffer message line
  time_t message_time; // Time when E.message was printed
  double message_timeout; // Timeout for temporary messages in seconds

  bool opt_emacs_modeline;
  bool opt_vim_tildes;
} EditorState;

/* =============================================================================
 * 2. Global State Variable
 * ========================================================================== */

extern EditorState E;
extern bool quit_editor;

void editor_init(void);
void editor_teardown(void);

/* =============================================================================
 * 3. Module Function Prototypes
 * ========================================================================== */

// --- ecl_bridge.c (ECL Integration) ---
#ifdef WITH_ECL
void ecl_init(void);
void ecl_teardown(void);
void ecl_dispatch_key(int key);
bool ecl_is_active(void);
#endif

/// functions

// --- terminal.c (Terminal/OS Driver) ---
void terminal_init(void);
void terminal_teardown(void);
void terminal_update_size(void);

// --- render.c (Screen Painting) ---
void render_refresh_screen(void);
void editor_print(const char *fmt, ...);
void render_refresh_screen33(void);

// --- input.c (Keypress Processing) ---
int input_read_key(void);

// --- dispatch.c (Key Routing) ---
void dispatch_key(int key);

/// commmands

// --- command.c (Editing & Navigation Actions) ---
void command_cursor_right(void);
void command_cursor_left(void);
void command_cursor_up(void);
void command_cursor_down(void);
void command_insert_char(char c);
void command_insert_newline(void);
void command_delete_back(void);
void command_delete_forward(void);
void command_cursor_bol(void);
void command_cursor_eol(void);
void command_cursor_bof(void);
void command_cursor_eof(void);

char *read_from_minibuffer(const char *prompt);

void command_buffer_switch(void);
void command_execute_extended_command(void);
void command_eval_expression(void);
void command_print_expression(void);

void command_eval_buffer(void);
void command_eval_region(void);
void command_eval_last_sexp(void);

void command_global_set_key(void);
void command_switch_to_buffer(void);
void command_other_window(void);
void command_quit(void);
void command_save_buffer(void);

#endif
