#include "editor.h"
#include <stdio.h>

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
  E.message_time = 0;
  E.message_timeout = 1.2;
  E.opt_emacs_modeline = true;
  E.opt_vim_tildes = false;

  // E.opt_emacs_modeline = false;
  // E.opt_vim_tildes = true;
}

void editor_teardown(void) {
  window_free(E.current_window);
  buffer_free(E.buffers);
}

void editor_handle_cmdline_args(int argc, char **argv) {
  if (argc < 2)
    return;
  const char *filename = argv[1];
  Buffer *buf = buffer_create(filename, filename);
  bool loaded = buffer_load_file(buf, filename);

  // Swap scratch buffer/window for the requested file
  window_free(E.current_window);
  buffer_free(E.buffers);
  Window *win = window_create(buf);
  E.buffers = buf;
  E.windows = win;
  E.current_window = win;

  if (!loaded)
    snprintf(E.message, sizeof(E.message), "New file: %s", filename);
}

int main(int argc, char **argv) {
  // Initialize editor state first
  editor_init();

#ifdef WITH_ECL
  ecl_init();
#endif

  // Parse command-line arguments (e.g. file to open)
  editor_handle_cmdline_args(argc, argv);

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

#ifdef WITH_ECL
  ecl_teardown();
#endif

  // Clean up editor state last
  editor_teardown();

  return 0;
}
