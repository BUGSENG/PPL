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
/*! \relates ppl_@CLASS@_tag \brief
  Returns a positive value when the @TERMINATION_ID@ method establishes
  termination of the transition relation in \p pset; returns zero otherwise.

  @satisfies PPL-SPEC-001563
*/
int
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t pset));

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Applies the @TERMINATION_ID@ termination test to the before/after
  representations. Returns a positive value when the test establishes
  termination and zero otherwise.

  @satisfies PPL-SPEC-001563
*/
int
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
PPL_PROTO((ppl_const_@CLASS@_t pset_before, ppl_const_@CLASS@_t pset_after));

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Searches for an affine ranking function with the @TERMINATION_ID@ method. On
  a positive result writes its coefficients to the existing generator \p
  point. Zero means no witness was obtained.

  @satisfies PPL-SPEC-001563
*/
int
ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t pset,
           ppl_Generator_t point));

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Searches the before/after representations for an affine ranking function
  using @TERMINATION_ID@. On a positive result writes the witness to the
  existing generator \p point; zero means no witness was obtained.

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
/*! \relates ppl_@CLASS@_tag \brief
  Writes the polyhedron of affine ranking-function coefficients obtained by
  @TERMINATION_ID@ into the existing output polyhedron. Returns zero on
  success.

  @satisfies PPL-SPEC-001563
*/
int
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t pset,
           ppl_Polyhedron_t ph));

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Writes the @TERMINATION_ID@ affine ranking-function coefficient set for the
  before/after representations into the existing output polyhedron. Returns
  zero on success.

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
/*! \relates ppl_@CLASS@_tag \brief
  Writes the MS decreasing and bounded coefficient sets into the two existing
  output polyhedra. Returns zero on success.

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
/*! \relates ppl_@CLASS@_tag \brief
  Computes the MS decreasing and bounded coefficient sets from the
  before/after representations and assigns the existing output polyhedra.
  Returns zero on success.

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
/*! \relates ppl_@CLASS@_tag \brief
  Creates an owned @TOPOLOGY@@CLASS@ of dimension \p d and writes its handle
  at \p pph. A nonzero \p empty selects the empty set; zero selects the
  universe. Returns zero on success.

  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_dimension_type d, int empty));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Creates an owned @TOPOLOGY@@CLASS@ from the source value. Conversion follows
  the native domain approximation and topology rules. The source is preserved;
  the output handle is unchanged on failure.

  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_const_@A_FRIEND@_t ph));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Creates an owned @TOPOLOGY@@CLASS@ from the source with the selected
  complexity policy. See \ref C_Domain_Complexity. The source is preserved and
  the output handle is unchanged on failure.

  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_const_@A_FRIEND@_t ph, int complexity));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Creates an owned @TOPOLOGY@@CLASS@ from the supplied @BUILD_REPRESENT@
  system. The native domain determines admitted representations and
  approximation. Returns zero on success; the output handle is unchanged on
  failure.

  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_from_@!BUILD_REPRESENT@_System
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_const_@!BUILD_REPRESENT@_System_t cs));

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_recycle_@BUILD_REPRESENT@s_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Creates an owned @TOPOLOGY@@CLASS@ while permitting reuse of storage from
  the @BUILD_REPRESENT@ system. The source system remains caller-owned and
  must still be released normally. Returns zero on success.

  @satisfies PPL-SPEC-001554
*/
int
ppl_new_@TOPOLOGY@@CLASS@_recycle_@!BUILD_REPRESENT@_System
PPL_PROTO((ppl_@CLASS@_t* pph, ppl_@!BUILD_REPRESENT@_System_t cs));

')

