#include "editor.h"

#include <ctype.h>
#include <curses.h>

#define CTRL_KEY(k) ((k) & 0x1f)
#define META_KEY(k) ((k) | 0x80)

static int c_boot_dispatch(DeeEditor *editor, const DeeInputEvent *event,
                           void *userdata) {
    char text[2];
    (void)userdata;

    if (editor->mode == DEE_MODE_MINIBUFFER) {
        return dee_minibuffer_handle_event(editor, event);
    }

    if (event->kind == DEE_INPUT_QUIT || event->key == CTRL_KEY('q') ||
        event->key == CTRL_KEY('c')) {
        return dee_command_execute(editor, "quit", 0, NULL);
    }

    if (event->kind != DEE_INPUT_KEY) {
        return 0;
    }

    if (editor->point > editor->buffer.len) {
        editor->point = editor->buffer.len;
    }

    if (editor->meta_pending) {
        editor->meta_pending = 0;
        if (event->key == 'x' || event->key == 'X') {
            return dee_command_execute(editor, "execute-extended-command", 0,
                                       NULL);
        }

        dee_editor_message(editor, "Undefined meta key");
        return 0;
    }

    if (event->key == META_KEY('x') || event->key == META_KEY('X')) {
        return dee_command_execute(editor, "execute-extended-command", 0,
                                   NULL);
    }

    if (event->key == 27) {
        editor->meta_pending = 1;
        dee_editor_message(editor, "ESC-");
        return 0;
    }

    if (event->key == KEY_LEFT) {
        return dee_command_execute(editor, "left-char", 0, NULL);
    }

    if (event->key == KEY_RIGHT) {
        return dee_command_execute(editor, "right-char", 0, NULL);
    }

    if (event->key == KEY_UP) {
        return dee_command_execute(editor, "previous-line", 0, NULL);
    }

    if (event->key == KEY_DOWN) {
        return dee_command_execute(editor, "next-line", 0, NULL);
    }

    if (event->key == KEY_BACKSPACE || event->key == 127 ||
        event->key == '\b') {
        if (editor->point == 0) {
            return 0;
        }

        editor->point--;
        return dee_buffer_delete(&editor->buffer, editor->point, 1);
    }

    if (event->key == KEY_ENTER || event->key == '\r' ||
        event->key == '\n') {
        if (dee_buffer_insert(&editor->buffer, editor->point, "\n") == 0) {
            editor->point++;
            return 0;
        }

        return -1;
    }

    if (event->key >= 0 && event->key <= 255 && isprint(event->key)) {
        text[0] = (char)event->key;
        text[1] = '\0';
        if (dee_buffer_insert(&editor->buffer, editor->point, text) == 0) {
            editor->point++;
            return 0;
        }

        return -1;
    }

    dee_editor_message(editor, "C boot dispatcher: unbound key");
    return 0;
}

void dee_dispatch_install_c_boot(DeeEditor *editor) {
    editor->dispatcher.dispatch = c_boot_dispatch;
    editor->dispatcher.userdata = NULL;
    editor->dispatcher.name = "c-boot";
}

int dee_dispatch_event(DeeEditor *editor, const DeeInputEvent *event) {
    if (!editor->dispatcher.dispatch) {
        dee_dispatch_install_c_boot(editor);
    }

    return editor->dispatcher.dispatch(editor, event,
                                       editor->dispatcher.userdata);
}
