#include "editor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GAP_BUFFER_MIN_CAP 1024
#define GAP_BUFFER_GROW_FACTOR 2
#define GAP_BUFFER_SHRINK_FACTOR 2
#define LINE_CACHE_INIT_CAP 16

struct Buffer {
  char *name;     // Buffer name (e.g. "*scratch*" or "Makefile")
  char *filename; // Full file path (NULL if not associated with a file)

  // --- The Gap Buffer ---
  char *data;       // The single contiguous block of memory
  size_t capacity;  // Total size of 'data' allocated in memory
  size_t gap_start; // Current start index of the gap
  size_t gap_end;   // Current end index of the gap (exclusive)

  // --- The Line Cache ---
  size_t *line_starts; // Dynamic array of offsets where each line begins in the
                       // buffer
  size_t num_lines;    // Total number of lines
  size_t line_capacity; // Allocated size of the line_starts array

  bool is_dirty; // Has modifications since last save
};

// Forward declarations
static void buffer_grow(Buffer *buf);
static void buffer_shrink(Buffer *buf);
void buffer_rebuild_line_starts(Buffer *buf);
size_t buffer_get_size(const Buffer *buf);

Buffer *buffer_create(const char *name, const char *filename) {
  Buffer *buf = malloc(sizeof(Buffer));
  buf->name = strdup(name);
  buf->filename = filename ? strdup(filename) : NULL;
  buf->capacity = GAP_BUFFER_MIN_CAP;
  buf->data = malloc(buf->capacity);
  buf->gap_start = 0;
  buf->gap_end = buf->capacity;
  buf->is_dirty = false;

  buf->line_capacity = LINE_CACHE_INIT_CAP;
  buf->line_starts = malloc(buf->line_capacity * sizeof(size_t));
  buf->line_starts[0] = 0;
  buf->num_lines = 1;
  return buf;
}

void buffer_free(Buffer *buf) {
  if (buf) {
    free(buf->name);
    if (buf->filename)
      free(buf->filename);
    free(buf->data);
    free(buf->line_starts);
    free(buf);
  }
}

// buffer API - General & Lifecycle

bool buffer_load_file(Buffer *buf, const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (!fp)
    return false;

  // Update filename
  if (buf->filename)
    free(buf->filename);
  buf->filename = strdup(filename);

  // Read file contents into the gap buffer char by char
  int ch;
  while ((ch = fgetc(fp)) != EOF) {
    if (buf->gap_start == buf->gap_end)
      buffer_grow(buf);
    buf->data[buf->gap_start++] = (char)ch;
  }
  fclose(fp);

  buf->is_dirty = false;
  buffer_rebuild_line_starts(buf);
  return true;
}

bool buffer_save_file(Buffer *buf) {
  if (!buf->filename)
    return false;

  FILE *fp = fopen(buf->filename, "w");
  if (!fp)
    return false;

  // Write the part before the gap
  fwrite(buf->data, 1, buf->gap_start, fp);
  // Write the part after the gap
  size_t after_len = buf->capacity - buf->gap_end;
  fwrite(buf->data + buf->gap_end, 1, after_len, fp);

  fclose(fp);
  buf->is_dirty = false;
  return true;
}

char buffer_get_char(const Buffer *buf, size_t pos) {
  size_t size = buffer_get_size(buf);
  if (pos >= size)
    return '\0';
  if (pos < buf->gap_start) {
    return buf->data[pos];
  } else {
    size_t gap_len = buf->gap_end - buf->gap_start;
    return buf->data[pos + gap_len];
  }
}

// buffer API - Info

const char *buffer_get_name(const Buffer *buf) { return buf->name; }

const char *buffer_get_filename(const Buffer *buf) { return buf->filename; }

char buffer_get_hash(const Buffer *buf) {
  (void)buf;
  return '\0';
}

bool buffer_is_dirty(const Buffer *buf) { return buf->is_dirty; }

size_t buffer_get_size(const Buffer *buf) {
  return buf->capacity - (buf->gap_end - buf->gap_start);
}

// buffer API - Line

size_t buffer_get_num_lines(const Buffer *buf) { return buf->num_lines; }

size_t buffer_get_line_start(const Buffer *buf, size_t line_idx) {
  if (line_idx >= buf->num_lines) {
    return buffer_get_size(buf);
  }
  return buf->line_starts[line_idx];
}

