(* Load the dependency, bindings and test modules into a plain native host.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. *)
let () =
  for i = 1 to Array.length Sys.argv - 1 do
    Dynlink.loadfile Sys.argv.(i)
  done
