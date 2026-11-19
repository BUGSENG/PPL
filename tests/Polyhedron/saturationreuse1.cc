/* Exact H/V answers for conversion with reused saturation rows.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <utility>
#include <iterator>
#include <vector>

namespace {

/* @verifies PPL-SPEC-001327 */
struct Answer {
  Constraint_System constraints;
  Generator_System generators;

  /* @verifies PPL-SPEC-001327 */
  Answer(dimension_type dimensions, Representation representation)
    : constraints(representation), generators(representation) {
    constraints.set_space_dimension(dimensions);
    generators.set_space_dimension(dimensions);
  }
};

// Compare literal rows without converting either system to a polyhedron.
// All facets/vertices in these closed answers are necessary and unique.
/* @verifies PPL-SPEC-001327 */
template <typename System>
bool
same_rows(const System& actual, const System& expected) {
  if (!actual.OK() || actual.space_dimension() != expected.space_dimension()) {
    return false;
  }
  std::vector<bool> seen(std::distance(expected.begin(), expected.end()), false);
  for (const auto& row : actual) {
    std::size_t index = 0;
    for (const auto& wanted : expected) {
      if (!seen[index] && row.is_equivalent_to(wanted)) {
        seen[index] = true;
        break;
      }
      ++index;
    }
    if (index == seen.size()) {
      return false;
    }
  }
  for (bool present : seen) {
    if (!present) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001327 */
Answer
cube(dimension_type dimensions, Representation representation,
     bool open, int first_upper = 1) {
  Answer result(dimensions, representation);
  for (dimension_type i = 0; i != dimensions; ++i) {
    const Variable x(i);
    const int upper = i == 0 ? first_upper : 1;
    if (open) {
      result.constraints.insert(x > -1);
      result.constraints.insert(x < upper);
    } else {
      result.constraints.insert(x >= -1);
      result.constraints.insert(x <= upper);
    }
  }
  for (unsigned mask = 0; mask != (1U << dimensions); ++mask) {
    Linear_Expression vertex(0);
    for (dimension_type i = 0; i != dimensions; ++i) {
      const int upper = i == 0 ? first_upper : 1;
      vertex += ((mask & (1U << i)) ? upper : -1) * Variable(i);
    }
    if (open) {
      result.generators.insert(closure_point(vertex));
    } else {
      result.generators.insert(point(vertex));
    }
  }
  if (open) {
    // Closure vertices plus any strictly interior point generate this open
    // cube. A solver may choose a different interior point, so its point
    // generators are checked by the literal strict facets below.
    result.generators.insert(point());
  }
  return result;
}

/* @verifies PPL-SPEC-001327 */
Answer
cross_polytope(Representation representation) {
  const dimension_type dimensions = 4;
  Answer result(dimensions, representation);
  for (unsigned mask = 0; mask != (1U << dimensions); ++mask) {
    Linear_Expression normal(0);
    for (dimension_type i = 0; i != dimensions; ++i) {
      normal += ((mask & (1U << i)) ? 1 : -1) * Variable(i);
    }
    result.constraints.insert(normal <= 1);
  }
  for (dimension_type i = 0; i != dimensions; ++i) {
    result.generators.insert(point(Variable(i)));
    result.generators.insert(point(-Variable(i)));
  }
  return result;
}

/* @verifies PPL-SPEC-001327 */
bool
closed_conversion(const Answer& answer, bool clip_cube) {
  Constraint_System h(answer.constraints);
  h.insert(2 * Variable(0) <= 3); // Redundant, including a rational bound.
  h.insert(*answer.constraints.begin());
  C_Polyhedron from_h(std::move(h));
  if (!same_rows(from_h.minimized_generators(), answer.generators)) {
    return false;
  }
  Generator_System v(answer.generators);
  v.insert(point()); // Redundant interior point.
  v.insert(*answer.generators.begin());
  C_Polyhedron from_v(std::move(v));
  if (!same_rows(from_v.minimized_constraints(), answer.constraints)
      || !from_h.OK() || !from_v.OK()) {
    return false;
  }
  if (clip_cube) {
    // A second conversion reclassifies/recycles existing destination rows.
    // Its answer is another literal box, not a round trip of the result.
    from_h.add_constraint(Variable(0) <= 0);
    const Answer clipped = cube(4, DENSE, false, 0);
    if (!same_rows(from_h.minimized_generators(), clipped.generators)
        || !same_rows(from_h.minimized_constraints(), clipped.constraints)) {
      return false;
    }
    from_h.poly_hull_assign(from_v);
    if (!same_rows(from_h.minimized_generators(), answer.generators)
        || !same_rows(from_h.minimized_constraints(), answer.constraints)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check closed cube and cross polytope.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
closed_cube_and_cross_polytope() {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!closed_conversion(cube(4, representation, false), true)
        || !closed_conversion(cross_polytope(representation), false)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001327 */
bool
open_generator_answer(const Generator_System& actual, const Answer& answer) {
  Generator_System closure_vertices;
  closure_vertices.set_space_dimension(3);
  unsigned points = 0;
  for (const auto& generator : actual) {
    if (generator.is_closure_point()) {
      closure_vertices.insert(generator);
    } else if (generator.is_point()) {
      ++points;
      for (const auto& facet : answer.constraints) {
        Coefficient value = facet.inhomogeneous_term() * generator.divisor();
        for (dimension_type i = 0; i != 3; ++i) {
          value += facet.coefficient(Variable(i))
            * generator.coefficient(Variable(i));
        }
        if (value <= 0) {
          return false;
        }
      }
    } else {
      // The independently specified cube is bounded.
      return false;
    }
  }
  Generator_System expected_closure_vertices;
  expected_closure_vertices.set_space_dimension(3);
  for (const auto& generator : answer.generators) {
    if (generator.is_closure_point()) {
      expected_closure_vertices.insert(generator);
    }
  }
  return points != 0 && same_rows(closure_vertices, expected_closure_vertices);
}

/*!
  \brief Check strict nnc cube both directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
strict_nnc_cube_both_directions() {
  for (Representation representation : {DENSE, SPARSE}) {
    const Answer answer = cube(3, representation, true);
    Constraint_System h(answer.constraints);
    h.insert(Variable(0) < 2); // Strict but redundant.
    NNC_Polyhedron from_h(std::move(h));
    if (!open_generator_answer(from_h.minimized_generators(), answer)) {
      return false;
    }
    Generator_System v(answer.generators);
    v.insert(point(Variable(0), 2)); // Another strictly interior point.
    NNC_Polyhedron from_v(std::move(v));
    if (!same_rows(from_v.minimized_constraints(), answer.constraints)
        || !from_h.OK() || !from_v.OK()) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(closed_cube_and_cross_polytope);
DO_TEST(strict_nnc_cube_both_directions);
END_MAIN
