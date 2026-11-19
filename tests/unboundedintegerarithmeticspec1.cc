/* Unbounded integer named arithmetic tests.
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
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000514
  @verifies PPL-SPEC-000515
  @verifies PPL-SPEC-000516
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000514
  @verifies PPL-SPEC-000515
  @verifies PPL-SPEC-000516
*/
struct Division {
  mpz_class quotient;
  mpz_class remainder;
};

/*!
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000514
  @verifies PPL-SPEC-000515
  @verifies PPL-SPEC-000516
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
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000515
*/
mpz_class
rounded_quotient(const mpz_class& numerator, const mpz_class& denominator,
                 Rounding_Dir direction, bool delegated_ceiling) {
  const Division divided(long_division(numerator, denominator));
  mpz_class result(divided.quotient);
  if (divided.remainder == 0) {
    return result;
  }
  const bool negative = (numerator < 0) != (denominator < 0);
  if (round_down(direction) && negative) {
    --result;
  } else if ((round_up(direction) ||
              (round_ignore(direction) && delegated_ceiling)) &&
             !negative) {
    ++result;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000515
*/
Result
exactness_status() {
#ifdef NDEBUG
  return V_LGE;
#else
  return V_EQ;
#endif
}

/*!
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000515
*/
Result
quotient_status(const Division& divided, Rounding_Dir direction,
                bool delegated_ceiling) {
  if (round_not_needed(direction)) {
    return exactness_status();
  }
  if (round_ignore(direction)) {
    return delegated_ceiling ? V_LE : V_LGE;
  }
  if (round_strict_relation(direction)) {
    return divided.remainder == 0  ? V_EQ
           : round_down(direction) ? V_GT
                                   : V_LT;
  }
  return round_down(direction) ? V_GE : V_LE;
}

/*!
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000514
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
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000515
  @verifies PPL-SPEC-000516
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
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000514
*/
Result
exact_binary(unsigned operation, mpz_class& output, const mpz_class& x,
             const mpz_class& y, Rounding_Dir direction) {
  switch (operation) {
  case 0:
    return add_assign_r(output, x, y, direction);
  case 1:
    return sub_assign_r(output, x, y, direction);
  default:
    return mul_assign_r(output, x, y, direction);
  }
}

/*!
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000515
  @verifies PPL-SPEC-000516
*/
Result
exact_unary(unsigned operation, mpz_class& output, const mpz_class& source,
            Rounding_Dir direction) {
  switch (operation) {
  case 0:
    return neg_assign_r(output, source, direction);
  case 1:
    return abs_assign_r(output, source, direction);
  case 2:
    return floor_assign_r(output, source, direction);
  case 3:
    return ceil_assign_r(output, source, direction);
  default:
    return trunc_assign_r(output, source, direction);
  }
}

/*! @verifies PPL-SPEC-000511 Checks literal exact arithmetic, integer unary
    assignments, all eight requests, aliases and coefficient independence. */
bool
exact_arithmetic() {
  for (long x : {-23L, -7L, 0L, 7L, 23L}) {
    for (long y : {-23L, -7L, 0L, 7L, 23L}) {
      const long answers[] = {x + y, x - y, x * y};
      for (Rounding_Dir direction : directions) {
        for (unsigned operation = 0; operation != 3; ++operation) {
          if (!binary_cases(
                mpz_class(x), mpz_class(y), mpz_class(answers[operation]),
                V_EQ,
                [&](mpz_class& to, const mpz_class& a, const mpz_class& b) {
                  return exact_binary(operation, to, a, b, direction);
                })) {
            return false;
          }
        }
      }
    }
  }
  const char* literals[] = {
    "0", "23", "-23", "100000000000000000000000000000000000000000000000003",
    "-100000000000000000000000000000000000000000000000003"};
  for (const char* literal : literals) {
    const mpz_class source(literal);
    const mpz_class expected[] = {-source, source < 0 ? -source : source,
                                  source, source, source};
    for (Rounding_Dir direction : directions) {
      for (unsigned operation = 0; operation != 5; ++operation) {
        if (!unary_cases(source, expected[operation], V_EQ,
                         [&](mpz_class& to, const mpz_class& from) {
                           return exact_unary(operation, to, from, direction);
                         })) {
          return false;
        }
      }
    }
  }

  struct Literal {
    const char* x;
    const char* y;
    const char* answers[3];
  };

  const Literal large[] = {
    {"100000000000000000000000000000000000000000000000003",
     "-1000000000000000000000000000000000000000000007",
     {"99998999999999999999999999999999999999999999999996",
      "100001000000000000000000000000000000000000000000010",
      "-100000000000000000000000000000000000000000000700003000000000000000000000000000000000000000000021"}},
    {"-100000000000000000000000000000000000000000000000003",
     "-100000000000000000000000000000000000000000000000003",
     {"-200000000000000000000000000000000000000000000000006", "0",
      "10000000000000000000000000000000000000000000000000600000000000000000000000000000000000000000000000009"}},
    {"100000000000000000000000000000000000000000000000003",
     "100000000000000000000000000000000000000000000000003",
     {"200000000000000000000000000000000000000000000000006", "0",
      "10000000000000000000000000000000000000000000000000600000000000000000000000000000000000000000000000009"}},
  };
  for (const Literal& literal : large) {
    for (Rounding_Dir direction : directions) {
      for (unsigned operation = 0; operation != 3; ++operation) {
        if (!binary_cases(
              mpz_class(literal.x), mpz_class(literal.y),
              mpz_class(literal.answers[operation]), V_EQ,
              [&](mpz_class& to, const mpz_class& a, const mpz_class& b) {
                return exact_binary(operation, to, a, b, direction);
              })) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000512 Checks entry-value accumulation with all
    permitted source/accumulator aliases and every rounding request. */
bool
product_accumulation() {
  for (Rounding_Dir direction : directions) {
    for (bool subtract : {false, true}) {
      auto operation = [&](mpz_class& to, const mpz_class& x,
                           const mpz_class& y) {
        return subtract ? sub_mul_assign_r(to, x, y, direction)
                        : add_mul_assign_r(to, x, y, direction);
      };
      const int sign = subtract ? -1 : 1;
      const mpz_class x(7), y(-2);
      mpz_class value(3);
      if (operation(value, x, y) != V_EQ || value != 3 + sign * (-14) ||
          x != 7 || y != -2) {
        return false;
      }
      value = x;
      if (operation(value, value, y) != V_EQ || value != 7 + sign * (-14)) {
        return false;
      }
      value = y;
      if (operation(value, x, value) != V_EQ || value != -2 + sign * (-14)) {
        return false;
      }
      value = 3;
      if (operation(value, x, x) != V_EQ || value != 3 + sign * 49) {
        return false;
      }
      value = 7;
      if (operation(value, value, value) != V_EQ || value != 7 + sign * 49) {
        return false;
      }
      const mpz_class huge(
        "100000000000000000000000000000000000000000000000003");
      value = 11;
      const mpz_class expected(
        subtract
          ? "-10000000000000000000000000000000000000000000000000600000000000000000000000000000000000000000000000009"
          : "10000000000000000000000000000000000000000000000000600000000000000000000000000000000000000000000000009");
      if (operation(value, huge, huge) != V_EQ || value != expected + 11) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000514
*/
std::vector<std::array<mpz_class, 2>>
division_sources() {
  std::vector<std::array<mpz_class, 2>> sources;
  for (long x : {-23L, -8L, -7L, 0L, 7L, 8L, 23L}) {
    for (long y : {-7L, -2L, -1L, 1L, 2L, 7L}) {
      sources.push_back({mpz_class(x), mpz_class(y)});
    }
  }
  const mpz_class large(
    "100000000000000000000000000000000000000000000000003");
  const mpz_class divisor("1000000000000000000000000007");
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      sources.push_back({large * sx, divisor * sy});
      sources.push_back({large * sx, large * sy});
    }
  }
  return sources;
}

/*! @verifies PPL-SPEC-000513 Checks independent floor/ceiling quotients,
    directed exactness before aliased writes and explicit delegated ceiling.
 */
bool
directed_division() {
  const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};
  for (const auto& source : division_sources()) {
    const Division divided(long_division(source[0], source[1]));
    for (Rounding_Dir direction : requests) {
      const mpz_class expected(
        rounded_quotient(source[0], source[1], direction, true));
      if (!binary_cases(
            source[0], source[1], expected,
            quotient_status(divided, direction, true),
            [&](mpz_class& to, const mpz_class& x, const mpz_class& y) {
              return div_assign_r(to, x, y, direction);
            })) {
        return false;
      }
    }
    if (divided.remainder == 0 &&
        !binary_cases(
          source[0], source[1], divided.quotient, exactness_status(),
          [&](mpz_class& to, const mpz_class& x, const mpz_class& y) {
            return div_assign_r(to, x, y, ROUND_NOT_NEEDED);
          })) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000514 Checks exact truncated quotient/remainder,
    independent reconstruction, every source sign and all eight requests. */
bool
truncated_division() {
  for (const auto& source : division_sources()) {
    const Division divided(long_division(source[0], source[1]));
    if (source[0] != divided.quotient * source[1] + divided.remainder ||
        abs(divided.remainder) >= abs(source[1]) ||
        (divided.remainder != 0 &&
         (divided.remainder < 0) != (source[0] < 0))) {
      return false;
    }
    for (Rounding_Dir direction : directions) {
      if (!binary_cases(
            source[0], source[1], divided.quotient, V_EQ,
            [&](mpz_class& to, const mpz_class& x, const mpz_class& y) {
              return idiv_assign_r(to, x, y, direction);
            }) ||
          !binary_cases(
            source[0], source[1], divided.remainder, V_EQ,
            [&](mpz_class& to, const mpz_class& x, const mpz_class& y) {
              return rem_assign_r(to, x, y, direction);
            })) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000515 Checks unrestricted dyadic exponents, exact
    arithmetic, directed division and delegated truncation with aliases. */
bool
powers_of_two() {
  const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};
  for (unsigned exponent : {0U, 1U, 7U, 8U, 31U, 32U, 63U, 64U, 130U, 255U}) {
    const mpz_class power(mpz_class(1) << exponent);
    for (long entry : {-95L, -8L, 0L, 8L, 95L}) {
      const mpz_class source(entry);
      const mpz_class expected[] = {source + power, source - power,
                                    source * power};
      for (Rounding_Dir direction : directions) {
        for (unsigned operation = 0; operation != 3; ++operation) {
          if (!unary_cases(
                source, expected[operation], V_EQ,
                [&](mpz_class& to, const mpz_class& from) {
                  switch (operation) {
                  case 0:
                    return add_2exp_assign_r(to, from, exponent, direction);
                  case 1:
                    return sub_2exp_assign_r(to, from, exponent, direction);
                  default:
                    return mul_2exp_assign_r(to, from, exponent, direction);
                  }
                })) {
            return false;
          }
        }
      }
      const Division divided(long_division(source, power));
      for (Rounding_Dir direction : requests) {
        if (!unary_cases(
              source, rounded_quotient(source, power, direction, false),
              quotient_status(divided, direction, false),
              [&](mpz_class& to, const mpz_class& from) {
                return div_2exp_assign_r(to, from, exponent, direction);
              })) {
          return false;
        }
      }
      if (divided.remainder == 0 &&
          !unary_cases(source, divided.quotient, exactness_status(),
                       [&](mpz_class& to, const mpz_class& from) {
                         return div_2exp_assign_r(to, from, exponent,
                                                  ROUND_NOT_NEEDED);
                       })) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000516 Checks independent congruence/interval
   witnesses, both half-modulus endpoints, exponent zero, large powers and
   aliases. */
bool
modular_residues() {
  for (unsigned exponent : {0U, 1U, 7U, 8U, 31U, 32U, 63U, 64U, 130U, 255U}) {
    const mpz_class power(mpz_class(1) << exponent), half(power >> 1);
    const std::vector<mpz_class> sources{
      mpz_class(0), mpz_class(95), mpz_class(-95), power,    -power,
      half,         -half,         half - 1,       half + 1, -half - 1,
      -half + 1,    power * 5 + 7, -power * 5 - 7};
    for (const mpz_class& source : sources) {
      const Division divided(long_division(source, power));
      mpz_class nonnegative(divided.remainder);
      if (nonnegative < 0) {
        nonnegative += power;
      }
      mpz_class centered(nonnegative);
      if (exponent != 0 && centered >= half) {
        centered -= power;
      }
      if (exponent == 0) {
        centered = 0;
      }
      for (Rounding_Dir direction : directions) {
        if (!unary_cases(source, centered, V_EQ,
                         [&](mpz_class& to, const mpz_class& from) {
                           return smod_2exp_assign_r(to, from, exponent,
                                                     direction);
                         }) ||
            !unary_cases(source, nonnegative, V_EQ,
                         [&](mpz_class& to, const mpz_class& from) {
                           return umod_2exp_assign_r(to, from, exponent,
                                                     direction);
                         })) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000513 Checks strict delegated ceiling division and
    exactness requests with independent signs, operand aliases and borrowed
   cells. */
bool
strict_delegated_unbounded_division() {
  for (long x : {-8L, -7L, 0L, 7L, 8L}) {
    for (long y : {-3L, -2L, 2L, 3L}) {
      const mpz_class numerator(x), denominator(y);
      const Division divided(long_division(numerator, denominator));
      mpz_class ceiling(divided.quotient);
      if (divided.remainder != 0 && ((x < 0) == (y < 0))) {
        ++ceiling;
      }
      for (Rounding_Dir direction :
           {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION,
            ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
        if (round_not_needed(direction) && divided.remainder != 0) {
          continue;
        }
        const Result status = !round_strict_relation(direction) ? V_LE
                              : divided.remainder == 0          ? V_EQ
                                                                : V_LT;
        if (!binary_cases(
              numerator, denominator, ceiling, status,
              [&](mpz_class& to, const mpz_class& a, const mpz_class& b) {
                return div_assign_r(to, a, b, direction);
              })) {
          return false;
        }
      }
    }
  }
  for (bool denominator_alias : {false, true}) {
    mpq_class owner = denominator_alias ? mpq_class(8, 5) : mpq_class(7, 2);
    owner.canonicalize();
    mpz_class& destination =
      denominator_alias ? owner.get_den() : owner.get_num();
    const Result status =
      div_assign_r(destination, owner.get_num(), owner.get_den(),
                   ROUND_IGNORE | ROUND_STRICT_RELATION);
    const bool good =
      status == V_LT && destination == (denominator_alias ? 2 : 4);
    owner.canonicalize();
    if (!good) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000515 Checks strict truncating dyadic division against
    exact integer residuals, including in-place negative and divisible inputs.
 */
bool
strict_delegated_unbounded_power_division() {
  for (long x : {-8L, -7L, 0L, 7L, 8L}) {
    for (unsigned exponent : {0U, 1U, 3U, 65U}) {
      const mpz_class source(x), denominator(mpz_class(1) << exponent);
      const Division divided(long_division(source, denominator));
      for (Rounding_Dir direction :
           {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION,
            ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
        if (round_not_needed(direction) && divided.remainder != 0) {
          continue;
        }
        const Result status = !round_strict_relation(direction) ? V_LGE
                              : divided.remainder == 0          ? V_EQ
                              : x < 0                           ? V_LT
                                                                : V_GT;
        if (!unary_cases(source, divided.quotient, status,
                         [&](mpz_class& to, const mpz_class& from) {
                           return div_2exp_assign_r(to, from, exponent,
                                                    direction);
                         })) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Run the unboundedintegerarithmeticspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000514
  @verifies PPL-SPEC-000515
  @verifies PPL-SPEC-000516
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the unboundedintegerarithmeticspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-000514
  @verifies PPL-SPEC-000515
  @verifies PPL-SPEC-000516
*/
int
main() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return 1;
  }
  const Test tests[] = {
    {"exact_arithmetic", exact_arithmetic},
    {"product_accumulation", product_accumulation},
    {"directed_division", directed_division},
    {"truncated_division", truncated_division},
    {"powers_of_two", powers_of_two},
    {"modular_residues", modular_residues},

    {"strict_delegated_unbounded_division",
     strict_delegated_unbounded_division},
    {"strict_delegated_unbounded_power_division",
     strict_delegated_unbounded_power_division},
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
