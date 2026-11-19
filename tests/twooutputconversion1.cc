/* Test exact and outward two-output real conversions.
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
#include <cfenv>
#include <cmath>
#include <limits>

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/* @verifies PPL-SPEC-000687 */
class Environment_Guard {
  std::fenv_t saved;
  bool held;

public:
  /* @verifies PPL-SPEC-000687 */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /* @verifies PPL-SPEC-000687 */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /* @verifies PPL-SPEC-000687 */
  bool
  valid() const {
    return held;
  }
};

// Recover the exact rational value independently of the library's raw-format
// codecs. Each binary scaling/subtraction below is exact, including
// subnormals.
/* @verifies PPL-SPEC-000687 */
template <typename T>
mpq_class
exact_binary_value(T value) {
  if (value == 0) {
    return mpq_class(0);
  }
  const bool negative = std::signbit(value);
  if (negative) {
    value = -value;
  }
  int exponent;
  T fraction = std::frexp(value, &exponent);
  mpz_class numerator(0), denominator(1);
  for (int bit = 0; bit < std::numeric_limits<T>::digits; ++bit) {
    fraction = std::ldexp(fraction, 1);
    numerator <<= 1;
    if (fraction >= 1) {
      ++numerator;
      fraction -= 1;
    }
  }
  const int shift = exponent - std::numeric_limits<T>::digits;
  if (shift >= 0) {
    numerator <<= static_cast<unsigned>(shift);
  } else {
    denominator <<= static_cast<unsigned>(-shift);
  }
  if (negative) {
    numerator = -numerator;
  }
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

/* @verifies PPL-SPEC-000687 */
template <typename To, typename From>
bool
equality_bracket(const From& source, const mpq_class& exact,
                 bool precise_relation) {
  To lower = To(17), upper = To(19);
  Result upper_relation = V_EMPTY;
  const I_Constraint<From, By_Ref> constraint(V_EQ, source, true);
  const Result lower_relation =
    constraint.convert_real(lower, upper_relation, upper);
  // V_LGE disables the first output. Its payload is deliberately not read.
  if (lower_relation == V_LGE) {
    return upper_relation == V_EQ && std::isfinite(upper) &&
           exact_binary_value(upper) == exact;
  }
  const bool lower_infinity = std::isinf(lower);
  const bool upper_infinity = std::isinf(upper);
  if (lower_infinity) {
    return lower < 0 && !upper_infinity && std::isfinite(upper) &&
           lower_relation == V_GT_MINUS_INFINITY &&
           (upper_relation == V_LT ||
            (!precise_relation && upper_relation == V_LE)) &&
           upper == -std::numeric_limits<To>::max() &&
           exact < exact_binary_value(upper);
  }
  if (upper_infinity) {
    return upper > 0 && std::isfinite(lower) &&
           upper_relation == V_LT_PLUS_INFINITY &&
           (lower_relation == V_GT ||
            (!precise_relation && lower_relation == V_GE)) &&
           lower == std::numeric_limits<To>::max() &&
           exact_binary_value(lower) < exact;
  }
  if (!std::isfinite(lower) || !std::isfinite(upper) ||
      !(exact_binary_value(lower) < exact) ||
      !(exact < exact_binary_value(upper)) ||
      std::nextafter(lower, std::numeric_limits<To>::infinity()) != upper) {
    return false;
  }
  return (lower_relation == V_GT ||
          (!precise_relation && lower_relation == V_GE)) &&
         (upper_relation == V_LT ||
          (!precise_relation && upper_relation == V_LE));
}

/* @verifies PPL-SPEC-000687 */
template <typename To>
bool
rational_cells(unsigned scenario) {
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  if (scenario == 0) {
    for (const mpq_class& exact :
         {mpq_class(0), mpq_class(3, 2), mpq_class(-5, 8), mpq_class(17)}) {
      if (!equality_bracket<To>(exact, exact, true)) {
        return false;
      }
    }
    return true;
  }
  if (scenario < 3) {
    for (mpq_class exact :
         {mpq_class(1, 3), mpq_class(2, 7), mpq_class(10, 11)}) {
      if (scenario == 2) {
        exact = -exact;
      }
      if (!equality_bracket<To>(exact, exact, true)) {
        return false;
      }
    }
    return true;
  }
  mpq_class exact(1, 3);
  if (scenario == 3) {
    exact.get_den() <<=
      static_cast<unsigned>(std::numeric_limits<To>::digits -
                            std::numeric_limits<To>::min_exponent + 4);
  } else {
    exact.get_num() <<=
      static_cast<unsigned>(std::numeric_limits<To>::max_exponent + 4);
  }
  exact.canonicalize();
  return equality_bracket<To>(exact, exact, true) &&
         equality_bracket<To>(mpq_class(-exact), mpq_class(-exact), true);
}

/* @verifies PPL-SPEC-000687 */
bool
all_rational_cells(unsigned scenario) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = rational_cells<float>(scenario) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = rational_cells<double>(scenario) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = rational_cells<long double>(scenario) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/* @verifies PPL-SPEC-000687 */
template <typename To, typename From>
bool
native_cells(unsigned scenario) {
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  if (scenario == 0) {
    for (From value : {From(0), From(1.5), From(-0.625), From(17)}) {
      if (!equality_bracket<To>(value, exact_binary_value(value), false)) {
        return false;
      }
    }
    return true;
  }
  if (std::numeric_limits<From>::digits <= std::numeric_limits<To>::digits) {
    return true;
  }
  // This source point lies exactly halfway between 1 and its destination
  // successor. The source type has enough bits to represent the midpoint.
  From value =
    From(1) + std::ldexp(From(1), -std::numeric_limits<To>::digits);
  if (scenario == 2) {
    value = -value;
  }
  return equality_bracket<To>(value, exact_binary_value(value), false);
}

/* @verifies PPL-SPEC-000687 */
template <typename From>
bool
native_destinations(unsigned scenario) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_cells<float, From>(scenario) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_cells<double, From>(scenario) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_cells<long double, From>(scenario) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/* @verifies PPL-SPEC-000687 */
bool
all_native_cells(unsigned scenario) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_destinations<float>(scenario) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_destinations<double>(scenario) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_destinations<long double>(scenario) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Check exact rational equalities use one active output.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
exact_rational_equalities_use_one_active_output() {
  // This nonnative control runs even when no native format is supported.
  for (const mpq_class& exact :
       {mpq_class(0), mpq_class(1, 3), mpq_class(-2, 7)}) {
    mpq_class lower(17), upper(19);
    Result upper_relation = V_EMPTY;
    const I_Constraint<mpq_class, By_Ref> constraint(V_EQ, exact, true);
    if (constraint.convert_real(lower, upper_relation, upper) != V_LGE ||
        upper_relation != V_EQ || upper != exact) {
      return false;
    }
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_rational_cells(0);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check positive rational equalities have adjacent outward bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
positive_rational_equalities_have_adjacent_outward_bounds() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_rational_cells(1);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check negative rational equalities have adjacent outward bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
negative_rational_equalities_have_adjacent_outward_bounds() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_rational_cells(2);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check subnormal rational equalities have adjacent outward bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
subnormal_rational_equalities_have_adjacent_outward_bounds() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_rational_cells(3);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check overflowing rational equalities have extreme outward bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
overflowing_rational_equalities_have_extreme_outward_bounds() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_rational_cells(4);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check exact native equalities collapse coincident bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
exact_native_equalities_collapse_coincident_bounds() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_native_cells(0);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check positive native midpoints have adjacent outward bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
positive_native_midpoints_have_adjacent_outward_bounds() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_native_cells(1);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check negative native midpoints have adjacent outward bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000687
*/
bool
negative_native_midpoints_have_adjacent_outward_bounds() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  return all_native_cells(2);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

} // namespace

BEGIN_MAIN
DO_TEST(exact_rational_equalities_use_one_active_output);
DO_TEST(positive_rational_equalities_have_adjacent_outward_bounds);
DO_TEST(negative_rational_equalities_have_adjacent_outward_bounds);
DO_TEST(subnormal_rational_equalities_have_adjacent_outward_bounds);
DO_TEST(overflowing_rational_equalities_have_extreme_outward_bounds);
DO_TEST(exact_native_equalities_collapse_coincident_bounds);
DO_TEST(positive_native_midpoints_have_adjacent_outward_bounds);
DO_TEST(negative_native_midpoints_have_adjacent_outward_bounds);
END_MAIN