m4_define(`ppl_delete_@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Destroys the caller-owned object and invalidates its handles and borrowed
  views. Never pass a borrowed object. Returns zero on success.

  @satisfies PPL-SPEC-001554
*/
int
ppl_delete_@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_assign_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Assigns the source value to the existing destination. Both objects must have
  the stated topology. The destination keeps its ownership; returns zero on
  success.

  @satisfies PPL-SPEC-001554
*/
int
ppl_assign_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@
PPL_PROTO((ppl_@CLASS@_t dst, ppl_const_@CLASS@_t src));

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Writes the @DIMENSION@ of the represented set to the supplied dimension
  output. Returns zero on success.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Returns the bitwise combination of PPL relation flags describing the
  relation to the supplied @RELATION_REPRESENT@. A negative result is an error
  rather than a relation flag.

  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_relation_with_@!RELATION_REPRESENT@
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_@!RELATION_REPRESENT@_t c));

')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Returns a positive value if the represented set satisfies @HAS_PROPERTY@ and
  zero otherwise. A negative result reports an error.

  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@HAS_PROPERTY@
PPL_PROTO((ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Tests whether the expression is bounded from @ABOVEBELOW@ under the native
  domain boundedness rules. Returns a positive value for true and zero for
  false.

  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_bounds_from_@ABOVEBELOW@
PPL_PROTO((ppl_const_@CLASS@_t ph,
           ppl_const_Linear_Expression_t le));

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Attempts @MAXMIN@. A positive result writes the rational result into the
  existing coefficient objects and reports attainment of the actual extremum.
  The native domain approximation guarantees apply. On zero ignore outputs;
  see \ref C_Domain_Results.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Attempts @MAXMIN@ with a witness. A positive result writes the native
  extremum value and assigns the existing output generator to a point when
  attained or a closure point otherwise. On zero ignore outputs; see \ref
  C_Domain_Results.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Tests for a finite @UPPERLOWER@ bound on the selected variable. On a
  positive result writes its rational value into the existing coefficient
  outputs and reports whether the bound is closed. Zero means no bound result;
  ignore outputs then.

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
`/*! \relates ppl_@CLASS@_tag \brief
  On a positive result writes the frequency and value as numerator/denominator
  pairs into the existing coefficient outputs. Returns zero if the native
  domain cannot provide such a result; ignore outputs then.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Returns a positive value exactly when the @COMPARISON@ relation holds from
  \p x to \p y. Returns zero when it does not hold and a negative value on
  error.

  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_@COMPARISON@_@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Returns a positive value if the two objects represent the same set and zero
  otherwise. A negative value reports an error.

  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_equals_@CLASS@
PPL_PROTO((ppl_const_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_OK_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Returns a positive value if the object satisfies its representation
  invariants and zero otherwise. This is a diagnostic check; it does not
  validate arbitrary handles.

  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_OK
PPL_PROTO((ppl_const_@CLASS@_t ph));

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @SIMPLIFY@ to the existing object. Returns zero on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_@SIMPLIFY@
PPL_PROTO((ppl_@CLASS@_t ph));

')

m4_define(`ppl_@CLASS@_constrains_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Returns a positive value if the set constrains the selected coordinate and
  zero otherwise. The coordinate must be in the ambient space.

  @satisfies PPL-SPEC-001555
*/
int
ppl_@CLASS@_constrains
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var));

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Cylindrifies the set along the selected coordinate while preserving the
  ambient dimension. Returns zero on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_unconstrain_space_dimension
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type var));

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Cylindrifies the set along the coordinates in the array while preserving the
  ambient dimension. Array indices must be in space; duplicates are harmless.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_unconstrain_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type ds[],
           size_t n));

')

m4_define(`ppl_@CLASS@_@BINOP@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Updates \p x by applying @BINOP@ with \p y. Operands must satisfy the
  dimension and topology requirements of that native operation. Returns zero
  on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_@BINOP@
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Assigns positive-time elapse to the receiver using the rate set. Dimensions
  and topologies must be compatible. Returns zero on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_positive_time_elapse_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Attempts @UB_EXACT@ with the second operand. A positive result means an
  exact upper bound was obtained; zero means exactness was not established. A
  negative result reports an error.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_@UB_EXACT@
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies meet-preserving simplification to the receiver using the context. A
  zero result certifies an empty intersection; a positive result follows the
  native domain contract.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_simplify_using_context_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Adds the supplied @CLASS_REPRESENT@ to the object. Its form must be admitted
  by the native domain; unsupported input is an error. Returns zero on
  success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_add_@CLASS_REPRESENT@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!CLASS_REPRESENT@_t c));

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Refines the object with the supplied @REFINE_REPRESENT@ using the native
  domain approximation. Unrepresentable information may be ignored. Returns
  zero on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_refine_with_@REFINE_REPRESENT@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!REFINE_REPRESENT@_t c));

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Adds the supplied @CLASS_REPRESENT@ system. Its elements must be admitted by
  the native domain. Returns zero on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_add_@CLASS_REPRESENT@s
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!CLASS_REPRESENT@_System_t cs));

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Refines the object with the supplied @REFINE_REPRESENT@ system using the
  native domain approximation. Unrepresentable information may be ignored.
  Returns zero on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_const_@!REFINE_REPRESENT@_System_t cs));

')

m4_define(`ppl_@CLASS@_add_recycled_@CLASS_REPRESENT@s_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Adds the @CLASS_REPRESENT@ system while permitting reuse of its storage. The
  system handle remains caller-owned and must still be released normally.
  Returns zero on success.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_add_recycled_@CLASS_REPRESENT@s
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_@!CLASS_REPRESENT@_System_t cs));

