(** @file
    @verifies PPL-SPEC-001694 expect_timeout checks supported native interruption translation.
*)
(* Simple program testing the PPL OCaml interface on a few random things.
   Copyright (C) 2001-2010 Roberto Bagnara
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
site: https://bugseng.com/ppl . *)

open Ppl_ocaml
open Printf
open Ppl_ocaml_test_common

let mip1 = ppl_new_MIP_Problem 10 constraints1 e3 Maximization;;
let objective_func = ppl_MIP_Problem_objective_function mip1;;
print_string_if_noisy "\n";;
print_linear_expression objective_func;;
let i = ppl_MIP_Problem_space_dimension mip1;;
print_string_if_noisy "\n";;
let i = ppl_MIP_Problem_constraints mip1;;
print_string_if_noisy "\n";;
List.iter print_constraint i;;
let i = ppl_MIP_Problem_get_control_parameter mip1 Pricing;;
print_string_if_noisy "\n";;
ppl_MIP_Problem_set_control_parameter mip1 Pricing_Textbook;;
let i = ppl_MIP_Problem_get_control_parameter mip1 Pricing;;
check "MIP control parameter" (i = Pricing_Textbook);;
check "MIP dimension" (ppl_MIP_Problem_space_dimension mip1 = 10);;
check "MIP invariants" (ppl_MIP_Problem_OK mip1);;

print_string_if_noisy "\n";;
ppl_set_rounding_for_PPL ();;
ppl_restore_pre_PPL_rounding ();;
print_string_if_noisy "\n";;
print_string_if_noisy "Major version is: ";
print_int_if_noisy(ppl_version_major ());;
print_string_if_noisy ", minor version is: ";
print_int_if_noisy(ppl_version_minor ());;
print_string_if_noisy ", revision is: ";
print_int_if_noisy(ppl_version_revision ());;
print_string_if_noisy ", beta is: ";
print_int_if_noisy(ppl_version_beta ());;
print_string_if_noisy "\n";;
let v = ppl_version ();;
print_string_if_noisy "Version is: ";
print_string_if_noisy(v);;
let b = ppl_banner ();;
print_string_if_noisy "\n";;
print_string_if_noisy "Banner is: ";
print_string_if_noisy(b);;
print_string_if_noisy "\n\n";;
print_string_if_noisy "PPL Coefficient integer datatype is " ;;
if (ppl_Coefficient_is_bounded())
then print_string_if_noisy "bounded\n"
else print_string_if_noisy "unbounded\n" ;;
print_string_if_noisy "Maximum space dimension is: ";
let i = ppl_max_space_dimension()
in print_int_if_noisy i;;
print_string_if_noisy "\n";;
print_string_if_noisy "Irrational precision is: ";
let p = ppl_irrational_precision()
in print_int_if_noisy(p);;
print_string_if_noisy "\n";;

(* Testing exceptions *)
try
  let _ = ppl_new_MIP_Problem_from_space_dimension (-10)
  in failwith "negative MIP dimension was accepted"
with Invalid_argument what ->
  print_string_if_noisy "Exception test succeeded; caught exception is:\n";
  print_string_if_noisy what;
  print_string_if_noisy "\n";;

(* Native domain and dimension errors must be catchable OCaml exceptions.
   These calls used to dereference unregistered exception names and crash. *)
let expect_domain_error name compute =
  try compute (); failwith (name ^ ": domain error was not raised")
  with PPL_domain_error message -> check name (String.length message > 0)
;;

let infeasible_mip =
  ppl_new_MIP_Problem 1
    [Greater_Or_Equal (Coefficient Z.zero, Coefficient Z.one)]
    (Coefficient Z.zero) Maximization
;;
check "infeasible MIP fixture" (not (ppl_MIP_Problem_is_satisfiable infeasible_mip));;
expect_domain_error "infeasible MIP feasible point"
  (fun () -> ignore (ppl_MIP_Problem_feasible_point infeasible_mip));;
expect_domain_error "infeasible MIP optimizing point"
  (fun () -> ignore (ppl_MIP_Problem_optimizing_point infeasible_mip));;
expect_domain_error "infeasible MIP optimal value"
  (fun () -> ignore (ppl_MIP_Problem_optimal_value infeasible_mip));;

let unbounded_mip = ppl_new_MIP_Problem 1 [] (Variable 0) Maximization;;
check "unbounded MIP fixture"
  (ppl_MIP_Problem_solve unbounded_mip = Unbounded_Mip_Problem);;
expect_domain_error "unbounded MIP optimizing point"
  (fun () -> ignore (ppl_MIP_Problem_optimizing_point unbounded_mip));;
expect_domain_error "unbounded MIP optimal value"
  (fun () -> ignore (ppl_MIP_Problem_optimal_value unbounded_mip));;
ignore (ppl_MIP_Problem_feasible_point unbounded_mip);;

(* The common dimension limit is conservative and can be below the MIP
   limit. Unused MIP dimensions are implicit, so growing them reaches the
   MIP limit without allocating a huge constraint or coefficient array. *)
let dimension_limit_mip = ppl_new_MIP_Problem_from_space_dimension 0;;
let rec reach_dimension_limit attempts =
  if attempts = 0 then failwith "MIP dimension limit was not reached";
  try
    ppl_MIP_Problem_add_space_dimensions_and_embed dimension_limit_mip max_int;
    reach_dimension_limit (attempts - 1)
  with PPL_length_error message ->
    check "MIP dimension-limit diagnostic" (String.length message > 0)
;;
reach_dimension_limit 8;;
ppl_MIP_Problem_clear dimension_limit_mip;;

Gc.full_major ();;
Gc.compact ();;
ppl_MIP_Problem_clear infeasible_mip;;
check "MIP remains usable after caught errors"
  (ppl_MIP_Problem_is_satisfiable infeasible_mip);;

(* Testing timeouts.  Record the outcome before cleanup so a cleanup
   exception cannot be mistaken for the expected computation timeout. *)
let check_timeout name setup reset expect_timeout compute =
  try
    let outcome = try setup (); compute (); None with exn -> Some exn in
    begin
      try reset () with exn ->
        begin match outcome with
        | Some original ->
          eprintf "%s: computation raised %s before cleanup failed\n%!"
            name (Printexc.to_string original)
        | None -> ()
        end;
        raise exn
    end;
    begin match outcome with
    | Some PPL_timeout_exception when expect_timeout -> ()
    | None when not expect_timeout -> ()
    | None -> failwith "expected PPL timeout exception was not raised"
    | Some exn -> raise exn
    end;
    print_string_if_noisy (name ^ " succeeded.\n")
  with exn ->
    eprintf "%s: %s\n%!" name (Printexc.to_string exn);
    raise exn
;;

let timeout_workload () =
  let zero = Coefficient (Z.of_int 0)
  and one = Coefficient (Z.of_int 1) in
  let rec bounds dim =
    if dim = 0 then []
    else Greater_Or_Equal (Variable (dim - 1), zero)
      :: Less_Or_Equal (Variable (dim - 1), one) :: bounds (dim - 1)
  in
  (* Repeated small optimizations bound memory use and do not require a
     standalone Polyhedron interface. *)
  let deadline = Sys.time () +. 0.05 in
  let rec compute () =
    let mip = ppl_new_MIP_Problem 4 (bounds 4) (Variable 0) Maximization in
    ignore (ppl_MIP_Problem_solve mip);
    if Sys.time () < deadline then compute ()
  in compute ()
;;

check_timeout "ppl_reset_timeout"
  (fun () -> ppl_set_timeout 1; ppl_reset_timeout ())
  ppl_reset_timeout false timeout_workload;;
check_timeout "ppl_set_timeout"
  (fun () -> ppl_set_timeout 1)
  ppl_reset_timeout true timeout_workload;;
check_timeout "ppl_reset_deterministic_timeout"
  (fun () -> ppl_set_deterministic_timeout 1 0;
    ppl_reset_deterministic_timeout ())
  ppl_reset_deterministic_timeout false timeout_workload;;
check_timeout "ppl_set_deterministic_timeout"
  (fun () -> ppl_set_deterministic_timeout 1 0)
  ppl_reset_deterministic_timeout true timeout_workload;;


print_string_if_noisy "\nStarting PIP_Problem \n";;

(* Select representable fixtures, rather than accepting overflow as success.
   The larger historical examples remain exercised by wider coefficients. *)
let narrow_coefficients = ppl_Coefficient_bits () = 8;;

print_string_if_noisy "PIP_Problem 1 \n";;
print_string_if_noisy "testing PIP_Problem_solution, ";;
print_string_if_noisy "PIP_Problem_OK ";;
print_string_if_noisy "and PIP_Tree_Node_is_bottom \n";;
let first_conflict =
  if narrow_coefficients then
    [a >=/ c; a <=/ c -/ linear_expression_of_int 1]
  else [e1 >=/ e2; e1 <=/ e2 -/ linear_expression_of_int 7];;
let pip = ppl_new_PIP_Problem 3 first_conflict [2];;
let ptree = ppl_PIP_Problem_solution pip;;
check "contradictory PIP invariants" (ppl_PIP_Problem_OK pip);;
check "contradictory PIP satisfiability"
  (not (ppl_PIP_Problem_is_satisfiable pip));;
check "contradictory PIP solution" (ppl_PIP_Tree_Node_is_bottom ptree);;
print_string_if_noisy "\n";;

print_string_if_noisy "PIP_Problem 2 \n";;
let params = [7];;
let second_conflict =
  if narrow_coefficients then
    [a >=/ Variable 7; a <=/ Variable 7 -/ linear_expression_of_int 1]
  else constraints1;;
let pip2 = ppl_new_PIP_Problem 10 second_conflict params;;
let i = ppl_PIP_Problem_space_dimension pip2;;
let i = ppl_PIP_Problem_constraints pip2;;
print_string_if_noisy "PIP_Problem constraints are \n";;
List.iter print_constraint i;;
print_string_if_noisy "\n";;
ppl_PIP_Problem_add_constraint pip2 constraint1;;
ppl_PIP_Problem_add_constraints pip2 second_conflict;;
let i = ppl_PIP_Problem_parameter_space_dimensions pip2;;
let i = ppl_PIP_Problem_get_control_parameter pip2 Cutting_Strategy;;
ppl_PIP_Problem_set_control_parameter pip2 Cutting_Strategy_First;;
let i = ppl_PIP_Problem_get_control_parameter pip2 Cutting_Strategy;;
check "PIP cutting strategy" (i = Cutting_Strategy_First);;
check "PIP dimension" (ppl_PIP_Problem_space_dimension pip2 = 10);;
check "PIP parameter dimensions" (ppl_PIP_Problem_parameter_space_dimensions pip2 = [7]);;
print_string_if_noisy "\n";;
let b0 = ppl_PIP_Problem_has_big_parameter_dimension pip2;;
ppl_PIP_Problem_set_big_parameter_dimension pip2 7;;
let big_par = ppl_PIP_Problem_get_big_parameter_dimension pip2;;
let b1 = ppl_PIP_Problem_has_big_parameter_dimension pip2;;
check "PIP big parameter dimension" (not b0 && b1 && big_par = 7);;
print_string_if_noisy "\n";;

check "PIP contradictory constraints"
  (not (ppl_PIP_Problem_is_satisfiable pip2));;
print_string_if_noisy "\n";;
print_string_if_noisy "testing ppl_PIP_Problem_ascii_dump: ";;
print_string_if_noisy (ppl_PIP_Problem_ascii_dump pip2);;
print_string_if_noisy "\n";;
let ptree2 = ppl_PIP_Problem_solution pip2;;
check "PIP bottom solution" (ppl_PIP_Tree_Node_is_bottom ptree2);;
check "PIP contradictory invariants after additions" (ppl_PIP_Problem_OK pip2);;
print_string_if_noisy "\n";;

print_string_if_noisy "\nPIP_Problem 3 \n";;
let i = Variable 0
and j = Variable 1
and n = Variable 2
and m = Variable 3
and artificial = Variable 4
and inhomogeneous n = linear_expression_of_int n;;
let j_coefficient = if narrow_coefficients then 1 else 3;;
let bound = if narrow_coefficients then 6 else 8;;
let pip_cs =
  [(Z.of_int 2) */ i +/ (Z.of_int j_coefficient) */ j >=/ inhomogeneous bound;
   (Z.of_int (if narrow_coefficients then 1 else 4)) */ i -/ j
     >=/ inhomogeneous (if narrow_coefficients then 0 else 4);
   m >=/ j; n >=/ i];;
let pip3 = ppl_new_PIP_Problem 4 pip_cs [2; 3];;

(* Compare every coefficient and constant of these affine results. Evaluating
   at zero and the five basis vectors is exact for linear expressions. *)
let rec evaluate variables = function
  | Variable index -> variables.(index)
  | Coefficient value -> value
  | Unary_Plus e -> evaluate variables e
  | Unary_Minus e -> Z.neg (evaluate variables e)
  | Plus (e, f) -> Z.add (evaluate variables e) (evaluate variables f)
  | Minus (e, f) -> Z.sub (evaluate variables e) (evaluate variables f)
  | Times (value, e) -> Z.mul value (evaluate variables e);;
let same_expression actual expected =
  let variables = Array.make 5 Z.zero in
  let same () = Z.equal (evaluate variables actual) (evaluate variables expected) in
  let result = ref (same ()) in
  for index = 0 to 4 do
    variables.(index) <- Z.one;
    result := same () && !result;
    variables.(index) <- Z.zero
  done;
  !result;;
let single_lower_bound constraints lhs rhs =
  match constraints with
  | [Greater_Or_Equal (actual_lhs, actual_rhs)] ->
      same_expression (actual_lhs -/ actual_rhs) (lhs -/ rhs)
  | _ -> false;;

check "PIP piecewise solve"
  (ppl_PIP_Problem_solve pip3 = Optimized_Pip_Problem);;
let node = ppl_PIP_Problem_solution pip3;;
check "PIP root invariants" (ppl_PIP_Tree_Node_OK node);;
check "PIP root decision" (ppl_PIP_Tree_Node_is_decision node);;
check "PIP root artificials" (ppl_PIP_Tree_Node_artificials node = []);;
check "PIP root context"
  (single_lower_bound (ppl_PIP_Tree_Node_constraints node) n (inhomogeneous 2));;
check "PIP root false branch"
  (ppl_PIP_Tree_Node_is_bottom (ppl_PIP_Tree_Node_false_child node));;
let child = ppl_PIP_Tree_Node_true_child node;;
check "PIP child invariants" (ppl_PIP_Tree_Node_OK child);;
check "PIP child decision" (ppl_PIP_Tree_Node_is_decision child);;
check "PIP child artificials" (ppl_PIP_Tree_Node_artificials child = []);;
check "PIP child context"
  (single_lower_bound (ppl_PIP_Tree_Node_constraints child) m (inhomogeneous 2));;
let upper = ppl_PIP_Tree_Node_true_child child;;
check "PIP upper solution" (ppl_PIP_Tree_Node_is_solution upper);;
check "PIP upper invariants" (ppl_PIP_Tree_Node_OK upper);;
check "PIP upper artificials" (ppl_PIP_Tree_Node_artificials upper = []);;
check "PIP upper context" (ppl_PIP_Tree_Node_constraints upper = []);;
List.iter (fun index ->
  check "PIP upper parametric value"
    (same_expression (ppl_PIP_Tree_Node_parametric_values upper index)
       (inhomogeneous 2))) [0; 1];;
let lower = ppl_PIP_Tree_Node_false_child child;;
check "PIP lower solution" (ppl_PIP_Tree_Node_is_solution lower);;
check "PIP lower invariants" (ppl_PIP_Tree_Node_OK lower);;
begin match ppl_PIP_Tree_Node_artificials lower with
| [(numerator, denominator)] ->
    check "PIP floor numerator" (same_expression numerator m);
    check "PIP floor denominator" (Z.equal denominator (Z.of_int 2))
| _ -> failwith "PIP lower artificial parameter"
end;;
check "PIP lower context"
  (single_lower_bound (ppl_PIP_Tree_Node_constraints lower)
     ((Z.of_int 2) */ n +/ (Z.of_int j_coefficient) */ m)
     (inhomogeneous bound));;
let expected_i, expected_j =
  if narrow_coefficients then
    inhomogeneous 3 -/ artificial, (Z.of_int 2) */ artificial
  else inhomogeneous 4 -/ m -/ artificial, m;;
check "PIP lower value for i"
  (same_expression (ppl_PIP_Tree_Node_parametric_values lower 0) expected_i);;
check "PIP lower value for j"
  (same_expression (ppl_PIP_Tree_Node_parametric_values lower 1) expected_j);;
(* Retain the owner until all tree queries have completed. *)
check "PIP piecewise owner invariants" (ppl_PIP_Problem_OK pip3);;

at_exit Gc.full_major;;
print_string_if_noisy "\nBye!\n"
