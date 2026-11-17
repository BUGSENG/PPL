/* Independent floating boundary neighbors for test oracles.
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

#ifndef PPL_TEST_FLOATING_TEST_ORACLE_HH
#define PPL_TEST_FLOATING_TEST_ORACLE_HH 1

#include <cmath>
#include <limits>

namespace Floating_Test_Oracle {

// These boundary values follow from the format, independently of libm's
// overflow rounding and its handling of the normal/subnormal transition.
// Every finite subtraction here is exactly representable.
/*!
  @verifies PPL-SPEC-000918
  @verifies PPL-SPEC-001234
*/
template <typename F>
F
neighbor(F value, F toward) {
  const F maximum = std::numeric_limits<F>::max();
  const F minimum = std::numeric_limits<F>::min();
  const F quantum = std::numeric_limits<F>::denorm_min();
  if (value == maximum && toward > value) {
    return std::numeric_limits<F>::infinity();
  }
  if (value == -maximum && toward < value) {
    return -std::numeric_limits<F>::infinity();
  }
  if (quantum > F(0) && value == minimum && toward < value) {
    return minimum - quantum;
  }
  if (quantum > F(0) && value == -minimum && toward > value) {
    return -(minimum - quantum);
  }
  return std::nextafter(value, toward);
}

} // namespace Floating_Test_Oracle

#endif // !defined(PPL_TEST_FLOATING_TEST_ORACLE_HH)
