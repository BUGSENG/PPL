dnl  -*- C -*-
m4_divert(-1)

This m4 file contains the program header code for generating the
files ppl_c_domains.h.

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

dnl No code is needed for these procedure schemas in the C interface.
dnl
m4_define(`ppl_@CLASS@_swap_code', `')
m4_define(`ppl_@CLASS@_ascii_dump_code', `')

dnl There is no code at present for these procedures in the C interface.
dnl Remove the macro if its definition is added.
dnl

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t pset));

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
PPL_PROTO((ppl_const_@CLASS@_t pset_before, ppl_const_@CLASS@_t pset_after));

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t pset,
           ppl_Generator_t point));

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
PPL_PROTO((ppl_const_@CLASS@_t pset_before,
           ppl_const_@CLASS@_t pset_after,
           ppl_Generator_t point));

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t pset,
           ppl_Polyhedron_t ph));

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
PPL_PROTO((ppl_const_@CLASS@_t pset_before,
           ppl_const_@CLASS@_t pset_after,
           ppl_Polyhedron_t ph));

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t pset,
           ppl_Polyhedron_t ph_decreasing,
           ppl_Polyhedron_t ph_bounded));

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001563
*/
int
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2
PPL_PROTO((ppl_const_@CLASS@_t pset_before,
           ppl_const_@CLASS@_t pset_after,
           ppl_Polyhedron_t ph_decreasing,
           ppl_Polyhedron_t ph_bounded));

')

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  Partitions \p y with respect to \p x.  On success|COMMA| writes newly allocated|COMMA|
  caller-owned objects to \p p_inters and \p p_rest: their intersection
  and a powerset whose disjuncts are pairwise disjoint and disjoint from
  \p x.  The union of both results equals \p y.  Both results remain valid
  after either input is changed or deleted.  Delete them using
  ppl_delete_@CLASS@() and ppl_delete_Pointset_Powerset_NNC_Polyhedron()|COMMA|
  respectively.

  The inputs must have equal space dimensions and|COMMA| for polyhedra|COMMA| the same
  topology; otherwise returns PPL_ERROR_INVALID_ARGUMENT.  The intersection
  has the same topology as the inputs.  Both output pointers must be valid
  writable addresses that do not overlap.  On failure|COMMA| both outputs are
  unchanged and no ownership is transferred.
  @satisfies PPL-SPEC-001562
*/
int
ppl_@CLASS@_linear_@PARTITION@
PPL_PROTO((ppl_const_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           ppl_@CLASS@_t* p_inters,
           ppl_Pointset_Powerset_NNC_Polyhedron_t* p_rest));

')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  Partitions \p y with respect to \p x when a finite partition exists.
  On success|COMMA| writes newly allocated|COMMA| caller-owned objects to \p p_inters
  and \p p_rest|COMMA| and writes 1 or 0 to \p p_finite.  The first result is
  the intersection of the inputs.  If \p *p_finite is 1|COMMA| the second result
  has pairwise disjoint disjuncts disjoint from \p x|COMMA| and the union of
  both results equals \p y.  Otherwise|COMMA| the second result contains a
  single disjunct equal to \p y.

  Both results remain valid after either input is changed or deleted.
  Delete them using ppl_delete_@CLASS@() and
  ppl_delete_Pointset_Powerset_Grid()|COMMA| respectively.  The inputs must have
  equal space dimensions; otherwise returns PPL_ERROR_INVALID_ARGUMENT.
  All output pointers must be valid writable addresses that do not overlap.
  On failure|COMMA| all three outputs are unchanged and no ownership is transferred.
  @satisfies PPL-SPEC-001562
*/
int
ppl_@CLASS@_approximate_@PARTITION@
PPL_PROTO((ppl_const_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           ppl_@CLASS@_t* p_inters,
           ppl_Pointset_Powerset_Grid_t* p_rest,
           int* p_finite));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_dimension_type d, int empty));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_const_@A_FRIEND@_t ph));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_const_@A_FRIEND@_t ph, int complexity));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_@!BUILD_REPRESENT@_System
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_const_@!BUILD_REPRESENT@_System_t cs));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_recycle_@BUILD_REPRESENT@s_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_recycle_@!BUILD_REPRESENT@_System
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_@!BUILD_REPRESENT@_System_t cs));

