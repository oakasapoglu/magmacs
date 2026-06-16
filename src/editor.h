#ifndef EDITOR_H
#define EDITOR_H

#include <stdbool.h>
#include <stddef.h>

/* =============================================================================
 * 1. Data Structures & Types
 * ========================================================================== */

// Represents an open buffer (opaque type)
typedef struct Buffer Buffer;

// Represents a viewport displaying a buffer (opaque type)
typedef struct Window Window;

// Represents the global editor state
typedef struct {
  Buffer *buffers;        // Head of the linked list of open buffers
  Window *windows;        // Head of the linked list of open windows
  Window *current_window; // Pointer to the active window/viewport

  int screen_rows;   // Screen text height (excluding status and minibuffer)
  int screen_cols;   // Screen text width
  char message[128]; // Minibuffer message line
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

// --- buffer.c (Gap Buffer Logic) ---
void buffer_init(Buffer *buf, const char *name, const char *filename);
void buffer_insert_char(Buffer *buf, char c);
void buffer_delete_back(Buffer *buf);
void buffer_move_gap(Buffer *buf, size_t pos);
void buffer_rebuild_line_starts(Buffer *buf);
void buffer_free(Buffer *buf);
Buffer *buffer_create(const char *name, const char *filename);

// --- window.c (Window viewport logic) ---
Window *window_create(Buffer *buf);
void window_free(Window *win);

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
void command_buffer_switch(void);
void command_execute_extended_command(void);
void command_eval_buffer(void);
void command_eval_region(void);
void command_eval_last_sexp(void);
void command_global_set_key(void);
void command_switch_to_buffer(void);
void command_other_window(void);
void command_quit(void);

#endif
