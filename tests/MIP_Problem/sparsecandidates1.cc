/* Test sparse MIP fractional-candidate collection.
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

#include "branching_test.hh"
#include <cstdint>

namespace {

using namespace Parma_Polyhedra_Library::Implementation::MIP_Branching_Tests;

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001652
*/
void
add_scoring_rows(MIP_Problem& problem, Representation representation) {
  const dimension_type dimension = problem.space_dimension();
  for (unsigned i = 0; i != 6; ++i) {
    Linear_Expression row(representation);
    row.set_space_dimension(dimension);
    row.set_coefficient(Variable((11 * i + 3) % dimension), Coefficient(1));
    row.set_coefficient(Variable((17 * i + 7) % dimension), Coefficient(-1));
    const bool equality = i % 2 == 0;
    anchor_row(problem, row, representation, equality,
               equality || i % 3 != 0);
  }
}

/*! @verifies PPL-SPEC-001652
    @verifies PPL-SPEC-001475 */
bool
large_sparse_points_preserve_candidates_and_scores() {
  for (dimension_type dimension : {dimension_type{65}, dimension_type{129}}) {
    for (Representation representation : {DENSE, SPARSE}) {
      for (unsigned pattern = 0; pattern != 12; ++pattern) {
        Linear_Expression expression(representation);
        expression.set_space_dimension(dimension);
        for (dimension_type i = 0; i != dimension; ++i) {
          int numerator = 0;
          switch (pattern) {
          case 0:
            numerator = i + 1 == dimension ? 1 : 0;
            break;
          case 1:
            numerator = i == 40 ? -1 : 0;
            break;
          case 2:
            numerator = i < 4 || i == 40 ? 1 : 0;
            break;
          case 3:
            numerator = i < 5 || i == 40 ? 1 : 0;
            break;
          case 4:
            numerator = i >= 32 ? (i % 2 == 0 ? 1 : 2) : 0;
            break;
          case 5:
            numerator = i < 32 ? 1 : 0;
            break;
          case 6:
            numerator = 2;
            break;
          case 7:
            numerator = i % 11 == 0 ? -1 : 0;
            break;
          case 8:
            numerator = (i >= 40 && i < 43) || i >= 60 ? 1 : 0;
            break;
          case 9:
            numerator = (i >= 40 && i < 44) || i == 60 ? 1 : 0;
            break;
          case 10:
            numerator = i == 1 || i == 5 || i == 62 ? 1 : 0;
            break;
          default:
            numerator = i == 0 || i == 64 ? 2 : 0;
            break;
          }
          expression.set_coefficient(Variable(i), Coefficient(numerator));
        }
        for (unsigned subset = 0; subset != 7; ++subset) {
          MIP_Problem problem(dimension);
          problem.*member(Cached_Point{}) =
            point(expression, pattern == 6 ? 1 : 3, representation);
          Variables_Set integers;
          for (dimension_type i = 0; i != dimension; ++i) {
            if (subset == 0 || (subset == 1 && i % 2 == 0) ||
                (subset == 2 && i >= 32) || (subset == 3 && i < 8) ||
                (subset == 5 && i < 63) || (subset == 6 && i < 64)) {
              integers.insert(i);
            }
          }
          add_scoring_rows(problem, representation);
          if (!branch_matches_counts(problem, integers)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001652
    @verifies PPL-SPEC-001475 */
bool
random_supports_and_integer_subsets_match_exact_scores() {
  std::uint32_t state = 451974;
  auto next = [&] {
    state = 1664525U * state + 1013904223U;
    return state;
  };
  for (Representation representation : {DENSE, SPARSE}) {
    for (unsigned trial = 0; trial != 72; ++trial) {
      const dimension_type dimension = 129;
      MIP_Problem problem(dimension);
      Linear_Expression expression(representation);
      expression.set_space_dimension(dimension);
      Variables_Set integers;
      for (dimension_type i = 0; i != dimension; ++i) {
        if (next() % 4 != 0) {
          integers.insert(i);
        }
        if (next() % 7 == 0) {
          expression.set_coefficient(Variable(i),
                                     Coefficient(int(next() % 5) - 2));
        }
      }
      problem.*member(Cached_Point{}) =
        point(expression, trial % 3 + 1, representation);
      add_scoring_rows(problem, representation);
      if (!branch_matches_counts(problem, integers)) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(large_sparse_points_preserve_candidates_and_scores);
DO_TEST(random_supports_and_integer_subsets_match_exact_scores);
END_MAIN
