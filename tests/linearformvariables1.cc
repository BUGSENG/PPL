/* Test variable differences with signed and unsigned intervals.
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

/*! @verifies PPL-SPEC-000923 */
bool
exact_variable_difference_coefficients() {
  for (dimension_type a : {0U, 2U, 7U, 65U}) {
    for (dimension_type b : {0U, 2U, 7U, 65U}) {
      const Linear_Form<rt_r_oc> difference =
        Parma_Polyhedra_Library::operator-
        <rt_r_oc>(Variable(a), Variable(b));
      if (!difference.OK() ||
          difference.space_dimension() != std::max(a, b) + 1) {
        return false;
      }
      for (dimension_type i = 0; i != difference.space_dimension(); ++i) {
        const int expected = (i == a ? 1 : 0) - (i == b ? 1 : 0);
        if (difference.coefficient(Variable(i)).lower() != expected ||
            difference.coefficient(Variable(i)).upper() != expected) {
          return false;
        }
      }
      if (difference.inhomogeneous_term().lower() != 0 ||
          difference.inhomogeneous_term().upper() != 0) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000923 */
bool
unsigned_interval_contains_negative_unit() {
  using I = Interval<unsigned int, Rational_Interval_Info>;
  const auto difference =
    Parma_Polyhedra_Library::operator- <I>(Variable(0), Variable(2));
  return difference.OK() &&
         difference.coefficient(Variable(2)).contains(-1) &&
         difference.coefficient(Variable(0)).contains(1);
}
} // namespace

BEGIN_MAIN
DO_TEST(exact_variable_difference_coefficients);
DO_TEST(unsigned_interval_contains_negative_unit);
END_MAIN
