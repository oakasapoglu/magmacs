#include "editor.h"

#include <ctype.h>
#include <curses.h>
#include <stdio.h>
#include <string.h>

#define CTRL_KEY(k) ((k) & 0x1f)

static int minibuffer_accept(DeeEditor *editor) {
    char command[sizeof(editor->minibuffer.input)];

    snprintf(command, sizeof(command), "%s", editor->minibuffer.input);
    editor->mode = DEE_MODE_NORMAL;
    editor->minibuffer.action = DEE_MINIBUFFER_NONE;
    editor->minibuffer.input[0] = '\0';
    editor->minibuffer.point = 0;

    if (command[0] == '\0') {
        dee_editor_message(editor, "Quit");
        return 0;
    }

    return dee_command_execute(editor, command, 0, NULL);
}

void dee_minibuffer_start(DeeEditor *editor, const char *prompt,
                          DeeMinibufferAction action) {
    if (!prompt) {
        prompt = "";
    }

    snprintf(editor->minibuffer.prompt, sizeof(editor->minibuffer.prompt),
             "%s", prompt);
    editor->minibuffer.input[0] = '\0';
    editor->minibuffer.point = 0;
    editor->minibuffer.action = action;
    editor->mode = DEE_MODE_MINIBUFFER;
}

void dee_minibuffer_cancel(DeeEditor *editor) {
    editor->mode = DEE_MODE_NORMAL;
    editor->minibuffer.action = DEE_MINIBUFFER_NONE;
    editor->minibuffer.input[0] = '\0';
    editor->minibuffer.point = 0;
    dee_editor_message(editor, "Quit");
}

int dee_minibuffer_handle_event(DeeEditor *editor,
                                const DeeInputEvent *event) {
    size_t len;
    char *input = editor->minibuffer.input;
    char text[2];

    if (event->kind != DEE_INPUT_KEY) {
        return 0;
    }

    if (event->key == CTRL_KEY('g')) {
        dee_minibuffer_cancel(editor);
        return 0;
    }

    if (event->key == KEY_ENTER || event->key == '\r' ||
        event->key == '\n') {
        return minibuffer_accept(editor);
    }

    len = strlen(input);
    if (editor->minibuffer.point > len) {
        editor->minibuffer.point = len;
    }

    if (event->key == KEY_LEFT) {
        if (editor->minibuffer.point > 0) {
            editor->minibuffer.point--;
        }
        return 0;
    }

    if (event->key == KEY_RIGHT) {
        if (editor->minibuffer.point < len) {
            editor->minibuffer.point++;
        }
        return 0;
    }

    if (event->key == KEY_BACKSPACE || event->key == 127 ||
        event->key == '\b') {
        if (editor->minibuffer.point == 0) {
            return 0;
        }

        editor->minibuffer.point--;
        memmove(input + editor->minibuffer.point,
                input + editor->minibuffer.point + 1,
                len - editor->minibuffer.point);
        return 0;
    }

    if (event->key >= 0 && event->key <= 255 && isprint(event->key)) {
        if (len + 1 >= sizeof(editor->minibuffer.input)) {
            dee_editor_message(editor, "Minibuffer is full");
            return 0;
        }

        text[0] = (char)event->key;
        text[1] = '\0';
        memmove(input + editor->minibuffer.point + 1,
                input + editor->minibuffer.point,
                len - editor->minibuffer.point + 1);
        input[editor->minibuffer.point] = text[0];
        editor->minibuffer.point++;
        return 0;
    }

    return 0;
}
