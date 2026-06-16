#include "editor.h"

#define CTRL_KEY(k) ((k) & 0x1f)
#define ALT_KEY(k) ((k) | 0x80)

#define KEY_DOWN 258
#define KEY_UP 259
#define KEY_LEFT 260
#define KEY_RIGHT 261

void dispatch_key(int key) {
  switch (key) {

  case CTRL_KEY('c'):
    command_quit();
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
  default:
    break;
  }
}
