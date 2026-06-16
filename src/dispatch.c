#include "editor.h"

void dispatch_key(int key) {
  if (key == CTRL_KEY('c')) {
    command_quit();
  }
}
