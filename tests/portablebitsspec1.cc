/* Numerical result and rounding protocol tests.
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

#include "ppl-config.h"
#include <bit>
#include <cstdint>
#include <cstddef>
#include <climits>
#include <cassert>
#include <limits>
#include <cstdio>
#include <initializer_list>
// Select the actual portable definitions without changing compiler identity.
#define PPL_TEST_PORTABLE_BITS 1
#include "compiler.hh"
using namespace Parma_Polyhedra_Library;

namespace {
/*!
  \brief Check unsigned bit-position primitives against C++20 bit operations.
  \tparam U Unsigned native storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001630
*/
template <typename U>
bool
bit_type() {
  constexpr unsigned width = std::numeric_limits<U>::digits;
  const auto check = [](U value) {
    unsigned leading = 0;
    for (U bit = U(1) << (width - 1); (value & bit) == 0; bit >>= 1) {
      ++leading;
    }
    unsigned trailing = 0;
    for (U rest = value; (rest & U(1)) == 0; rest >>= 1) {
      ++trailing;
    }
    return clz(value) == leading && ctz(value) == trailing;
  };
  for (unsigned k = 0; k != width; ++k) {
    const U bit = U(1) << k;
    for (U value : {bit, U(bit | (bit - 1)),
                    U(std::numeric_limits<U>::max() ^ (bit - 1))}) {
      if (!check(value)) {
        return false;
      }
    }
  }
  U state = 1;
  for (unsigned i = 0; i != 8192; ++i) {
    state = state * U(1664525) + U(1013904223);
    if (state != 0 && !check(state)) {
      return false;
    }
  }
  return true;
}
} // namespace

/*! @verifies PPL-SPEC-001630 */
static bool
portable_bit_positions() {
  return bit_type<unsigned>() && bit_type<unsigned long>() &&
         bit_type<unsigned long long>();
}

/*!
  \brief Run the portablebitsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001630
*/
int
main() {
  const bool ok = portable_bit_positions();
  std::puts(ok ? "portable bit positions: PASS"
               : "portable bit positions: FAIL");
  return ok ? 0 : 1;
}
