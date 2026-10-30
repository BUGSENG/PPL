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
site: http://bugseng.com/products/ppl/ . */

#include "ppl-config.h"
#include <bit>
#include <cstdint>
#include <cstddef>
#include <climits>
#include <cassert>
#include <limits>
#include <cstdio>
#include <initializer_list>
// Select the actual portable definitions after system headers are parsed.
#undef __GNUC__
#include "compiler.hh"
using namespace Parma_Polyhedra_Library;

/*! @verifies PPL-SPEC-001630 */
bool
portable_bit_positions() {
  for (unsigned k = 0; k != 64; ++k) {
    const uint64_t bit = uint64_t(1) << k;
    for (uint64_t value :
         {bit, uint64_t(bit | (bit - 1)), uint64_t(UINT64_MAX ^ (bit - 1))}) {
      if (clz64(value) != unsigned(std::countl_zero(value)) ||
          ctz64(value) != unsigned(std::countr_zero(value))) {
        return false;
      }
      const auto low = uint32_t(value);
      if (low && (clz32(low) != unsigned(std::countl_zero(low)) ||
                  ctz32(low) != unsigned(std::countr_zero(low)))) {
        return false;
      }
    }
  }
  uint64_t state = 1;
  for (unsigned i = 0; i != 8192; ++i) {
    state = state * UINT64_C(6364136223846793005) + 1;
    if (state && (clz64(state) != unsigned(std::countl_zero(state)) ||
                  ctz64(state) != unsigned(std::countr_zero(state)))) {
      return false;
    }
  }
  return clz(1U) == sizeof_to_bits(sizeof(unsigned)) - 1 &&
         clz(1UL) == sizeof_to_bits(sizeof(unsigned long)) - 1 &&
         clz(1ULL) == sizeof_to_bits(sizeof(unsigned long long)) - 1 &&
         ctz(8U) == 3 && ctz(8UL) == 3 && ctz(8ULL) == 3;
}

int
main() {
  const bool ok = portable_bit_positions();
  std::puts(ok ? "portable bit positions: PASS"
               : "portable bit positions: FAIL");
  return ok ? 0 : 1;
}
