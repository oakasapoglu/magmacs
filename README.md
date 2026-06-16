# Magmacs

Magmacs is a lightweight, Emacs-like text editor featuring a standard C core (the bedrock) and an optional Embeddable Common Lisp (ECL) runtime (the lava) for dynamic, live-reloadable extension.

## The Lava & Obsidian Metaphor

Magmacs is designed around the cycle of volcanic solidification (as detailed in [docs/lore.md](docs/lore.md)):
*   **The Lava (Lisp Subsystem)**: A hot, fluid, and malleable playground. New features, keymaps, and commands are prototyped live in Lisp without needing to recompile the editor.
*   **The Obsidian (C Engine)**: A razor-sharp, hard volcanic glass. Once a feature is proven in the Lisp laboratory, it is translated into standard C and compiled into the core registry.
*   **The Bedrock**: The C engine runs completely standalone, growing stronger over time as features are promoted.

For a deeper dive into the system concepts, see [docs/design.md](docs/design.md).

## Build & Run

All compiled targets are output to the `build/` directory.

### 1. Pure C Mode (Default / Basalt)
The standard build requires no Lisp dependencies. It compiles the C core into a lightweight, standalone terminal editor.

```sh
make
# or: make basalt
./build/magmacs
```

### 2. ECL-Enabled Mode (Lava)
Compiles the editor with Embeddable Common Lisp (ECL) runtime integration.

```sh
make lava
./build/magmacs
```

### 3. Utility Targets
*   **Run**: `make run` executes the compiled binary (`./build/magmacs`).
*   **Clean**: `make clean` removes the `build/` directory and intermediate object files.
*   **Dependency Check**: `make check-deps` runs validation checks for standard compiler, ncurses, and ECL settings.

## License

This project is licensed under the Apache License, Version 2.0. See the [LICENSE](LICENSE) file for the full text.

