/* Integral coefficient helper tests.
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
#include "Coefficient_defs.hh"
#include "math_utilities_defs.hh"
#include <array>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Support and run the coefficient value and lifetime controls.
  @verifies PPL-SPEC-000046
  @verifies PPL-SPEC-000047
*/
class Coefficient_Constants {
public:
  /*!
    \brief Support and run the coefficient value and lifetime controls.
    @verifies PPL-SPEC-000046
    @verifies PPL-SPEC-000047
  */
  Coefficient_Constants() {
    Coefficient_constants_initialize();
  }

  /*!
    \brief Support and run the coefficient value and lifetime controls.
    @verifies PPL-SPEC-000046
    @verifies PPL-SPEC-000047
  */
  ~Coefficient_Constants() {
    Coefficient_constants_finalize();
  }

  /*!
    \brief Support and run the coefficient value and lifetime controls.
    @verifies PPL-SPEC-000046
    @verifies PPL-SPEC-000047
  */
  Coefficient_Constants(const Coefficient_Constants&) = delete;
  /*!
    \brief Support and run the coefficient value and lifetime controls.
    \return Reference to this assigned control object.
    @verifies PPL-SPEC-000046
    @verifies PPL-SPEC-000047
  */
  Coefficient_Constants&
  operator=(const Coefficient_Constants&) = delete;
};

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
using Raw = typename std::remove_reference<
  decltype(std::declval<Coefficient&>().raw_value())>::type;
#endif

