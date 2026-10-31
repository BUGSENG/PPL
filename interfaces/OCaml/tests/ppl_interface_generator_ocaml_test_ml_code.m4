dnl Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
dnl Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
dnl
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl
dnl The PPL is free software; you can redistribute it and/or modify it
dnl under the terms of the GNU Affero General Public License as published by
dnl the Free Software Foundation; version 3 of the License only.
dnl
dnl The PPL is distributed in the hope that it will be useful, but WITHOUT
dnl ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
dnl FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
dnl License for more details.
dnl
dnl You should have received a copy of the GNU Affero General Public License
dnl along with this program; if not, see <https://www.gnu.org/licenses/>.
dnl
dnl For the most up-to-date information see the Parma Polyhedra Library
dnl site: http://bugseng.com/products/ppl/ .
m4_divert(-1)

dnl Code for generating the domain elements to be used in the tests.
dnl Note that if a test may change these at all, then a copy should be used.
m4_define(`m4_add_init_class_code', `dnl
let @!TOPOLOGY@@!CLASS@01
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Universe;;
ppl_@CLASS@_refine_with_@CONSTRAINER@s
  @!TOPOLOGY@@!CLASS@01 @CONSTRAINER@s01;;
let @!TOPOLOGY@@!CLASS@02
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Universe;;
ppl_@CLASS@_refine_with_@CONSTRAINER@s
  @!TOPOLOGY@@!CLASS@02 @CONSTRAINER@s02;;
let @!TOPOLOGY@@!CLASS@03
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Universe;;
ppl_@CLASS@_refine_with_@CONSTRAINER@s
  @!TOPOLOGY@@!CLASS@03 @CONSTRAINER@s03;;
print_string_if_noisy "\n";;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`
print_string_if_noisy "testing ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension" ;;
print_string_if_noisy "\n";;
print_string_if_noisy ("space_dimension: ");;
for i = 6 downto 0 do
  (let @!TOPOLOGY@@!CLASS@
    = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension i Empty
    in let dimension
       =  ppl_@CLASS@_space_dimension(@!TOPOLOGY@@!CLASS@)
       in (print_int_if_noisy dimension;
     print_string_if_noisy "@COMMA@ "))
done;;
print_string_if_noisy "\n";;

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`
print_string_if_noisy "testing ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@: " ;;
let ps
  = ppl_new_@FRIEND@_from_space_dimension 3 Universe;;
let ps1
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@(ps);;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps1);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`
print_string_if_noisy
  "testing ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity: " ;;
print_string_if_noisy "\n";;
let ps
  = ppl_new_@FRIEND@_from_space_dimension 3 Universe;;
let ps_pc
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity ps Polynomial_Complexity ;;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity with Polynomial_Complexity"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps_pc);;
print_string_if_noisy "\n";;
let ps_sc
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity ps Simplex_Complexity ;;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity with Simplex_Complexity"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps_sc);;
print_string_if_noisy "\n";;
let ps_ac
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity ps Any_Complexity ;;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity with Any_Complexity"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps_ac);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`
print_string_if_noisy "testing ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s: " ;;
let @!TOPOLOGY@@!CLASS@
  = ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s(@BUILD_REPRESENT@s1);;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@UB_EXACT@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let _result
  =  ppl_@CLASS@_@UB_EXACT@ copy01 copy02;;
