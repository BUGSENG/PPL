/* Interval integer-point decisions and endpoint normalization.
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

#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include "checked_numeric_limits.hh"
#include <cfenv>
#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <utility>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Interval policy used by exact integer-point controls.
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
struct Closed_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
};

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
using Closed =
  Interval<mpq_class, Interval_Info_Bitset<unsigned, Closed_Policy>>;

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
mpq_class
quarter(int numerator) {
  mpq_class value(numerator, 4);
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
std::pair<mpz_class, mpz_class>
integer_hull(const mpq_class& lower, const mpq_class& upper, bool lower_open,
             bool upper_open) {
  mpz_class first, last;
  mpz_cdiv_q(first.get_mpz_t(), lower.get_num_mpz_t(), lower.get_den_mpz_t());
  mpz_fdiv_q(last.get_mpz_t(), upper.get_num_mpz_t(), upper.get_den_mpz_t());
  if (lower_open && lower.get_den() == 1) {
    ++first;
  }
  if (upper_open && upper.get_den() == 1) {
    --last;
  }
  return {first, last};
}

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
Rational_Interval
make(const mpq_class& lower, const mpq_class& upper, bool lower_open,
     bool upper_open) {
  Rational_Interval value;
  value.build(
    i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, lower, true),
    i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, upper, true));
  return value;
}

/*! @verifies PPL-SPEC-000709 Checks exact rational integer-point existence
   against independent GMP ceil/floor inequalities.
    @verifies PPL-SPEC-000710 Checks the exact closed interval hull of integer
   points and idempotence.
*/
bool
rational_integer_hulls() {
  for (int l = -16; l <= 16; ++l) {
    for (int u = l; u <= 16; ++u) {
      for (bool open_l : {false, true}) {
        for (bool open_u : {false, true}) {
          const mpq_class lower = quarter(l), upper = quarter(u);
          const auto expected = integer_hull(lower, upper, open_l, open_u);
          const bool exists = expected.first <= expected.second;
          Rational_Interval value = make(lower, upper, open_l, open_u);
          const Rational_Interval original(value);
          if (value.contains_integer_point() != exists || value != original) {
            return false;
          }
          value.drop_some_non_integer_points();
          if (!value.OK() || value.is_empty() == exists ||
              value.contains_integer_point() != exists) {
            return false;
          }
          if (exists && (value.lower() != expected.first ||
                         value.upper() != expected.second ||
                         value.lower_is_open() || value.upper_is_open())) {
            return false;
          }
          for (int n = -6; n <= 6; ++n) {
            if (value.contains(n) != original.contains(n)) {
              return false;
            }
          }
          const Rational_Interval normalized(value);
          value.drop_some_non_integer_points();
          if (value != normalized) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000709 Checks empty/universe/ray integer-point
   decisions and initialized integral presets.
    @verifies PPL-SPEC-000710 Checks unbounded endpoint preservation and
   one-sided exact integer hulls.
*/
bool
unbounded_and_integral_intervals() {
  Rational_Interval empty(EMPTY), universe(UNIVERSE);
  if (empty.contains_integer_point() || !universe.contains_integer_point()) {
    return false;
  }
  empty.drop_some_non_integer_points();
  universe.drop_some_non_integer_points();
  if (!empty.is_empty() || !universe.is_universe()) {
    return false;
  }
  for (int n = -15; n <= 15; ++n) {
    for (bool open : {false, true}) {
      const mpq_class cutoff = quarter(n);
      const auto expected = integer_hull(cutoff, cutoff, open, open);
      Rational_Interval lower(UNIVERSE), upper(UNIVERSE);
      lower.add_constraint(
        i_constraint(open ? GREATER_THAN : GREATER_OR_EQUAL, cutoff, true));
      upper.add_constraint(
        i_constraint(open ? LESS_THAN : LESS_OR_EQUAL, cutoff, true));
      if (!lower.contains_integer_point() ||
          !upper.contains_integer_point()) {
        return false;
      }
      lower.drop_some_non_integer_points();
      upper.drop_some_non_integer_points();
      if (!lower.OK() || !upper.OK() || lower.lower() != expected.first ||
          upper.upper() != expected.second || lower.lower_is_open() ||
          upper.upper_is_open() || !lower.upper_is_boundary_infinity() ||
          !upper.lower_is_boundary_infinity()) {
        return false;
      }
    }
  }
  for (int l = -4; l <= 4; ++l) {
    for (int u = l; u <= 4; ++u) {
      Integer_Interval integer;
      integer.build(i_constraint(GREATER_OR_EQUAL, l),
                    i_constraint(LESS_OR_EQUAL, u));
      const Integer_Interval original(integer);
      integer.drop_some_non_integer_points();
      if (!integer.contains_integer_point() || integer != original) {
        return false;
      }
      Closed closed;
      closed.build(i_constraint(GREATER_OR_EQUAL, quarter(4 * l + 1), true),
                   i_constraint(LESS_OR_EQUAL, quarter(4 * u + 3), true));
      const auto expected =
        integer_hull(quarter(4 * l + 1), quarter(4 * u + 3), false, false);
      if (closed.contains_integer_point() !=
          (expected.first <= expected.second)) {
        return false;
      }
      closed.drop_some_non_integer_points();
      if (closed.is_empty() != (expected.first > expected.second)) {
        return false;
      }
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000710
*/
struct Native_Open_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
template <typename F>
bool
floating_integer_hulls() {
  using I = Interval<F, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  for (int l = -16; l <= 16; ++l) {
    for (int u = l; u <= 16; ++u) {
      for (bool ol : {false, true}) {
        for (bool ou : {false, true}) {
          const auto expected = integer_hull(quarter(l), quarter(u), ol, ou);
          const bool exists = expected.first <= expected.second;
          I value;
          value.build(
            i_constraint(ol ? GREATER_THAN : GREATER_OR_EQUAL, F(l) / F(4)),
            i_constraint(ou ? LESS_THAN : LESS_OR_EQUAL, F(u) / F(4)));
          if (value.contains_integer_point() != exists) {
            return false;
          }
          value.drop_some_non_integer_points();
          if (!value.OK() || value.is_empty() == exists) {
            return false;
          }
          if (exists && (value.lower() != F(expected.first.get_si()) ||
                         value.upper() != F(expected.second.get_si()) ||
                         value.lower_is_open() || value.upper_is_open())) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
struct Extended_Info_Policy : Native_Open_Policy {
  static constexpr bool may_contain_infinity = true;
};

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
struct Extended_Scalar_Policy : Extended_Number_Policy {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_IGNORE;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_IGNORE;
};

/*!
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
template <typename F>
bool
retained_extended_endpoints() {
  using B = Checked_Number<F, Extended_Scalar_Policy>;
  using I = Interval<B, Interval_Info_Bitset<unsigned, Extended_Info_Policy>>;
  for (F sign : {F(-1), F(1)}) {
    I point(EMPTY);
    point.lower().raw_value() = point.upper().raw_value() =
      sign * std::numeric_limits<F>::infinity();
    point.drop_some_non_integer_points();
    if (!point.OK() || !point.is_singleton() ||
        point.infinity_sign() != (sign < F(0) ? -1 : 1)) {
      return false;
    }
    const I before(point);
    point.drop_some_non_integer_points();
    if (point != before) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000709 Checks exact native integer-point decisions at
   all quarter-grid endpoint topologies.
    @verifies PPL-SPEC-000710 Checks directed native normalization and
   retention of admitted checked extended infinity endpoints.
*/
bool
native_integer_hulls() {
  const int previous = std::fegetround();

  struct Restore {
    int mode;

    ~Restore() {
      std::fesetround(mode);
    }
  } restore{previous};

  if (previous == -1 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!floating_integer_hulls<float>() ||
      !retained_extended_endpoints<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_integer_hulls<double>() ||
      !retained_extended_endpoints<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_integer_hulls<long double>() ||
      !retained_extended_endpoints<long double>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
}
#endif
/*!
  @verifies PPL-SPEC-000709
*/
template <typename I>
bool
integer_decision_keeps_record(const I& value, bool expected) {
  std::ostringstream before, after;
  value.ascii_dump(before);
  const bool result = value.contains_integer_point();
  value.ascii_dump(after);
  return result == expected && before.str() == after.str();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000709
*/
template <typename F, typename B>
bool
extended_integer_decisions_for_type() {
  using I = Interval<B, Interval_Info_Bitset<unsigned, Extended_Info_Policy>>;
  for (F sign : {F(-1), F(1)}) {
    I point(EMPTY);
    assign_r(point.lower(), sign * std::numeric_limits<F>::infinity(),
             ROUND_NOT_NEEDED);
    assign_r(point.upper(), sign * std::numeric_limits<F>::infinity(),
             ROUND_NOT_NEEDED);
    if (!point.OK() || !point.is_singleton() ||
        !integer_decision_keeps_record(point, false)) {
      return false;
    }
  }
  I empty(EMPTY), universe(UNIVERSE), lower(UNIVERSE), upper(UNIVERSE);
  lower.add_constraint(i_constraint(GREATER_THAN, F(1) / F(2)));
  upper.add_constraint(i_constraint(LESS_THAN, -F(1) / F(2)));
  I zero(F(0)), half(F(1) / F(2));
  return integer_decision_keeps_record(empty, false) &&
         integer_decision_keeps_record(universe, true) &&
         integer_decision_keeps_record(lower, true) &&
         integer_decision_keeps_record(upper, true) &&
         integer_decision_keeps_record(zero, true) &&
         integer_decision_keeps_record(half, false);
}

/*!
  @verifies PPL-SPEC-000709
*/
template <typename F>
bool
extended_integer_decisions() {
  return extended_integer_decisions_for_type<F, F>() &&
         extended_integer_decisions_for_type<
           F, Checked_Number<F, Extended_Scalar_Policy>>();
}
#endif

/*! @verifies PPL-SPEC-000709 Checks signed extended-infinity singleton
   rejection, ordinary unbounded controls and preserved boundary/metadata
   records. */
bool
infinity_only_singletons_have_no_integer_point() {
  const Rational_Interval empty(EMPTY), universe(UNIVERSE), zero(0),
    half(quarter(2));
  if (!integer_decision_keeps_record(empty, false) ||
      !integer_decision_keeps_record(universe, true) ||
      !integer_decision_keeps_record(zero, true) ||
      !integer_decision_keeps_record(half, false)) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const int incoming = std::fegetround();

  struct Restore {
    int mode;

    ~Restore() {
      std::fesetround(mode);
    }
  } restore{incoming};

  if (incoming == -1 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!extended_integer_decisions<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!extended_integer_decisions<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!extended_integer_decisions<long double>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
#else
  return true;
#endif
}

/*!
  @verifies PPL-SPEC-000710
*/
struct Inactive_Integer_Policy : Checked_Number_Transparent_Policy<int32_t> {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_IGNORE;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_IGNORE;
};

/*!
  @verifies PPL-SPEC-000710
*/
template <typename B>
struct Normalize_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = !std::numeric_limits<B>::has_infinity;
};

/*!
  @verifies PPL-SPEC-000710
*/
template <typename B, typename Info = Interval_Info_Bitset<
                        unsigned, Normalize_Info_Policy<B>>>
bool
normalize_inactive_type() {
  using I = Interval<B, Info>;
  I universe(UNIVERSE), empty(EMPTY);
  universe.drop_some_non_integer_points();
  empty.drop_some_non_integer_points();
  if (!universe.OK() || !universe.is_universe() || !empty.OK() ||
      !empty.is_empty()) {
    return false;
  }
  for (bool open : {false, true}) {
    if (open && !Info::store_open) {
      continue;
    }
    I lower(UNIVERSE), upper(UNIVERSE), finite(UNIVERSE);
    lower.add_constraint(
      i_constraint(open ? GREATER_THAN : GREATER_OR_EQUAL, 1));
    upper.add_constraint(i_constraint(open ? LESS_THAN : LESS_OR_EQUAL, 4));
    finite.add_constraint(
      i_constraint(open ? GREATER_THAN : GREATER_OR_EQUAL, 1));
    finite.add_constraint(i_constraint(open ? LESS_THAN : LESS_OR_EQUAL, 4));
    lower.drop_some_non_integer_points();
    upper.drop_some_non_integer_points();
    finite.drop_some_non_integer_points();
    const int first = open ? 2 : 1, last = open ? 3 : 4;
    if (!lower.OK() || lower.is_empty() ||
        lower.lower_is_boundary_infinity() || lower.lower() != first ||
        lower.lower_is_open() || !lower.upper_is_boundary_infinity() ||
        !upper.OK() || upper.is_empty() ||
        !upper.lower_is_boundary_infinity() ||
        upper.upper_is_boundary_infinity() || upper.upper() != last ||
        upper.upper_is_open() || !finite.OK() || finite.is_empty() ||
        finite.lower_is_boundary_infinity() ||
        finite.upper_is_boundary_infinity() || finite.lower() != first ||
        finite.upper() != last || finite.lower_is_open() ||
        finite.upper_is_open()) {
      return false;
    }
    const I saved_lower(lower), saved_upper(upper), saved_finite(finite);
    lower.drop_some_non_integer_points();
    upper.drop_some_non_integer_points();
    finite.drop_some_non_integer_points();
    if (lower != saved_lower || upper != saved_upper ||
        finite != saved_finite) {
      return false;
    }
  }
  universe.add_constraint(i_constraint(GREATER_OR_EQUAL, 2));
  universe.add_constraint(i_constraint(LESS_OR_EQUAL, 3));
  universe.drop_some_non_integer_points();
  return universe.OK() && !universe.is_empty() &&
         !universe.lower_is_boundary_infinity() &&
         !universe.upper_is_boundary_infinity() && universe.lower() == 2 &&
         universe.upper() == 3 && !universe.lower_is_open() &&
         !universe.upper_is_open();
}

/*! @verifies PPL-SPEC-000710 Checks integer normalization of empty, universe,
    rays and finite values without replacing unbounded sides by finite cuts.
 */
bool
inactive_endpoints_stay_unbounded_during_integer_hulls() {
  const int incoming = std::fegetround();

  struct Restore {
    int mode;

    ~Restore() {
      std::fesetround(mode);
    }
  } restore{incoming};

  if (incoming == -1 || std::fesetround(FE_UPWARD) != 0 ||
      !normalize_inactive_type<char>() || !normalize_inactive_type<int>() ||
      !normalize_inactive_type<mpz_class>() ||
      !normalize_inactive_type<mpq_class>() ||
      !normalize_inactive_type<mpz_class, Integer_Interval::info_type>() ||
      !normalize_inactive_type<mpq_class, Closed::info_type>() ||
      !normalize_inactive_type<
        Checked_Number<int32_t, Inactive_Integer_Policy>>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!normalize_inactive_type<float>() ||
      !normalize_inactive_type<
        float, Interval_Info_Bitset<unsigned, Native_Open_Policy>>() ||
      !normalize_inactive_type<
        Checked_Number<float, Extended_Scalar_Policy>,
        Interval_Info_Bitset<unsigned, Extended_Info_Policy>>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!normalize_inactive_type<double>() ||
      !normalize_inactive_type<
        double, Interval_Info_Bitset<unsigned, Native_Open_Policy>>() ||
      !normalize_inactive_type<
        Checked_Number<double, Extended_Scalar_Policy>,
        Interval_Info_Bitset<unsigned, Extended_Info_Policy>>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!normalize_inactive_type<long double>() ||
      !normalize_inactive_type<
        long double, Interval_Info_Bitset<unsigned, Native_Open_Policy>>() ||
      !normalize_inactive_type<
        Checked_Number<long double, Extended_Scalar_Policy>,
        Interval_Info_Bitset<unsigned, Extended_Info_Policy>>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
}

} // namespace

/*!
  \brief Run the intervalintegerspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
*/
int
main() {
#define RUN_CASE(name)                                                       \
  do {                                                                       \
    if (!name()) {                                                           \
      std::cerr << #name << " failed\n";                                     \
      return 1;                                                              \
    }                                                                        \
  } while (false)
  RUN_CASE(rational_integer_hulls);
  RUN_CASE(unbounded_and_integral_intervals);
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  RUN_CASE(native_integer_hulls);
#endif
  RUN_CASE(infinity_only_singletons_have_no_integer_point);
  RUN_CASE(inactive_endpoints_stay_unbounded_during_integer_hulls);
#undef RUN_CASE
  return 0;
}
