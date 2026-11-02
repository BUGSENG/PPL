/* Test exact MIP integrality and branching contracts.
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

#include "branching_test.hh"

namespace {

using namespace Parma_Polyhedra_Library::Implementation::MIP_Branching_Tests;

/*! @verifies PPL-SPEC-001652
    @verifies PPL-SPEC-001475 */
bool
sparse_active_counts_match_dense_oracles() {
  for (Representation point_representation : {DENSE, SPARSE}) {
    for (Representation row_representation : {DENSE, SPARSE}) {
      for (unsigned pattern = 0; pattern != 4; ++pattern) {
        const dimension_type dimension = PPL_COEFFICIENT_BITS != 0
                                          && PPL_COEFFICIENT_BITS < 32 ? 16 : 256;
        MIP_Problem problem(dimension);
        Linear_Expression e;
        e.set_space_dimension(dimension);
        for (dimension_type i = 0; i != dimension; ++i) {
          e.set_coefficient(Variable(i), Coefficient(1));
        }
        problem.*member(Cached_Point{}) = point(e, 2, point_representation);
        Variables_Set integers;
        for (dimension_type i = 0; i != dimension; ++i) {
          if (pattern != 1 || i % 3 == 0) {
            integers.insert(i);
          }
        }
        // Sparse rows with noncandidate positions force lower_bound seeks.
        for (dimension_type row = 0; row != 12; ++row) {
          Linear_Expression c;
          c.set_space_dimension(dimension);
          if (pattern == 2) {
            for (dimension_type i = 0; i != dimension; ++i) {
              c.set_coefficient(Variable(i), Coefficient(1));
            }
          } else {
            c.set_coefficient(Variable(row % dimension), Coefficient(1));
            if (row % 3 == 0) {
              c.set_coefficient(Variable(dimension - 1), Coefficient(-1));
            }
          }
          anchor_row(problem, c, row_representation, row % 4 == 0,
                     row % 4 == 0 || row % 3 != 0);
        }
        // Constants, short rows and absent candidate suffixes are explicit.
        anchor_row(problem, Linear_Expression(0), row_representation, true, true);
        anchor_row(problem, Variable(0), row_representation, false, true);
        if (pattern == 3) {
          integers.clear();
          integers.insert(2);
          integers.insert(dimension - 2);
        }
        if (!branch_matches_counts(problem, integers)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001652 */
bool
empty_scores_keep_the_last_candidate_tie_rule() {
  for (Representation representation : {DENSE, SPARSE}) {
    MIP_Problem problem(8);
    problem.*member(Cached_Point{}) = point(Variable(1) + Variable(7), 2,
                                            representation);
    Variables_Set integers;
    integers.insert(1);
    integers.insert(7);
    anchor_row(problem, Variable(0), representation, false, true);
    anchor_row(problem, Variable(2), representation, false, false);
    if (!branch_matches_counts(problem, integers)) {
      return false;
    }
    dimension_type selected = not_a_dimension();
    if (member(Choose_Branch{})(problem, integers, selected) || selected != 7) {
      return false;
    }
  }
  return true;
}

} // namespace
BEGIN_MAIN
  DO_TEST(sparse_active_counts_match_dense_oracles);
  DO_TEST(empty_scores_keep_the_last_candidate_tie_rule);
END_MAIN
