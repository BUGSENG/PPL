/* Test BD_Shape::BD_Shape(const Octagonal_Shape&).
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

/*! @verifies PPL-SPEC-001076 */
bool
octagonal_sum_bounds_imply_unary_difference_hull() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TOctagonal_Shape os(cs);
  os.add_constraint(A + B <= 5);
  os.add_constraint(A + B >= -10);

  TBD_Shape bds(os);

  BD_Shape<mpq_class> known_result(cs);
  known_result.add_constraint(2*A <= 23);
  known_result.add_constraint(B >= -14);
  known_result.add_constraint(B <= 5);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001076 */
bool
inconsistent_octagonal_sum_bounds_give_empty_shape() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 5);
  cs.insert(A + B >= 10);
  TOctagonal_Shape os(cs);

  TBD_Shape bds(os);

  BD_Shape<mpq_class> known_result(os.space_dimension(), EMPTY);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}


// Both zero-dimensional abstract values are represented exactly by conversion;
// a subsequent embedding must preserve whether the unique point exists.
/*! @verifies PPL-SPEC-001076 */
bool
zero_dimensional_octagonal_conversion_preserves_the_unique_point_or_empty_set() {
  for (Degenerate_Element kind : {UNIVERSE, EMPTY}) {
    const TOctagonal_Shape source(0, kind);
    const TOctagonal_Shape saved(source);
    TBD_Shape converted(source);
    if (converted.space_dimension() != 0
        || converted.is_empty() != (kind == EMPTY)
        || source != saved || !converted.OK() || !source.OK())
      return false;
    converted.add_space_dimensions_and_embed(3);
    const TBD_Shape expected(3, kind);
    if (converted != expected || !converted.OK())
      return false;
  }
  return true;
}



/*!
  @verifies PPL-SPEC-001076
*/
template <typename Raw>
bool
signed_octagonal_triangle_conversion(unsigned history) {
  const Variable A(0), B(1), C(2);
  for (int sign : {-1, 1}) {
    Constraint_System input;
    input.insert(sign*A >= 0);
    input.insert(sign*B >= 0);
    input.insert(sign*A+sign*B <= 2);
    input.insert(C == -1);
    Octagonal_Shape<Raw> source(input);
    if (history == 1)
      (void) source.minimized_constraints();
    if (history == 2) {
      source.add_constraint(sign*A <= 1);
      input.insert(sign*A <= 1);
    }
    const Octagonal_Shape<Raw> saved(source);
    const TBD_Shape converted(source);
    // The signed triangle's difference hull is its unary box: the two
    // opposite corners attain both difference extremes. A<=1 clips just
    // the corresponding unary endpoint. The fixed C contributes no new
    // correlations beyond those unary bounds.
    Constraint_System literal;
    literal.insert(sign*A >= 0);
    literal.insert(sign*A <= (history == 2 ? 1 : 2));
    literal.insert(sign*B >= 0);
    literal.insert(sign*B <= 2);
    literal.insert(C == -1);
    if (C_Polyhedron(converted.constraints()) != C_Polyhedron(literal)
        || source != saved || !source.OK() || !converted.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001076
*/
bool signed_triangle_supported_types(unsigned history) {
  bool ok = signed_octagonal_triangle_conversion<mpq_class>(history)
    && signed_octagonal_triangle_conversion<mpz_class>(history);
#if PPL_SUPPORTED_FLOAT
  ok = signed_octagonal_triangle_conversion<float>(history) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = signed_octagonal_triangle_conversion<double>(history) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = signed_octagonal_triangle_conversion<long double>(history) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-001076 */
bool
signed_octagonal_triangles_convert_to_their_literal_difference_hulls() {
  return signed_triangle_supported_types(0);
}

/*! @verifies PPL-SPEC-001076 */
bool
minimizing_the_octagonal_source_preserves_its_difference_conversion() {
  return signed_triangle_supported_types(1);
}

/*! @verifies PPL-SPEC-001076 */
bool
clipping_an_octagonal_source_refreshes_its_difference_conversion() {
  return signed_triangle_supported_types(2);
}

} // namespace

BEGIN_MAIN
  DO_TEST(octagonal_sum_bounds_imply_unary_difference_hull);
  DO_TEST(inconsistent_octagonal_sum_bounds_give_empty_shape);
  DO_TEST(zero_dimensional_octagonal_conversion_preserves_the_unique_point_or_empty_set);
  DO_TEST(signed_octagonal_triangles_convert_to_their_literal_difference_hulls);
  DO_TEST(minimizing_the_octagonal_source_preserves_its_difference_conversion);
  DO_TEST(clipping_an_octagonal_source_refreshes_its_difference_conversion);
END_MAIN
