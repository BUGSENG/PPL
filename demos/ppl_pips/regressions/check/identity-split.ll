((Balanced comments (including (nested) text) do not define names.)
 (if #[1 -3]
   (list #[1 0])
   (if #[-1 0] (list #[1 0]) (list #[1 0]))))
