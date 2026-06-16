#include "editor.h"

struct Buffer {
  char *name;     // Buffer name (e.g. "*scratch*" or "Makefile")
  char *filename; // Full file path (NULL if not associated with a file)

  // --- The Gap Buffer ---
  char *data;       // The single contiguous block of memory
  size_t capacity;  // Total size of 'data' allocated in memory
  size_t gap_start; // Current start index of the gap
  size_t gap_end;   // Current end index of the gap (exclusive)

  // --- The Line Cache ---
  size_t *line_starts; // Dynamic array of offsets where each line begins in the buffer
  size_t num_lines;    // Total number of lines
  size_t line_capacity; // Allocated size of the line_starts array

  bool is_dirty;       // Has modifications since last save
  struct Buffer *next; // Pointer to the next buffer in the global list
};

#include <stdlib.h>
#include <string.h>

void buffer_init(Buffer *buf, const char *name, const char *filename) {
    buf->name = strdup(name);
    buf->filename = filename ? strdup(filename) : NULL;
    buf->capacity = 1024;
    buf->data = malloc(buf->capacity);
    buf->gap_start = 0;
    buf->gap_end = buf->capacity;
    buf->is_dirty = false;
    buf->next = NULL;

    buf->line_capacity = 16;
    buf->line_starts = malloc(buf->line_capacity * sizeof(size_t));
    buf->line_starts[0] = 0;
    buf->num_lines = 1;
}

Buffer *buffer_create(const char *name, const char *filename) {
    Buffer *buf = malloc(sizeof(Buffer));
    buffer_init(buf, name, filename);
    return buf;
}

void buffer_insert_char(Buffer *buf, char c) {
    (void)buf; (void)c;
}

void buffer_delete_back(Buffer *buf) {
    (void)buf;
}

void buffer_move_gap(Buffer *buf, size_t pos) {
    (void)buf; (void)pos;
}

void buffer_rebuild_line_starts(Buffer *buf) {
    (void)buf;
}

void buffer_free(Buffer *buf) {
    if (buf) {
        free(buf->name);
        if (buf->filename) free(buf->filename);
        free(buf->data);
        free(buf->line_starts);
        free(buf);
    }
}

