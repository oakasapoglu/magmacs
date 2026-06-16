(require :gray-streams)

(defclass editor-output-stream (gray:fundamental-character-output-stream)
  ((buf :initform (make-array 0 :element-type 'character :adjustable t :fill-pointer 0) :accessor stream-buf)))

(defmethod gray:stream-write-char ((stream editor-output-stream) char)
  (if (char= char #\Newline)
      (progn
        (lisp-editor-print (stream-buf stream))
        (setf (fill-pointer (stream-buf stream)) 0))
      (vector-push-extend char (stream-buf stream)))
  char)

(defmethod gray:stream-write-string ((stream editor-output-stream) string &optional start end)
  (let ((s (or start 0))
        (e (or end (length string))))
    (loop for i from s below e
          do (gray:stream-write-char stream (char string i))))
  string)

(defmethod gray:stream-force-output ((stream editor-output-stream))
  (when (> (length (stream-buf stream)) 0)
    (lisp-editor-print (stream-buf stream))
    (setf (fill-pointer (stream-buf stream)) 0))
  nil)

(let ((out (make-instance 'editor-output-stream)))
  (setq *standard-output* out)
  (setq *error-output* out)
  (setq *trace-output* out))
