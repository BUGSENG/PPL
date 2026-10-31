((x=max(p,q) when both parameters are at most three.)
 (if #[-1 0 3]
   (if #[0 -1 3]
     (if #[1 -1 0] (list #[1 0 0]) (list #[0 1 0]))
     ())
   ()))
