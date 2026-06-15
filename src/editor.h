#ifndef EDITOR_H
#define EDITOR_H

#include <stddef.h>
#include <stdbool.h>

// Represents an open buffer (each buffer keeps its own cursor and view state)
typedef struct Buffer {
    char *name;          // Buffer name (e.g. "*scratch*" or "Makefile")
    char *filename;      // Full file path (NULL if not associated with a file)
    
    // --- The Gap Buffer ---
    char *data;          // The single contiguous block of memory
    size_t capacity;     // Total size of 'data' allocated in memory
    size_t gap_start;    // Current start index of the gap
    size_t gap_end;      // Current end index of the gap (exclusive)
    
    // --- The Logical Cursor ---
    size_t cursor;       // Current position of the cursor in the file (0 to text_length)
    
    // --- The Line Cache ---
    size_t *line_starts; // Dynamic array of offsets where each line begins in the buffer
    size_t num_lines;     // Total number of lines
    size_t line_capacity;// Allocated size of the line_starts array
    
    bool is_dirty;       // Has modifications since last save
    struct Buffer *next; // Pointer to the next buffer in the global list
} Buffer;

// Represents the global editor state
typedef struct {
    Buffer *buffers;         // Head of the linked list of open buffers
    Buffer *current_buffer;  // Pointer to the active buffer being edited
    
    int screen_rows;         // Screen text height (excluding status and minibuffer)
    int screen_cols;         // Screen text width
    char message[128];       // Minibuffer message line
} EditorState;

extern EditorState E;

// Function prototypes

// --- buffer.c ---
void buffer_init(Buffer *buf, const char *name, const char *filename);
void buffer_insert_char(Buffer *buf, char c);
void buffer_delete_back(Buffer *buf);
void buffer_move_gap(Buffer *buf, size_t pos);
void buffer_rebuild_line_starts(Buffer *buf);
void buffer_free(Buffer *buf);

// --- terminal.c ---
void terminal_init(void);
void terminal_teardown(void);
void terminal_update_size(void);

// --- render.c ---
void render_refresh_screen(void);

// --- input.c ---
int input_read_key(void);

// --- dispatch.c ---
void dispatch_key(int key);

// --- command.c ---
void command_cursor_right(void);
void command_cursor_left(void);
void command_cursor_up(void);
void command_cursor_down(void);

// --- ecl_bridge.c ---
#ifdef WITH_ECL
void ecl_init(void);
void ecl_teardown(void);
void ecl_dispatch_key(int key);
bool ecl_is_active(void);
#endif

#endif
