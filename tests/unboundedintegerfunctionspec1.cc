/* Unbounded integer divisor and square-root tests.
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
#include "Checked_Number_defs.hh"
#include <array>
#include <cfenv>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000517
  @verifies PPL-SPEC-000518
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000517
  @verifies PPL-SPEC-000518
*/
struct Division {
  mpz_class quotient;
  mpz_class remainder;
};

/*!
  @verifies PPL-SPEC-000517
  @verifies PPL-SPEC-000518
*/
Division
long_division(const mpz_class& numerator, const mpz_class& denominator) {
  const mpz_class divisor(denominator < 0 ? -denominator : denominator);
  mpz_class remainder(numerator < 0 ? -numerator : numerator), quotient(0);
  const long shift =
    static_cast<long>(mpz_sizeinbase(remainder.get_mpz_t(), 2)) -
    static_cast<long>(mpz_sizeinbase(divisor.get_mpz_t(), 2));
  for (long bit = shift; bit >= 0; --bit) {
    const mpz_class trial(divisor << bit);
    if (remainder >= trial) {
      remainder -= trial;
      quotient += mpz_class(1) << bit;
    }
  }
  if ((numerator < 0) != (denominator < 0)) {
    quotient = -quotient;
  }
  if (numerator < 0) {
    remainder = -remainder;
  }
  return {quotient, remainder};
}

