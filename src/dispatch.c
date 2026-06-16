#include "editor.h"
#include <ncurses.h>

#define CTRL_KEY(k) ((k) & 0x1f)
#define ALT_KEY(k) ((k) | 0x80)

#define KEY_DOWN 258
#define KEY_UP 259
#define KEY_LEFT 260
#define KEY_RIGHT 261

#define KEY_BACKSPACE 263

void dispatch_key(int key) {

#ifdef WITH_ECL
  if (ecl_is_active()) {
    ecl_dispatch_key(key);
    return;
  }
#endif

  switch (key) {

  case CTRL_KEY('c'):
    command_quit();
    break;

  case CTRL_KEY('x'):
    command_eval_expression();
    break;

  case ALT_KEY('x'):
    command_execute_extended_command();
    break;

  case CTRL_KEY('s'):
    command_save_buffer();
    break;

  case KEY_UP:
    command_cursor_up();
    break;
  case KEY_DOWN:
    command_cursor_down();
    break;
  case KEY_LEFT:
    command_cursor_left();
    break;
  case KEY_RIGHT:
    command_cursor_right();
    break;

  case 127:
  case 8:
  case KEY_BACKSPACE:
    command_delete_back();
    break;

  case '\r':
  case '\n':
    command_insert_newline();
    break;

  default:
    if (key >= 32 && key <= 126) {
      command_insert_char((char)key);
    }
    break;
  }
}
