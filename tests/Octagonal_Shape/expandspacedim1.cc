/* Test Octagonal_Shape::expand_space_dimension().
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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"

namespace {

/*!
  @verifies PPL-SPEC-001203
*/
bool
expanding_a_free_coordinate_keeps_universe() {
  Variable A(0);

  TOctagonal_Shape oct1(3);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(A, 1);

  TOctagonal_Shape known_result(4);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "*** after oct1.expand_space_dimension(A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expanding_an_empty_octagon_preserves_emptiness() {
  //  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(3, EMPTY);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(B, 1);

  TOctagonal_Shape known_result(4, EMPTY);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "*** oct1.expand_space_dimension(B, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expanding_by_zero_preserves_existing_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A >= 0);
  oct1.add_constraint(A - B <= 2);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(A, 0);

  TOctagonal_Shape known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A - B <= 2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "*** oct1.expand_space_dimension(A, 0) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expanding_the_first_coordinate_of_an_empty_octagon_stays_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(2, EMPTY);
  oct1.add_constraint(B >= 0);
  oct1.add_constraint(A - B <= 2);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(A, 1);

  TOctagonal_Shape known_result(3, EMPTY);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "*** oct1.expand_space_dimension(A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expansion_duplicates_unary_and_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A >= 0);
  oct1.add_constraint(A - B <= 2);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(A, 1);

  TOctagonal_Shape known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A - B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - B <= 2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "*** oct1.expand_space_dimension(A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expansion_can_create_two_independent_coordinate_copies() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A >= 0);
  oct1.add_constraint(A - B <= 2);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(A, 2);

  TOctagonal_Shape known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A - B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - B <= 2);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D - B <= 2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "*** oct1.expand_space_dimension(A, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
successive_expansions_preserve_copied_fixed_and_bounded_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(A <= 1);
  oct1.add_constraint(C == 1);
  oct1.add_constraint(A - B >= 1);
  oct1.add_constraint(B <= 1);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(A, 1);
  oct1.expand_space_dimension(C, 1);

  TOctagonal_Shape known_result(5);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(A - B >= 1);
  known_result.add_constraint(C == 1);
  known_result.add_constraint(E == 1);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(D <= 1);
  known_result.add_constraint(D - B >= 1);

  bool ok = (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.expand_space_dimension(A, 1);"
                    " oct1.expand_space_dimension(C, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expanding_the_second_coordinate_of_an_empty_octagon_stays_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(2, EMPTY);
  oct1.add_constraint(A <= 2);
  oct1.add_constraint(A - B >= 1);
  oct1.add_constraint(B <= 1);

  print_constraints(oct1, "*** oct1 ***");

  oct1.expand_space_dimension(B, 1);

  TOctagonal_Shape known_result(3, EMPTY);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "*** oct1.expand_space_dimension(A, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expansion_rejects_an_out_of_space_coordinate() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(1);
  oct.add_constraint(x >= 1);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::expand_space_dimension(v, m):
    // it is illegal to apply this method to a variable
    // that is not in the space of the octagon.
    oct.expand_space_dimension(y, 2);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expansion_rejects_dimensions_above_the_maximum() {
  Variable x(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(x >= 1);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::expand_space_dimension(v, m):
    // it is illegal to apply this method when the maximum allowed space
    // dimension would be exceeded.
    oct.expand_space_dimension(x, TOctagonal_Shape::max_space_dimension());
  }
  catch (const std::length_error& e) {
    nout << "std::length_error: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
check_exact_signed_expansion_and_fold(const Octagonal_Shape<mpq_class>& source,
                                      Variable variable, dimension_type added,
                                      const C_Polyhedron& expanded_literal,
                                      const C_Polyhedron& original_literal,
                                      dimension_type expanded_affine_dimension) {
  using Shape = Octagonal_Shape<mpq_class>;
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

/*!
  @verifies PPL-SPEC-001203
*/
bool
expanded_signed_band_copies_have_independent_offsets() {
  const Variable A(0), B(1), C(2), D(3);
  Octagonal_Shape<mpq_class> source(2);
  source.add_constraint(A + B >= 1);
  source.add_constraint(A + B <= 3);
  C_Polyhedron original(2, EMPTY), expanded(4, EMPTY);
  original.add_generator(point(A));
  original.add_generator(point(3*A));
  original.add_generator(line(-A + B));
  for (int a : {1, 3})
    for (int c : {1, 3})
      for (int d : {1, 3})
        expanded.add_generator(point(a*A + c*C + d*D));
  expanded.add_generator(line(-A + B - C - D));
  // Each of A+B, C+B and D+B chooses its offset in [1,3].
  // These copies need not coincide, despite sharing a signed counterpart.
  return check_exact_signed_expansion_and_fold(source, A, 2,
                                               expanded, original, 4);
}

/*!
  @verifies PPL-SPEC-001203
*/
bool
expanded_signed_equality_forces_a_copy_to_coincide() {
  const Variable A(0), B(1), C(2), D(3);
  Octagonal_Shape<mpq_class> source(3);
  source.add_constraint(A + B == 2);
  source.add_constraint(A - C >= 1);
  source.add_constraint(A - C <= 3);
  C_Polyhedron original(3, EMPTY), expanded(4, EMPTY);
  original.add_generator(point(A + B));
  original.add_generator(point(3*A - B));
  original.add_generator(line(A - B + C));
  expanded.add_generator(point(A + B + D));
  expanded.add_generator(point(3*A - B + 3*D));
  expanded.add_generator(line(A - B + C + D));
  // A+B=2 is copied to D+B=2, hence D=A. The free signed
  // translation and the interval A-C in [1,3] give affine dimension two.
  return check_exact_signed_expansion_and_fold(source, A, 1,
                                               expanded, original, 2);
}

} // namespace

BEGIN_MAIN
  DO_TEST(expanding_a_free_coordinate_keeps_universe);
  DO_TEST(expanding_an_empty_octagon_preserves_emptiness);
  DO_TEST(expanding_by_zero_preserves_existing_constraints);
  DO_TEST(expanding_the_first_coordinate_of_an_empty_octagon_stays_empty);
  DO_TEST(expansion_duplicates_unary_and_difference_bounds);
  DO_TEST(expansion_can_create_two_independent_coordinate_copies);
  DO_TEST(successive_expansions_preserve_copied_fixed_and_bounded_coordinates);
  DO_TEST(expanding_the_second_coordinate_of_an_empty_octagon_stays_empty);
  DO_TEST(expansion_rejects_an_out_of_space_coordinate);
  DO_TEST(expansion_rejects_dimensions_above_the_maximum);
  DO_TEST(expanded_signed_band_copies_have_independent_offsets);
  DO_TEST(expanded_signed_equality_forces_a_copy_to_coincide);
END_MAIN
