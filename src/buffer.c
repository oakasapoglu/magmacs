#include "editor.h"

void buffer_init(Buffer *buf, const char *name, const char *filename) {
    (void)buf; (void)name; (void)filename;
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
    (void)buf;
}
