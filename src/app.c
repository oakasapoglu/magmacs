#include "editor.h"

#include <stdio.h>
#include <string.h>

static int editor_init(DeeEditor *editor) {
    memset(editor, 0, sizeof(*editor));
    editor->running = 1;

    if (dee_buffer_init(&editor->buffer) != 0) {
        return -1;
    }

    dee_dispatch_install_c_boot(editor);
    dee_editor_message(editor, "Deepecl skeleton: C core active");
    return 0;
}

static void editor_destroy(DeeEditor *editor) {
    dee_buffer_destroy(&editor->buffer);
}

void dee_editor_message(DeeEditor *editor, const char *message) {
    if (!message) {
        message = "";
    }

    snprintf(editor->status, sizeof(editor->status), "%s", message);
}

int dee_app_run(int argc, char **argv) {
    DeeEditor editor;
    DeeInputEvent event;
    (void)argc;
    (void)argv;

    if (editor_init(&editor) != 0) {
        return 1;
    }

    if (dee_terminal_enter() != 0) {
        editor_destroy(&editor);
        return 1;
    }

    while (editor.running) {
        dee_render(&editor);

        if (dee_input_read(&event) != 0) {
            dee_editor_message(&editor, "input error");
            break;
        }

        dee_dispatch_event(&editor, &event);
    }

    dee_terminal_leave();
    editor_destroy(&editor);
    return 0;
}
