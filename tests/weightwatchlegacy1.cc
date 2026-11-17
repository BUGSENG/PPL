/* Owner-specific computational-weight conversion checks.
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
#include <limits>
#include <stdexcept>

namespace {

/*!
  @verifies PPL-SPEC-000864
*/
bool
delta_equals(unsigned long unscaled, unsigned scale,
             Weightwatch_Traits::Delta expected) {
  const Weightwatch_Traits::Delta actual =
    Weightwatch_Traits::compute_delta(unscaled, scale);
  if (actual != expected) {
    nout << "compute_delta(" << unscaled << ", " << scale << ") = " << actual
         << "; expected " << expected << endl;
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000864
*/
bool
delta_is_invalid(unsigned long unscaled, unsigned scale) {
  try {
    const Weightwatch_Traits::Delta actual =
      Weightwatch_Traits::compute_delta(unscaled, scale);
    nout << "compute_delta(" << unscaled << ", " << scale << ") = " << actual
         << "; expected invalid_argument" << endl;
    return false;
  } catch (const std::invalid_argument&) {
    return true;
  }
}

/*! @verifies PPL-SPEC-000864 */
bool
weight_delta_conversion_matches_exact_shift_arithmetic() {
  typedef Weightwatch_Traits::Delta Delta;
  const unsigned width = std::numeric_limits<Delta>::digits;
  const Delta maximum = std::numeric_limits<Delta>::max();
  const unsigned long unscaled_maximum =
    std::numeric_limits<unsigned long>::max();
  const unsigned unscaled_width = std::numeric_limits<unsigned long>::digits;
  const unsigned scale = width - unscaled_width;

  // These expectations use arithmetic independently of the shifted
  // conversion.
  const Delta factor =
    scale == 0 ? Delta(1) : maximum / (Delta(unscaled_maximum) + 1) + 1;
  return delta_equals(0, 0, 0) && delta_equals(0, width - 1, 0) &&
         delta_equals(0, width, 0) && delta_equals(0, width + 1, 0) &&
         delta_equals(0, std::numeric_limits<unsigned>::max(), 0) &&
         delta_equals(1, 0, 1) &&
         delta_equals(1, width - 1, maximum / 2 + 1) &&
         delta_equals(3, width - 2, maximum - maximum / 4) &&
         delta_equals(unscaled_maximum, 0, Delta(unscaled_maximum)) &&
         delta_equals(unscaled_maximum, scale, maximum - (factor - 1));
}

/*! @verifies PPL-SPEC-000864 */
bool
reject_weight_delta_shift_beyond_width() {
  const unsigned width =
    std::numeric_limits<Weightwatch_Traits::Delta>::digits;
  return delta_is_invalid(1, width) && delta_is_invalid(1, width + 1) &&
         delta_is_invalid(1, std::numeric_limits<unsigned>::max());
}

/*! @verifies PPL-SPEC-000864 */
bool
reject_weight_delta_multiplication_overflow() {
  const unsigned width =
    std::numeric_limits<Weightwatch_Traits::Delta>::digits;
  const unsigned unscaled_width = std::numeric_limits<unsigned long>::digits;
  return delta_is_invalid(2, width - 1) && delta_is_invalid(4, width - 2) &&
         delta_is_invalid(std::numeric_limits<unsigned long>::max(),
                          width - unscaled_width + 1);
}

} // namespace

BEGIN_MAIN
DO_TEST(weight_delta_conversion_matches_exact_shift_arithmetic);
DO_TEST(reject_weight_delta_shift_beyond_width);
DO_TEST(reject_weight_delta_multiplication_overflow);
END_MAIN
