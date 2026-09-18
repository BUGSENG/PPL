/* Test checked integer arithmetic at power-of-two boundaries.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3 of the License, or (at your
option) any later version.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software Foundation,
Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02111-1307, USA.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <limits>

namespace {

// Compare native modulo with GMP, including masks reaching the sign bit
// and negative inputs whose unsigned remainder cannot fit in the result.
template <typename Type>
bool
test_modulo() {
  const Type min = std::numeric_limits<Type>::min();
  const Type max = std::numeric_limits<Type>::max();
  const Type values[] = {min, static_cast<Type>(min + 1), -1, 0, 1, max};
  const unsigned int width
    = static_cast<unsigned int>(std::numeric_limits<Type>::digits) + 1;
  mpz_class limit;
  assign_r(limit, max, ROUND_NOT_NEEDED);
  for (Type x : values) {
    for (unsigned int exp = 0; exp <= width + 1; ++exp) {
      mpz_class expected;
      assign_r(expected, x, ROUND_NOT_NEEDED);
      mpz_fdiv_r_2exp(expected.get_mpz_t(), expected.get_mpz_t(), exp);
      Result expected_result = V_EQ;
      if (expected > limit) {
        expected = limit;
        expected_result = V_GT_SUP;
      }
      Type to;
      const Result result = umod_2exp_assign_r(to, x, exp, ROUND_DOWN);
      mpz_class actual;
      assign_r(actual, to, ROUND_NOT_NEEDED);
      if (result != expected_result || actual != expected) {
        nout << "unsigned modulo: width=" << width
             << ", x=" << static_cast<long long>(x) << ", exp=" << exp
             << ", expected=" << expected << ", actual=" << actual << endl;
        return false;
      }
    }
  }
  return true;
}

// Preserve exact negative powers of two, overflow reporting and both
// rounding directions when native division discards low bits.
template <typename Type>
bool
test_shifts() {
  const Type min = std::numeric_limits<Type>::min();
  const Type max = std::numeric_limits<Type>::max();
  const unsigned int exp
    = static_cast<unsigned int>(std::numeric_limits<Type>::digits);
  Type to;
  return mul_2exp_assign_r(to, Type(-1), exp, ROUND_DOWN) == V_EQ
    && to == min
    && mul_2exp_assign_r(to, Type(1), exp, ROUND_DOWN) == V_GT_SUP
    && to == max
    && mul_2exp_assign_r(to, min, 0, ROUND_DOWN) == V_EQ
    && to == min
    && div_2exp_assign_r(to, min, exp, ROUND_DOWN) == V_EQ
    && to == -1
    && div_2exp_assign_r(to, max, exp, ROUND_DOWN) == V_GT
    && to == 0
    && div_2exp_assign_r(to, Type(-1), 1, ROUND_DOWN) == V_GT
    && to == -1
    && div_2exp_assign_r(to, Type(-1), 1, ROUND_UP) == V_LT
    && to == 0;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test_modulo<signed char>);
  DO_TEST(test_modulo<short>);
  DO_TEST(test_modulo<int>);
  DO_TEST(test_modulo<long>);
  DO_TEST(test_modulo<long long>);
  DO_TEST(test_shifts<signed char>);
  DO_TEST(test_shifts<short>);
  DO_TEST(test_shifts<int>);
  DO_TEST(test_shifts<long>);
  DO_TEST(test_shifts<long long>);
END_MAIN
