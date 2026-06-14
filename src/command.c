#include "editor.h"

#include <string.h>

static size_t line_start(const DeeBuffer *buffer, size_t point) {
    while (point > 0 && buffer->data[point - 1] != '\n') {
        point--;
    }

    return point;
}

static size_t line_end(const DeeBuffer *buffer, size_t point) {
    while (point < buffer->len && buffer->data[point] != '\n') {
        point++;
    }

    return point;
}

static size_t point_column(const DeeBuffer *buffer, size_t point) {
    return point - line_start(buffer, point);
}

static void move_to_column(DeeEditor *editor, size_t start, size_t column) {
    size_t end = line_end(&editor->buffer, start);
    size_t target = start + column;

    editor->point = target < end ? target : end;
}

static int cmd_left_char(DeeEditor *editor) {
    if (editor->point > 0) {
        editor->point--;
    }

    return 0;
}

static int cmd_right_char(DeeEditor *editor) {
    if (editor->point < editor->buffer.len) {
        editor->point++;
    }

    return 0;
}

static int cmd_previous_line(DeeEditor *editor) {
    size_t current_start;
    size_t previous_end;
    size_t previous_start;
    size_t column;

    current_start = line_start(&editor->buffer, editor->point);
    if (current_start == 0) {
        return 0;
    }

    column = point_column(&editor->buffer, editor->point);
    previous_end = current_start - 1;
    previous_start = line_start(&editor->buffer, previous_end);
    move_to_column(editor, previous_start, column);
    return 0;
}

static int cmd_next_line(DeeEditor *editor) {
    size_t current_end;
    size_t next_start;
    size_t column;

    current_end = line_end(&editor->buffer, editor->point);
    if (current_end >= editor->buffer.len) {
        return 0;
    }

    column = point_column(&editor->buffer, editor->point);
    next_start = current_end + 1;
    move_to_column(editor, next_start, column);
    return 0;
}

int dee_command_register(DeeEditor *editor, const DeeCommand *command) {
    (void)editor;
    (void)command;

    /* Deferred: runtime command table for C commands and promoted features. */
    return 0;
}

int dee_command_execute(DeeEditor *editor, const char *name, int argc,
                        const char **argv) {
    (void)argc;
    (void)argv;

    if (!name) {
        return -1;
    }

    if (strcmp(name, "quit") == 0) {
        editor->running = 0;
        return 0;
    }

    if (strcmp(name, "execute-extended-command") == 0) {
        dee_minibuffer_start(editor, "M-x ",
                             DEE_MINIBUFFER_EXECUTE_COMMAND);
        return 0;
    }

    if (strcmp(name, "left-char") == 0) {
        return cmd_left_char(editor);
    }

    if (strcmp(name, "right-char") == 0) {
        return cmd_right_char(editor);
    }

    if (strcmp(name, "previous-line") == 0) {
        return cmd_previous_line(editor);
    }

    if (strcmp(name, "next-line") == 0) {
        return cmd_next_line(editor);
    }

    if (strcmp(name, "self-insert-demo") == 0) {
        if (dee_buffer_insert(&editor->buffer, editor->point, "x") == 0) {
            editor->point++;
            return 0;
        }

        return -1;
    }

    dee_editor_message(editor, "unknown command");
    return -1;
}
