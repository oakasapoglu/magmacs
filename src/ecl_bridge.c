#include "editor.h"

#ifdef WITH_ECL
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <ecl/ecl.h>
#pragma GCC diagnostic pop

static cl_object lisp_editor_print(cl_object str) {
  cl_object base_str = si_copy_to_simple_base_string(str);
  const char *c_str = ecl_base_string_pointer_safe(base_str);
  editor_print("%s", c_str);
  return ECL_NIL;
}

void ecl_init(void) {
  int argc = 1;
  char *argv[] = {""};
  cl_boot(argc, argv);

  // Register C print function in Lisp
  ecl_def_c_function(c_string_to_object("LISP-EDITOR-PRINT"),
                     (cl_objectfn_fixed)lisp_editor_print, 1);

  // Load custom Gray Stream output redirection
  cl_safe_eval(
      c_string_to_object("(load \"lisp/streams.lisp\" :if-does-not-exist nil)"),
      ECL_NIL, ECL_NIL);

  // Load user core lisp definitions on boot
  cl_safe_eval(
      c_string_to_object("(load \"lisp/core.lisp\" :if-does-not-exist nil)"),
      ECL_NIL, ECL_NIL);

  // Load custom init file on boot
  cl_safe_eval(
      c_string_to_object("(load \"lisp/init.lisp\" :if-does-not-exist nil)"),
      ECL_NIL, ECL_NIL);
}

void ecl_teardown(void) { cl_shutdown(); }

void ecl_dispatch_key(int key) { (void)key; }

bool ecl_is_active(void) { return false; }

#endif
