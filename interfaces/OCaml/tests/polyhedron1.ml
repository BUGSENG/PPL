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

let () = print_string_if_noisy "space dimensions: ";;
for i = 6 downto 0 do
  let polyhedron1 = ppl_new_C_Polyhedron_from_space_dimension i Empty
  in let dimension =  ppl_Polyhedron_space_dimension(polyhedron1)
  in (check "Polyhedron dimension" (dimension = i);
     print_int_if_noisy dimension;
     print_string_if_noisy ", ")
done;;
print_string_if_noisy "\n";;

let c1 = (a  >=/ linear_expression_of_int 0);;
let c2 = (a  <=/ linear_expression_of_int 2);;
let c2a = (a  <=/ linear_expression_of_int 3);;
let c3 = (b  >=/ linear_expression_of_int 0);;
let c4 = (b  <=/ linear_expression_of_int 2);;
let cs1 = [c1; c2; c3; c4];;
let cs2 = [c1; c2a; c3; c4];;
let poly1 = ppl_new_C_Polyhedron_from_constraints(cs1);;
let poly2 = ppl_new_C_Polyhedron_from_constraints(cs2);;

let polyhedron1 = ppl_new_C_Polyhedron_from_constraints(constraints1);;
let polyhedron2 = ppl_new_C_Polyhedron_from_generators(generators1);;
let result =  ppl_Polyhedron_bounds_from_above polyhedron1 e2;;
let p = Ppl_ocaml.ppl_new_C_Polyhedron_from_constraints [];;
let u = Ppl_ocaml.ppl_Polyhedron_add_constraints p [];;
let out = if (u == ())
  then "ppl_Polyhedron_add_constraints returns unit"
  else "ppl_Polyhedron_add_constraints does not return unit"
    in (print_string_if_noisy out);;
print_string_if_noisy "\n";;

ppl_Polyhedron_add_constraint polyhedron1 constraint1;;
ppl_Polyhedron_add_generator polyhedron1 generator1;;
let b = ppl_Polyhedron_is_disjoint_from_Polyhedron
  polyhedron1 polyhedron2;;
ppl_Polyhedron_concatenate_assign polyhedron1 polyhedron2;;
let congruences = ppl_Polyhedron_get_congruences polyhedron1 in
List.iter print_congruence congruences;;
print_string_if_noisy "\n";;

print_string_if_noisy "\nTesting affine transformations \n";;
ppl_Polyhedron_bounded_affine_preimage polyhedron1 1 e1 e2 (Z.from_int 10);;
ppl_Polyhedron_bounded_affine_preimage polyhedron1 1 e1 e2 (Z.from_int 10);;
ppl_Polyhedron_affine_image polyhedron1 1 e1 (Z.from_int 10);;

print_string_if_noisy "\nTesting widenings and extrapolations \n";;
let tokens_l_BHRZ03 =
  ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens
  polyhedron1 polyhedron1 constraints1 10;;
let tokens_b_BHRZ03 =
  ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens
  polyhedron1 polyhedron1 constraints1 10;;
let tokens_b_H79 = ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens
  polyhedron1 polyhedron1 constraints1 10;;
let tokens_H79 = ppl_Polyhedron_H79_widening_assign_with_tokens poly2 poly1 2;;
ppl_Polyhedron_H79_widening_assign polyhedron1 polyhedron1 ;;
print_string_if_noisy "tokens b_H79 = ";;
print_int_if_noisy tokens_b_H79;;
print_string_if_noisy "\n";;
print_string_if_noisy "tokens b_BHRZ03 = ";;
print_int_if_noisy tokens_b_BHRZ03;;
print_string_if_noisy "\n";;
print_string_if_noisy "tokens H79 = ";;
print_int_if_noisy tokens_H79;;
print_string_if_noisy "\n";;

check "Polyhedron invariants" (ppl_Polyhedron_OK polyhedron1);;
ppl_Polyhedron_generalized_affine_preimage_lhs_rhs
  polyhedron1 e1 Equal_RS e1;;
ppl_Polyhedron_generalized_affine_image
  polyhedron1 1 Equal_RS e2 (Z.from_int 10);;
print_string_if_noisy "\n";;
print_string_if_noisy "Testing minimization";;
let is_bounded, num, den, is_supremum, gen
  = ppl_Polyhedron_minimize_with_point polyhedron1 e3;;
print_string_if_noisy "\n";;
print_string_if_noisy "Value: ";;
print_int_if_noisy(Z.to_int num);;
print_string_if_noisy "/";;
print_int_if_noisy(Z.to_int den);;
print_string_if_noisy ", is_bounded: ";;
print_string_if_noisy (string_of_bool is_bounded);;
print_string_if_noisy ", is_supremum: ";;
print_string_if_noisy (string_of_bool is_supremum);;
print_string_if_noisy ", generator: ";;
print_generator(gen);;
print_string_if_noisy "\n";;
let dimensions_to_remove = [3;0];;
ppl_Polyhedron_remove_space_dimensions polyhedron1 dimensions_to_remove;;
let dimensions_to_fold = [1];;
ppl_Polyhedron_fold_space_dimensions polyhedron1 dimensions_to_fold 0;;
let dimensions_to_map = [(0,1);(1,2);(2,0);];;
let i = ppl_Polyhedron_space_dimension polyhedron1;;
print_string_if_noisy "\n";;
print_string_if_noisy "Space dimension is: ";
print_int_if_noisy i;;
print_string_if_noisy "\n";;
ppl_Polyhedron_map_space_dimensions polyhedron1 dimensions_to_map;;
ppl_Polyhedron_constrains polyhedron1 1;;
ppl_Polyhedron_unconstrain_space_dimension polyhedron1 1;;
let dimensions_to_unconstrain = [1];;
ppl_Polyhedron_unconstrain_space_dimensions
  polyhedron1 dimensions_to_unconstrain;;
print_string_if_noisy "\n";;
ppl_Polyhedron_swap polyhedron1 polyhedron2;;
let result = ppl_Polyhedron_simplify_using_context_assign
  polyhedron1 polyhedron2;;
let c_polyhedron1 = ppl_new_C_Polyhedron_from_space_dimension 10 Universe;;
let constraints = ppl_Polyhedron_get_minimized_constraints c_polyhedron1;;
let cs_size = List.length constraints;;
check "universe has no minimized constraints" (cs_size = 0);;
print_string_if_noisy "\nSize of minimized constraints get from a C_Polyhedron built from Universe : ";;
print_int_if_noisy(cs_size);;
let nnc_polyhedron1 = ppl_new_NNC_Polyhedron_from_space_dimension 10 Universe;;
let constraints = ppl_Polyhedron_get_minimized_constraints nnc_polyhedron1;;
let cs_size = List.length constraints;;
check "universe has no minimized constraints" (cs_size = 0);;
print_string_if_noisy "\nSize of minimized constraints get from a NNC_Polyhedron built from Universe : ";;
print_int_if_noisy(cs_size);;

at_exit Gc.full_major;;
