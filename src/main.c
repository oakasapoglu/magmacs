#include "editor.h"

EditorState E;

void editor_init(void) {
  Buffer *scratch = buffer_create("*scratch*", NULL);
  Window *win = window_create(scratch);

  E.buffers = scratch;
  E.windows = win;
  E.current_window = win;

  E.screen_rows = 0;
  E.screen_cols = 0;
  E.message[0] = '\0';
  E.opt_emacs_modeline = true;
  E.opt_vim_tildes = false;

  E.opt_emacs_modeline = false;
  E.opt_vim_tildes = true;
}

void editor_teardown(void) {
  window_free(E.current_window);
  buffer_free(E.buffers);
}

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  // Initialize editor state first
  editor_init();

  // Initialize terminal next
  terminal_init();

  // Main editor loop
  while (!quit_editor) {
    render_refresh_screen();
    int key = input_read_key();
    dispatch_key(key);
  }

  // Clean up terminal first
  terminal_teardown();

  // Clean up editor state last
  editor_teardown();

  return 0;
}
