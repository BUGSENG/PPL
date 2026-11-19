/* Test resized copies of public coefficient objects.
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

/* @verifies PPL-SPEC-000227 */
template <typename Object>
Object
resized_copy(const Object& source, dimension_type dimension,
             Representation representation, bool force_representation) {
  return force_representation ? Object(source, dimension, representation)
                              : Object(source, dimension);
}

/* @verifies PPL-SPEC-000227 */
Representation
opposite(Representation representation) {
  return representation == DENSE ? SPARSE : DENSE;
}

/* @verifies PPL-SPEC-000227 */
bool
check_copies(const Grid_Generator& source, dimension_type dimension,
             const Grid_Generator& expected) {
  const Grid_Generator saved(source);
  bool ok = true;
  for (bool force : {false, true}) {
    const Representation representation =
      force ? opposite(source.representation()) : source.representation();
    const Grid_Generator copy =
      resized_copy(source, dimension, representation, force);
    bool same = copy.OK() && copy.space_dimension() == dimension &&
                copy.representation() == representation &&
                copy.type() == expected.type() && copy == expected;
    if (!copy.is_line()) {
      same = copy.divisor() > 0 && same;
      for (dimension_type i = 0; i < dimension; ++i) {
        same = copy.coefficient(Variable(i)) * expected.divisor() ==
                 expected.coefficient(Variable(i)) * copy.divisor() &&
               same;
      }
      // Parameter scale is deliberately preserved, not direction-normalized.
      if (copy.is_parameter()) {
        same = copy.divisor() == source.divisor() && same;
      }
    }
    ok = same && source == saved &&
         source.representation() == saved.representation() && ok;
  }
  return ok;
}

/*!
  \brief Check parameter prefix copies preserve the rational lattice step.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000227
*/
bool
parameter_prefix_copies_preserve_the_rational_lattice_step() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid_Generator source(parameter(2 * A - B, 3, representation));
    for (dimension_type dimension : {0U, 1U, 2U, 4U}) {
      Linear_Expression literal;
      if (dimension > 0) {
        literal += 2 * A;
      }
      if (dimension > 1) {
        literal -= B;
      }
      literal.set_space_dimension(dimension);
      ok = check_copies(source, dimension, parameter(literal, 3)) && ok;
    }
  }
  return ok;
}

/*!
  \brief Check grid point prefix copies preserve the zero parameter trailer.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000227
*/
bool
grid_point_prefix_copies_preserve_the_zero_parameter_trailer() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid_Generator source(grid_point(2 * A - B, 3, representation));
    for (dimension_type dimension : {0U, 1U, 2U, 4U}) {
      Linear_Expression literal;
      if (dimension > 0) {
        literal += 2 * A;
      }
      if (dimension > 1) {
        literal -= B;
      }
      literal.set_space_dimension(dimension);
      ok = check_copies(source, dimension, grid_point(literal, 3)) && ok;
    }
  }
  return ok;
}

/*!
  \brief Check nonzero grid line prefix copies preserve the retained span.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000227
*/
bool
nonzero_grid_line_prefix_copies_preserve_the_retained_span() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid_Generator source(grid_line(2 * A - 3 * B, representation));
    for (dimension_type dimension : {1U, 2U, 4U}) {
      Linear_Expression literal(2 * A);
      if (dimension > 1) {
        literal -= 3 * B;
      }
      literal.set_space_dimension(dimension);
      ok = check_copies(source, dimension, grid_line(literal)) && ok;
    }
  }
  // No zero-direction Grid line truncation is given a contract here.
  return ok;
}

/*!
  \brief Check zero dimensional parameters and origins can grow.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000227
*/
bool
zero_dimensional_parameters_and_origins_can_grow() {
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool parameter_kind : {false, true}) {
      const Grid_Generator source =
        parameter_kind ? parameter(Linear_Expression(), 3, representation)
                       : grid_point(Linear_Expression(), 3, representation);
      for (dimension_type dimension : {0U, 1U, 4U}) {
        Linear_Expression literal;
        literal.set_space_dimension(dimension);
        const Grid_Generator expected =
          parameter_kind ? parameter(literal, 3) : grid_point(literal, 3);
        ok = check_copies(source, dimension, expected) && ok;
      }
    }
  }
  return ok;
}

/*!
  \brief Check parameter steps do not collapse to normalized directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000227
*/
bool
parameter_steps_do_not_collapse_to_normalized_directions() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Grid_Generator source(parameter(2 * A + 4 * B, 3, representation));
    for (dimension_type dimension : {1U, 2U, 4U}) {
      Linear_Expression literal(2 * A);
      if (dimension > 1) {
        literal += 4 * B;
      }
      literal.set_space_dimension(dimension);
      // The step2/3 generates2Z/3, not Z/3: reducing the numerator alone
      // would change the lattice. Exact coordinate/divisor pairs decide it.
      ok = check_copies(source, dimension, parameter(literal, 3)) && ok;
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(parameter_prefix_copies_preserve_the_rational_lattice_step);
DO_TEST(grid_point_prefix_copies_preserve_the_zero_parameter_trailer);
DO_TEST(nonzero_grid_line_prefix_copies_preserve_the_retained_span);
DO_TEST(zero_dimensional_parameters_and_origins_can_grow);
DO_TEST(parameter_steps_do_not_collapse_to_normalized_directions);
END_MAIN
