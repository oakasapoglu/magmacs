#include "editor.h"
#include <ncurses.h>

EditorState E;

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    
    // Initialize terminal
    terminal_init();
    
    // Wait for any key press to exit
    getch();
    
    // Clean up
    terminal_teardown();
    return 0;
}