size_t buffer_get_line_at_pos(const Buffer *buf, size_t pos) {
  size_t size = buffer_get_size(buf);
  if (pos >= size)
    return buf->num_lines - 1;

  size_t low = 0;
  size_t high = buf->num_lines - 1;
  size_t ans = 0;
  while (low <= high) {
    size_t mid = low + (high - low) / 2;
    if (buf->line_starts[mid] <= pos) {
      ans = mid;
      low = mid + 1;
    } else {
      if (mid == 0)
        break;
      high = mid - 1;
    }
  }
  return ans;
}

// buffer API - Region

char buffer_get_range_contents(const Buffer *buf, size_t pos, size_t len) {
  (void)buf;
  (void)pos;
  (void)len;
  return '\0';
}

void buffer_delete_range(Buffer *buf, size_t pos, size_t len) {
  (void)buf;
  (void)pos;
  (void)len;
}

// buffer API - Edit

void buffer_insert_string(Buffer *buf, const char *s) {
  (void)buf;
  (void)s;
}

void buffer_insert_char(Buffer *buf, char c) {
  if (buf->gap_start == buf->gap_end) {
    buffer_grow(buf);
  }
  buf->data[buf->gap_start] = c;
  buf->gap_start++;
  buf->is_dirty = true;
  buffer_rebuild_line_starts(buf);
}

void buffer_delete_back(Buffer *buf) {
  if (buf->gap_start > 0) {
    buf->gap_start--;
    buf->is_dirty = true;
    buffer_rebuild_line_starts(buf);

    size_t text_len = buf->capacity - (buf->gap_end - buf->gap_start);
    if (text_len < buf->capacity / 4) {
      buffer_shrink(buf);
    }
  }
}

void buffer_delete_forward(Buffer *buf) {
  if (buf->gap_end < buf->capacity) {
    buf->gap_end++;
    buf->is_dirty = true;
    buffer_rebuild_line_starts(buf);

    size_t text_len = buf->capacity - (buf->gap_end - buf->gap_start);
    if (text_len < buf->capacity / 4) {
      buffer_shrink(buf);
    }
  }
}

// Implementation: a gap buffer

static void buffer_grow(Buffer *buf) {
  size_t old_cap = buf->capacity;
  size_t new_cap = old_cap * GAP_BUFFER_GROW_FACTOR;
  char *new_data = malloc(new_cap);
  if (!new_data)
    return;

  // Copy elements before the gap
  memcpy(new_data, buf->data, buf->gap_start);

  // Copy elements after the gap to the end of the new buffer
  size_t right_len = old_cap - buf->gap_end;
  size_t new_gap_end = new_cap - right_len;
  memcpy(new_data + new_gap_end, buf->data + buf->gap_end, right_len);

  free(buf->data);
  buf->data = new_data;
  buf->capacity = new_cap;
  buf->gap_end = new_gap_end;
}

static void buffer_shrink(Buffer *buf) {
  if (buf->capacity <= GAP_BUFFER_MIN_CAP)
    return;

  size_t old_cap = buf->capacity;
  size_t new_cap = old_cap / GAP_BUFFER_SHRINK_FACTOR;
  char *new_data = malloc(new_cap);
  if (!new_data)
    return;

  // Copy elements before the gap
  memcpy(new_data, buf->data, buf->gap_start);

  // Copy elements after the gap to the end of the new buffer
  size_t right_len = old_cap - buf->gap_end;
  size_t new_gap_end = new_cap - right_len;
  memcpy(new_data + new_gap_end, buf->data + buf->gap_end, right_len);

  free(buf->data);
  buf->data = new_data;
  buf->capacity = new_cap;
  buf->gap_end = new_gap_end;
}

void buffer_move_gap(Buffer *buf, size_t pos) {
  if (pos == buf->gap_start)
    return;

  // Move gap to the right
  while (buf->gap_start < pos) {
    buf->data[buf->gap_start] = buf->data[buf->gap_end];
    buf->gap_start++;
    buf->gap_end++;
  }

  // Move gap to the left
  while (buf->gap_start > pos) {
    buf->gap_start--;
    buf->gap_end--;
    buf->data[buf->gap_end] = buf->data[buf->gap_start];
  }
}

void buffer_rebuild_line_starts(Buffer *buf) {
  buf->num_lines = 1;
  buf->line_starts[0] = 0;

  size_t total_size = buffer_get_size(buf);
  for (size_t i = 0; i < total_size; i++) {
    char c = buffer_get_char(buf, i);
    if (c == '\n') {
      if (buf->num_lines >= buf->line_capacity) {
        buf->line_capacity *= 2;
        buf->line_starts =
            realloc(buf->line_starts, buf->line_capacity * sizeof(size_t));
      }
      buf->line_starts[buf->num_lines] = i + 1;
      buf->num_lines++;
    }
  }
}
