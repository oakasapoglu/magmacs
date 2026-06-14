#ifndef DEEPECL_EDITOR_H
#define DEEPECL_EDITOR_H

#include <stddef.h>

typedef struct DeeBuffer DeeBuffer;
typedef struct DeeEditor DeeEditor;
typedef struct DeeInputEvent DeeInputEvent;
typedef struct DeeMinibuffer DeeMinibuffer;

typedef int (*DeeDispatchFn)(DeeEditor *editor, const DeeInputEvent *event,
                             void *userdata);
typedef int (*DeeCommandFn)(DeeEditor *editor, int argc, const char **argv,
                            void *userdata);

typedef struct {
    DeeDispatchFn dispatch;
    void *userdata;
    const char *name;
} DeeDispatcher;

typedef struct {
    const char *name;
    const char *doc;
    DeeCommandFn fn;
    void *userdata;
} DeeCommand;

typedef enum {
    DEE_INPUT_NONE = 0,
    DEE_INPUT_KEY,
    DEE_INPUT_QUIT
} DeeInputKind;

typedef enum {
    DEE_MODE_NORMAL = 0,
    DEE_MODE_MINIBUFFER
} DeeMode;

typedef enum {
    DEE_MINIBUFFER_NONE = 0,
    DEE_MINIBUFFER_EXECUTE_COMMAND
} DeeMinibufferAction;

struct DeeInputEvent {
    DeeInputKind kind;
    int key;
};

struct DeeBuffer {
    char *data;
    size_t len;
    size_t cap;
    char *filename;
    int dirty;
};

struct DeeMinibuffer {
    char prompt[64];
    char input[256];
    size_t point;
    DeeMinibufferAction action;
};

struct DeeEditor {
    DeeBuffer buffer;
    DeeMinibuffer minibuffer;
    size_t point;
    DeeMode mode;
    DeeDispatcher dispatcher;
    int meta_pending;
    int running;
    char status[256];
};

int dee_app_run(int argc, char **argv);

int dee_buffer_init(DeeBuffer *buffer);
void dee_buffer_destroy(DeeBuffer *buffer);
int dee_buffer_insert(DeeBuffer *buffer, size_t at, const char *text);
int dee_buffer_delete(DeeBuffer *buffer, size_t at, size_t len);

void dee_minibuffer_start(DeeEditor *editor, const char *prompt,
                          DeeMinibufferAction action);
void dee_minibuffer_cancel(DeeEditor *editor);
int dee_minibuffer_handle_event(DeeEditor *editor,
                                const DeeInputEvent *event);

int dee_command_register(DeeEditor *editor, const DeeCommand *command);
int dee_command_execute(DeeEditor *editor, const char *name, int argc,
                        const char **argv);

void dee_dispatch_install_c_boot(DeeEditor *editor);
int dee_dispatch_event(DeeEditor *editor, const DeeInputEvent *event);

int dee_input_read(DeeInputEvent *event);

int dee_render(DeeEditor *editor);

int dee_terminal_enter(void);
void dee_terminal_leave(void);

void dee_editor_message(DeeEditor *editor, const char *message);

#endif