')

m4_define(`ppl_delete_@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001554
*/
int
ppl_delete_@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_assign_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001554
*/
int
ppl_assign_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_@CLASS@_t dst, ppl_const_@CLASS@_t src));

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@DIMENSION@
PPL_PROTO((ppl_const_@CLASS@_t ph, ppl_dimension_type* m));

')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code', `')
m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code', `')

m4_define(`ppl_@CLASS@_get_@BORROWED_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Writes at \p pcs a borrowed read-only handle to the @BORROWED_REPRESENT@ system
  stored in \p ph. No system is copied by this accessor.

  The caller must not modify or delete the returned system. Keep \p ph
  and its owners alive; another operation on \p ph (including a const
  query) may invalidate the system or its iterators and elements.
  Reading and traversing the returned system is permitted. To retain it
  across operations on \p ph first use
  ppl_new_@!BORROWED_REPRESENT@_System_from_@!BORROWED_REPRESENT@_System.
  On failure \p *pcs is unchanged.
  See \ref C_Borrowed_Domain_Systems for the complete lifetime contract.
  @satisfies PPL-SPEC-001556
*/
int
ppl_@CLASS@_get_@BORROWED_REPRESENT@s
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_@!BORROWED_REPRESENT@_System_t* pcs));

')

m4_define(`ppl_@CLASS@_get_minimized_@BORROWED_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Writes at \p pcs a borrowed read-only handle to the minimized @BORROWED_REPRESENT@ system
  stored in \p ph. No system is copied by this accessor.

  The caller must not modify or delete the returned system. Keep \p ph
  and its owners alive; another operation on \p ph (including a const
  query) may invalidate the system or its iterators and elements.
  Reading and traversing the returned system is permitted. To retain it
  across operations on \p ph first use
  ppl_new_@!BORROWED_REPRESENT@_System_from_@!BORROWED_REPRESENT@_System.
  On failure \p *pcs is unchanged.
  See \ref C_Borrowed_Domain_Systems for the complete lifetime contract.
  @satisfies PPL-SPEC-001556
*/
int
ppl_@CLASS@_get_minimized_@BORROWED_REPRESENT@s
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_@!BORROWED_REPRESENT@_System_t* pcs));

')

m4_define(`ppl_new_@!OWNED_REPRESENT@_System_from_@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Constructs the @OWNED_REPRESENT@ system computed from \p ph and writes
  its caller-owned handle at \p pcs.

  The new system is independent of \p ph and remains valid after \p ph
  is changed or deleted. The caller must release it with
  ppl_delete_@!OWNED_REPRESENT@_System. Construction transfers the computed
  storage without an additional deep copy in the C wrapper.
  On failure \p *pcs is unchanged and no ownership is transferred.
  See \ref C_Computed_Domain_Systems for the mathematical meaning (which
  may be an approximation) and \ref C_Handle_Ownership for lifetime rules.
  @satisfies PPL-SPEC-001556
*/
int
ppl_new_@!OWNED_REPRESENT@_System_from_@CLASS@
PPL_PROTO((ppl_@!OWNED_REPRESENT@_System_t* pcs,
           ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_new_@!OWNED_REPRESENT@_System_from_@CLASS@_minimized_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Constructs the minimized @OWNED_REPRESENT@ system computed from \p ph and writes
  its caller-owned handle at \p pcs.

  The new system is independent of \p ph and remains valid after \p ph
  is changed or deleted. The caller must release it with
  ppl_delete_@!OWNED_REPRESENT@_System. Construction transfers the computed
  storage without an additional deep copy in the C wrapper.
  On failure \p *pcs is unchanged and no ownership is transferred.
  See \ref C_Computed_Domain_Systems for the mathematical meaning (which
  may be an approximation) and \ref C_Handle_Ownership for lifetime rules.
  @satisfies PPL-SPEC-001556
*/
int
ppl_new_@!OWNED_REPRESENT@_System_from_@CLASS@_minimized
PPL_PROTO((ppl_@!OWNED_REPRESENT@_System_t* pcs,
           ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_relation_with_@!RELATION_REPRESENT@
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_@!RELATION_REPRESENT@_t c));

')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@HAS_PROPERTY@
PPL_PROTO((ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_bounds_from_@ABOVEBELOW@
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_Linear_Expression_t le));

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@MAXMIN@
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_Linear_Expression_t le,
           ppl_Coefficient_t ext_n,
           ppl_Coefficient_t ext_d,
           int* poptimum));

')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@MAXMIN@_with_point
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_Linear_Expression_t le,
           ppl_Coefficient_t ext_n,
           ppl_Coefficient_t ext_d,
           int* poptimum,
           ppl_Generator_t point));

')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_has_@UPPERLOWER@_bound
PPL_PROTO((ppl_@CLASS@_t ps,
           ppl_dimension_type var,
           ppl_Coefficient_t ext_n,
           ppl_Coefficient_t ext_d,
           int* pclosed));

')

m4_define(`ppl_@CLASS@_frequency_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_frequency
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_Linear_Expression_t le,
           ppl_Coefficient_t ext_fn,
           ppl_Coefficient_t ext_fd,
           ppl_Coefficient_t ext_vn,
           ppl_Coefficient_t ext_vd));

