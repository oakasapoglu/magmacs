;;;; Deepecl Lisp power-mode skeleton.

(defpackage #:deepecl
  (:use #:cl)
  (:export #:install-dispatcher
           #:dispatch-event))

(in-package #:deepecl)

(defun install-dispatcher ()
  "Future entry point called by the C ECL bridge."
  nil)

(defun dispatch-event (event)
  "Future Lisp command dispatcher."
  (declare (ignore event))
  nil)
