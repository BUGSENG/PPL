/* Test coefficients through the installed public C++ interface.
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
site: http://bugseng.com/products/ppl/ . */

#include <ppl.hh>
#include <type_traits>

namespace PPL = Parma_Polyhedra_Library;

/*! \brief Checks the installed configured coefficient interface.
  @verifies PPL-SPEC-000041 Checks public coefficient and return-trait
  exposure.
  @verifies PPL-SPEC-000042 Checks default construction and independent copied
  values.
  @verifies PPL-SPEC-000043 Checks materialized and compound integral
  arithmetic.
  @verifies PPL-SPEC-000044 Checks quotient and remainder signs through the
  public header.
  @verifies PPL-SPEC-000046 Checks initialized zero and unit constants.
  @verifies PPL-SPEC-000048 Checks public dyadic helper exposure and aliasing.
*/
int
main() {
  using PPL::Coefficient;
  static_assert(
    std::is_same<decltype(PPL::Coefficient_zero()),
                 PPL::Coefficient_traits::const_reference>::value);
  static_assert(
    std::is_same<decltype(PPL::Coefficient_one()),
                 PPL::Coefficient_traits::const_reference>::value);
  Coefficient zero;
  Coefficient x(-33);
  const Coefficient copy(x);
  const Coefficient divisor(5);
  const Coefficient quotient(x / divisor);
  const Coefficient remainder(x % divisor);
  Coefficient sum(x + divisor);
  if (zero != 0 || PPL::Coefficient_zero() != 0 ||
      PPL::Coefficient_one() != 1 || quotient != -6 || remainder != -3 ||
      sum != -28 || !(x < zero) || copy != x) {
    return 1;
  }
  x += divisor;
  if (x != -28 || copy != -33) {
    return 1;
  }
  PPL::div_2exp_assign(x, copy, 1);
  if (x != -16 || copy != -33) {
    return 1;
  }
  PPL::mul_2exp_assign(x, x, 1);
  return x == -32 && copy == -33 ? 0 : 1;
}
