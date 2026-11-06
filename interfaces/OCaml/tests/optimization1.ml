(* Simple program testing the PPL OCaml interface on a few random things.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . *)

open Ppl_ocaml

let check name condition = if not condition then failwith name

let check_bool name expected actual =
  let value = Obj.repr actual in
  check (name ^ ": noncanonical OCaml Boolean")
    (Obj.is_int value
     && (value == Obj.repr false || value == Obj.repr true));
  check name (actual = expected)

let expect_invalid name f =
  try f (); failwith (name ^ ": expected Invalid_argument")
  with Invalid_argument _ -> ()

let zero = Coefficient (Z.of_int 0)
let one = Coefficient (Z.of_int 1)
let x = Variable 0
let contradiction = [Greater_Or_Equal (x, one); Less_Or_Equal (x, zero)]

let test_mip_booleans () =
  let mip = ppl_new_MIP_Problem_from_space_dimension 1 in
  check_bool "feasible MIP" true (ppl_MIP_Problem_is_satisfiable mip);
  check_bool "valid MIP" true (ppl_MIP_Problem_OK mip);
  ppl_MIP_Problem_add_constraints mip contradiction;
  check_bool "infeasible MIP" false (ppl_MIP_Problem_is_satisfiable mip);
  check_bool "infeasible MIP remains valid" true (ppl_MIP_Problem_OK mip);
  check "MIP solve agrees with satisfiability"
    (ppl_MIP_Problem_solve mip = Unfeasible_Mip_Problem)

let test_pip_booleans () =
  let pip = ppl_new_PIP_Problem_from_space_dimension 1 in
  check_bool "feasible PIP" true (ppl_PIP_Problem_is_satisfiable pip);
  check_bool "valid PIP" true (ppl_PIP_Problem_OK pip);
  check_bool "feasible PIP solution" false
    (ppl_PIP_Tree_Node_is_bottom (ppl_PIP_Problem_solution pip));
  ppl_PIP_Problem_add_constraints pip contradiction;
  check_bool "infeasible PIP" false (ppl_PIP_Problem_is_satisfiable pip);
  check "PIP solve agrees with satisfiability"
    (ppl_PIP_Problem_solve pip = Unfeasible_Pip_Problem);
  check_bool "infeasible PIP solution" true
    (ppl_PIP_Tree_Node_is_bottom (ppl_PIP_Problem_solution pip))

let check_pip_handle dimension parameters pip =
  check "PIP constructor returns a handle" (Obj.is_block (Obj.repr pip));
  Gc.full_major ();
  check "PIP constructor dimension"
    (ppl_PIP_Problem_space_dimension pip = dimension);
  check "PIP constructor parameters"
    (ppl_PIP_Problem_parameter_space_dimensions pip = parameters);
  check_bool "PIP constructor invariants" true (ppl_PIP_Problem_OK pip)

let test_pip_constructors () =
  let empty = ppl_new_PIP_Problem 0 [] [] in
  check_pip_handle 0 [] empty;
  check_bool "zero-dimensional PIP" true (ppl_PIP_Problem_is_satisfiable empty);
  let feasible = ppl_new_PIP_Problem 1 [] [] in
  check_pip_handle 1 [] feasible;
  check_bool "empty-parameter PIP" true (ppl_PIP_Problem_is_satisfiable feasible);
  let infeasible = ppl_new_PIP_Problem 1 contradiction [] in
  check_pip_handle 1 [] infeasible;
  check_bool "empty-parameter contradictory PIP" false
    (ppl_PIP_Problem_is_satisfiable infeasible);
  let parametric = ppl_new_PIP_Problem 2 [] [1; 1] in
  check_pip_handle 2 [1] parametric;
  check_bool "parametric PIP" true (ppl_PIP_Problem_is_satisfiable parametric)

let test_invalid_arguments () =
  expect_invalid "negative MIP dimension"
    (fun () -> ignore (ppl_new_MIP_Problem_from_space_dimension (-1)));
  expect_invalid "negative PIP dimension"
    (fun () -> ignore (ppl_new_PIP_Problem (-1) [] []));
  expect_invalid "negative PIP parameter"
    (fun () -> ignore (ppl_new_PIP_Problem 1 [] [-1]));
  expect_invalid "out-of-range PIP parameter"
    (fun () -> ignore (ppl_new_PIP_Problem 1 [] [1]))

let test_strict_mixed_feasibility () =
  let rows = [Greater_Than(x,zero); Less_Than(x,one)] in
  check_bool "strict selected integer coordinate" true
    (ppl_is_mixed_integer_satisfiable 2 rows [1]);
  check_bool "strict integer open interval" false
    (ppl_is_mixed_integer_satisfiable 2 rows [0;1]);
  check_bool "empty rows retain ambient dimension" true
    (ppl_is_mixed_integer_satisfiable 2 [] [0;1]);
  check_bool "zero-dimensional universe" true
    (ppl_is_mixed_integer_satisfiable 0 [] []);
  expect_invalid "out-of-space integer coordinate"
    (fun () -> ignore(ppl_is_mixed_integer_satisfiable 1 rows [1]));
  expect_invalid "negative ambient dimension"
    (fun () -> ignore(ppl_is_mixed_integer_satisfiable (-1) [] []))

let () =
  test_strict_mixed_feasibility ();
  test_mip_booleans ();
  test_pip_booleans ();
  test_pip_constructors ();
  test_invalid_arguments ();
  Gc.full_major ()