')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@COMPARISON@_@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_equals_@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_OK_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_OK
PPL_PROTO((ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_@SIMPLIFY@
PPL_PROTO((ppl_@CLASS@_t ph));

')

m4_define(`ppl_@CLASS@_constrains_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_constrains
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var));

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_unconstrain_space_dimension
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var));

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_unconstrain_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type ds[],
           size_t n));

')

m4_define(`ppl_@CLASS@_@BINOP@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_@BINOP@
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_positive_time_elapse_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_@UB_EXACT@
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_simplify_using_context_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_add_@CLASS_REPRESENT@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!CLASS_REPRESENT@_t c));

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_refine_with_@REFINE_REPRESENT@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!REFINE_REPRESENT@_t c));

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_add_@CLASS_REPRESENT@s
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!CLASS_REPRESENT@_System_t cs));

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!REFINE_REPRESENT@_System_t cs));

')

m4_define(`ppl_@CLASS@_add_recycled_@CLASS_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_add_recycled_@CLASS_REPRESENT@s
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_@!CLASS_REPRESENT@_System_t cs));

')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001558
*/
int
ppl_@CLASS@_@AFFIMAGE@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var,
           ppl_const_Linear_Expression_t le,
           ppl_const_Coefficient_t d));

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001558
*/
int
ppl_@CLASS@_bounded_@AFFIMAGE@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var,
           ppl_const_Linear_Expression_t lb,
           ppl_const_Linear_Expression_t ub,
           ppl_const_Coefficient_t d));

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001558
*/
int
ppl_@CLASS@_generalized_@AFFIMAGE@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var,
           enum ppl_enum_Constraint_Type relsym,
           ppl_const_Linear_Expression_t le,
           ppl_const_Coefficient_t d));

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001558
*/
int
ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_Linear_Expression_t lhs,
           enum ppl_enum_Constraint_Type relsym,
           ppl_const_Linear_Expression_t rhs));

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001558
*/
int
ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var,
           enum ppl_enum_Constraint_Type relsym,
           ppl_const_Linear_Expression_t le,
           ppl_const_Coefficient_t d,
           ppl_const_Coefficient_t m));

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001558
*/
int
ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_Linear_Expression_t lhs,
           enum ppl_enum_Constraint_Type relsym,
           ppl_const_Linear_Expression_t rhs,
           ppl_const_Coefficient_t m));

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned* tp));

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@WIDEN@_widening_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_widening_assign_with_tokens
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned* tp));

')

m4_define(`ppl_@CLASS@_widening_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_widening_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           ppl_const_@!CONSTRAINER@_System_t cs,
           unsigned* tp));

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           ppl_const_@!CONSTRAINER@_System_t cs));

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned* tp));

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`/*! \relates ppl_@CLASS@_tag
  Uses the @A_DISJUNCT_WIDEN@ certificate with @DISJUNCT_WIDEN@ widening.
  For Rational_Box CC76 uses the integer stopping points from -2 to 2
  without delay tokens. The source is preserved and dimensions must agree.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned disjuncts));

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type d));

')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_remove_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type ds[],
           size_t n));

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_remove_higher_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type d));

')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_map_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type maps[],
           size_t n));

')

m4_define(`ppl_@CLASS@_expand_space_dimension_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_expand_space_dimension
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type d,
           ppl_dimension_type m));

