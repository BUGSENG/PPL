/* Test grids built from consumed generator systems and later assignments.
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
#include <utility>
#include <initializer_list>
#include <stdexcept>

namespace {

/* @verifies PPL-SPEC-001246 */
Linear_Expression
ambient(Linear_Expression expression, dimension_type dimension) {
  expression.set_space_dimension(dimension);
  return expression;
}

// Every generator is made in the complete ambient dimension. In particular,
// these tests do not invoke the separately held resized-copy constructors.
/* @verifies PPL-SPEC-001246 */
Grid_Generator
pnt(const Linear_Expression& expression, int denominator,
    dimension_type dimension, Representation representation) {
  return grid_point(ambient(expression, dimension), denominator,
                    representation);
}

/* @verifies PPL-SPEC-001246 */
Grid_Generator
par(const Linear_Expression& expression, int denominator,
    dimension_type dimension, Representation representation) {
  return parameter(ambient(expression, dimension), denominator,
                   representation);
}

/* @verifies PPL-SPEC-001246 */
Grid_Generator
lin(const Linear_Expression& expression, dimension_type dimension,
    Representation representation) {
  return grid_line(ambient(expression, dimension), representation);
}

// The external donor dies immediately after construction; nothing about its
// value, capacity, iterators or reuse is assumed after it has been consumed.
/* @verifies PPL-SPEC-001246 */
Grid
recycled(unsigned scenario, Representation representation) {
  const Variable A(0), B(1), C(2), D(3), G(6);
  const dimension_type dimension = scenario == 5 ? 7 : scenario == 6 ? 4 : 3;
  Grid_Generator_System donor(dimension, representation);
  if (scenario == 0) {
    donor.insert(pnt(6 * A - 4 * B + 15 * C, 12, dimension, representation));
  } else if (scenario == 1) {
    donor.insert(pnt(6 * A - 4 * B + 15 * C, 12, dimension, representation));
    donor.insert(par(2 * A + B, 3, dimension, representation));
    donor.insert(lin(C, dimension, representation));
  } else if (scenario == 2) {
    donor.insert(pnt(2 * A - B + 3 * C, 2, dimension, representation));
    donor.insert(lin(A + 2 * B, dimension, representation));
    donor.insert(lin(C, dimension, representation));
  } else if (scenario == 3) {
    donor.insert(pnt(6 * A - 4 * B + 3 * C, 12, dimension, representation));
    donor.insert(par(2 * A + B, 3, dimension, representation));
    donor.insert(par(B + 2 * C, 5, dimension, representation));
  } else if (scenario == 5) {
    donor.insert(pnt(2 * G, 3, dimension, representation));
    for (dimension_type i = 0; i != dimension; ++i) {
      donor.insert(lin(Variable(i), dimension, representation));
    }
  } else if (scenario == 6) {
    donor.insert(pnt(2 * C, 5, dimension, representation));
    donor.insert(lin(A, dimension, representation));
    donor.insert(lin(B, dimension, representation));
    donor.insert(par(2 * D, 3, dimension, representation));
  }
  return Grid(std::move(donor));
}

/* @verifies PPL-SPEC-001246 */
bool
contains(const Grid& grid, const Grid_Generator& point_value) {
  return grid.relation_with(point_value)
    .implies(Poly_Gen_Relation::subsumes());
}

/* @verifies PPL-SPEC-001246 */
bool
same_grid(const Grid& actual, const Grid& expected) {
  print_congruences(actual, "*** recycled-generator grid ***");
  print_congruences(expected, "*** independent rational congruences ***");
  return actual.OK() && expected.OK() &&
         actual.space_dimension() == expected.space_dimension() &&
         actual == expected;
}

