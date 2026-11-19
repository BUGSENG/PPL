/* Test full-lineality queries after redundant public generator additions.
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
#include <initializer_list>

namespace {

/* @verifies PPL-SPEC-001340 */
enum class Added_Kind {
  POINT,
  RAY,
  LINE,
  CLOSURE_POINT
};

// At dimensions 1, 2 and 4 the direction is respectively
// (2), (2,-3), and (2,-3,4,-5), so every ray and line is nonzero.
/* @verifies PPL-SPEC-001340 */
Generator
literal_generator(dimension_type dimension, Representation representation,
                  Added_Kind kind) {
  Linear_Expression expression;
  expression.set_space_dimension(dimension);
  for (dimension_type i = 0; i != dimension; ++i) {
    const int magnitude = static_cast<int>(i) + 2;
    expression += ((i % 2 == 0) ? magnitude : -magnitude) * Variable(i);
  }
  switch (kind) {
  case Added_Kind::POINT:
    return point(expression, 3, representation);
  case Added_Kind::RAY:
    return ray(-expression, representation);
  case Added_Kind::LINE:
    return line(expression, representation);
  case Added_Kind::CLOSURE_POINT:
    return closure_point(expression, 5, representation);
  }
  PPL_UNREACHABLE;
}

/* @verifies PPL-SPEC-001340 */
template <typename PH>
bool
all_coordinates_are_free(const PH& actual, dimension_type dimension) {
  if (actual.space_dimension() != dimension) {
    return false;
  }
  for (dimension_type i = 0; i != dimension; ++i) {
    if (actual.constrains(Variable(i))) {
      nout << "Unexpected constrained coordinate " << i << " in dimension "
           << dimension << '\n';
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001340 */
template <typename PH>
bool
one_contained_addition(dimension_type dimension,
                       Representation representation, Added_Kind kind) {
  PH actual(dimension, UNIVERSE);
  // Finish the public minimization before the redundant addition. Do not
  // retain a borrowed generator-system reference across that mutation.
  actual.minimized_generators();
  const Generator added = literal_generator(dimension, representation, kind);
  const Generator saved_added(added);
  actual.add_generator(added);

  // Copies are made before any query that could process the pending state.
  // Their public values must remain independent of the original owner.
  PH copied(actual);
  PH assigned(dimension + 1, EMPTY);
  assigned = actual;
  if (!all_coordinates_are_free(actual, dimension) ||
      !all_coordinates_are_free(copied, dimension) ||
      !all_coordinates_are_free(assigned, dimension)) {
    return false;
  }

  const PH universe(dimension, UNIVERSE);
  if (actual != universe || copied != universe || assigned != universe ||
      added != saved_added) {
    return false;
  }

  // Refine the two owned copies in different coordinates. In dimension 1
  // these are disjoint half-lines; in larger dimensions they are independent
  // half-spaces, with every unmentioned coordinate still free.
  const Variable first(0), last(dimension - 1);
  copied.add_constraint(3 * first >= 1);
  assigned.add_constraint(2 * last <= -1);
  // Independent generator descriptions of the two exact half-spaces.
  // The bases carry the full ambient dimension even when it is 1.
  Linear_Expression lower_base(first), upper_base(-last);
  lower_base.set_space_dimension(dimension);
  upper_base.set_space_dimension(dimension);
  Generator_System lower_generators, upper_generators;
  lower_generators.insert(point(lower_base, 3));
  lower_generators.insert(ray(first));
  upper_generators.insert(point(upper_base, 2));
  upper_generators.insert(ray(-last));
  for (dimension_type i = 0; i != dimension; ++i) {
    if (i != 0) {
      lower_generators.insert(line(Variable(i)));
    }
    if (i != dimension - 1) {
      upper_generators.insert(line(Variable(i)));
    }
  }
  const PH expected_copy(lower_generators);
  const PH expected_assigned(upper_generators);
  for (dimension_type i = 0; i != dimension; ++i) {
    if (copied.constrains(Variable(i)) != (i == 0) ||
        assigned.constrains(Variable(i)) != (i == dimension - 1)) {
      return false;
    }
  }
  return actual == universe && all_coordinates_are_free(actual, dimension) &&
         copied == expected_copy && assigned == expected_assigned &&
         actual.OK() && copied.OK() && assigned.OK() && added == saved_added;
}

/* @verifies PPL-SPEC-001340 */
template <typename PH>
bool
contained_additions(Added_Kind kind) {
  for (const dimension_type dimension : {1u, 2u, 4u}) {
    for (const Representation representation : {DENSE, SPARSE}) {
      if (!one_contained_addition<PH>(dimension, representation, kind)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check closed universe keeps free coordinates after rational points.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
*/
bool
closed_universe_keeps_free_coordinates_after_rational_points() {
  return contained_additions<C_Polyhedron>(Added_Kind::POINT);
}

/*!
  \brief Check closed universe keeps free coordinates after rays.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
*/
bool
closed_universe_keeps_free_coordinates_after_rays() {
  return contained_additions<C_Polyhedron>(Added_Kind::RAY);
}

/*!
  \brief Check closed universe keeps free coordinates after lines.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
*/
bool
closed_universe_keeps_free_coordinates_after_lines() {
  return contained_additions<C_Polyhedron>(Added_Kind::LINE);
}

/*!
  \brief Check nnc universe keeps free coordinates after points and closure
  points.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
*/
bool
nnc_universe_keeps_free_coordinates_after_points_and_closure_points() {
  return contained_additions<NNC_Polyhedron>(Added_Kind::POINT) &&
         contained_additions<NNC_Polyhedron>(Added_Kind::CLOSURE_POINT);
}

/*!
  \brief Check nnc universe keeps free coordinates after rays.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
*/
bool
nnc_universe_keeps_free_coordinates_after_rays() {
  return contained_additions<NNC_Polyhedron>(Added_Kind::RAY);
}

/*!
  \brief Check nnc universe keeps free coordinates after lines.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
*/
bool
nnc_universe_keeps_free_coordinates_after_lines() {
  return contained_additions<NNC_Polyhedron>(Added_Kind::LINE);
}

} // namespace

BEGIN_MAIN
DO_TEST(closed_universe_keeps_free_coordinates_after_rational_points);
DO_TEST(closed_universe_keeps_free_coordinates_after_rays);
DO_TEST(closed_universe_keeps_free_coordinates_after_lines);
DO_TEST(nnc_universe_keeps_free_coordinates_after_points_and_closure_points);
DO_TEST(nnc_universe_keeps_free_coordinates_after_rays);
DO_TEST(nnc_universe_keeps_free_coordinates_after_lines);
END_MAIN
