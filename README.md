# Magmacs

Magmacs is a lightweight, Emacs-like text editor featuring a standard C core (the bedrock) and an optional Embeddable Common Lisp (ECL) runtime (the lava) for dynamic, live-reloadable extension.

## The Lava & Obsidian Metaphor

Magmacs is designed around the cycle of volcanic solidification (as detailed in [docs/lore.md](docs/lore.md)):
*   **The Lava (Lisp Subsystem)**: A hot, fluid, and malleable playground. New features, keymaps, and commands are prototyped live in Lisp without needing to recompile the editor.
*   **The Obsidian (C Engine)**: A razor-sharp, hard volcanic glass. Once a feature is proven in the Lisp laboratory, it is translated into standard C and compiled into the core registry.
*   **The Bedrock**: The C engine runs completely standalone and dependency-free, growing stronger over time as features are promoted.

For a deeper dive into the system concepts, see [docs/design.md](docs/design.md).

## Build & Run

### 1. Pure C Mode (Default)
The standard build requires no Lisp dependencies. It compiles the C core into a lightweight, standalone terminal editor.

```sh
make
./magmacs
```

### 2. ECL-Enabled Mode
Checks whether the ECL runtime is available on your system for extension work.