/*!
  @verifies PPL-SPEC-000517
*/
template <typename Function>
bool
binary_cases(const mpz_class& x, const mpz_class& y,
             const mpz_class& expected, Result expected_status,
             Function function) {
  const int hardware = std::fegetround();
  const mpz_class old_x(x), old_y(y);
  mpz_class output(17);
  if (function(output, x, y) != expected_status || output != expected ||
      x != old_x || y != old_y || std::fegetround() != hardware) {
    return false;
  }
  output = x;
  if (function(output, output, y) != expected_status || output != expected ||
      y != old_y || std::fegetround() != hardware) {
    return false;
  }
  output = y;
  if (function(output, x, output) != expected_status || output != expected ||
      x != old_x || std::fegetround() != hardware) {
    return false;
  }
  if (x == y) {
    output = x;
    if (function(output, output, output) != expected_status ||
        output != expected) {
      return false;
    }
  }
  return x == old_x && y == old_y && std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000519
*/
template <typename Function>
bool
unary_cases(const mpz_class& source, const mpz_class& expected,
            Result expected_status, Function function) {
  const int hardware = std::fegetround();
  const mpz_class old(source);
  mpz_class output(17);
  if (function(output, source) != expected_status || output != expected ||
      source != old || std::fegetround() != hardware) {
    return false;
  }
  output = source;
  return function(output, output) == expected_status && output == expected &&
         source == old && std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000517
  @verifies PPL-SPEC-000518
*/
mpz_class
independent_gcd(mpz_class x, mpz_class y) {
  if (x < 0) {
    x = -x;
  }
  if (y < 0) {
    y = -y;
  }
  while (y != 0) {
    const Division divided(long_division(x, y));
    x = y;
    y = divided.remainder;
  }
  return x;
}

/*!
  @verifies PPL-SPEC-000517
  @verifies PPL-SPEC-000518
*/
std::vector<mpz_class>
sources() {
  return {mpz_class(-30),
          mpz_class(-23),
          mpz_class(-12),
          mpz_class(-1),
          mpz_class(0),
          mpz_class(1),
          mpz_class(12),
          mpz_class(23),
          mpz_class(30),
          mpz_class("100000000000000000000000000000000000000000000000003"),
          mpz_class("-100000000000000000000000000000000000000000000000003"),
          mpz_class("1000000000000000000000000007")};
}

/*! @verifies PPL-SPEC-000517 Checks an independent Euclidean oracle, zero
    and sign conventions, large values, aliases and all eight requests. */
bool
common_divisors_and_multiples() {
  for (const mpz_class& x : sources()) {
    for (const mpz_class& y : sources()) {
      const mpz_class gcd(independent_gcd(x, y));
      mpz_class lcm(0);
      if (x != 0 && y != 0) {
        lcm = long_division(x, gcd).quotient * y;
        if (lcm < 0) {
          lcm = -lcm;
        }
      }
      for (Rounding_Dir direction : directions) {
        if (!binary_cases(
              x, y, gcd, V_EQ,
              [&](mpz_class& to, const mpz_class& a, const mpz_class& b) {
                return gcd_assign_r(to, a, b, direction);
              }) ||
            !binary_cases(
              x, y, lcm, V_EQ,
              [&](mpz_class& to, const mpz_class& a, const mpz_class& b) {
                return lcm_assign_r(to, a, b, direction);
              })) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000518 Checks exact Bezout reconstruction against an
    independent gcd, shared inputs, all sign/zero combinations and requests.
 */
bool
bezout_coefficients() {
  for (const mpz_class& x : sources()) {
    for (const mpz_class& y : sources()) {
      const mpz_class old_x(x), old_y(y), expected(independent_gcd(x, y));
      for (Rounding_Dir direction : directions) {
        const int hardware = std::fegetround();
        mpz_class gcd(17), s(19), t(23);
        if (gcdext_assign_r(gcd, s, t, x, y, direction) != V_EQ ||
            gcd != expected || x * s + y * t != gcd || x != old_x ||
            y != old_y || std::fegetround() != hardware) {
          return false;
        }
        if (x == y) {
          gcd = 17;
          s = 19;
          t = 23;
          if (gcdext_assign_r(gcd, s, t, x, x, direction) != V_EQ ||
              gcd != expected || x * s + x * t != gcd || x != old_x) {
            return false;
          }
        }
        gcd = 29;
        s = 31;
        t = 37;
        if (x != old_x || y != old_y) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000519
*/
mpz_class
floor_root(const mpz_class& source) {
  mpz_class lower(0);
  mpz_class upper(mpz_class(1)
                  << ((mpz_sizeinbase(source.get_mpz_t(), 2) + 1) / 2));
  while (upper - lower > 1) {
    const mpz_class middle((lower + upper) >> 1);
    if (middle * middle <= source) {
      lower = middle;
    } else {
      upper = middle;
    }
  }
  return lower;
}

/*! @verifies PPL-SPEC-000519 Checks independent bisection, squared bounds,
    perfect-square neighbors, directed/delegated/exactness cases and aliases.
 */
bool
integer_square_roots() {
  std::vector<mpz_class> inputs;
  for (unsigned i = 0; i != 40; ++i) {
    inputs.push_back(mpz_class(i));
  }
  const mpz_class large(
    "100000000000000000000000000000000000000000000000003");
  inputs.push_back(large * large - 1);
  inputs.push_back(large * large);
  inputs.push_back(large * large + 1);
  inputs.push_back(mpz_class(1) << 511);
  const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};
  for (const mpz_class& input : inputs) {
    const mpz_class root(floor_root(input));
    const bool perfect = root * root == input;
    if (root * root > input || (root + 1) * (root + 1) <= input) {
      return false;
    }
    for (Rounding_Dir direction : requests) {
      const mpz_class expected(root +
                               (round_up(direction) && !perfect ? 1 : 0));
      const Result status = round_ignore(direction) ? V_GE
                            : perfect               ? V_EQ
                            : round_down(direction) ? V_GT
                                                    : V_LT;
      if (!unary_cases(input, expected, status,
                       [&](mpz_class& to, const mpz_class& from) {
                         return sqrt_assign_r(to, from, direction);
                       })) {
        return false;
      }
    }
    if (perfect) {
#ifdef NDEBUG
      const Result status = V_GE;
#else
      const Result status = V_EQ;
#endif
      if (!unary_cases(input, root, status,
                       [&](mpz_class& to, const mpz_class& from) {
                         return sqrt_assign_r(to, from, ROUND_NOT_NEEDED);
                       })) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000519 Checks strict delegated integer roots and exact
    no-rounding-needed inputs using independent squared bounds and aliases. */
bool
strict_delegated_unbounded_square_roots() {
  for (const mpz_class& input :
       {mpz_class(0), mpz_class(1), mpz_class(8), mpz_class(9), mpz_class(10),
        mpz_class("100000000000000000000000000000003")}) {
    const mpz_class root(floor_root(input));
    const bool exact = root * root == input;
    if (root * root > input || (root + 1) * (root + 1) <= input) {
      return false;
    }
    for (Rounding_Dir direction :
         {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION,
          ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
      if (round_not_needed(direction) && !exact) {
        continue;
      }
      const Result status = !round_strict_relation(direction) ? V_GE
                            : exact                           ? V_EQ
                                                              : V_GT;
      if (!unary_cases(input, root, status,
                       [&](mpz_class& to, const mpz_class& from) {
                         return sqrt_assign_r(to, from, direction);
                       })) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Run the unboundedintegerfunctionspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000517
  @verifies PPL-SPEC-000518
  @verifies PPL-SPEC-000519
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the unboundedintegerfunctionspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000517
  @verifies PPL-SPEC-000518
  @verifies PPL-SPEC-000519
*/
int
main() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return 1;
  }
  const Test tests[] = {
    {"common_divisors_and_multiples", common_divisors_and_multiples},
    {"bezout_coefficients", bezout_coefficients},
    {"integer_square_roots", integer_square_roots},

    {"strict_delegated_unbounded_square_roots",
     strict_delegated_unbounded_square_roots},
  };
  bool all_succeeded = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (const Test& test : tests) {
      bool succeeded = false;
      try {
        succeeded = test.function();
      } catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
      } catch (...) {
        std::cerr << test.name << ": unexpected exception\n";
      }
      if (!succeeded || std::fegetround() != mode) {
        std::cerr << test.name << ": failed in hardware mode " << mode
                  << '\n';
        all_succeeded = false;
      }
    }
  }
  std::fesetenv(&saved);
  return all_succeeded ? 0 : 1;
}
