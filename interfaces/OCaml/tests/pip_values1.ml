(* PIP affine result conversion regression tests.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>. *)

open Ppl_ocaml

let checks = ref 0
let check message condition =
  incr checks;
  if not condition then failwith message
let rec evaluate variables = function
  | Variable i -> variables.(i)
  | Coefficient n -> n
  | Unary_Plus e -> evaluate variables e
  | Unary_Minus e -> Z.neg (evaluate variables e)
  | Plus (e,f) -> Z.add (evaluate variables e) (evaluate variables f)
  | Minus (e,f) -> Z.sub (evaluate variables e) (evaluate variables f)
  | Times (n,e) -> Z.mul n (evaluate variables e)
let c n = Coefficient (Z.of_int n)
let x = Variable 0 and p = Variable 1
let keep problem =
  ignore (ppl_PIP_Problem_space_dimension (Sys.opaque_identity problem))
let test_constant get n =
  let problem = ppl_new_PIP_Problem 1 [Greater_Or_Equal (x,Coefficient n)] [] in
  let node = get problem in
  Gc.compact ();
  let expression = ppl_PIP_Tree_Node_parametric_values node 0 in
  check "constant solution value was lost"
    (Z.equal (evaluate [|Z.zero|] expression) n);
  keep problem
let test_affine get offset =
  let problem = ppl_new_PIP_Problem 2
    [Greater_Or_Equal (x, Plus (p,c offset)); Greater_Or_Equal (p,c 3)] [1] in
  let node = get problem in
  check "expected an affine solution node" (ppl_PIP_Tree_Node_is_solution node);
  let expression = ppl_PIP_Tree_Node_parametric_values node 0 in
  for n = 3 to 17 do
    check "affine solution constant changed"
      (Z.equal (evaluate [|Z.zero;Z.of_int n|] expression) (Z.of_int (n+offset)))
  done;
  keep problem
let test_artificial get =
  (* x = ceil((p+1)/2); native representation uses an artificial parameter
     whose numerator has a nonzero constant as well as a parameter term. *)
  let problem = ppl_new_PIP_Problem 2
    [Greater_Or_Equal (Times (Z.of_int 2,x),Plus (p,c 1))] [1] in
  let node = get problem in
  check "expected artificial solution node" (ppl_PIP_Tree_Node_is_solution node);
  let artificials = ppl_PIP_Tree_Node_artificials node in
  check "expected one artificial parameter" (List.length artificials = 1);
  let expression = ppl_PIP_Tree_Node_parametric_values node 0 in
  Gc.compact ();
  for n = 0 to 17 do
    let variables = [|Z.zero; Z.of_int n; Z.zero|] in
    List.iteri (fun i (numerator,denominator) ->
      check "artificial denominator must be positive" (Z.sign denominator > 0);
      variables.(2+i) <- Z.fdiv (evaluate variables numerator) denominator
    ) artificials;
    check "artificial numerator or solution constant changed"
      (Z.equal (evaluate variables expression) (Z.of_int ((n+2)/2)))
  done;
  keep problem
let () =
  List.iter (fun get ->
    List.iter (fun n -> test_constant get (Z.of_int n)) [0;1;7];
    if not (ppl_Coefficient_is_bounded ()) then
      test_constant get (Z.add (Z.shift_left Z.one 130) Z.one);
    List.iter (test_affine get) [-3;0;4];
    test_artificial get
  ) [ppl_PIP_Problem_solution; ppl_PIP_Problem_optimizing_solution];
  Printf.printf "PIP value checks: %d\n%!" !checks
