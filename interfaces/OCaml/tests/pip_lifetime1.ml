(** @file
    @verifies PPL-SPEC-001693 Checks independent constructors, owner retention and collection.
*)
(* PIP tree-handle ownership and invalidation regression tests.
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
let gc () = Gc.full_major (); Gc.full_major (); Gc.compact ()
let c n = Coefficient (Z.of_int n)
let x = Variable 0
let scalar () = ppl_new_PIP_Problem 1 [Greater_Or_Equal (x, c 1)] []
let branching () =
  let i = Variable 0 and j = Variable 1 and n = Variable 2 and m = Variable 3 in
  let narrow = ppl_Coefficient_bits () = 8 in
  let j_coefficient, bound, i_coefficient, offset =
    if narrow then 1, 6, 1, 0 else 3, 8, 4, 4
  in
  (* Keep the branching shape without out-of-range narrow intermediates. *)
  ppl_new_PIP_Problem 4
    [Greater_Or_Equal (Times (Z.of_int j_coefficient,j),
                      Plus (Times (Z.of_int (-2),i),c bound));
     Less_Or_Equal (j, Minus (Times (Z.of_int i_coefficient,i),c offset));
     Less_Or_Equal (i,n); Less_Or_Equal (j,m)] [2;3]
let rec leaf node =
  if ppl_PIP_Tree_Node_is_solution node then node
  else leaf (ppl_PIP_Tree_Node_true_child node)
let keep problem =
  ignore (ppl_PIP_Problem_space_dimension (Sys.opaque_identity problem))
let expect_stale f =
  let prefix = "PPL OCaml PIP tree handle is no longer valid:" in
  try f (); failwith "stale PIP handle was accepted"
  with Invalid_argument message ->
    check "wrong error for stale PIP handle"
      (String.length message >= String.length prefix
       && String.sub message 0 (String.length prefix) = prefix)
let all_operations node =
  [ (fun () -> ignore (ppl_PIP_Tree_Node_constraints node));
    (fun () -> ignore (ppl_PIP_Tree_Node_artificials node));
    (fun () -> ignore (ppl_PIP_Tree_Node_ascii_dump node));
    (fun () -> ignore (ppl_PIP_Tree_Node_OK node));
    (fun () -> ignore (ppl_PIP_Tree_Node_is_bottom node));
    (fun () -> ignore (ppl_PIP_Tree_Node_is_solution node));
    (fun () -> ignore (ppl_PIP_Tree_Node_is_decision node));
    (fun () -> ignore (ppl_PIP_Tree_Node_parametric_values node 0));
    (fun () -> ignore (ppl_PIP_Tree_Node_true_child node));
    (fun () -> ignore (ppl_PIP_Tree_Node_false_child node)) ]

let test_gc get descendant =
  let owner = Weak.create 1 and parent = Weak.create 1 in
  let make () =
    let problem = if descendant then branching () else scalar () in
    Weak.set owner 0 (Some problem);
    let root = get problem in
    Weak.set parent 0 (Some root);
    if descendant then begin
      check "example must branch" (ppl_PIP_Tree_Node_is_decision root);
      leaf (ppl_PIP_Tree_Node_true_child root)
    end else root
  in
  let node = make () in
  gc ();
  check "tree must keep its problem alive" (Weak.check owner 0);
  if descendant then
    check "child need not retain parent wrapper" (not (Weak.check parent 0));
  check "tree unusable after owner-handle collection"
    (ppl_PIP_Tree_Node_is_solution node);
  check "retained native tree invariants" (ppl_PIP_Tree_Node_OK node)

let test_release get =
  let owner = Weak.create 1 in
  let exercise () =
    let problem = scalar () in
    Weak.set owner 0 (Some problem);
    let node = get problem in
    gc ();
    check "problem collected too early" (Weak.check owner 0);
    check "live node unusable" (ppl_PIP_Tree_Node_is_solution node)
  in
  exercise ();
  gc ();
  check "problem leaked after final handle was dropped" (not (Weak.check owner 0))

let test_clear get descendant =
  let problem = if descendant then branching () else scalar () in
  let root = get problem in
  let node = if descendant then leaf (ppl_PIP_Tree_Node_true_child root) else root in
  ppl_PIP_Problem_clear problem;
  gc ();
  List.iter expect_stale (all_operations root @ all_operations node);
  check "fresh handle after clear"
    (ppl_PIP_Tree_Node_is_solution (get problem));
  keep problem

let test_updates get =
  let updates =
    [ (fun p -> ppl_PIP_Problem_add_constraint p (Greater_Or_Equal (x,c 2)));
      (fun p -> ppl_PIP_Problem_add_constraints p [Greater_Or_Equal (x,c 2)]);
      (fun p -> ppl_PIP_Problem_add_space_dimensions_and_embed p 1 0);
      (* Even no-op and failed native update attempts invalidate views. *)
      (fun p -> ppl_PIP_Problem_add_to_parameter_space_dimensions p []);
      (fun p -> ppl_PIP_Problem_set_control_parameter p Cutting_Strategy_All);
      (fun p ->
        try ppl_PIP_Problem_set_big_parameter_dimension p 0
        with Invalid_argument _ -> ()) ]
  in
  List.iter (fun update ->
    let problem = scalar () in
    let old = get problem in
    update problem;
    expect_stale (fun () -> ignore (ppl_PIP_Tree_Node_is_solution old));
    ignore (get problem);
    expect_stale (fun () -> ignore (ppl_PIP_Tree_Node_is_solution old));
    keep problem
  ) updates

let test_queries get =
  let problem = scalar () in
  let old = get problem in
  ignore (ppl_PIP_Problem_is_satisfiable problem);
  ignore (ppl_PIP_Problem_solve problem);
  ignore (ppl_PIP_Problem_solution problem);
  ignore (ppl_PIP_Problem_optimizing_solution problem);
  check "cached queries invalidated a live view"
    (ppl_PIP_Tree_Node_is_solution old);
  (* Invalidate immediately, before a subsequent query re-solves the tree. *)
  ppl_PIP_Problem_add_constraint problem (Less_Than (c 0,c 0));
  expect_stale (fun () -> ignore (ppl_PIP_Tree_Node_is_solution old));
  check "new infeasible solution is bottom"
    (ppl_PIP_Tree_Node_is_bottom (get problem));
  expect_stale (fun () -> ignore (ppl_PIP_Tree_Node_is_solution old));
  keep problem

let test_swap get =
  let left = scalar () and right = scalar () in
  let old_left = get left and old_right = get right in
  ppl_PIP_Problem_swap left right;
  List.iter expect_stale (all_operations old_left @ all_operations old_right);
  gc ();
  check "fresh left view after swap" (ppl_PIP_Tree_Node_is_solution (get left));
  check "fresh right view after swap" (ppl_PIP_Tree_Node_is_solution (get right));
  keep left; keep right

let test_swapped_owner_collection get =
  let left = scalar () in
  let dropped = Weak.create 1 in
  let make () =
    let right = scalar () in
    Weak.set dropped 0 (Some right);
    let old = get left in
    ppl_PIP_Problem_swap left right;
    old
  in
  let old = make () in
  gc ();
  check "swapped-away problem should be collectible" (not (Weak.check dropped 0));
  expect_stale (fun () -> ignore (ppl_PIP_Tree_Node_is_solution old));
  keep left

let test_bottom get =
  let owner = Weak.create 1 in
  let make () =
    let problem = ppl_new_PIP_Problem 0 [Less_Than (c 0,c 0)] [] in
    Weak.set owner 0 (Some problem);
    get problem
  in
  let bottom = make () in
  gc ();
  check "bottom must retain owner" (Weak.check owner 0);
  check "bottom lost its meaning" (ppl_PIP_Tree_Node_is_bottom bottom);
  match Weak.get owner 0 with
  | None -> failwith "bottom owner unexpectedly collected"
  | Some problem ->
      ppl_PIP_Problem_clear problem;
      List.iter expect_stale (all_operations bottom);
      check "fresh cleared bottom problem is feasible"
        (ppl_PIP_Tree_Node_is_solution (get problem));
      keep problem

let test_constructor_isolation () =
  let problems = Array.init 32 (fun i ->
    let dimension = i mod 5 in
    if i mod 2 = 0 then ppl_new_PIP_Problem_from_space_dimension dimension
    else ppl_new_PIP_Problem dimension [] []) in
  for round = 0 to 3 do
    for i = 0 to 63 do
      ignore (ppl_new_PIP_Problem_from_space_dimension ((i + round) mod 9))
    done;
    gc ();
    Array.iteri (fun i problem ->
      check "constructor handles lost their independent dimensions"
        (ppl_PIP_Problem_space_dimension problem = i mod 5)
    ) problems
  done;
  Array.iteri (fun i problem ->
    if i mod 2 = 0 then ppl_PIP_Problem_clear problem
  ) problems;
  gc ();
  Array.iteri (fun i problem ->
    check "clearing one constructor result changed another"
      (ppl_PIP_Problem_space_dimension problem =
       if i mod 2 = 0 then 0 else i mod 5)
  ) problems

let () =
  test_constructor_isolation ();
  List.iter (fun get ->
    test_gc get false; test_gc get true; test_release get;
    test_clear get false; test_clear get true; test_updates get;
    test_queries get; test_swap get; test_swapped_owner_collection get;
    test_bottom get
  ) [ppl_PIP_Problem_solution; ppl_PIP_Problem_optimizing_solution];
  Printf.printf "PIP lifetime checks: %d\n%!" !checks
