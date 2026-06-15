#include "editor.h"

#ifdef WITH_ECL

void ecl_init(void) {
}

void ecl_teardown(void) {
}

void ecl_dispatch_key(int key) {
    (void)key;
}

bool ecl_is_active(void) {
    return false;
}

#endif
