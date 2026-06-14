#include "../../src/editor.h"

int dee_ecl_attach(DeeEditor *editor) {
    (void)editor;

    /*
     * Deferred:
     * - initialize ECL
     * - expose C primitives to Lisp
     * - load lisp/core.lisp
     * - install a Lisp dispatcher in editor->dispatcher
     */
    return -1;
}
