# Deepecl

Deepecl is planned as a small Emacs-like editor with a dependency-free C core
and an optional ECL-powered mode for live extension.

## Design

- The C core is the stable editor: terminal handling, buffers, rendering, files,
  primitive commands, and an emergency dispatcher.
- ECL is optional. When attached, it can install a Lisp dispatcher and provide
  commands, keymaps, hooks, eval, modes, and init files.
- Lisp is the lab. Useful Lisp features can later be promoted into the C core
  under the same command names.

## Build

```sh
make
./deepecl
```

The base build does not require ECL.

```sh
make ecl-check
```

checks whether ECL is available for future power-mode work.