')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_fold_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type ds[],
           size_t n,
           ppl_dimension_type d));

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_drop_some_non_integer_points
PPL_PROTO((ppl_@CLASS@_t ph,
           int complexity));

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_drop_some_non_integer_points_2
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type ds[],
           size_t n,
           int complexity));

')

m4_define(`ppl_@CLASS@_wrap_assign_code',
`/*! \relates ppl_@CLASS@_tag
  The address \p pcs must be non-null. A null handle stored at that address
  denotes absent guards.
  @satisfies PPL-SPEC-001564
*/
int
ppl_@CLASS@_wrap_assign
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type ds[],
           size_t n,
           enum ppl_enum_Bounded_Integer_Type_Width w,
           enum ppl_enum_Bounded_Integer_Type_Representation r,
           enum ppl_enum_Bounded_Integer_Type_Overflow o,
           const ppl_const_Constraint_System_t* pcs,
           unsigned complexity_threshold,
           int wrap_individually));
')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@MEMBYTES@
PPL_PROTO((ppl_const_@CLASS@_t ps,
           size_t* sz));

')

m4_define(`ppl_new_@CLASS@_iterator_code',
`dnl
/*! \interface ppl_@CLASS@_iterator_tag
  \brief Types and functions for iterating on the disjuncts of a
  ppl_@CLASS@_tag.
*/
/*! \interface ppl_@CLASS@_const_iterator_tag
  \brief Types and functions for iterating on the disjuncts of a
  const ppl_@CLASS@_tag.
*/

PPL_TYPE_DECLARATION(@CLASS@_iterator)
PPL_TYPE_DECLARATION(@CLASS@_const_iterator)

/*! \relates ppl_@CLASS@_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_iterator
PPL_PROTO((ppl_@CLASS@_iterator_t* pit));

/*! \relates ppl_@CLASS@_const_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_const_iterator
PPL_PROTO((ppl_@CLASS@_const_iterator_t* pit));

')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_iterator_from_iterator
PPL_PROTO((ppl_@CLASS@_iterator_t* px,
           ppl_const_@CLASS@_iterator_t y));

/*! \relates ppl_@CLASS@_const_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_const_iterator_from_const_iterator
PPL_PROTO((ppl_@CLASS@_const_iterator_t* px,
           ppl_const_@CLASS@_const_iterator_t y));

')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_iterator_equal_test
PPL_PROTO((ppl_const_@CLASS@_iterator_t x,
           ppl_const_@CLASS@_iterator_t y));

/*! \relates ppl_@CLASS@_const_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_const_iterator_equal_test
PPL_PROTO((ppl_const_@CLASS@_const_iterator_t x,
           ppl_const_@CLASS@_const_iterator_t y));

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_iterator_@BEGINEND@
PPL_PROTO((ppl_@CLASS@_t ps,
           ppl_@CLASS@_iterator_t psit));

/*! \relates ppl_@CLASS@_const_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_const_iterator_@BEGINEND@
PPL_PROTO((ppl_const_@CLASS@_t ps,
           ppl_@CLASS@_const_iterator_t psit));

')

m4_define(`ppl_delete_@CLASS@_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_delete_@CLASS@_iterator
PPL_PROTO((ppl_const_@CLASS@_iterator_t psit));

/*! \relates ppl_@CLASS@_const_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_delete_@CLASS@_const_iterator
PPL_PROTO((ppl_const_@CLASS@_const_iterator_t psit));

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_iterator_@INCDEC@
PPL_PROTO((ppl_@CLASS@_iterator_t psit));

/*! \relates ppl_@CLASS@_const_iterator_tag
  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_const_iterator_@INCDEC@
PPL_PROTO((ppl_@CLASS@_const_iterator_t psit));

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_drop_disjunct
PPL_PROTO((ppl_@CLASS@_t ps,
 ppl_const_@CLASS@_iterator_t cit,
 ppl_@CLASS@_iterator_t it));

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_drop_disjuncts
PPL_PROTO((ppl_@CLASS@_t ps,
 ppl_const_@CLASS@_iterator_t first,
 ppl_const_@CLASS@_iterator_t last));

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
`/*! \relates ppl_@CLASS@_tag
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_add_disjunct
PPL_PROTO((ppl_@CLASS@_t ps,
           ppl_const_@DISJUNCT@_t d));

')

m4_define(`ppl_@CLASS@_get_disjunct_code',
`/*! \relates ppl_@CLASS@_iterator_tag \brief
  Writes at \p d a borrowed read-only handle to the disjunct at \p ps.
  The iterator must be valid and dereferenceable. The result belongs to
  the powerset and must not be modified or deleted. On failure \p *d is
  unchanged. See \ref C_Powerset_Iterators for permitted traversal and
  owner-dependent invalidation rules.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_iterator_dereference
PPL_PROTO((ppl_const_@CLASS@_iterator_t ps,
           ppl_const_@DISJUNCT@_t* d));

/*! \relates ppl_@CLASS@_const_iterator_tag \brief
  Writes at \p d a borrowed read-only handle to the disjunct at \p ps.
  The iterator must be valid and dereferenceable. The result belongs to
  the powerset and must not be modified or deleted. On failure \p *d is
  unchanged. See \ref C_Powerset_Iterators for permitted traversal and
  owner-dependent invalidation rules.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_const_iterator_dereference
PPL_PROTO((ppl_const_@CLASS@_const_iterator_t ps,
           ppl_const_@DISJUNCT@_t* d));

')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Adds the HH95 old-to-new hull-edge directions to the closed hull.
  Empty is neutral and self-extrapolation preserves the set. No convergence
  guarantee is made. Operands must be closed and dimension-compatible.
*/
int
ppl_C_@CLASS@_HH95_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t lhs, ppl_const_@CLASS@_t rhs));

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Retains the affine equalities of the closed hull and the hull facets
  whose boundary meets the entry receiver. Empty is neutral and
  self-extrapolation preserves the set. No convergence guarantee is made.
  Operands must be closed and dimension-compatible.
