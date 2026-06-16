#include "editor.h"

#ifdef WITH_ECL
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <ecl/ecl.h>
#pragma GCC diagnostic pop

void ecl_init(void) {
  int argc = 1;
  char *argv[] = {""};
  cl_boot(argc, argv);
}

void ecl_teardown(void) { cl_shutdown(); }

void ecl_dispatch_key(int key) { (void)key; }

bool ecl_is_active(void) { return false; }

#endif
