/* Test BD_Shape::expand_space_dimension().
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

/*! @verifies PPL-SPEC-001107 */
bool
expand_universe_with_unconstrained_axis() {
  Variable A(0);

  TBD_Shape bds(3);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(A, 1);

  TBD_Shape known_result(4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** After bds.expand_space_dimension(A, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107 */
bool
expand_empty_shape_preserves_emptiness() {
  //  Variable A(0);
  Variable B(1);

  TBD_Shape bds(3, EMPTY);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(B, 1);

  TBD_Shape known_result(4, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.expand_space_dimension(B, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107 */
bool
zero_expansion_preserves_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A - B <= 2);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(A, 0);

  TBD_Shape known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A - B <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.expand_space_dimension(A, 0) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107 */
bool
expand_empty_shape_with_recorded_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2, EMPTY);
  bds.add_constraint(B >= 0);
  bds.add_constraint(A - B <= 2);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(A, 1);

  TBD_Shape known_result(3, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.expand_space_dimension(A, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107 */
bool
duplicate_nonnegative_axis_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A - B <= 2);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(A, 1);

  TBD_Shape known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A - B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - B <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.expand_space_dimension(A, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107 */
bool
duplicate_axis_into_two_new_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A - B <= 2);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(A, 2);

  TBD_Shape known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A - B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - B <= 2);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D - B <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.expand_space_dimension(A, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107 */
bool
expand_bounded_and_fixed_axes_successively() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(3);
  bds.add_constraint(A <= 1);
  bds.add_constraint(C == 1);
  bds.add_constraint(A - B >= 1);
  bds.add_constraint(B <= 1);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(A, 1);
  bds.expand_space_dimension(C, 1);

  TBD_Shape known_result(5);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(A - B >= 1);
  known_result.add_constraint(C == 1);
  known_result.add_constraint(E == 1);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(D <= 1);
  known_result.add_constraint(D - B >= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.expand_space_dimension(A, 1);"
                    " bds.expand_space_dimension(C, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107 */
bool
expand_empty_bounded_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2, EMPTY);
  bds.add_constraint(A <= 2);
  bds.add_constraint(A - B >= 1);
  bds.add_constraint(B <= 1);

  print_constraints(bds, "*** bds ***");

  bds.expand_space_dimension(B, 1);

  TBD_Shape known_result(3, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.expand_space_dimension(A, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001107
    @verifies PPL-SPEC-001108 */
bool
check_exact_bd_expansion_and_fold(const BD_Shape<mpq_class>& source,
                                  Variable variable, dimension_type added,
                                  const C_Polyhedron& expanded_literal,
                                  const C_Polyhedron& original_literal,
                                  dimension_type expanded_affine_dimension) {
  using Shape = BD_Shape<mpq_class>;
  const Shape saved_source(source);
  for (unsigned history = 0; history != 3; ++history) {
    Shape actual(source);
    if (history == 1)
      (void) actual.minimized_constraints();
    else if (history == 2) {
      Shape cached(source);
      (void) cached.constraints();
      actual = cached;
    }
    actual.expand_space_dimension(variable, added);
    const Constraint_System minimized = actual.minimized_constraints();
    C_Polyhedron exported(actual.space_dimension());
    exported.add_constraints(minimized);
    if (exported != expanded_literal
        || actual.affine_dimension() != expanded_affine_dimension || !actual.OK())
      return false;
    Shape folded(actual);
    Variables_Set copies;
    for (dimension_type i = source.space_dimension();
         i != actual.space_dimension(); ++i)
      copies.insert(Variable(i));
    folded.fold_space_dimensions(copies, variable);
    if (folded.space_dimension() != source.space_dimension()
        || C_Polyhedron(folded.constraints()) != original_literal || !folded.OK()
        || C_Polyhedron(actual.constraints()) != expanded_literal)
      return false;
  }
  return source == saved_source && source.OK()
    && C_Polyhedron(source.constraints()) == original_literal;
}

/*! @verifies PPL-SPEC-001107
    @verifies PPL-SPEC-001108 */
bool
expanded_difference_band_copies_have_independent_offsets() {
  const Variable A(0), B(1), C(2), D(3);
  BD_Shape<mpq_class> source(2);
  source.add_constraint(A - B >= 1);
  source.add_constraint(A - B <= 3);
  C_Polyhedron original(2, EMPTY), expanded(4, EMPTY);
  original.add_generator(point(A));
  original.add_generator(point(3*A));
  original.add_generator(line(A + B));
  for (int a : {1, 3})
    for (int c : {1, 3})
      for (int d : {1, 3})
        expanded.add_generator(point(a*A + c*C + d*D));
  expanded.add_generator(line(A + B + C + D));
  // Each copy independently chooses its offset from B in [1,3].
  // Folding the symmetric copies back into A restores the original band.
  return check_exact_bd_expansion_and_fold(source, A, 2, expanded, original, 4);
}

/*! @verifies PPL-SPEC-001107
    @verifies PPL-SPEC-001108 */
bool
expanded_difference_equality_forces_copies_to_coincide() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  BD_Shape<mpq_class> source(3);
  source.add_constraint(A - B == 2);
  source.add_constraint(B - C >= 0);
  source.add_constraint(B - C <= 1);
  C_Polyhedron original(3, EMPTY), expanded(5, EMPTY);
  original.add_generator(point(2*A));
  original.add_generator(point(3*A + B));
  original.add_generator(line(A + B + C));
  expanded.add_generator(point(2*A));
  expanded.add_generator(point(3*A + B + D + E));
  expanded.add_generator(line(A + B + C + D + E));
  // A-B=2 is copied to A-D=2 and A-E=2, forcing B=D=E.
  // Their common offset from C still ranges independently over [0,1].
  return check_exact_bd_expansion_and_fold(source, B, 2, expanded, original, 2);
}

} // namespace

BEGIN_MAIN
  DO_TEST(expand_universe_with_unconstrained_axis);
  DO_TEST(expand_empty_shape_preserves_emptiness);
  DO_TEST(zero_expansion_preserves_constraints);
  DO_TEST(expand_empty_shape_with_recorded_constraints);
  DO_TEST(duplicate_nonnegative_axis_constraints);
  DO_TEST(duplicate_axis_into_two_new_coordinates);
  DO_TEST(expand_bounded_and_fixed_axes_successively);
  DO_TEST(expand_empty_bounded_axis);
  DO_TEST(expanded_difference_band_copies_have_independent_offsets);
  DO_TEST(expanded_difference_equality_forces_copies_to_coincide);
END_MAIN
