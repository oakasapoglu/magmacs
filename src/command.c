#include "editor.h"

bool quit_editor = false;


// move

void command_cursor_right(void) {}

void command_cursor_left(void) {}

void command_cursor_up(void) {}

void command_cursor_down(void) {}

// move advanced

void command_cursor_bol(void) {}

void command_cursor_eol(void) {}

void command_cursor_bof(void) {}

void command_cursor_eof(void) {}

// insert and delete

void command_insert_char(char c) { (void)c; }

void command_insert_newline(void) {}

void command_delete_back(void) {}

void command_delete_forward(void) {}

// addsfsd

void command_execute_extended_command(void) {}

void command_eval_region(void) {}

// asd

void command_switch_to_buffer(void) {}

void command_eval_buffer(void) {}

void command_eval_last_sexp(void) {}

void command_global_set_key(void) {}

void command_other_window(void) {}

void command_quit(void) {
    quit_editor = true;
}

