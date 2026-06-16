#include "editor.h"
#include <ncurses.h>

#ifndef CTRL_KEY
#define CTRL_KEY(k) ((k) & 0x1f)
#endif

#ifndef ALT_KEY
#define ALT_KEY(k) ((k) | 0x80)
#endif

/* =============================================================================
 * Reference: Common ncurses key codes (already defined in <ncurses.h>)
 * =============================================================================
 *  Arrow Keys:
 *    KEY_UP         0403 (259)  - Up-arrow key
 *    KEY_DOWN       0402 (258)  - Down-arrow key
 *    KEY_LEFT       0404 (260)  - Left-arrow key
 *    KEY_RIGHT      0405 (261)  - Right-arrow key
 *
 *  Navigation & Editing Keys:
 *    KEY_BACKSPACE  0407 (263)  - Backspace key
 *    KEY_DC         0512 (330)  - Delete character key
 *    KEY_IC         0513 (331)  - Insert char/char mode key
 *    KEY_HOME       0406 (262)  - Home key
 *    KEY_END        0550 (360)  - End key
 *    KEY_PPAGE      0523 (339)  - Page Up key
 *    KEY_NPAGE      0522 (338)  - Page Down key
 *
 *  Function Keys:
 *    KEY_F(n)      (KEY_F0 + n) - Function key F1-F64 (e.g. KEY_F(1) for F1)
 *
 * =============================================================================
 */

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

  case CTRL_KEY('l'):
    command_eval_last_sexp();
    break;

  case ALT_KEY('x'):
    command_execute_extended_command();
    break;

  case CTRL_KEY('s'):
    command_save_buffer();
    break;

  case CTRL_KEY('a'):
    command_cursor_bol();
    break;

  case CTRL_KEY('e'):
    command_cursor_eol();
    break;
  /*
  case CTRL_KEY('<'):
    command_cursor_bof();
    break;

  case CTRL_KEY('>'):
    command_cursor_eof();
    break;
 */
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