check "ppl_@CLASS@_@UB_EXACT@"
  (ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_swap_code',
`
print_string_if_noisy "testing ppl_@CLASS@_swap: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_swap copy01 copy02;;
check "ppl_@CLASS@_swap"
  (u = () & ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@DIMENSION@: " ;;
let dim
  =  ppl_@CLASS@_@DIMENSION@ @!TOPOLOGY@@!CLASS@01;;
check "ppl_@CLASS@_@DIMENSION@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
print_string_if_noisy "@DIMENSION@: ";;
print_int_if_noisy dim ;;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_relation_with_@RELATION_REPRESENT@: " ;;
let _result
  = ppl_@CLASS@_relation_with_@RELATION_REPRESENT@
    @!TOPOLOGY@@!CLASS@01 @RELATION_REPRESENT@1;;
check "ppl_@CLASS@_relation_with_@RELATION_REPRESENT@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code',
`
print_string_if_noisy "testing ppl_@CLASS@_get_@CLASS_REPRESENT@s: ";;
let @CLASS_REPRESENT@s = ppl_@CLASS@_get_@CLASS_REPRESENT@s
  @!TOPOLOGY@@!CLASS@01;;
check "ppl_@CLASS@_get_@CLASS_REPRESENT@s"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
List.iter print_@CLASS_REPRESENT@ @CLASS_REPRESENT@s;;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@HAS_PROPERTY@: ";;
let result = ppl_@CLASS@_@HAS_PROPERTY@ @!TOPOLOGY@@!CLASS@01;;
check "ppl_@CLASS@_@HAS_PROPERTY@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
print_string_if_noisy "@HAS_PROPERTY@: ";;
print_bool_if_noisy result;;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@SIMPLIFY@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_@SIMPLIFY@ copy01;;
check "ppl_@CLASS@_@SIMPLIFY@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_bounds_from_@ABOVEBELOW@: " ;;
let _result
  =  ppl_@CLASS@_bounds_from_above @!TOPOLOGY@@!CLASS@01 e2;;
check "ppl_@CLASS@_bounds_from_@ABOVEBELOW@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@MAXMIN@: ";;
let (is_bounded, num, den, is_supremum)
  = ppl_@CLASS@_@MAXMIN@ @!TOPOLOGY@@!CLASS@01 e3;;
check "ppl_@CLASS@_@MAXMIN@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
print_int_if_noisy(Z.to_int num);;
print_string_if_noisy "/";;
print_int_if_noisy(Z.to_int den);;
print_string_if_noisy (", bound: ");;
print_string_if_noisy (string_of_bool is_bounded);;
print_string_if_noisy (", sup: ");;
print_string_if_noisy (string_of_bool is_supremum);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@MAXMIN@_with_point: ";;
let (is_bounded, num, den, is_supremum, pt)
  = ppl_@CLASS@_@MAXMIN@_with_point @!TOPOLOGY@@!CLASS@01 e3;;
check "ppl_@CLASS@_@MAXMIN@_with_point"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
print_int_if_noisy(Z.to_int num);;
print_string_if_noisy "/";;
print_int_if_noisy(Z.to_int den);;
print_string_if_noisy (", bound: ");;
print_string_if_noisy (string_of_bool is_bounded);;
print_string_if_noisy (", sup: ");;
print_string_if_noisy (string_of_bool is_supremum);;
print_string_if_noisy (", ");;
print_generator(pt);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@COMPARISON@_@CLASS@: " ;;
let b = ppl_@CLASS@_@COMPARISON@_@CLASS@
  @!TOPOLOGY@@!CLASS@01 @!TOPOLOGY@@!CLASS@02;;
check "ppl_@CLASS@_@COMPARISON@_@CLASS@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01
               & ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_equals_@CLASS@: " ;;
let b = ppl_@CLASS@_equals_@CLASS@
  @!TOPOLOGY@@!CLASS@01 @!TOPOLOGY@@!CLASS@02;;
check "ppl_@CLASS@_equals_@CLASS@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01
               & ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_OK_code',
`
print_string_if_noisy "testing ppl_@CLASS@_OK: ";;
check "ppl_@CLASS@_OK"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01
               & ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_add_@CLASS_REPRESENT@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_add_@CLASS_REPRESENT@ copy01 @CLASS_REPRESENT@1;;
check "ppl_@CLASS@_add_@CLASS_REPRESENT@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`
print_string_if_noisy "testing ppl_@CLASS@_add_@CLASS_REPRESENT@s: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_add_@CLASS_REPRESENT@s copy01 @CLASS_REPRESENT@s1;;
check "ppl_@CLASS@_add_@CLASS_REPRESENT@s"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`
print_string_if_noisy
  "testing ppl_@CLASS@_refine_with_@REFINE_REPRESENT@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_refine_with_@REFINE_REPRESENT@
  copy01 @REFINE_REPRESENT@01;;
check "ppl_@CLASS@_refine_with_@REFINE_REPRESENT@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`
print_string_if_noisy
  "testing ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s
  copy01 @REFINE_REPRESENT@s01;;
check "ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@BINOP@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@BINOP@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_@BINOP@ copy01 copy02;;
check "ppl_@CLASS@_@BINOP@"
  (u = () & ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_simplify_using_context_assign: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let b = ppl_@CLASS@_simplify_using_context_assign copy01 copy02;;
check "ppl_@CLASS@_simplify_using_context_assign"
  (ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@AFFIMAGE@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_@AFFIMAGE@ copy01 1 ((Z.of_int 2) */ v2) (Z.from_int 2);;
check "ppl_@CLASS@_@AFFIMAGE@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_bounded_@AFFIMAGE@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_bounded_@AFFIMAGE@ copy01 1
  ((Z.of_int 2) */ v2) v2 (Z.from_int 10);;
check "ppl_@CLASS@_bounded_@AFFIMAGE@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_generalized_@AFFIMAGE@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_generalized_@AFFIMAGE@
  copy01 1 Equal_RS v1 (Z.from_int 10);;
check "ppl_@CLASS@_generalized_@AFFIMAGE@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
`
print_string_if_noisy "testing ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs
  copy01 ((Z.of_int 1) */ v0) Equal_RS (linear_expression_of_int 7);;
check "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code',
`
print_string_if_noisy "testing ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence
  copy01 1 Equal_RS v1 (Z.from_int 1) (Z.from_int 10);;
check "ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code',
`
print_string_if_noisy "testing ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence
  copy01 ((Z.of_int 1) */ v0) Equal_RS (linear_expression_of_int 7) (Z.from_int 1);;
check "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@ copy01 2;;
check "ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
`
print_string_if_noisy "testing ppl_@CLASS@_remove_space_dimensions: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_to_remove = [2;0];;
let u = ppl_@CLASS@_remove_space_dimensions copy01 dimensions_to_remove;;
check "ppl_@CLASS@_remove_space_dimensions"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
`
print_string_if_noisy "testing ppl_@CLASS@_remove_higher_space_dimensions: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_remove_higher_space_dimensions copy01 1;;
check "ppl_@CLASS@_remove_higher_space_dimensions"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_expand_space_dimension_code',
`
print_string_if_noisy "testing ppl_@CLASS@_expand_space_dimension: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_expand_space_dimension copy01 1 1;;
check "ppl_@CLASS@_expand_space_dimension"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
`
print_string_if_noisy "testing ppl_@CLASS@_fold_space_dimensions: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_to_fold = [1];;
let u = ppl_@CLASS@_fold_space_dimensions copy01 dimensions_to_fold 0;;
check "ppl_@CLASS@_fold_space_dimensions"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
`
print_string_if_noisy "testing ppl_@CLASS@_map_space_dimensions: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_to_map = [(0,1);(1,2);(2,0);];;
let u = ppl_@CLASS@_map_space_dimensions copy01 dimensions_to_map;;
check "ppl_@CLASS@_map_space_dimensions"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_constrains_code',
`
print_string_if_noisy "testing ppl_@CLASS@_constrains: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
ppl_@CLASS@_constrains copy01 1;;
let dimensions_to_map = [(0,1);(1,2);(2,0);];;
ppl_@CLASS@_map_space_dimensions copy01 dimensions_to_map;;
check "ppl_@CLASS@_constrains"
  (ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
`
print_string_if_noisy "testing ppl_@CLASS@_unconstrain_space_dimension: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_unconstrain_space_dimension copy01 1;;
check "ppl_@CLASS@_unconstrain_space_dimension"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
`
print_string_if_noisy "testing ppl_@CLASS@_unconstrain_space_dimensions: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_to_unconstrain = [1];;
let u = ppl_@CLASS@_unconstrain_space_dimensions
  copy01 dimensions_to_unconstrain;;
check "ppl_@CLASS@_unconstrain_space_dimensions"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@MEMBYTES@: " ;;
let mb
  =  ppl_@CLASS@_@MEMBYTES@ @!TOPOLOGY@@!CLASS@01;;
check "ppl_@CLASS@_@MEMBYTES@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
print_string_if_noisy "@MEMBYTES@: ";;
print_int_if_noisy mb;;
print_string_if_noisy "\n";;
')

dnl Test widening geometry independently of the shared three-dimensional fixtures.
m4_define(`m4_ocaml_widening_test', `
let () =
  let name = "ppl_@CLASS@_$1" in
  let make system =
    let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Universe in
    ppl_@CLASS@_refine_with_@CONSTRAINER@s domain system;
    domain
  in
  let copy = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@ in
  let equal = ppl_@CLASS@_equals_@CLASS@ in
  let initial = make @CONSTRAINER@s_widen_current in
  let previous = make @CONSTRAINER@s_widen_previous in
  let previous_copy = copy previous in
  let expected = make @CONSTRAINER@s_widen_expected in
  check (name ^ ": distinct, ordered operands")
    (ppl_@CLASS@_contains_@CLASS@ initial previous
     && not (equal initial previous) && not (equal initial expected));
  let plain = copy initial in
  ppl_@CLASS@_$1 plain previous $2;
  check (name ^ ": tokenless result")
    (equal plain expected && ppl_@CLASS@_OK plain);
  let zero = copy initial in
  let remaining = ppl_@CLASS@_$1_with_tokens zero previous $2 0 in
  check (name ^ ": zero-token result")
    (remaining = 0 && equal zero expected && ppl_@CLASS@_OK zero);
  let delayed = copy initial in
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 2 in
  check (name ^ ": first delayed step")
    (remaining = 1 && equal delayed initial && ppl_@CLASS@_OK delayed);
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 remaining in
  check (name ^ ": last delayed step")
    (remaining = 0 && equal delayed initial && ppl_@CLASS@_OK delayed);
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 remaining in
  check (name ^ ": exhausted-token result")
    (remaining = 0 && equal delayed expected && ppl_@CLASS@_OK delayed);
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 2 in
  check (name ^ ": stable result preserves tokens")
    (remaining = 2 && equal delayed expected && ppl_@CLASS@_OK delayed);
  check (name ^ ": previous operand preserved")
    (equal previous previous_copy && ppl_@CLASS@_OK previous)
;;
')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`m4_ocaml_widening_test(`@WIDEN@_widening_assign', `')')
m4_define(`ppl_@CLASS@_widening_assign_code',
`m4_ocaml_widening_test(`widening_assign', `')')
m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`m4_ocaml_widening_test(`@EXTRAPOLATION@_extrapolation_assign', `')')
m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`m4_ocaml_widening_test(`@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign', `@CONSTRAINER@s_widen_limits')')

