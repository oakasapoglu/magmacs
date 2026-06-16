#include "editor.h"

EditorState E;

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  // Initialize terminal
  terminal_init();

  // Main editor loop
  while (!quit_editor) {
    int key = input_read_key();
    dispatch_key(key);
  }

  // Clean up
  terminal_teardown();
  return 0;
}
