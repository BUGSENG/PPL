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
open Printf
open Gmp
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
  let zero = Coefficient (Gmp.Z.of_int 0)
  and one = Coefficient (Gmp.Z.of_int 1) in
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

print_string_if_noisy "PIP_Problem 1 \n";;
print_string_if_noisy "testing PIP_Problem_solution, ";;
print_string_if_noisy "PIP_Problem_OK ";;
print_string_if_noisy "and PIP_Tree_Node_is_bottom \n";;
let pip = ppl_new_PIP_Problem 3
             [e1 >=/ e2; e1 <=/ e2 -/ (linear_expression_of_int 7)] [2];;

begin
try
  let ptree = ppl_PIP_Problem_solution pip
  in check "contradictory PIP invariants" (ppl_PIP_Problem_OK pip);
     check "contradictory PIP satisfiability"
       (not (ppl_PIP_Problem_is_satisfiable pip));
     check "contradictory PIP solution" (ppl_PIP_Tree_Node_is_bottom ptree)
with PPL_arithmetic_overflow what ->
  let unexpected = (ppl_Coefficient_bits() != 8)
  in if (unexpected)
       then raise (PPL_arithmetic_overflow(what));
  print_string_if_noisy "Expected overflow exception caught: ";
  print_string_if_noisy what;
  print_string_if_noisy "\n"
end;;
print_string_if_noisy "\n";;

print_string_if_noisy "PIP_Problem 2 \n";;
let params = [7];;
let pip2 = ppl_new_PIP_Problem 10 constraints1 params;;
let i = ppl_PIP_Problem_space_dimension pip2;;
let i = ppl_PIP_Problem_constraints pip2;;
print_string_if_noisy "PIP_Problem constraints are \n";;
List.iter print_constraint i;;
print_string_if_noisy "\n";;
ppl_PIP_Problem_add_constraint pip2 constraint1;;
ppl_PIP_Problem_add_constraints pip2 constraints1;;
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

begin
try
  (* constraints1 requires both e1 >= e2 and e1 <= e2 - 3. *)
  check "PIP contradictory constraints"
    (not (ppl_PIP_Problem_is_satisfiable pip2));
  print_string_if_noisy "\n";
  print_string_if_noisy "testing ppl_PIP_Problem_ascii_dump: ";
  print_string_if_noisy (ppl_PIP_Problem_ascii_dump pip2);
  print_string_if_noisy "\n";
  let ptree2 = ppl_PIP_Problem_solution pip2
  in check "PIP bottom solution" (ppl_PIP_Tree_Node_is_bottom ptree2);
  print_string_if_noisy "\n"
with PPL_arithmetic_overflow what ->
  let unexpected = (ppl_Coefficient_bits() != 8)
  in if (unexpected)
       then raise (PPL_arithmetic_overflow(what));
  print_string_if_noisy "Expected overflow exception caught: ";
  print_string_if_noisy what;
  print_string_if_noisy "\n"
end;;

print_string_if_noisy "\nPIP_Problem 3 \n";;
let i = Variable 0
and j = Variable 1
and n = Variable 2
and m = Variable 3
and v2 = Z.from_int 2
and v3 = Z.from_int 3
and v4 = Z.from_int 4
and v8 = Z.from_int 8
and inhomogeneous n = linear_expression_of_int n
;;

let pip_c1 = v3 */ j +/ v2 */ i >=/ (inhomogeneous 8);;
print_constraint pip_c1; print_string_if_noisy "\n" ;;
let pip_c2 = v4 */ i -/ j >=/ (inhomogeneous 4);;
print_constraint pip_c2; print_string_if_noisy "\n" ;;
let pip_c3 = m >=/ j;;
print_constraint pip_c3; print_string_if_noisy "\n" ;;
let pip_c4 = n >=/ i;;
print_constraint pip_c4; print_string_if_noisy "\n" ;;
let pip_cs = [pip_c1; pip_c2; pip_c3; pip_c4] ;;

let ps = [2; 3];;
let pip3 = ppl_new_PIP_Problem 4 pip_cs ps;;

begin
try
  let result = ppl_PIP_Problem_solve pip3 in
  check "PIP Problem_solve pip3 test" (result == Optimized_Pip_Problem);
  print_string_if_noisy "\n";
  let node = ppl_PIP_Problem_solution pip3 in
  begin
  check "ppl_PIP_Tree_Node_OK node test" (ppl_PIP_Tree_Node_OK node);
  print_string_if_noisy "\n";
  check "ppl_PIP_Tree_Node_is_decision node test" (ppl_PIP_Tree_Node_is_decision node);
  print_string_if_noisy "\n";
  check "ppl_PIP_Tree_Node_artificials node test" (ppl_PIP_Tree_Node_artificials node = []);
  print_string_if_noisy "\n";
  let _node_cs = ppl_PIP_Tree_Node_constraints node in ();
  let
    _fchild = ppl_PIP_Tree_Node_false_child node
  and
    tchild = (ppl_PIP_Tree_Node_true_child node)
  in (
    check "ppl_PIP_Tree_Node_is_decision tchild test" (ppl_PIP_Tree_Node_is_decision tchild);
    print_string_if_noisy "\n";
    let
      ttchild = (ppl_PIP_Tree_Node_true_child tchild)
    and
      ftchild = (ppl_PIP_Tree_Node_false_child tchild)
    in (
      check "ppl_PIP_Tree_Node_is_solution ttchild test" (ppl_PIP_Tree_Node_is_solution ttchild);
      print_string_if_noisy "\n";
      let _par_vals = ppl_PIP_Tree_Node_parametric_values ttchild 0 in ();
      let _ftchild_arts = ppl_PIP_Tree_Node_artificials ftchild in ()
    )
  );
  print_string_if_noisy "\n"
  end
with PPL_arithmetic_overflow what ->
  let unexpected = (ppl_Coefficient_bits() != 8)
  in if (unexpected)
       then raise (PPL_arithmetic_overflow(what));
  print_string_if_noisy "Expected overflow exception caught: ";
  print_string_if_noisy what;
  print_string_if_noisy "\n"
end;;

at_exit Gc.full_major;;
print_string_if_noisy "\nBye!\n"
