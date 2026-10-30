/* Test hidden-last expression support sentinels.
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

/*! @verifies PPL-SPEC-001570 */
bool
zero_visible_support_uses_whole_query_sentinel() {
  for (Representation rep : {DENSE, SPARSE}) {
    for (dimension_type d : {1U, 3U}) {
      Linear_Expression raw(Coefficient(0), rep);
      raw.set_space_dimension(d);
      raw.set_coefficient(Variable(d - 1), 17);
      const Expression_Hide_Last<Linear_Expression> view(raw, true);
      if (view.last_nonzero() != 0 || view.last_nonzero(0, d) != d) {
        return false;
      }
      raw.set_inhomogeneous_term(9);
      if (view.last_nonzero() != 0 || view.last_nonzero(0, d) != 0) {
        return false;
      }
      if (d > 1) {
        raw.set_coefficient(Variable(0), 3);
        if (view.last_nonzero() != 1) {
          return false;
        }
      }
    }
    const Generator origin = point(Linear_Expression(Coefficient(0), rep));
    if (origin.expression().last_nonzero() != 0) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(zero_visible_support_uses_whole_query_sentinel);
END_MAIN