/*!
  @verifies PPL-SPEC-000055
  @verifies PPL-SPEC-000057
*/
mpz_class
exact_integer(const Coefficient& value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*!
  @verifies PPL-SPEC-000051
*/
int
sign_of(int value) {
  return (value > 0) - (value < 0);
}

/*!
  @verifies PPL-SPEC-000054
  @verifies PPL-SPEC-000055
  @verifies PPL-SPEC-000058
*/
int
small_gcd(int a, int b) {
  if (a < 0) {
    a = -a;
  }
  if (b < 0) {
    b = -b;
  }
  while (b != 0) {
    const int remainder = a % b;
    a = b;
    b = remainder;
  }
  return a;
}

/*! @verifies PPL-SPEC-000051 Checks raw-reference types and identity,
    in-range raw mutation, and sign/comparison values without subtraction. */
bool
representation_and_sign() {
  Coefficient value(-7);
  const Coefficient& constant = value;
#ifdef PPL_GMP_INTEGERS
  static_assert(std::is_same<decltype(raw_value(value)), mpz_class&>::value);
  static_assert(
    std::is_same<decltype(raw_value(constant)), const mpz_class&>::value);
  if (&raw_value(value) != &value || &raw_value(constant) != &constant) {
    return false;
  }
#else
  static_assert(std::is_same<decltype(raw_value(value)), Raw&>::value);
  static_assert(
    std::is_same<decltype(raw_value(constant)), const Raw&>::value);
  if (&raw_value(value) != &value.raw_value() ||
      &raw_value(constant) != &constant.raw_value()) {
    return false;
  }
#endif
  raw_value(value) = 11;
  if (value != 11 || &raw_value(value) != &raw_value(constant)) {
    return false;
  }
  constexpr int small[] = {-17, -1, 0, 1, 19};
  for (int a : small) {
    const Coefficient x(a);
    if (sgn(x) != sign_of(a)) {
      return false;
    }
    for (int b : small) {
      const Coefficient y(b);
      if (sign_of(cmp(x, y)) != sign_of(a - b) || x != a || y != b) {
        return false;
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient large("340282366920938463463374607431768211507");
  const Coefficient negative(-large);
  if (sgn(large) != 1 || sgn(negative) != -1 || cmp(large, negative) <= 0 ||
      cmp(negative, large) >= 0 || cmp(large, large) != 0) {
    return false;
  }
#else
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient high(std::numeric_limits<Raw>::max());
  if (sgn(low) != -1 || sgn(high) != 1 || cmp(low, high) >= 0 ||
      cmp(high, low) <= 0 || cmp(low, low) != 0) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000052 Checks both arities of sign assignments,
    explicit source/destination aliasing, and independent source preservation.
 */
bool
negation_and_absolute_value() {
  for (int a : {-19, -1, 0, 1, 23}) {
    const Coefficient source(a);
    const int magnitude = a < 0 ? -a : a;
    Coefficient output(17);
    neg_assign(output, source);
    if (output != -a || source != a) {
      return false;
    }
    abs_assign(output, source);
    if (output != magnitude || source != a) {
      return false;
    }
    output = source;
    neg_assign(output);
    if (output != -a) {
      return false;
    }
    output = source;
    abs_assign(output);
    if (output != magnitude) {
      return false;
    }
    output = source;
    neg_assign(output, output);
    if (output != -a) {
      return false;
    }
    output = source;
    abs_assign(output, output);
    if (output != magnitude) {
      return false;
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient source("-340282366920938463463374607431768211507");
  Coefficient output;
  neg_assign(output, source);
  if (output != -source) {
    return false;
  }
  abs_assign(output, output);
  if (output != -source || source >= 0) {
    return false;
  }
#else
  const Coefficient high(std::numeric_limits<Raw>::max());
  const Coefficient near_low(-std::numeric_limits<Raw>::max());
  Coefficient output;
  neg_assign(output, high);
  if (output != near_low) {
    return false;
  }
  abs_assign(output, near_low);
  if (output != high) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000053 Checks truncated remainders and exact
    quotients, both source aliases and the all-same nonzero case. */
bool
remainder_and_exact_division() {
  for (int a : {-19, -12, -1, 0, 1, 12, 19}) {
    for (int b : {-7, -3, -1, 1, 3, 7}) {
      const Coefficient x(a), y(b);
      Coefficient output(17);
      rem_assign(output, x, y);
      if (output != a % b || x != a || y != b) {
        return false;
      }
      output = x;
      rem_assign(output, output, y);
      if (output != a % b) {
        return false;
      }
      output = y;
      rem_assign(output, x, output);
      if (output != a % b) {
        return false;
      }
      if (a % b == 0) {
        output = 17;
        exact_div_assign(output, x, y);
        if (output != a / b || x != a || y != b) {
          return false;
        }
        output = x;
        exact_div_assign(output, output, y);
        if (output != a / b) {
          return false;
        }
        output = y;
        exact_div_assign(output, x, output);
        if (output != a / b) {
          return false;
        }
      }
    }
  }
  for (int a : {-7, 1, 11}) {
    Coefficient all(a);
    rem_assign(all, all, all);
    if (all != 0) {
      return false;
    }
    all = a;
    exact_div_assign(all, all, all);
    if (all != 1) {
      return false;
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient factor("340282366920938463463374607431768211507");
  const Coefficient dividend(-factor * 37);
  Coefficient output;
  exact_div_assign(output, dividend, factor);
  if (output != -37) {
    return false;
  }
  rem_assign(output, dividend, Coefficient(37));
  if (output != 0 || dividend != -factor * 37) {
    return false;
  }
#else
  const Coefficient low(std::numeric_limits<Raw>::min()), minus_one(-1);
  Coefficient output;
  rem_assign(output, low, minus_one);
  if (output != 0) {
    return false;
  }
  output = low;
  rem_assign(output, output, minus_one);
  if (output != 0) {
    return false;
  }
  output = minus_one;
  rem_assign(output, low, output);
  if (output != 0) {
    return false;
  }
  const Coefficient two(2);
  exact_div_assign(output, low, two);
  if (exact_integer(output) != exact_integer(low) / 2) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000054 Checks signed gcd/lcm, zero conventions,
    destination/input aliases and representable minimum-input results. */
bool
divisors_and_multiples() {
  for (int a : {-12, -7, -1, 0, 1, 7, 12}) {
    for (int b : {-10, -7, -1, 0, 1, 7, 10}) {
      const int g = small_gcd(a, b);
      const int l =
        (a == 0 || b == 0) ? 0 : (a / g * b < 0 ? -(a / g * b) : a / g * b);
      const Coefficient x(a), y(b);
      Coefficient output(17);
      gcd_assign(output, x, y);
      if (output != g || x != a || y != b) {
        return false;
      }
      output = x;
      gcd_assign(output, output, y);
      if (output != g) {
        return false;
      }
      output = y;
      gcd_assign(output, x, output);
      if (output != g) {
        return false;
      }
      lcm_assign(output, x, y);
      if (output != l || x != a || y != b) {
        return false;
      }
      output = x;
      lcm_assign(output, output, y);
      if (output != l) {
        return false;
      }
      output = y;
      lcm_assign(output, x, output);
      if (output != l) {
        return false;
      }
    }
    Coefficient same(a);
    gcd_assign(same, same, same);
    if (same != (a < 0 ? -a : a)) {
      return false;
    }
    same = a;
    lcm_assign(same, same, same);
    if (same != (a < 0 ? -a : a)) {
      return false;
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient factor("340282366920938463463374607431768211507");
  const Coefficient x(-factor * 21), y(factor * 15);
  Coefficient output;
  gcd_assign(output, x, y);
  if (output != factor * 3) {
    return false;
  }
  lcm_assign(output, x, y);
  if (output != factor * 105) {
    return false;
  }
#else
  const Coefficient low(std::numeric_limits<Raw>::min()), one(1), zero(0);
  Coefficient output;
  gcd_assign(output, low, one);
  if (output != 1) {
    return false;
  }
  gcd_assign(output, one, low);
  if (output != 1) {
    return false;
  }
  lcm_assign(output, low, zero);
  if (output != 0) {
    return false;
  }
  lcm_assign(output, zero, low);
  if (output != 0) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000055 Checks the Bezout identity with an unbounded
    oracle over exhaustive small signed operands and large GMP values. */
bool
extended_greatest_common_divisor() {
  for (int a = -12; a <= 12; ++a) {
    for (int b = -12; b <= 12; ++b) {
      const Coefficient x(a), y(b);
      Coefficient g(17), s(19), t(23);
      gcdext_assign(g, s, t, x, y);
      const mpz_class identity = a * exact_integer(s) + b * exact_integer(t);
      if (g != small_gcd(a, b) || identity != exact_integer(g) || x != a ||
          y != b) {
        return false;
      }
    }
  }
  const Coefficient same(-11);
  Coefficient g, s, t;
  gcdext_assign(g, s, t, same, same);
  if (g != 11 || -11 * exact_integer(s) - 11 * exact_integer(t) != 11) {
    return false;
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient a("-340282366920938463463374607431768211507");
  const Coefficient b("18446744073709551617");
  gcdext_assign(g, s, t, a, b);
  if (g < 0 || a * s + b * t != g) {
    return false;
  }
  Coefficient divisor;
  gcd_assign(divisor, a, b);
  if (g != divisor) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000056 Checks product accumulation/subtraction
    against entry values for every source/destination alias partition. */
bool
product_accumulation() {
  for (bool subtract : {false, true}) {
    Coefficient x(2), y(-3), z(4);
    const int direction = subtract ? -1 : 1;
    if (subtract) {
      sub_mul_assign(x, y, z);
    } else {
      add_mul_assign(x, y, z);
    }
    if (x != 2 + direction * -12 || y != -3 || z != 4) {
      return false;
    }
    x = -3;
    if (subtract) {
      sub_mul_assign(x, x, z);
    } else {
      add_mul_assign(x, x, z);
    }
    if (x != -3 + direction * -12 || z != 4) {
      return false;
    }
    x = 4;
    if (subtract) {
      sub_mul_assign(x, y, x);
    } else {
      add_mul_assign(x, y, x);
    }
    if (x != 4 + direction * -12 || y != -3) {
      return false;
    }
    x = 2;
    if (subtract) {
      sub_mul_assign(x, y, y);
    } else {
      add_mul_assign(x, y, y);
    }
    if (x != 2 + direction * 9 || y != -3) {
      return false;
    }
    x = -3;
    if (subtract) {
      sub_mul_assign(x, x, x);
    } else {
      add_mul_assign(x, x, x);
    }
    if (x != -3 + direction * 9) {
      return false;
    }
    x = -7;
    const Coefficient zero(0), positive(3);
    if (subtract) {
      sub_mul_assign(x, zero, positive);
    } else {
      add_mul_assign(x, zero, positive);
    }
    if (x != -7) {
      return false;
    }
    x = -12;
    if (subtract) {
      sub_mul_assign(x, y, z);
    } else {
      add_mul_assign(x, y, z);
    }
    if (x != -12 + direction * -12) {
      return false;
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient a("340282366920938463463374607431768211507");
  const Coefficient b("18446744073709551617");
  Coefficient output(-a);
  add_mul_assign(output, a, b);
  if (output != a * (b - 1)) {
    return false;
  }
  sub_mul_assign(output, a, b);
  if (output != -a) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000057
*/
bool
root_is_floor(const Coefficient& source) {
  Coefficient root;
  sqrt_assign(root, source);
  const mpz_class a = exact_integer(source), q = exact_integer(root);
  if (q < 0 || q * q > a || (q + 1) * (q + 1) <= a) {
    return false;
  }
  Coefficient alias(source);
  sqrt_assign(alias, alias);
  return alias == root && exact_integer(source) == a;
}

/*! @verifies PPL-SPEC-000057 Checks root inequalities using unbounded
    arithmetic, nonsquare neighbors, maximum bounded values and self-aliasing.
 */
bool
integer_square_roots() {
  for (int i = 0; i <= 127; ++i) {
    if (!root_is_floor(Coefficient(i))) {
      return false;
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient large("340282366920938463463374607431768211507");
  const Coefficient square(large * large);
  return root_is_floor(Coefficient(square - 1)) && root_is_floor(square) &&
         root_is_floor(Coefficient(square + 1));
#else
  return root_is_floor(Coefficient(std::numeric_limits<Raw>::max()));
#endif
}

/*! @verifies PPL-SPEC-000058 Checks reduced pairs and zero components,
    independent outputs and each permitted corresponding-source alias. */
bool
pair_normalization() {
  for (int a : {-12, -7, -1, 0, 1, 7, 12}) {
    for (int b : {-10, -7, -1, 0, 1, 7, 10}) {
      const int g = small_gcd(a, b);
      if (g == 0) {
        continue;
      }
      const Coefficient x(a), y(b);
      Coefficient nx(17), ny(19);
      normalize2(x, y, nx, ny);
      if (nx != a / g || ny != b / g || x != a || y != b) {
        return false;
      }
      nx = x;
      normalize2(nx, y, nx, ny);
      if (nx != a / g || ny != b / g || y != b) {
        return false;
      }
      ny = y;
      normalize2(x, ny, nx, ny);
      if (nx != a / g || ny != b / g || x != a) {
        return false;
      }
      nx = x;
      ny = y;
      normalize2(nx, ny, nx, ny);
      if (nx != a / g || ny != b / g) {
        return false;
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient factor("340282366920938463463374607431768211507");
  const Coefficient a(-factor * 21), b(factor * 15);
  Coefficient nx, ny;
  normalize2(a, b, nx, ny);
  if (nx != -7 || ny != 5) {
    return false;
  }
#else
  const Coefficient low(std::numeric_limits<Raw>::min()), one(1);
  Coefficient nx, ny;
  normalize2(low, one, nx, ny);
  if (nx != low || ny != 1) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000059 Checks parity, inverse pairs and extrema
    for signed operands, identity aliases and bounded range endpoints. */
bool
predicates_and_extrema() {
  for (int a = -17; a <= 17; ++a) {
    const Coefficient x(a);
    if (is_even(x) != (a % 2 == 0)) {
      return false;
    }
    for (int b = -17; b <= 17; ++b) {
      const Coefficient y(b);
      if (is_additive_inverse(x, y) != (a == -b) || x != a || y != b) {
        return false;
      }
      Coefficient output(x);
      min_assign(output, y);
      if (output != (a < b ? a : b)) {
        return false;
      }
      output = x;
      max_assign(output, y);
      if (output != (a > b ? a : b)) {
        return false;
      }
      output = x;
      min_assign(output, output);
      max_assign(output, output);
      if (output != a || x != a || y != b) {
        return false;
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient a("340282366920938463463374607431768211507");
  const Coefficient negative(-a), even(a + 1);
  if (is_even(a) || !is_even(even) || !is_additive_inverse(a, negative) ||
      is_additive_inverse(a, a)) {
    return false;
  }
#else
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient high(std::numeric_limits<Raw>::max());
  if (!is_even(low) || is_even(high) || is_additive_inverse(high, low)) {
    return false;
  }
#ifdef PPL_CHECKED_INTEGERS
  for (int peer : {-1, 0, 1}) {
    if (is_additive_inverse(low, Coefficient(peer))) {
      return false;
    }
  }
  if (is_additive_inverse(low, low) || is_additive_inverse(low, high)) {
    return false;
  }
#endif
  Coefficient output(high);
  min_assign(output, low);
  if (output != low) {
    return false;
  }
  max_assign(output, high);
  if (output != high) {
    return false;
  }
#endif
  return true;
}

#ifdef PPL_CHECKED_INTEGERS
template <typename Operation>
bool
reports_overflow(Coefficient& output, Operation operation) {
  try {
    operation();
  } catch (const std::overflow_error&) {
    output = 7;
    output += 1;
    return output == 8;
  } catch (...) {
    return false;
  }
  return false;
}

/*! @verifies PPL-SPEC-000052 Checks both checked MIN sign-operation failures.
    @verifies PPL-SPEC-000054 Checks gcd magnitude and lcm range failure.
    @verifies PPL-SPEC-000055 Checks each source-absolute-value failure path.
    @verifies PPL-SPEC-000056 Checks product and final-step overflows of
    both signs, including cancellation after an unrepresentable product.
    @verifies PPL-SPEC-000058 Checks checked normalization gcd overflow. */
bool
checked_helper_failures() {
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient high(std::numeric_limits<Raw>::max());
  const Coefficient zero(0), one(1), two(2);
  Coefficient output, s, t;
  if (!reports_overflow(output,
                        [&] {
                          neg_assign(output, low);
                        }) ||
      !reports_overflow(output, [&] {
        abs_assign(output, low);
      })) {
    return false;
  }
  output = low;
  if (!reports_overflow(output, [&] {
        neg_assign(output);
      })) {
    return false;
  }
  output = low;
  if (!reports_overflow(output,
                        [&] {
                          abs_assign(output);
                        }) ||
      !reports_overflow(output,
                        [&] {
                          gcd_assign(output, low, zero);
                        }) ||
      !reports_overflow(output,
                        [&] {
                          lcm_assign(output, high, two);
                        }) ||
      !reports_overflow(output,
                        [&] {
                          lcm_assign(output, low, one);
                        }) ||
      !reports_overflow(output,
                        [&] {
                          lcm_assign(output, one, low);
                        }) ||
      !reports_overflow(output,
                        [&] {
                          gcdext_assign(output, s, t, low, zero);
                        }) ||
      !reports_overflow(output,
                        [&] {
                          gcdext_assign(output, s, t, low, one);
                        }) ||
      !reports_overflow(output,
                        [&] {
                          gcdext_assign(output, s, t, one, low);
                        }) ||
      !reports_overflow(output, [&] {
        normalize2(low, zero, output, s);
      })) {
    return false;
  }
  s = 11;
  t = 13;
  if (s != 11 || t != 13) {
    return false;
  }
  for (bool subtract : {false, true}) {
    for (int destination : {-1, 0, 1}) {
      for (bool positive_product : {false, true}) {
        output = destination;
        if (!reports_overflow(output, [&] {
              const Coefficient& factor = positive_product ? high : low;
              if (subtract) {
                sub_mul_assign(output, factor, two);
              } else {
                add_mul_assign(output, factor, two);
              }
            })) {
          return false;
        }
      }
    }
    for (bool positive_overflow : {false, true}) {
      output = positive_overflow ? high : low;
      const Coefficient addend(positive_overflow ? 1 : -1);
      if (!reports_overflow(output, [&] {
            if (subtract) {
              Coefficient negated(addend);
              neg_assign(negated);
              sub_mul_assign(output, negated, one);
            } else {
              add_mul_assign(output, addend, one);
            }
          })) {
        return false;
      }
    }
  }
  return true;
}
#endif

/*!
  \brief Support and run the coefficient value and lifetime controls.
  @verifies PPL-SPEC-000046
  @verifies PPL-SPEC-000047
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Support and run the coefficient value and lifetime controls.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000046
  @verifies PPL-SPEC-000047
*/
int
main() {
  const Coefficient_Constants constants;
  const Test tests[] = {
    {"representation_and_sign", representation_and_sign},
    {"negation_and_absolute_value", negation_and_absolute_value},
    {"remainder_and_exact_division", remainder_and_exact_division},
    {"divisors_and_multiples", divisors_and_multiples},
    {"extended_greatest_common_divisor", extended_greatest_common_divisor},
    {"product_accumulation", product_accumulation},
    {"integer_square_roots", integer_square_roots},
    {"pair_normalization", pair_normalization},
    {"predicates_and_extrema", predicates_and_extrema},
#ifdef PPL_CHECKED_INTEGERS
    {"checked_helper_failures", checked_helper_failures},
#endif
  };
  bool all_succeeded = true;
  for (const Test& test : tests) {
    bool succeeded = false;
    try {
      succeeded = test.function();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    } catch (...) {
      std::cerr << test.name << ": unexpected exception\n";
    }
    if (!succeeded) {
      std::cerr << test.name << ": failed\n";
      all_succeeded = false;
    }
  }
  return all_succeeded ? 0 : 1;
}
