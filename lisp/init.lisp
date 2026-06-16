;;; Magmacs User Initialization File

(format t "Magmacs: init.lisp loaded.~%")

(defun fib (n)
  "Calculate the Nth Fibonacci number."
  (if (< n 2)
      n
      (+ (fib (- n 1)) (fib (- n 2)))))

(defun square (x)
  "Calculate the square of X."
  (* x x))

(defun greet (name)
  "Return a friendly greeting."
  (format nil "Hello, ~A! Welcome to Magmacs Lava." name))
