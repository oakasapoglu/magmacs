#include "editor.h"
#include <stdio.h>

EditorState E;

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    
    // Initialize terminal and first buffer
    terminal_init();
    
    printf("Magmacs: Basalt Bedrock Initialized.\n");
    
    terminal_teardown();
    return 0;
}