/*!
  \brief Check rational singletons keep all numerators and denominators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
rational_singletons_keep_all_numerators_and_denominators() {
  const Variable A(0), B(1), C(2);
  Grid expected(3);
  expected.add_congruence(Congruence(2 * A == 1));
  expected.add_congruence(Congruence(3 * B == -1));
  expected.add_congruence(Congruence(4 * C == 5));
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid actual = recycled(0, representation);
    if (!same_grid(actual, expected) || actual.affine_dimension() != 0 ||
        !contains(actual,
                  pnt(6 * A - 4 * B + 15 * C, 12, 3, representation)) ||
        contains(actual, pnt(6 * A + 15 * C, 12, 3, representation))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check rational parameters and real lines form the exact coset
  cylinder.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
rational_parameters_and_real_lines_form_the_exact_coset_cylinder() {
  const Variable A(0), B(1), C(2);
  Grid expected(3);
  expected.add_congruence(Congruence(6 * A - 12 * B == 7));
  expected.add_congruence((3 * B %= -1) / 1);
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid actual = recycled(1, representation);
    // u=1 and an arbitrary real displacement in C.
    if (!same_grid(actual, expected) || actual.affine_dimension() != 2 ||
        !contains(actual, pnt(7 * A + 12 * C, 6, 3, representation))
        // u=1/2 satisfies the affine equality but not the integral parameter.
        || contains(actual,
                    pnt(10 * A - 2 * B + 15 * C, 12, 3, representation))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check independent real line directions preserve the rational affine
  plane.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
independent_real_line_directions_preserve_the_rational_affine_plane() {
  const Variable A(0), B(1), C(2);
  Grid expected(3);
  expected.add_congruence(Congruence(4 * A - 2 * B == 5));
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid actual = recycled(2, representation);
    if (!same_grid(actual, expected) || actual.affine_dimension() != 2 ||
        !contains(actual,
                  pnt(4 * A + 3 * B + 14 * C, 2, 3, representation)) ||
        contains(actual, pnt(0 * A, 1, 3, representation))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check skew parameters retain two independent integrality conditions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
skew_parameters_retain_two_independent_integrality_conditions() {
  const Variable A(0), B(1), C(2);
  Grid expected(3);
  expected.add_congruence(Congruence(12 * A - 24 * B + 12 * C == 17));
  expected.add_congruence((6 * A %= 3) / 4);
  expected.add_congruence((20 * C %= 5) / 8);
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid actual = recycled(3, representation);
    // The two witnesses use (u,v)=(1,1) and (-1,2), respectively.
    if (!same_grid(actual, expected) || actual.affine_dimension() != 2 ||
        !contains(actual,
                  pnt(70 * A + 12 * B + 39 * C, 60, 3, representation)) ||
        !contains(actual,
                  pnt(-10 * A - 16 * B + 63 * C, 60, 3, representation)) ||
        contains(actual,
                 pnt(10 * A - 2 * B + 3 * C, 12, 3, representation))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check empty and scalar donors preserve their degenerate sets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
empty_and_scalar_donors_preserve_their_degenerate_sets() {
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid empty = recycled(4, representation);
    if (!same_grid(empty, Grid(3, EMPTY))) {
      return false;
    }
    Grid scalar_empty(2), scalar_point(2, EMPTY);
    {
      Grid_Generator_System donor(dimension_type(0), representation);
      scalar_empty = Grid(std::move(donor));
    }
    {
      Grid_Generator_System donor(dimension_type(0), representation);
      donor.insert(pnt(Linear_Expression(0), 1, 0, representation));
      scalar_point = Grid(std::move(donor));
    }
    if (!same_grid(scalar_empty, Grid(0, EMPTY)) ||
        !same_grid(scalar_point, Grid(0))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check full real bases erase no coordinate of a high dimension
  universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
full_real_bases_erase_no_coordinate_of_a_high_dimension_universe() {
  const Variable A(0), G(6);
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid actual = recycled(5, representation);
    if (!same_grid(actual, Grid(7)) || !actual.is_universe() ||
        actual.affine_dimension() != 7 ||
        !contains(actual, pnt(5 * A - 11 * G, 7, 7, representation))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check cached assignment and later mutations own independent
  generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
cached_assignment_and_later_mutations_own_independent_generators() {
  const Variable A(0), B(1), C(2), D(3);
  Grid expected(4);
  expected.add_congruence(Congruence(5 * C == 2));
  expected.add_congruence((3 * D %= 0) / 2);
  for (Representation representation : {DENSE, SPARSE}) {
    Grid target(2);
    target.add_congruence((A %= 1) / 2);
    target.add_congruence(Congruence(5 * B == 3));
    (void) target.minimized_congruences();
    (void) target.minimized_grid_generators();
    target = recycled(6, representation);
    if (!same_grid(target, expected)) {
      return false;
    }
    const Grid saved(target);
    (void) target.minimized_congruences();
    (void) target.minimized_grid_generators();
    target.affine_image(D, 3 * D + 1, 3);
    target.unconstrain(C);
    Grid changed(4);
    changed.add_congruence((3 * D %= 1) / 2);
    if (!same_grid(target, changed) || !same_grid(saved, expected) ||
        !contains(target,
                  pnt(9 * A - 7 * B + 8 * C + D, 3, 4, representation)) ||
        contains(saved,
                 pnt(9 * A - 7 * B + 8 * C + D, 3, 4, representation))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check point free systems are rejected without reading the consumed
  donor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
point_free_systems_are_rejected_without_reading_the_consumed_donor() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool use_line : {false, true}) {
      Grid_Generator_System donor(3, representation);
      donor.insert(use_line ? lin(A + B, 3, representation)
                            : par(2 * B - C, 3, 3, representation));
      bool rejected = false;
      try {
        const Grid unexpected(std::move(donor));
        PPL_USED(unexpected);
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected) {
        return false;
      }
    }
    // All failed objects have died; use a fresh donor for a valid control.
    if (!same_grid(recycled(0, representation), [A, B, C]() {
          Grid expected(3);
          expected.add_congruence(Congruence(2 * A == 1));
          expected.add_congruence(Congruence(3 * B == -1));
          expected.add_congruence(Congruence(4 * C == 5));
          return expected;
        }())) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(rational_singletons_keep_all_numerators_and_denominators);
DO_TEST(rational_parameters_and_real_lines_form_the_exact_coset_cylinder);
DO_TEST(independent_real_line_directions_preserve_the_rational_affine_plane);
DO_TEST(skew_parameters_retain_two_independent_integrality_conditions);
DO_TEST(empty_and_scalar_donors_preserve_their_degenerate_sets);
DO_TEST(full_real_bases_erase_no_coordinate_of_a_high_dimension_universe);
DO_TEST(cached_assignment_and_later_mutations_own_independent_generators);
DO_TEST(point_free_systems_are_rejected_without_reading_the_consumed_donor);
END_MAIN
