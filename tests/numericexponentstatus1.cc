/* Test numeric exponent status propagation with reduced parser bounds.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

// Including the implementation gives this regression access to its private
// parser. Reduced signed/unsigned 8-bit limits reach the native overflow
// decision with short tokens; the production defaults retain native limits.
#include "../src/checked.cc"
#include <array>
#include <iostream>
#include <sstream>
#include <string>

namespace PPL = Parma_Polyhedra_Library;

namespace {
/* @verifies PPL-SPEC-000525 */
struct Case {
  std::string token;
  PPL::Result expected;
  bool negative;
  unsigned long exponent;
};
}

/*!
  \brief Run the numericexponentstatus1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
int main() {
  const std::string zeros32(std::string::size_type{32}, '0');
  const std::string zeros33(std::string::size_type{33}, '0');
  const std::array cases{
    Case{"1", PPL::V_EQ, false, 0UL},
    Case{"0x1p127", PPL::V_EQ, false, 127UL},
    Case{"0x1" + zeros32 + "p127", PPL::V_EQ, false, 255UL},
    Case{"0x1" + zeros33 + "p127", PPL::V_CVT_STR_UNK, false, 0UL},
    Case{"0x0." + zeros32 + "1p-127", PPL::V_CVT_STR_UNK, false, 0UL},
    Case{"0x1" + zeros33 + "p-127", PPL::V_EQ, false, 5UL},
    Case{"0x0." + zeros32 + "1p127", PPL::V_EQ, true, 5UL},
    Case{"0x1p128", PPL::V_CVT_STR_UNK, false, 0UL},
    Case{"0x1p-128", PPL::V_CVT_STR_UNK, false, 0UL},
    Case{"1000e127", PPL::V_EQ, false, 130UL}
  };
  unsigned failures = 0U;
  for (const Case& c : cases) {
    PPL::Checked::number_struct number;
    std::istringstream input(c.token);
    const PPL::Result result
      = PPL::Checked::parse_number_part<127L, 255UL>(input, number);
    if ((result != c.expected)
        || ((result == PPL::V_EQ)
            && ((number.neg_exponent != c.negative)
                || (number.exponent != c.exponent)
                || (number.mantissa != "1")))) {
      std::cerr << "Unexpected exponent result for " << c.token << '\n';
      ++failures;
    }
  }
  // Exercise the exact-power admission check with a small capacity.
  const mpq_class value(3, 5);
  PPL::Checked::Radix_Scale scale;
  scale[0] = 6; // Two mantissa bits plus six binary scale bits.
  if (!PPL::Checked::input_scale_fits(value, scale, 8)
      || PPL::Checked::input_scale_fits(value, scale, 7)) {
    ++failures;
  }
  scale[0] = -6; // Three denominator bits plus six binary scale bits.
  if (!PPL::Checked::input_scale_fits(value, scale, 9)
      || PPL::Checked::input_scale_fits(value, scale, 8)) {
    ++failures;
  }
  return failures == 0U ? 0 : 1;
}
