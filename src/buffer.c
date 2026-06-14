#include "editor.h"

#include <stdlib.h>
#include <string.h>

int dee_buffer_init(DeeBuffer *buffer) {
    buffer->data = calloc(1, 1);
    if (!buffer->data) {
        return -1;
    }

    buffer->len = 0;
    buffer->cap = 1;
    buffer->filename = NULL;
    buffer->dirty = 0;
    return 0;
}

void dee_buffer_destroy(DeeBuffer *buffer) {
    free(buffer->data);
    free(buffer->filename);
}

int dee_buffer_insert(DeeBuffer *buffer, size_t at, const char *text) {
    size_t text_len;
    size_t needed;
    char *new_data;

    if (!text || at > buffer->len) {
        return -1;
    }

    text_len = strlen(text);
    needed = buffer->len + text_len + 1;

    if (needed > buffer->cap) {
        size_t new_cap = buffer->cap;
        while (new_cap < needed) {
            new_cap *= 2;
        }

        new_data = realloc(buffer->data, new_cap);
        if (!new_data) {
            return -1;
        }

        buffer->data = new_data;
        buffer->cap = new_cap;
    }

    memmove(buffer->data + at + text_len, buffer->data + at,
            buffer->len - at + 1);
    memcpy(buffer->data + at, text, text_len);
    buffer->len += text_len;
    buffer->dirty = 1;
    return 0;
}

int dee_buffer_delete(DeeBuffer *buffer, size_t at, size_t len) {
    if (at > buffer->len || len > buffer->len - at) {
        return -1;
    }

    if (len == 0) {
        return 0;
    }

    memmove(buffer->data + at, buffer->data + at + len,
            buffer->len - at - len + 1);
    buffer->len -= len;
    buffer->dirty = 1;
    return 0;
}
