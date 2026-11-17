/* Test solver value, persistence and ranking contracts.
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

/*!
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001513
*/
template <class P>
bool
empty_pairs(bool strict) {
  const Variable next(0), old(1);
  for (int k : {-2, 0, 3}) {
    for (bool bind : {false, true}) {
      P before(1), after(2);
      before.add_constraint(strict ? next > k : next >= k + 1);
      after.add_constraint(old <= k);
      if (bind) {
        after.add_constraint(next == old);
      }
      NNC_Polyhedron result(0);
      all_affine_ranking_functions_PR_2(before, after, result);
      if (result.space_dimension() != 2 || !result.is_universe()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001506
    @verifies PPL-SPEC-001513
*/
bool
closed_and_strict_incompatible_pairs_have_all_coefficients() {
  return empty_pairs<C_Polyhedron>(false) &&
         empty_pairs<NNC_Polyhedron>(false) &&
         empty_pairs<NNC_Polyhedron>(true);
}

/*!
  @verifies PPL-SPEC-001513
*/
template <class P>
bool
translations() {
  const Variable next(0), old(1), slope(0);
  P before(1), after(2);
  before.add_constraint(next >= 0);
  after.add_constraint(next == old - 1);
  NNC_Polyhedron result(0), expected(2);
  expected.add_constraint(slope > 0);
  all_affine_ranking_functions_PR_2(before, after, result);
  if (result != expected) {
    return false;
  }
  after.add_constraint(old <= 3);
  all_affine_ranking_functions_PR_2(before, after, result);
  return result == expected;
}

/*! @verifies PPL-SPEC-001513 */
bool
nonempty_translation_pairs_preserve_exact_coefficient_space() {
  return translations<C_Polyhedron>() && translations<NNC_Polyhedron>();
}

/*! @verifies PPL-SPEC-001506
    @verifies PPL-SPEC-001513
*/
bool
empty_conjunction_respects_two_coordinate_alignment() {
  const Variable x(0), y(1), old_x(2), old_y(3);
  NNC_Polyhedron before(2), after(4), result(0);
  before.add_constraint(x > y);
  after.add_constraint(old_x <= old_y);
  after.add_constraint(x == old_x - 1);
  all_affine_ranking_functions_PR_2(before, after, result);
  return result.space_dimension() == 3 && result.is_universe();
}
} // namespace

BEGIN_MAIN
DO_TEST(closed_and_strict_incompatible_pairs_have_all_coefficients);
DO_TEST(nonempty_translation_pairs_preserve_exact_coefficient_space);
DO_TEST(empty_conjunction_respects_two_coordinate_alignment);
END_MAIN
