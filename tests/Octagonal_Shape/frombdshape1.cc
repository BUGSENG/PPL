/* Test Octagonal_Shape construction from BD_Shape.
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
#include <initializer_list>

namespace {

/*! @verifies PPL-SPEC-001166 */
bool
difference_shape_conversion_preserves_unary_and_difference_bounds() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A - B <= 5);
  cs.insert(A - B >= -10);
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  TBD_Shape bd(cs);

  TOctagonal_Shape os(bd);

  Octagonal_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(os, known_result));

  print_constraints(os, "*** os ***");

  return ok;
}


// The empty-set image is empty independently of dimension and complexity hint.
/*! @verifies PPL-SPEC-001166 */
bool
empty_bd_conversions_preserve_dimension() {
  for (const dimension_type dimension : {dimension_type(0), dimension_type(1),
                                          dimension_type(3)}) {
    const TBD_Shape empty(dimension, EMPTY);
    const TBD_Shape universe(dimension, UNIVERSE);
    for (const Complexity_Class complexity
           : {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
      const TOctagonal_Shape converted_empty(empty, complexity);
      const TOctagonal_Shape converted_universe(universe, complexity);
      if (!converted_empty.OK() || !converted_universe.OK()
          || converted_empty.space_dimension() != dimension
          || converted_universe.space_dimension() != dimension
          || !converted_empty.is_empty() || !converted_universe.is_universe()
          || !empty.is_empty() || !universe.is_universe())
        return false;
    }
  }
  return true;
}

// Adding these two inequalities gives 0 <= -1, so there is no source point.
// Do not query source emptiness before the conversion checks it itself.
/*! @verifies PPL-SPEC-001166 */
bool
contradictory_bd_source_converts_to_empty_octagon() {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(A - B <= 0);
  constraints.insert(B - A <= -1);
  const TBD_Shape source(constraints);
  const TOctagonal_Shape converted(source);
  return C_Polyhedron(constraints).is_empty()
    && converted.OK() && converted.space_dimension() == 2
    && converted.is_empty() && source.OK() && source.is_empty();
}

} // namespace

BEGIN_MAIN
  DO_TEST(difference_shape_conversion_preserves_unary_and_difference_bounds);
  DO_TEST(empty_bd_conversions_preserve_dimension);
  DO_TEST(contradictory_bd_source_converts_to_empty_octagon);
END_MAIN