dnl The ordinary schemas above exercise both OCaml entry points together.
m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code', `')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code', `
let () =
  let name = "ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign" in
  let make system =
    let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Universe in
    ppl_@CLASS@_refine_with_constraints domain system;
    domain
  in
  let equal = ppl_@CLASS@_equals_@CLASS@ in
  let upper = make constraints_widen_current in
  let lower = make constraints_widen_previous in
  let expected = make constraints_widen_current in
  check (name ^ ": distinct, ordered operands")
    (ppl_@CLASS@_contains_@CLASS@ upper lower && not (equal upper lower));
  (* CC76 stores upper Delta lower in the receiver lower. *)
  ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign lower upper;
  check (name ^ ": narrowed receiver")
    (equal lower expected && ppl_@CLASS@_OK lower);
  check (name ^ ": upper operand preserved")
    (equal upper expected && ppl_@CLASS@_OK upper)
;;
')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign: ";;
let copy01
  = ppl_new_@CLASS@_from_@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy03
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@03);;
let u = ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign copy01 copy03 ;;
check "ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign: ";;
let copy01
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@01);;
let copy03
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@03);;
let u = ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign copy01 copy03 2;;
check "ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`
print_string_if_noisy "testing ppl_@BEGINEND@_iterator: " ;;
let it = ppl_@CLASS@_@BEGINEND@_iterator @!CLASS@01;;
check "ppl_@CLASS@_@BEGINEND@_iterator"
  (ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`
print_string_if_noisy "testing ppl_@CLASS@_iterator_equals_iterator: " ;;
let it = ppl_@CLASS@_begin_iterator @!CLASS@01;;
let it_begin = ppl_@CLASS@_begin_iterator @!CLASS@01;;
let b = ppl_@CLASS@_iterator_equals_iterator it it_begin;;
check "ppl_@CLASS@_iterator_equals_iterator"
  (ppl_@CLASS@_OK @!CLASS@01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`
print_string_if_noisy "testing ppl_new_@CLASS@_iterator_from_iterator: " ;;
let it_begin = ppl_@CLASS@_begin_iterator @!CLASS@01;;
let it_copy = ppl_new_@CLASS@_iterator_from_iterator it_begin;;
let b = ppl_@CLASS@_iterator_equals_iterator it_copy it_begin;;
check "ppl_new_@CLASS@_iterator_from_iterator"
  (ppl_@CLASS@_OK @!CLASS@01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@INCDEC@_iterator: " ;;
let itb = ppl_@CLASS@_begin_iterator @!CLASS@01;;
let it_begin = ppl_@CLASS@_begin_iterator @!CLASS@01;;
let ite = ppl_@CLASS@_end_iterator @!CLASS@01;;
let it_end = ppl_@CLASS@_end_iterator @!CLASS@01;;
let size = ppl_@CLASS@_size @!CLASS@01 in
if (size > 0)
  then (
    ppl_@CLASS@_increment_iterator itb;
    ppl_@CLASS@_decrement_iterator itb;
    ppl_@CLASS@_decrement_iterator ite;
    ppl_@CLASS@_increment_iterator ite;
  );;
check "ppl_@CLASS@_@INCDEC@_iterator"
  ((ppl_@CLASS@_OK @!CLASS@01)
               & (ppl_@CLASS@_iterator_equals_iterator itb it_begin)
               & (ppl_@CLASS@_iterator_equals_iterator ite it_end));;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_get_disjunct_code',
`
print_string_if_noisy "testing ppl_@CLASS@_get_disjunct: " ;;
let it = ppl_@CLASS@_begin_iterator @!CLASS@01;;
let d = ppl_@CLASS@_get_disjunct it;;
check "ppl_@CLASS@_get_disjunct"
  (ppl_@CLASS@_OK @!CLASS@01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`
print_string_if_noisy "testing ppl_@CLASS@_drop_disjunct: " ;;
let copy01
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@01);;
let it = ppl_@CLASS@_begin_iterator copy01;;
let u = ppl_@CLASS@_drop_disjunct copy01 it;;
check "ppl_@CLASS@_drop_disjunct"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`
print_string_if_noisy "testing ppl_@CLASS@_drop_disjuncts: " ;;
let copy01
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@01);;
let it1 = ppl_@CLASS@_begin_iterator copy01;;
let it2 = ppl_@CLASS@_begin_iterator copy01;;
let u = ppl_@CLASS@_drop_disjuncts copy01 it1 it2;;
check "ppl_@CLASS@_drop_disjuncts"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_ascii_dump_code',
`
print_string_if_noisy "testing ppl_@CLASS@_ascii_dump: " ;;
print_string_if_noisy (ppl_@CLASS@_ascii_dump @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_linear_@PARTITION@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let (intsn, ptt)
  =  ppl_@CLASS@_linear_partition copy01 copy02;;
check "ppl_@CLASS@_linear_@PARTITION@"
  (ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_linear_@PARTITION@: " ;;
let copy01
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@01);;
let copy02
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@01);;
let (intsn, ptt, is_finite)
  =  ppl_@CLASS@_approximate_partition copy01 copy02;;
check "ppl_@CLASS@_approximate_@PARTITION@"
  (ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
`
print_string_if_noisy "testing ppl_@CLASS@_drop_some_non_integer_points: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_drop_some_non_integer_points copy01 Any_Complexity ;;
check "ppl_@CLASS@_drop_some_non_integer_points"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`
print_string_if_noisy "testing ppl_@CLASS@_drop_some_non_integer_points: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_integer = [1];;
let u = ppl_@CLASS@_drop_some_non_integer_points_2 copy01 dimensions_integer Any_Complexity ;;
check "ppl_@CLASS@_drop_some_non_integer_points_2"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_wrap_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_wrap_assign: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_integer = [1];;
let u = ppl_@CLASS@_wrap_assign copy01 [] Bits_8 Unsigned Overflow_Wraps
                                [] 0 1;;
check "ppl_@CLASS@_wrap_assign"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`
print_string_if_noisy
  "testing ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let univ
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Universe;;
let u = ppl_@CLASS@_concatenate_assign copy01 @!TOPOLOGY@@!CLASS@01;;
let result1 = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ univ;;
let result2
  = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ copy01;;
check "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@"
  (not result1 & not result2 & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`
print_string_if_noisy
  "testing ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@02);;
let u = ppl_@CLASS@_concatenate_assign copy02 @!TOPOLOGY@@!CLASS@02;;
let result1
  = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 copy01 copy02;;
let univ01
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Universe;;
let univ02
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 4 Universe;;
let result2
  = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 univ01 univ02;;
check "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2"
  (not result1 & not result2 & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')