*/
int
ppl_C_@CLASS@_HPW01_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t lhs, ppl_const_@CLASS@_t rhs));

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`/*! \relates ppl_@CLASS@_tag \brief
  First tightens individual constraints for integer points and then
  examines at most the given number of minimized inequality pairs for
  Chvatal half-pair cuts. Preserves every integer point and introduces no
  point outside the entry set. Zero budget still performs the initial
  tightening. The budget bounds pair examination rather than normalization
  time. Requires a closed operand.
*/
int
ppl_C_@CLASS@_refine_with_chvatal_cuts
PPL_PROTO((ppl_@CLASS@_t lhs, ppl_dimension_type budget));

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Computes ordinary time elapse using generator rates in the same ambient
  dimension. Empty rates give the empty result. A nonempty system must
  contain an included supporting point. Borrowed receiver generators are
  accepted and read before mutation.
*/
int
ppl_@CLASS@_time_elapse_assign_with_generators
PPL_PROTO((ppl_@CLASS@_t ph, ppl_const_Generator_System_t rates));

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Tests existence of a point integral in exactly the listed coordinates.
  Other coordinates remain real. An empty list tests ordinary feasibility.
  Out-of-space indices are errors. Inputs are preserved.
*/
int
ppl_@CLASS@_contains_integer_point_in_dimensions
PPL_PROTO((ppl_const_@CLASS@_t ph, const ppl_dimension_type ds[], size_t n));

')
