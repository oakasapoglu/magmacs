# Deepecl Design Draft

## Identity

Deepecl is a C editor whose optional ECL mode acts as a live research lab for
features that can later be promoted back into the dependency-free core.

## Layers

```text
C core
  terminal setup and cleanup
  input events
  buffers
  rendering
  primitive commands
  emergency dispatcher

optional ECL layer
  Lisp dispatcher
  user init
  eval-last-sexp
  custom commands
  hooks and modes

promotion path
  prototype in Lisp
  use daily
  port stable features into C
```

## Runtime

```text
start
  initialize C app
  install C dispatcher
  optionally attach ECL later
  enter event loop

event loop
  read input event
  send event to active dispatcher
  render current editor state
```

## Rule

C exposes mechanisms and primitives. Lisp owns policy when power mode is active.
