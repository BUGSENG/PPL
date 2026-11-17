/* Octagonal convergence allocation-failure guarantees.
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include "octagonalshapevalueoracle.hh"
#include "boxallocationfixture.hh"

namespace {

namespace O = Octagonal_Shape_Value_Oracle;
namespace V = BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
*/
using B = Octagonal_Shape<mpq_class>;

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
*/
B
shape(unsigned n, const std::vector<V::Linear>& system) {
  return B(V::constraints(n, system));
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
*/
auto
rows(unsigned n, const std::vector<V::Linear>& system) {
  return V::halfspaces(n, system);
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
*/
bool
matches(const B& value, unsigned n, const O::Halfspaces& expected) {
  return O::matches(value, n, expected);
}

/*! @verifies PPL-SPEC-001214
    @verifies PPL-SPEC-001215
    @verifies PPL-SPEC-001216 Checks allocation failure while preparing a
    delayed result, including source lifetime and unchanged token ownership.
 */
bool
delayed_copy_failure() {
  const std::vector<mpq_class> stops{-2, -1, 0, 1, 2};
  for (unsigned method : {0U, 1U, 2U}) {
    B actual = shape(1, {{{1}, 0, 1}, {{-1}, 2, 1}});
    const B old = shape(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
    (void) actual.affine_dimension();
    (void) old.affine_dimension();
    unsigned tokens = 2;
    bool caught = false;
    {
      Box_Allocation::Observe active;
      Box_Allocation::fail_after = 0;
      try {
        if (method == 0) {
          actual.CC76_extrapolation_assign(old, &tokens);
        } else if (method == 1) {
          actual.CC76_extrapolation_assign(old, stops.begin(), stops.end(),
                                           &tokens);
        } else {
          actual.BHMZ05_widening_assign(old, &tokens);
        }
      } catch (const std::bad_alloc&) {
        caught = true;
      }
      Box_Allocation::fail_after = -1;
    }
    if (!caught || tokens != 2 ||
        !matches(actual, 1, rows(1, {{{1}, 0, 1}, {{-1}, 2, 1}})) ||
        !matches(old, 1, rows(1, {{{1}, 0, 1}, {{-1}, 1, 1}}))) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(delayed_copy_failure);
END_MAIN
