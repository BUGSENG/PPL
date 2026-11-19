/* Native overflow primitive mathematical-oracle tests.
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

#include "Integer_Overflow.hh"
#include "ppl-config.h"
#include <array>
#include <cstdint>
#include <cstdio>
#include <gmpxx.h>
#include <limits>
#include <type_traits>
#include <vector>
namespace O = Parma_Polyhedra_Library::Checked::Integer_Overflow;
/* @verifies PPL-SPEC-001663 */
static std::uint64_t checks = 0;
/* @verifies PPL-SPEC-001663 */
static std::uint64_t random_value = 0x87295b4e6d123ac9ULL;
/* @verifies PPL-SPEC-001663 */
static std::uint64_t
next() {
  random_value ^= random_value << 13;
  random_value ^= random_value >> 7;
  random_value ^= random_value << 17;
  return random_value;
}
/*! @verifies PPL-SPEC-001663 */
template <typename T>
bool
pair(T x, T y) {
  using U = std::make_unsigned_t<T>;
  for (unsigned op = 0; op != 3; ++op) {
    T expected;
    bool overflow;
    auto integer = [](T v) {
      using Unsigned_Value = std::make_unsigned_t<T>;
      const bool negative = std::is_signed_v<T> && v < T(0);
      Unsigned_Value magnitude = negative ? Unsigned_Value(Unsigned_Value(0) - Unsigned_Value(v)) : Unsigned_Value(v);
      mpz_class z;
      mpz_import(z.get_mpz_t(), 1, 1, sizeof(Unsigned_Value), 0, 0, &magnitude);
      return negative ? mpz_class(-z) : z;
    };
    const mpz_class a = integer(x), b = integer(y);
    mpz_class value;
    if (op == 0)
      value = a + b;
    else if (op == 1)
      value = a - b;
    else
      value = a * b;
    overflow = value < integer((std::numeric_limits<T>::min)()) ||
               value > integer((std::numeric_limits<T>::max)());
    const unsigned bits = unsigned(sizeof(T) * CHAR_BIT);
    mpz_fdiv_r_2exp(value.get_mpz_t(), value.get_mpz_t(), bits);
    U low = 0;
    mpz_export(&low, nullptr, -1, sizeof(U), 0, 0, value.get_mpz_t());
    expected = static_cast<T>(low);
    for (bool portable : {false, true}) {
      T out = T(7);
      const bool actual =
          op == 0 ? (portable ? O::portable_add(x, y, out) : O::add(x, y, out))
          : op == 1
              ? (portable ? O::portable_sub(x, y, out) : O::sub(x, y, out))
              : (portable ? O::portable_mul(x, y, out) : O::mul(x, y, out));
      if (actual != overflow || out != expected) {
        std::fprintf(
            stderr,
            "primitive mismatch bits%u signed%u op%u portable%u x%llu y%llu\n",
            unsigned(sizeof(T) * 8), unsigned(std::is_signed_v<T>), op,
            unsigned(portable), static_cast<unsigned long long>(static_cast<U>(x)),
            static_cast<unsigned long long>(static_cast<U>(y)));
        return false;
      }
      T alias = x;
      const bool alias_overflow =
          op == 0   ? (portable ? O::portable_add(alias, y, alias)
                                : O::add(alias, y, alias))
          : op == 1 ? (portable ? O::portable_sub(alias, y, alias)
                                : O::sub(alias, y, alias))
                    : (portable ? O::portable_mul(alias, y, alias)
                                : O::mul(alias, y, alias));
      if (alias_overflow != overflow || alias != expected)
        return false;
      alias = y;
      const bool second = op == 0 ? (portable ? O::portable_add(x, alias, alias)
                                              : O::add(x, alias, alias))
                          : op == 1
                              ? (portable ? O::portable_sub(x, alias, alias)
                                          : O::sub(x, alias, alias))
                              : (portable ? O::portable_mul(x, alias, alias)
                                          : O::mul(x, alias, alias));
      if (second != overflow || alias != expected)
        return false;
      ++checks;
    }
  }
  return true;
}
/* @verifies PPL-SPEC-001663 */
template <typename T>
bool
type() {
  using U = std::make_unsigned_t<T>;
  if constexpr (sizeof(T) == 1) {
    for (unsigned x = 0; x != 256; ++x)
      for (unsigned y = 0; y != 256; ++y)
        if (!pair(static_cast<T>(x), static_cast<T>(y)))
          return false;
  }
  std::vector<T> values{T(0),
                        T(1),
                        T(2),
                        T(7),
                        (std::numeric_limits<T>::min)(),
                        T((std::numeric_limits<T>::min)() + 1),
                        (std::numeric_limits<T>::max)(),
                        T((std::numeric_limits<T>::max)() - 1),
                        T((std::numeric_limits<T>::max)() / 2)};
  if constexpr (std::is_signed_v<T>) {
    values.push_back(T(-1));
    values.push_back(T(-2));
    values.push_back(T(-7));
    values.push_back(T((std::numeric_limits<T>::min)() / 2));
  }
  for (const T x : values)
    for (const T y : values)
      if (!pair(x, y))
        return false;
  for (unsigned n = 0; n != 40000; ++n)
    if (!pair(static_cast<T>(static_cast<U>(next())),
              static_cast<T>(static_cast<U>(next()))))
      return false;
  return true;
}
/*!
  \brief Supplies deterministic native pairs and exact wider/integer controls
  for the overflow primitive truth value and wrapped destination bits.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001663
*/
constexpr bool
constants() {
  signed char out{};
  return !O::add<signed char>(50, 60, out) && out == 110 &&
         O::add<signed char>(127, 1, out) && out == -128 &&
         O::sub<signed char>(-128, 1, out) && out == 127 &&
         O::mul<signed char>(-128, -1, out) && out == -128;
}
static_assert(constants());
/*!
  \brief Run the integeroverflowspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001663
*/
int
main() {
  const bool ok = type<char>() && type<signed char>() &&
                  type<unsigned char>() && type<short>() &&
                  type<unsigned short>() && type<int>() && type<unsigned>() &&
                  type<long>() && type<unsigned long>() && type<long long>() &&
                  type<unsigned long long>();
  std::printf("checks %llu result %s builtins %d%d%d char_signed %d\n",
              static_cast<unsigned long long>(checks), ok ? "PASS" : "FAIL",
              PPL_HAVE_BUILTIN_ADD_OVERFLOW, PPL_HAVE_BUILTIN_SUB_OVERFLOW,
              PPL_HAVE_BUILTIN_MUL_OVERFLOW, std::is_signed_v<char>);
  return !ok;
}
