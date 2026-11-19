/* Test identity cycles and kind-token rejection for grid generators.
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
#include <sstream>
#include <vector>

namespace {

/* @verifies PPL-SPEC-000233 */
std::vector<Grid_Generator>
literal_generators(Representation representation) {
  const Variable A(0), B(2), C(5);
  return {
    grid_line(Linear_Expression(2 * A - 3 * C, representation)),
    parameter(Linear_Expression(A + 2 * B, representation), 3),
    grid_point(Linear_Expression(2 * A - B + 3 * C, representation), 7)};
}

/* @verifies PPL-SPEC-000233 */
bool
matches_literal_generator(const Grid_Generator& value) {
  if (!value.OK()) {
    return false;
  }
  const dimension_type dimension = value.is_parameter() ? 3 : 6;
  if (value.space_dimension() != dimension) {
    return false;
  }
  for (dimension_type i = 0; i < dimension; ++i) {
    const Coefficient& coefficient = value.coefficient(Variable(i));
    if (value.is_line()) {
      // A line is unchanged by rescaling its nonzero direction vector.
      if (i == 0) {
        if (coefficient == 0) {
          return false;
        }
      } else if (i == 5) {
        if (2 * coefficient != -3 * value.coefficient(Variable(0))) {
          return false;
        }
      } else if (coefficient != 0) {
        return false;
      }
    } else {
      const int numerator = value.is_parameter() ? (i == 0   ? 1
                                                    : i == 2 ? 2
                                                             : 0)
                                                 : (i == 0   ? 2
                                                    : i == 2 ? -1
                                                    : i == 5 ? 3
                                                             : 0);
      const int denominator = value.is_parameter() ? 3 : 7;
      if (denominator * coefficient != numerator * value.divisor()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check empty and singleton cycles preserve each grid generator kind.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000233
*/
bool
empty_and_singleton_cycles_preserve_each_grid_generator_kind() {
  const Variable B(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Grid_Generator value : literal_generators(representation)) {
      const Grid_Generator expected(value);
      std::vector<Variable> cycle;
      value.permute_space_dimensions(cycle);
      if (!matches_literal_generator(value) || value != expected ||
          value.type() != expected.type() ||
          value.space_dimension() != expected.space_dimension()) {
        return false;
      }
      cycle.push_back(B);
      value.permute_space_dimensions(cycle);
      if (!matches_literal_generator(value) || value != expected ||
          value.type() != expected.type() ||
          value.space_dimension() != expected.space_dimension()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check unknown kind after a valid machine prefix is rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000233
*/
bool
unknown_kind_after_a_valid_machine_prefix_is_rejected() {
  const Variable C(5);
  for (Representation representation : {DENSE, SPARSE}) {
    for (const Grid_Generator& source : literal_generators(representation)) {
      std::ostringstream dump;
      source.ascii_dump(dump);
      const std::string record = dump.str();
      const std::string::size_type kind = record.find_last_not_of(" \t\r\n");
      if (kind == std::string::npos ||
          (record[kind] != 'L' && record[kind] != 'P' &&
           record[kind] != 'Q')) {
        return false;
      }
      std::string invalid(record);
      invalid[kind] = 'X';
      {
        Grid_Generator rejected(grid_point(0 * C));
        std::istringstream stream(invalid);
        if (rejected.ascii_load(stream)) {
          return false;
        }
        // No value or invariant is promised for the rejected destination.
      }
      Grid_Generator restored(grid_point(0 * C));
      std::istringstream stream(record);
      if (!restored.ascii_load(stream) ||
          !matches_literal_generator(restored) || restored != source ||
          restored.type() != source.type() ||
          restored.space_dimension() != source.space_dimension()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(empty_and_singleton_cycles_preserve_each_grid_generator_kind);
DO_TEST(unknown_kind_after_a_valid_machine_prefix_is_rejected);
END_MAIN
