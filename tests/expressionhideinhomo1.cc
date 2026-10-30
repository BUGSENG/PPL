/* Test hidden constant comparisons and implicit variables.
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

/*! @verifies PPL-SPEC-001569 */
bool
hidden_constant_ranges_and_scales() {
  const Variable A(0), B(1);
  for (Representation rep : {DENSE, SPARSE}) {
    const Linear_Expression raw(19 + 6 * A - 9 * B, rep),
      other(7 + 6 * A - 9 * B, rep);
    const Expression_Hide_Inhomo<Linear_Expression> view(raw);
    if (view.is_equal_to(other, 0, 1) || view.is_equal_to(other, 0, 3) ||
        !view.is_equal_to(other, 1, 3) || !view.is_equal_to(other, 0, 0)) {
      return false;
    }
    for (int c1 : {-2, 0, 3}) {
      for (int c2 : {-2, 0, 3}) {
        if (view.is_equal_to(other, Coefficient(c1), Coefficient(c2), 0, 1) !=
            (c2 == 0)) {
          return false;
        }
        if (!view.is_equal_to(other, Coefficient(c1), Coefficient(c2), 0,
                              0)) {
          return false;
        }
      }
    }
    const Linear_Expression saved(raw);
    const Generator p = point(6 * A - 9 * B, 5, rep);
    if (p.expression().is_equal_to(other) || !raw.is_equal_to(saved)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001569 */
bool
implicit_variable_arguments_remain_supported() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Linear_Expression raw(Variable(1), rep);
    const Expression_Hide_Inhomo<Linear_Expression> view(raw);
    if (!view.is_equal_to(Variable(1), 0, 3) ||
        !view.is_equal_to(Variable(1), Coefficient(1), Coefficient(1), 0,
                          3) ||
        !view.is_equal_to(Variable(1), Coefficient(0), Coefficient(0), 0,
                          3) ||
        !view.is_equal_to(Variable(9), 0, 0)) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(hidden_constant_ranges_and_scales);
DO_TEST(implicit_variable_arguments_remain_supported);
END_MAIN
