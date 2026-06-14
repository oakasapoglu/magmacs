#include "editor.h"

#include <curses.h>
#include <string.h>

static void render_buffer(const DeeBuffer *buffer, int max_y) {
    int y = 2;
    int x = 0;
    size_t i;

    if (max_y < 4 || COLS <= 0) {
        return;
    }

    for (i = 0; i < buffer->len && y < max_y - 2; i++) {
        if (buffer->data[i] == '\n') {
            y++;
            x = 0;
            continue;
        }

        mvaddch(y, x, (unsigned char)buffer->data[i]);
        x++;

        if (x >= COLS) {
            y++;
            x = 0;
        }
    }
}

static void point_to_screen(const DeeBuffer *buffer, size_t point, int max_y,
                            int *screen_y, int *screen_x) {
    int y = 2;
    int x = 0;
    size_t i;

    if (max_y < 4 || COLS <= 0) {
        *screen_y = 0;
        *screen_x = 0;
        return;
    }

    if (point > buffer->len) {
        point = buffer->len;
    }

    for (i = 0; i < point && i < buffer->len && y < max_y - 2; i++) {
        if (buffer->data[i] == '\n') {
            y++;
            x = 0;
            continue;
        }

        x++;
        if (x >= COLS) {
            y++;
            x = 0;
        }
    }

    if (y >= max_y - 2) {
        y = max_y - 3;
    }

    *screen_y = y;
    *screen_x = x;
}

int dee_render(DeeEditor *editor) {
    int max_y;
    int max_x;
    int cursor_y;
    int cursor_x;
    size_t prompt_len;

    getmaxyx(stdscr, max_y, max_x);
    erase();

    if (max_y < 4 || max_x < 1) {
        mvprintw(0, 0, "terminal too small");
        refresh();
        return 0;
    }

    if (editor->point > editor->buffer.len) {
        editor->point = editor->buffer.len;
    }

    mvprintw(0, 0, "Deepecl");
    mvprintw(0, 10, "dispatcher: %s",
             editor->dispatcher.name ? editor->dispatcher.name : "none");
    mvhline(1, 0, ACS_HLINE, max_x);

    render_buffer(&editor->buffer, max_y);

    mvhline(max_y - 2, 0, ACS_HLINE, max_x);

    if (editor->mode == DEE_MODE_MINIBUFFER) {
        mvprintw(max_y - 1, 0, "%s%s", editor->minibuffer.prompt,
                 editor->minibuffer.input);
        prompt_len = strlen(editor->minibuffer.prompt);
        cursor_y = max_y - 1;
        cursor_x = (int)(prompt_len + editor->minibuffer.point);
        if (cursor_x >= max_x) {
            cursor_x = max_x - 1;
        }
        move(cursor_y, cursor_x);
        refresh();
        return 0;
    }

    mvprintw(max_y - 1, 0, "%s", editor->status);

    point_to_screen(&editor->buffer, editor->point, max_y, &cursor_y,
                    &cursor_x);
    move(cursor_y, cursor_x);

    refresh();
    return 0;
}
