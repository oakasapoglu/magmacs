# Magmacs Project TODO

## 1. Keybindings & Navigation
- [ ] Implement line-by-line scrolling functions:
  - `C-<down>` / `M-x scroll-up-line`
  - `C-<up>` / `M-x scroll-down-line`
- [ ] Add word-level navigation:
  - `C-<left>` / `M-b` (`left-word` / `backward-word`)
  - `C-<right>` / `M-f` (`right-word` / `forward-word`)
- [ ] Uncomment and bind beginning/end of buffer commands:
  - `M-<` (`beginning-of-buffer`)
  - `M->` (`end-of-buffer`)

## 2. Core Editor Infrastructure (The Bedrock)
- [ ] **Window Management**:
  - Implement `command_other_window` to cycle focus between multiple active windows.
  - Implement window splitting capabilities (e.g. split window horizontally/vertically).
- [ ] **Buffer Management**:
  - Implement `command_switch_to_buffer` to interactively swap the current window's buffer.
  - Support buffer lists and listing open buffers (`C-x C-b`).

## 3. Lisp & ECL Integration (The Lava Layer)
- [ ] **Interactive Command Execution**:
  - Complete `command_execute_extended_command` (`M-x`) to interactively search and run commands.
- [ ] **Lisp Code Evaluation**:
  - Implement `command_eval_buffer` to evaluate the entire current buffer as Lisp code.
  - Implement `command_eval_region` to evaluate selected text/regions.
- [ ] **Runtime Customization**:
  - Implement `command_global_set_key` to bind keys to functions dynamically at runtime.
- [ ] **Dynamic Dispatch**:
  - Implement `ecl_is_active` and `ecl_dispatch_key` to route raw input events directly to Lisp handlers.
- [ ] **FFI Bindings**:
  - Expose buffer primitives (e.g. `buffer_insert_char`, `buffer_delete_back`) and cursor state to ECL.
