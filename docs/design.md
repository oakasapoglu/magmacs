# Magmacs System Architecture

*   **C Core (Mechanisms & Primitives)**: A standalone C engine that implements the editor's mechanisms—buffer state mutation, terminal I/O, and screen rendering. It runs independently and exposes its primitives to the extension layer.
*   **ECL Layer (Policy & Dispatch)**: An optional runtime environment that assumes ownership of editor policy (event routing, keymaps, and modes) when initialized. It interprets user input and calls C primitives to execute operations.
*   **Promotion Path (The Research Lab)**: A workflow where features are prototyped and run live in the ECL layer, then translated into C primitives and registered natively. This allows the C core to grow incrementally over time.


# Magmacs Design

### 1. Dual-Build Architecture
* **Pure C Mode**: A fast, dependency-free terminal text editor. It uses a built-in C event dispatcher and C command registry to handle everything.
* **ECL Extensible Mode**: Boots up ECL at runtime. A C bridge routes key events straight to Lisp, giving Lisp full control of editing policies, keymaps, and active dispatching.

### 2. The Development Flow
* **Prototype in Lisp**: Write and live-reload new commands/features inside Lisp.
* **Port to C**: Once a feature is stable, rewrite it in C, add it to C's command registry, and delete it from Lisp.
* **Result**: The base C editor continuously grows stronger, while Lisp remains your dynamic research lab.

### 3. File Architecture: Basalt & Lava Split

This section outlines the architectural division of the Magmacs source files. By separating our C components from the Lisp layer, we divide the codebase into three tiers:

Especially those files will have heavy interoperability between C and Lisp:
* `command.c`
* `buffer.c`


#### The Molten Lava (Lisp Policy)
*Defines key dispatching, editing commands, and user inputs. These components are moving to Lisp to enable dynamic runtime extension and fully customizable key bindings without recompilation.*
* `dispatch.c`
* `command.c`
* `input.c`

#### The Obsidian Crust (C Data & Lisp Bridge)
*Manages speed-critical data structures (gap buffers, windows, viewports) in C, while exposing their interfaces to Lisp through FFI bindings to keep the C speed but Lisp flexibility.*
* `buffer.c`
* `window.c`
* `ecl_bridge.c`
* `editor.h`

#### The Basalt Bedrock (C Drivers)
*Acts as the static host platform. It handles terminal setup, boots the Lisp runtime, routes raw OS events, and performs high-speed screen redrawing.*
* `render.c`
* `terminal.c`
* `main.c`
