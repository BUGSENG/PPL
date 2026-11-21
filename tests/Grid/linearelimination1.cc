/* Test rational grid-line elimination through the public Linear_System
template. Copyright (C) 2001-2010 Roberto Bagnara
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

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
*/
Grid
line_span(const Linear_System<Grid_Generator>& system) {
  Grid_Generator_System generators;
  generators.insert(grid_point());
  for (dimension_type i = 0; i < system.num_rows(); ++i) {
    const Grid_Generator& row = system[i];
    bool nonzero = false;
    for (dimension_type j = 0; j < system.space_dimension(); ++j) {
      nonzero = nonzero || row.coefficient(Variable(j)) != 0;
    }
    // A zero residual line represents the zero vector, adding no direction.
    if (nonzero) {
      generators.insert(row);
    }
  }
  return Grid(generators);
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
*/
bool
eliminate_lines(unsigned family) {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Grid_Generator> system(NECESSARILY_CLOSED, 3,
                                         representation);
    system.insert(grid_line(A + B + C, representation));
    if (family == 1) {
      system.insert(grid_line(2 * A + B - C, representation));
      system.insert(grid_line(A + 2 * B + 3 * C, representation));
    } else {
      system.insert(grid_line(A + 2 * B + C, representation));
      if (family == 2) {
        system.insert(grid_line(5 * A + 7 * B + 5 * C, representation));
      }
    }
    Grid expected(3);
    const dimension_type expected_rank = family == 1 ? 3 : 2;
    if (family != 1) {
      expected.add_constraint(A == C);
    }
    if (!system.OK() || system.num_pending_rows() != 0 ||
        line_span(system) != expected) {
      return false;
    }
    const dimension_type rank = system.gauss(system.num_rows());
    if (rank != expected_rank || !system.OK() ||
        line_span(system) != expected) {
      return false;
    }
    system.back_substitute(rank);
    if (!system.OK() || line_span(system) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
*/
bool
grid_line_elimination_preserves_a_literal_plane() {
  return eliminate_lines(0);
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
*/
bool
grid_line_elimination_preserves_a_full_rank_space() {
  return eliminate_lines(1);
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
*/
bool
grid_line_elimination_preserves_dependent_direction_spans() {
  return eliminate_lines(2);
}

} // namespace

BEGIN_MAIN
DO_TEST(grid_line_elimination_preserves_a_literal_plane);
DO_TEST(grid_line_elimination_preserves_a_full_rank_space);
DO_TEST(grid_line_elimination_preserves_dependent_direction_spans);
END_MAIN