')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @AFFIMAGE@ to the selected coordinate with the affine expression
  divided by the supplied nonzero denominator. Returns zero on success.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies bounded @AFFIMAGE@ using the lower and upper affine expressions and
  their common nonzero denominator. Returns zero on success.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies generalized @AFFIMAGE@ to the selected coordinate using the relation
  symbol and rational affine expression. The denominator must be nonzero.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies generalized @AFFIMAGE@ using the left and right expressions and
  relation symbol. Returns zero on success.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies generalized @AFFIMAGE@ using the relation symbol|COMMA| affine
  denominator and congruence modulus. Input admissibility follows the native
  Grid operation.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies generalized @AFFIMAGE@ to the two expressions using the relation
  symbol and congruence modulus. Input admissibility follows the native Grid
  operation.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @WIDEN@ widening to the receiver with the second operand and an
  optional delayed-widening token counter. The native widening preconditions
  must hold. Returns zero on success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned* tp));

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @WIDEN@ widening to the receiver with the second operand. The native
  widening preconditions must hold. Returns zero on success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@WIDEN@_widening_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies the default domain widening with an optional delayed-widening token
  counter. The native widening preconditions must hold. Returns zero on
  success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_widening_assign_with_tokens
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned* tp));

')

m4_define(`ppl_@CLASS@_widening_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies the default domain widening to the receiver with the second operand.
  The native widening preconditions must hold. Returns zero on success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_widening_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @LIMITEDBOUNDED@ @WIDENEXPN@ extrapolation using the constraint
  system and an optional delayed-extrapolation token counter. The native
  extrapolation preconditions must hold.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @LIMITEDBOUNDED@ @WIDENEXPN@ extrapolation using the constraint
  system. The native extrapolation preconditions must hold. Returns zero on
  success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           ppl_const_@!CONSTRAINER@_System_t cs));

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @EXTRAPOLATION@ extrapolation with an optional delayed-extrapolation
  token counter. The native extrapolation preconditions must hold. Returns
  zero on success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned* tp));

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @EXTRAPOLATION@ extrapolation to the receiver with the second
  operand. The native extrapolation preconditions must hold. Returns zero on
  success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies BHZ03 powerset widening using the selected disjunct widening. The
  native powerset widening preconditions must hold. Returns zero on success.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Applies BGP99 powerset extrapolation using the selected disjunct widening.
  Returns zero on success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y,
           unsigned disjuncts));

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Applies @EXTRAPOLATION@ narrowing to the receiver with the second operand.
  The native narrowing preconditions must hold. Returns zero on success.

  @satisfies PPL-SPEC-001560
*/
int
ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign
PPL_PROTO((ppl_@CLASS@_t x,
           ppl_const_@CLASS@_t y));

')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Adds the requested dimensions using @EMBEDPROJECT@ semantics. Returns zero
  on success.

  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type d));

')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Projects away the coordinates listed in the array and renumbers the
  survivors consecutively. Returns zero on success.

  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_remove_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type ds[],
           size_t n));

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Projects the object onto the first requested number of dimensions. Returns
  zero on success.

  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_remove_higher_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type d));

')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Maps space dimensions with the supplied partial coordinate map. The map must
  satisfy the native mapping preconditions. Returns zero on success.

  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_map_space_dimensions
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type maps[],
           size_t n));

')

m4_define(`ppl_@CLASS@_expand_space_dimension_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Adds copies of the selected coordinate according to the native expansion
  operation. Returns zero on success.

  @satisfies PPL-SPEC-001559
*/
int
ppl_@CLASS@_expand_space_dimension
PPL_PROTO((ppl_@CLASS@_t ph,
           ppl_dimension_type d,
           ppl_dimension_type m));

')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Folds the listed coordinates into the target coordinate and removes the
  listed dimensions. The target must not occur in the fold set. Returns zero
  on success.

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
/*! \relates ppl_@CLASS@_tag \brief
  May refine the receiver by discarding non-integer points according to the
  selected complexity policy. Preserves every integer point. An unknown
  selector reports PPL_ERROR_INVALID_ARGUMENT and leaves the receiver
  unchanged. See \ref C_Domain_Complexity.

  @satisfies PPL-SPEC-001557
*/
int
ppl_@CLASS@_drop_some_non_integer_points
PPL_PROTO((ppl_@CLASS@_t ph,
           int complexity));

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`dnl
/*! \relates ppl_@CLASS@_tag \brief
  Refines with respect to integrality of the listed coordinates only.
  Preserves every point integral in those coordinates. An unknown complexity
  selector reports PPL_ERROR_INVALID_ARGUMENT and leaves the receiver
  unchanged. See \ref C_Domain_Complexity.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Wraps the selected integer coordinates using the supplied width|COMMA|
  representation|COMMA| overflow policy and optional guards. Precision
  controls follow the native wrapping operation.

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
`/*! \relates ppl_@CLASS@_tag \brief
  Writes the @MEMBYTES@ measurement to the supplied size output. Returns zero
  on success.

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

/*! \relates ppl_@CLASS@_iterator_tag \brief
  Creates a new caller-owned iterator object. Initialize its position with a
  begin or end operation before using it.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_iterator
PPL_PROTO((ppl_@CLASS@_iterator_t* pit));

/*! \relates ppl_@CLASS@_const_iterator_tag \brief
  Creates a new caller-owned iterator object. Initialize its position with a
  begin or end operation before using it.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_const_iterator
PPL_PROTO((ppl_@CLASS@_const_iterator_t* pit));

')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag \brief
  Creates a caller-owned iterator copying the supplied position. The iterator
  continues to borrow from the same powerset.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_iterator_from_iterator
PPL_PROTO((ppl_@CLASS@_iterator_t* px,
           ppl_const_@CLASS@_iterator_t y));

/*! \relates ppl_@CLASS@_const_iterator_tag \brief
  Creates a caller-owned iterator copying the supplied position. The iterator
  continues to borrow from the same powerset.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_new_@CLASS@_const_iterator_from_const_iterator
PPL_PROTO((ppl_@CLASS@_const_iterator_t* px,
           ppl_const_@CLASS@_const_iterator_t y));

')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag \brief
  Returns a positive value for equal iterator positions and zero otherwise.
  Both positions must refer to the same live powerset.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_iterator_equal_test
PPL_PROTO((ppl_const_@CLASS@_iterator_t x,
           ppl_const_@CLASS@_iterator_t y));

/*! \relates ppl_@CLASS@_const_iterator_tag \brief
  Returns a positive value for equal iterator positions and zero otherwise.
  Both positions must refer to the same live powerset.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_const_iterator_equal_test
PPL_PROTO((ppl_const_@CLASS@_const_iterator_t x,
           ppl_const_@CLASS@_const_iterator_t y));

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag \brief
  Initializes the existing iterator to the @BEGINEND@ position of the
  powerset. Returns zero on success.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_iterator_@BEGINEND@
PPL_PROTO((ppl_@CLASS@_t ps,
           ppl_@CLASS@_iterator_t psit));

/*! \relates ppl_@CLASS@_const_iterator_tag \brief
  Initializes the existing iterator to the @BEGINEND@ position of the
  powerset. Returns zero on success.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_const_iterator_@BEGINEND@
PPL_PROTO((ppl_const_@CLASS@_t ps,
           ppl_@CLASS@_const_iterator_t psit));

')

m4_define(`ppl_delete_@CLASS@_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag \brief
  Destroys the caller-owned iterator object. This does not delete the powerset
  or its disjuncts. Returns zero on success.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_delete_@CLASS@_iterator
PPL_PROTO((ppl_const_@CLASS@_iterator_t psit));

/*! \relates ppl_@CLASS@_const_iterator_tag \brief
  Destroys the caller-owned iterator object. This does not delete the powerset
  or its disjuncts. Returns zero on success.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_delete_@CLASS@_const_iterator
PPL_PROTO((ppl_const_@CLASS@_const_iterator_t psit));

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`/*! \relates ppl_@CLASS@_iterator_tag \brief
  Applies @INCDEC@ to a valid iterator position. Movement must remain within
  the boundaries of the live powerset. Returns zero on success.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_iterator_@INCDEC@
PPL_PROTO((ppl_@CLASS@_iterator_t psit));

/*! \relates ppl_@CLASS@_const_iterator_tag \brief
  Applies @INCDEC@ to a valid iterator position. Movement must remain within
  the boundaries of the live powerset. Returns zero on success.

  See \ref C_Powerset_Iterators for ownership and valid iterator operations.
  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_const_iterator_@INCDEC@
PPL_PROTO((ppl_@CLASS@_const_iterator_t psit));

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Removes one disjunct at the supplied iterator and assigns the successor
  position to the existing output iterator. The input position must belong to
  the receiver. See \ref C_Powerset_Iterators.

  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_drop_disjunct
PPL_PROTO((ppl_@CLASS@_t ps,
 ppl_const_@CLASS@_iterator_t cit,
 ppl_@CLASS@_iterator_t it));

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Removes the half-open disjunct range specified by the two iterators. Both
  positions must belong to the receiver. See \ref C_Powerset_Iterators for
  invalidation rules.

  @satisfies PPL-SPEC-001561
*/
int
ppl_@CLASS@_drop_disjuncts
PPL_PROTO((ppl_@CLASS@_t ps,
 ppl_const_@CLASS@_iterator_t first,
 ppl_const_@CLASS@_iterator_t last));

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
`/*! \relates ppl_@CLASS@_tag \brief
  Adds a copy of the supplied base-domain value as a disjunct. The input
  retains its ownership. See \ref C_Powerset_Iterators for invalidation rules.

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
