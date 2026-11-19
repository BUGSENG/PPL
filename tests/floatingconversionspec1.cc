/* Finite floating-point conversion tests.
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
#include "floatingtestoracle.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000205
*/
class Rounding_State {
public:
  /*! \brief
    Record the current C rounding mode, retaining the -1 failure sentinel.

    @verifies PPL-SPEC-000205
  */
  Rounding_State() : previous(std::fegetround()) {
  }

  /* @verifies PPL-SPEC-000201
     @verifies PPL-SPEC-000202
     @verifies PPL-SPEC-000203
     @verifies PPL-SPEC-000204
     @verifies PPL-SPEC-000205 */
  ~Rounding_State() {
    if (previous != -1) {
      std::fesetround(previous);
    }
  }

private:
  int previous;
};

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
const std::array<Rounding_Dir, 6> range_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
mpq_class
fraction(const mpz_class& numerator, const mpz_class& denominator) {
  mpq_class value;
  value.get_num() = numerator;
  value.get_den() = denominator;
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
mpq_class
exact_native(T source) {
  if (source == T(0)) {
    return mpq_class(0);
  }
  const bool negative = source < 0;
  int exponent;
  T remainder = std::frexp(negative ? -source : source, &exponent);
  const int precision = std::numeric_limits<T>::digits;
  mpz_class significand(0);
  for (int bit = 0; bit != precision; ++bit) {
    remainder *= T(2);
    significand <<= 1;
    if (remainder >= T(1)) {
      ++significand;
      remainder -= T(1);
    }
  }
  if (negative) {
    significand = -significand;
  }
  const int power = exponent - precision;
  if (power >= 0) {
    return fraction(mpz_class(significand << power), mpz_class(1));
  }
  return fraction(significand, mpz_class(mpz_class(1) << -power));
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T, typename From>
bool
finite_case(const From& source, T expected, Result status,
            Rounding_Dir direction) {
  const int state = std::fegetround();
  T output = T(7);
  const Result result = assign_r(output, source, direction);
  return result == status && output == expected && std::isfinite(output) &&
         result_class(result) == VC_NORMAL && result_representable(result) &&
         std::fegetround() == state;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
exact_source(const mpq_class& source, T expected) {
  const mpz_class n(source.get_num()), d(source.get_den());
  for (Rounding_Dir direction : directions) {
    if (!finite_case(source, expected, V_EQ, direction)) {
      return false;
    }
    if (d == 1 && !finite_case(n, expected, V_EQ, direction)) {
      return false;
    }
    if (source.get_num() != n || source.get_den() != d) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
exact_type() {
  static_assert(std::numeric_limits<T>::radix == 2);
  const T maximum = std::numeric_limits<T>::max();
  const T normal = std::numeric_limits<T>::min();
  const T subnormal = std::numeric_limits<T>::denorm_min();
  const T one_successor = Floating_Test_Oracle::neighbor(T(1), T(2));
  const T integer_limit = std::ldexp(T(1), std::numeric_limits<T>::digits);
  const T values[] = {
    T(0),       T(1),          T(-1),          T(0.375),      T(-0.375),
    maximum,    -maximum,      normal,         -normal,       subnormal,
    -subnormal, one_successor, -one_successor, integer_limit, -integer_limit};
  for (T value : values) {
    if (!exact_source(exact_native(value), value)) {
      return false;
    }
  }
  const unsigned precision = std::numeric_limits<T>::digits;
  const unsigned shift = std::numeric_limits<T>::max_exponent - precision;
  const mpz_class expected_maximum(((mpz_class(1) << precision) - 1)
                                   << shift);
  if (exact_native(maximum) != expected_maximum) {
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
between(T lower, T upper) {
  const mpq_class a(exact_native(lower)), b(exact_native(upper));
  if (!(a < b)) {
    return false;
  }
  for (int numerator : {1, 2, 3}) {
    const mpq_class source((a * (4 - numerator) + b * numerator) / 4);
    const mpz_class entry_n(source.get_num()), entry_d(source.get_den());
    for (Rounding_Dir direction : bound_directions) {
      const bool upward = (static_cast<unsigned>(direction) & 7U) == 1;
      const T expected = upward ? upper : lower;
      const Result status = upward ? V_LT : V_GT;
      if (!finite_case(source, expected, status, direction)) {
        return false;
      }
      if (entry_d == 1 &&
          !finite_case(entry_n, expected, status, direction)) {
        return false;
      }
    }
    const T toward_zero = source < 0 ? upper : lower;
    const Result truncated_status = source < 0 ? V_LT : V_GT;
    for (Rounding_Dir direction :
         {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION}) {
      if (!finite_case(source, toward_zero, truncated_status, direction)) {
        return false;
      }
    }
    if (source.get_num() != entry_n || source.get_den() != entry_d) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
normal_bounds_type() {
  const T maximum = std::numeric_limits<T>::max();
  const T integer_limit = std::ldexp(T(1), std::numeric_limits<T>::digits);
  const T pairs[][2] = {
    {Floating_Test_Oracle::neighbor(T(1), T(0)), T(1)},
    {T(1), Floating_Test_Oracle::neighbor(T(1), T(2))},
    {Floating_Test_Oracle::neighbor(T(2), T(0)), T(2)},
    {integer_limit, Floating_Test_Oracle::neighbor(integer_limit, maximum)},
    {Floating_Test_Oracle::neighbor(maximum, T(0)), maximum}};
  for (const auto& pair : pairs) {
    if (!between(pair[0], pair[1]) || !between(-pair[1], -pair[0])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
subnormal_bounds_type() {
  const T subnormal = std::numeric_limits<T>::denorm_min();
  const T normal = std::numeric_limits<T>::min();
  const T subnormal_next = Floating_Test_Oracle::neighbor(subnormal, normal);
  const T subnormal_last = Floating_Test_Oracle::neighbor(normal, T(0));
  return between(T(0), subnormal) && between(-subnormal, T(0)) &&
         between(subnormal, subnormal_next) &&
         between(-subnormal_next, -subnormal) &&
         between(subnormal_last, normal) && between(-normal, -subnormal_last);
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T, typename From>
bool
range_source(const From& source, bool negative) {
  const T maximum = std::numeric_limits<T>::max();
  const T endpoint = negative ? -maximum : maximum;
  for (Rounding_Dir direction : range_directions) {
    const unsigned base = static_cast<unsigned>(direction) & 7U;
    const bool inward = negative ? base == 1 : base == 0;
    const int state = std::fegetround();
    T output = T(7);
    const Result result = assign_r(output, source, direction);
    const Result expected = negative
                              ? (inward ? V_LT_INF : V_GT_MINUS_INFINITY)
                              : (inward ? V_GT_SUP : V_LT_PLUS_INFINITY);
    if (result != expected || !result_representable(result) ||
        std::fegetround() != state) {
      return false;
    }
    if (inward) {
      if (output != endpoint || !std::isfinite(output)) {
        return false;
      }
    } else if (!std::isinf(output) || std::signbit(output) != negative) {
      return false;
    }
    output = T(7);
    if (output != T(7)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
large_range_type() {
  const int exponent = std::numeric_limits<T>::max_exponent;
  const mpz_class h(mpz_class(1) << exponent);
  const mpz_class sources[] = {h, mpz_class(h + 1), mpz_class(h << 2)};
  for (const mpz_class& source : sources) {
    const mpz_class negative(-source);
    if (!range_source<T>(source, false) || !range_source<T>(negative, true)) {
      return false;
    }
    const mpq_class rational(source);
    const mpq_class negative_rational(-rational);
    if (!range_source<T>(rational, false) ||
        !range_source<T>(negative_rational, true)) {
      return false;
    }
  }
  const mpq_class rational_sources[] = {
    fraction(mpz_class((h << 3) + 2), mpz_class(3)),
    fraction(mpz_class(3 * h + 1), mpz_class(3))};
  for (const mpq_class& source : rational_sources) {
    const mpq_class negative(-source);
    if (!range_source<T>(source, false) || !range_source<T>(negative, true)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
inward_endpoints_type() {
  const int precision = std::numeric_limits<T>::digits;
  const int exponent = std::numeric_limits<T>::max_exponent;
  const mpz_class maximum(((mpz_class(1) << precision) - 1)
                          << (exponent - precision));
  const mpz_class h(mpz_class(1) << exponent);
  const mpz_class integer_neighbors[] = {mpz_class(maximum + 1),
                                         mpz_class(h - 1)};
  for (const mpz_class& source : integer_neighbors) {
    for (bool negative : {false, true}) {
      const mpz_class signed_source(negative ? -source : source);
      const T expected = negative ? -std::numeric_limits<T>::max()
                                  : std::numeric_limits<T>::max();
      const Result status = negative ? V_LT : V_GT;
      const Rounding_Dir inward = negative ? ROUND_UP : ROUND_DOWN;
      for (Rounding_Dir direction :
           {inward, inward | ROUND_STRICT_RELATION, ROUND_IGNORE,
            ROUND_IGNORE | ROUND_STRICT_RELATION}) {
        if (!finite_case(signed_source, expected, status, direction)) {
          return false;
        }
      }
    }
  }
  const mpq_class rational(
    fraction(mpz_class(maximum * 3 + 1), mpz_class(3)));
  const mpq_class negative(-rational);
  for (Rounding_Dir direction :
       {ROUND_DOWN, ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_IGNORE,
        ROUND_IGNORE | ROUND_STRICT_RELATION}) {
    if (!finite_case(rational, std::numeric_limits<T>::max(), V_GT,
                     direction)) {
      return false;
    }
  }
  for (Rounding_Dir direction :
       {ROUND_UP, ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE,
        ROUND_IGNORE | ROUND_STRICT_RELATION}) {
    if (!finite_case(negative, -std::numeric_limits<T>::max(), V_LT,
                     direction)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename Operation>
bool
in_hardware_modes(Operation operation) {
  const Rounding_State saved;
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (int mode : modes) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    if (!operation() || std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000201 Checks supported native formats, exact
    integer/rational values, all requests and preservation of hardware
   rounding.
    @verifies PPL-SPEC-000204 Checks exact no-rounding-needed requests in
    both assertion modes with and without strict relation. */
bool
exact_values() {
  return in_hardware_modes([] {
#if PPL_SUPPORTED_FLOAT
    if (!exact_type<float>())
      return false;
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!exact_type<double>())
      return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!exact_type<long double>())
      return false;
#endif
    return true;
  });
}

/*! @verifies PPL-SPEC-000202 Checks adjacent normal finite bounds at
    quarter/half points, both signs, binade boundaries and integer precision.
    @verifies PPL-SPEC-000204 Checks toward-zero delegated conversion and
    definite strict relations between adjacent normal native values. */
bool
normal_bounds() {
  return in_hardware_modes([] {
#if PPL_SUPPORTED_FLOAT
    if (!normal_bounds_type<float>())
      return false;
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!normal_bounds_type<double>())
      return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!normal_bounds_type<long double>())
      return false;
#endif
    return true;
  });
}

/*! @verifies PPL-SPEC-000203 Checks exact rational subnormal/tiny bounds,
    signed minimum-neighbor cases and the subnormal-to-normal transition.
    @verifies PPL-SPEC-000204 Checks delegated toward-zero results for
    rational values in the underflow and subnormal range. */
bool
subnormal_bounds() {
  return in_hardware_modes([] {
#if PPL_SUPPORTED_FLOAT
    if (!subnormal_bounds_type<float>())
      return false;
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!subnormal_bounds_type<double>())
      return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!subnormal_bounds_type<long double>())
      return false;
#endif
    return true;
  });
}

/*! @verifies PPL-SPEC-000205 Checks gross exponent range failure,
    infinity classes, finite clamps and successful inward endpoint rounding.
 */
bool
range_outcomes() {
  return in_hardware_modes([] {
#if PPL_SUPPORTED_FLOAT
    if (!large_range_type<float>() || !inward_endpoints_type<float>())
      return false;
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!large_range_type<double>() || !inward_endpoints_type<double>())
      return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!large_range_type<long double>() ||
        !inward_endpoints_type<long double>())
      return false;
#endif
    return true;
  });
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename F>
std::vector<mpq_class>
interior_rationals() {
  const int precision = std::numeric_limits<F>::digits;
  const int scale = precision - std::numeric_limits<F>::min_exponent;
  const mpq_class step(fraction(1, mpz_class(mpz_class(1) << scale)));
  const mpq_class normal(exact_native(std::numeric_limits<F>::min()));
  std::vector<mpq_class> values{step / 3,
                                step / 2,
                                2 * step / 3,
                                3 * step / 2,
                                7 * step / 3,
                                normal - 4 * step / 3,
                                normal - step / 2,
                                normal - step / 3,
                                normal + step / 3,
                                normal + step / 2,
                                normal + 2 * step / 3,
                                mpq_class(1, 3)};
  for (int exponent : {scale - 9, scale - 1, scale + 1}) {
    const mpz_class power(mpz_class(1) << exponent);
    for (int offset : {-1, 0, 1}) {
      for (int numerator : {1, 7, 64}) {
        values.push_back(fraction(numerator, mpz_class(power + offset)));
      }
    }
  }
  return values;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename F, typename To, typename From>
bool
rational_neighbor_case(const mpq_class& entry, Rounding_Dir direction) {
  From source;
  Native_Checked_To_Wrapper<From>::raw_value(source) = entry;
  To output;
  Native_Checked_To_Wrapper<To>::raw_value(output) = F(7);
  const int hardware = std::fegetround();
  const Result status = assign_r(output, source, direction);
  const F value = Native_Checked_From_Wrapper<To>::raw_value(output);
  if (!std::isfinite(value)) {
    return false;
  }
  const mpq_class actual(exact_native(value));
  const bool upward =
    round_up(direction) || (round_ignore(direction) && entry < 0);
  bool correct;
  if (round_not_needed(direction)) {
    correct = actual == entry;
  } else if (upward) {
    correct = actual >= entry &&
              exact_native(Floating_Test_Oracle::neighbor(
                value, -std::numeric_limits<F>::infinity())) < entry;
  } else {
    correct = actual <= entry &&
              exact_native(Floating_Test_Oracle::neighbor(
                value, std::numeric_limits<F>::infinity())) > entry;
  }
  const Result expected = actual == entry  ? V_EQ
                          : actual < entry ? V_GT
                                           : V_LT;
  return correct && status == expected && result_class(status) == VC_NORMAL &&
         result_representable(status) && std::fegetround() == hardware &&
         Native_Checked_From_Wrapper<From>::raw_value(source) == entry;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename F, typename To, typename From>
bool
rational_neighbor_forms() {
  std::vector<mpq_class> values(interior_rationals<F>());
  const F step = std::numeric_limits<F>::denorm_min();
  const F normal = std::numeric_limits<F>::min();
  const F controls[] = {F(0),
                        step,
                        F(2) * step,
                        F(7) * step,
                        Floating_Test_Oracle::neighbor(normal, F(0)),
                        normal,
                        Floating_Test_Oracle::neighbor(normal, F(1)),
                        F(0.375),
                        F(1),
                        F(7)};
  const std::size_t rounded_count = values.size();
  for (F value : controls) {
    values.push_back(exact_native(value));
  }
  for (std::size_t i = 0; i != values.size(); ++i) {
    for (int sign : {-1, 1}) {
      const mpq_class source(sign * values[i]);
      for (Rounding_Dir direction : range_directions) {
        if (!rational_neighbor_case<F, To, From>(source, direction)) {
          std::cerr << "rational neighbour: precision "
                    << std::numeric_limits<F>::digits << ", case " << i
                    << ", sign " << sign << ", direction "
                    << static_cast<unsigned>(direction) << '\n';
          return false;
        }
      }
      if (i >= rounded_count) {
        for (Rounding_Dir direction :
             {ROUND_NOT_NEEDED, ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
          if (!rational_neighbor_case<F, To, From>(source, direction)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename F>
bool
rational_neighbor_type() {
  using To = Checked_Number<F, Check_Overflow_Policy<F>>;
  using From = Checked_Number<mpq_class, Check_Overflow_Policy<mpq_class>>;
  return rational_neighbor_forms<F, F, mpq_class>() &&
         rational_neighbor_forms<F, To, mpq_class>() &&
         rational_neighbor_forms<F, F, From>() &&
         rational_neighbor_forms<F, To, From>();
}

#endif

/*! @verifies PPL-SPEC-000203 Checks non-dyadic interior subnormal bounds,
    both signs, adjacent finite values and raw/checked storage combinations.
    @verifies PPL-SPEC-000204 Checks definite conversion relations, exact-only
    requests and hardware-independent toward-zero delegation. */
bool
interior_subnormal_neighbors() {
  return in_hardware_modes([] {
#if PPL_SUPPORTED_FLOAT
    if (!rational_neighbor_type<float>())
      return false;
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!rational_neighbor_type<double>())
      return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!rational_neighbor_type<long double>())
      return false;
#endif
    return true;
  });
}

/*!
  \brief Run the floatingconversionspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingconversionspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native floating-point conversions are not configured.\n";
  return 77;
#endif
  const Test tests[] = {
    {"exact_values", exact_values},
    {"normal_bounds", normal_bounds},
    {"subnormal_bounds", subnormal_bounds},
    {"range_outcomes", range_outcomes},
    {"interior_subnormal_neighbors", interior_subnormal_neighbors},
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
