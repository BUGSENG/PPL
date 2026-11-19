/* Logical results of interval operations across numerical profiles.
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

#include "ppl_test.hh"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include <array>
#include <limits>
#include <stdexcept>

namespace {

/*!
  \brief Check interval result claims against independently observed
    geometry.
  \param value Input value inspected or supplied by this control.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000681
*/
mpq_class
exact(int value) {
  return mpq_class(value);
}

/*!
  \brief Check interval result claims against independently observed
    geometry.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000681
*/
template <typename T>
mpq_class
exact(const T& value) {
  mpq_class out;
  assign_r(out, value, ROUND_NOT_NEEDED);
  return out;
}

/*!
  \brief Check interval result claims against independently observed
    geometry.
  \tparam I Interval or geometric-domain type selected for the reference
    comparison.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000681
*/
template <typename I>
I
bounded(int lower, int upper) {
  I out(EMPTY);
  out.build(i_constraint(GREATER_OR_EQUAL, lower),
            i_constraint(LESS_OR_EQUAL, upper));
  return out;
}

/*!
  \brief Check interval result claims against independently observed
    geometry.
  \tparam I Interval or geometric-domain type selected for the reference
    comparison.
  \param value Input value inspected or supplied by this control.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000681
*/
template <typename I>
bool
endpoints(const I& value, const mpq_class& lower, const mpq_class& upper,
          bool lower_open = false, bool upper_open = false) {
  return value.OK() && !value.is_empty() &&
         !value.lower_is_boundary_infinity() &&
         !value.upper_is_boundary_infinity() &&
         exact(value.lower()) == lower && exact(value.upper()) == upper &&
         value.lower_is_open() == lower_open &&
         value.upper_is_open() == upper_open;
}

/*!
  \brief Shape and definite status facts are checked against the independent
    image used by each caller. Absence of an optional status makes no
    opposite claim.
  \param flags Endpoint or result flags selected by the control.
  \param shape Geometric receiver or independently expected shape.
  \param exact_image Independent exact image used to compare the enclosure.
  \param unchanged Independent entry snapshot that must remain unchanged.
  \param singularities Expected singularity flags of the divisor case.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000681
*/
bool
claims(I_Result flags, I_Result shape, bool exact_image, bool unchanged,
       bool singularities = false) {
  const unsigned bits = static_cast<unsigned>(flags);
  return bits < 512 && (flags & shape) != 0 &&
         ((flags & I_EXACT) == 0 || exact_image) &&
         ((flags & I_INEXACT) == 0 || !exact_image) &&
         ((flags & I_CHANGED) == 0 || !unchanged) &&
         ((flags & I_UNCHANGED) == 0 || unchanged) &&
         ((flags & I_SINGULARITIES) == 0 || singularities);
}

/*! @verifies PPL-SPEC-000681 Checks all nine-bit Boolean set operations.
    @verifies PPL-SPEC-000708 Checks every complete flag word on independently
   known empty, singleton, proper and universe intervals.
*/
bool
complete_logical_flag_words() {
  const std::array<Rational_Interval, 4> values{
    {Rational_Interval(EMPTY), Rational_Interval(2),
     bounded<Rational_Interval>(1, 3), Rational_Interval(UNIVERSE)}};
  for (unsigned a = 0; a < 512; ++a) {
    const I_Result left = static_cast<I_Result>(a);
    const unsigned shape = a % 16;
    for (unsigned n = 0; n < values.size(); ++n) {
      const bool expected = shape == 1 || (shape != 14 && n == 0);
      if (values[n].check_empty(left) != expected) {
        return false;
      }
    }
    for (unsigned b = 0; b < 512; ++b) {
      const I_Result right = static_cast<I_Result>(b);
      const std::array<unsigned, 3> actual{
        {static_cast<unsigned>(left | right),
         static_cast<unsigned>(left & right),
         static_cast<unsigned>(left - right)}};
      for (unsigned operation = 0; operation < actual.size(); ++operation) {
        unsigned expected = 0, place = 1, x = a, y = b;
        for (unsigned bit = 0; bit < 9; ++bit) {
          const bool in_x = x % 2 != 0, in_y = y % 2 != 0;
          const bool keep = operation == 0   ? in_x || in_y
                            : operation == 1 ? in_x && in_y
                                             : in_x && !in_y;
          if (keep) {
            expected += place;
          }
          place *= 2;
          x /= 2;
          y /= 2;
        }
        if (actual[operation] != expected) {
          return false;
        }
      }
    }
  }
  return values[0].is_empty() && endpoints(values[1], 2, 2) &&
         endpoints(values[2], 1, 3) && values[3].is_universe();
}

/*! @verifies PPL-SPEC-000681 Checks finite, rounded, overflow, both infinity
 * and exceptional numerical outcomes without interpreting their bit positions
 * as logical facts. */
bool
numerical_pairs_leave_logical_facts_unknown() {
  const std::array<Result, 27> outcomes{{V_EMPTY,
                                         V_EQ,
                                         V_LT,
                                         V_GT,
                                         V_NE,
                                         V_LE,
                                         V_GE,
                                         V_LGE,
                                         V_OVERFLOW,
                                         V_LT_INF,
                                         V_GT_SUP,
                                         V_LT_PLUS_INFINITY,
                                         V_GT_MINUS_INFINITY,
                                         V_EQ_MINUS_INFINITY,
                                         V_EQ_PLUS_INFINITY,
                                         V_NAN,
                                         V_CVT_STR_UNK,
                                         V_DIV_ZERO,
                                         V_INF_ADD_INF,
                                         V_INF_DIV_INF,
                                         V_INF_MOD,
                                         V_INF_MUL_ZERO,
                                         V_INF_SUB_INF,
                                         V_MOD_ZERO,
                                         V_SQRT_NEG,
                                         V_UNKNOWN_NEG_OVERFLOW,
                                         V_UNKNOWN_POS_OVERFLOW}};
  for (Result lower : outcomes) {
    for (Result upper : outcomes) {
      if (combine(lower, upper) != I_ANY) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000708
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000720
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
assignment_profile() {
  for (unsigned entry = 0; entry < 4; ++entry) {
    I value = entry == 0   ? I(EMPTY)
              : entry == 1 ? I(2)
              : entry == 2 ? bounded<I>(1, 3)
                           : I(UNIVERSE);
    const I_Result flags = value.assign(2);
    if (!endpoints(value, 2, 2) ||
        !claims(flags, I_SINGLETON, true, entry == 1) ||
        value.check_empty(flags)) {
      return false;
    }
    const I_Result self = value.assign(value);
    if (!endpoints(value, 2, 2) || !claims(self, I_SINGLETON, true, true)) {
      return false;
    }
    const I source = bounded<I>(1, 3);
    const I_Result copied = value.assign(source);
    if (!endpoints(value, 1, 3) || !endpoints(source, 1, 3) ||
        !claims(copied, I_SOME, true, false)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Extended interval policies for result-shape claim checks.
  @verifies PPL-SPEC-000681
  @verifies PPL-SPEC-000703
*/
struct Extended_Number_Policy : Checked_Number_Transparent_Policy<mpq_class> {
  static constexpr bool has_infinity = true;
  static constexpr bool has_nan = true;
};

/*!
  \brief Extended interval policies for result-shape claim checks.
  @verifies PPL-SPEC-000681
  @verifies PPL-SPEC-000703
*/
struct Extended_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
  static constexpr bool may_contain_infinity = true;
};

/*!
  @verifies PPL-SPEC-000708
  @verifies PPL-SPEC-000711
*/
using Extended_Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000708
  @verifies PPL-SPEC-000711
*/
using Extended_Interval =
  Interval<Extended_Number,
           Interval_Info_Bitset<unsigned, Extended_Info_Policy>>;

/*! @verifies PPL-SPEC-000711 Checks assignment of scalar 2, self/copied
   values, outward rational conversion and included infinities.
    @verifies PPL-SPEC-000708 Checks that returned uncertain shape fields
   defer to actual nonempty endpoints.
*/
bool
assignments_and_included_infinities() {
  if (!assignment_profile<Rational_Interval>() ||
      !assignment_profile<Integer_Interval>() ||
      !assignment_profile<Interval<int, Integer_Interval_Info>>() ||
      !assignment_profile<Interval<signed char, Rational_Interval_Info>>()) {
    return false;
  }
  Integer_Interval rounded(2);
  const mpq_class third(1, 3);
  const I_Result converted = rounded.assign(third);
  if (!endpoints(rounded, 0, 1) || !claims(converted, I_SOME, false, false) ||
      rounded.check_empty(converted) || third != mpq_class(1, 3)) {
    return false;
  }
  Extended_Interval value(2);
  for (bool plus : {false, true}) {
    const I_Result flags =
      plus ? value.assign(PLUS_INFINITY) : value.assign(MINUS_INFINITY);
    const int sign = plus ? 1 : -1;
    if (!value.OK() || !value.is_singleton() ||
        infinity_sign(value.lower()) != sign ||
        infinity_sign(value.upper()) != sign ||
        !claims(flags, I_SINGLETON, true, false) ||
        value.check_empty(flags)) {
      return false;
    }
  }
  const I_Result flags = value.set_infinities();
  return value.OK() && value.is_universe() &&
         claims(flags, I_UNIVERSE, true, false) && !value.check_empty(flags);
}

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000720
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
set_profile() {
  const I left = bounded<I>(0, 1), right = bounded<I>(2, 3);
  I value(left);
  I_Result flags = value.join_assign(right);
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, false, false)) {
    return false;
  }
  value = left;
  flags = value.join_assign(value, right);
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, false, false)) {
    return false;
  }
  value = right;
  flags = value.join_assign(left, value);
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, false, false)) {
    return false;
  }
  flags = value.join_assign(value, value);
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, true, true)) {
    return false;
  }
  flags = value.join_assign(I(EMPTY));
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, true, true)) {
    return false;
  }
  const I hole = bounded<I>(1, 2);
  flags = value.difference_assign(hole);
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, false, true)) {
    return false;
  }
  const I whole = bounded<I>(0, 3);
  value = hole;
  flags = value.difference_assign(whole, value);
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, false, false)) {
    return false;
  }
  flags = value.difference_assign(I(EMPTY));
  if (!endpoints(value, 0, 3) || !claims(flags, I_SOME, true, true)) {
    return false;
  }
  flags = value.difference_assign(value, value);
  return value.OK() && value.is_empty() &&
         claims(flags, I_EMPTY, true, false) && value.check_empty(flags) &&
         endpoints(left, 0, 1) && endpoints(right, 2, 3) &&
         endpoints(hole, 1, 2) && endpoints(whole, 0, 3);
}

/*! @verifies PPL-SPEC-000712 Checks exact endpoints of disconnected hulls
   without claiming exact set union, including no-ops and aliases.
    @verifies PPL-SPEC-000715 Checks outer differences, interior holes,
   removed-all cases and receiver aliases.
*/
bool
set_images_preserve_truthful_result_claims() {
  return set_profile<Rational_Interval>() &&
         set_profile<Integer_Interval>() &&
         set_profile<Interval<int, Rational_Interval_Info>>();
}

/*!
  \brief Reject unintended cutoff access for unconditional interval
    relations.
  @verifies PPL-SPEC-000718
*/
struct Unread_Constraint : I_Constraint_Base {
  /*!
    \brief Reject unintended cutoff access for unconditional interval
      relations.
    \return Arithmetic or interval result flags produced by the selected
      operation.
    @verifies PPL-SPEC-000718
  */
  Result
  rel() const {
    return V_NAN;
  }

  /*!
    \brief Reject unintended cutoff access for unconditional interval
      relations.
    \return Exact value computed by the independent reference model.
    @verifies PPL-SPEC-000718
  */
  mpq_class
  value() const {
    throw std::logic_error("ignored cutoff was read");
  }
};

/*!
  @verifies PPL-SPEC-000708
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000720
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
ignored_profile() {
  const Unread_Constraint ignored;
  for (unsigned entry = 0; entry < 4; ++entry) {
    I value = entry == 0   ? I(EMPTY)
              : entry == 1 ? I(2)
              : entry == 2 ? bounded<I>(1, 3)
                           : I(UNIVERSE);
    const I before(value);
    for (bool upper : {false, true}) {
      const I_Result flags =
        upper ? value.upper_extend(ignored) : value.lower_extend(ignored);
      const I_Result shape = entry == 0   ? I_EMPTY
                             : entry == 1 ? I_SINGLETON
                             : entry == 2 ? I_SOME
                                          : I_UNIVERSE;
      if (!value.OK() || value != before ||
          flags != (I_ANY | I_EXACT | I_UNCHANGED) ||
          !claims(flags, shape, true, true) ||
          value.check_empty(flags) != (entry == 0)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000708
  @verifies PPL-SPEC-000720
*/
template <typename I, bool upper, typename C>
bool
ordinary_ignored_descriptor(const C& ignored) {
  for (unsigned entry = 0; entry < 4; ++entry) {
    I value = entry == 0   ? I(EMPTY)
              : entry == 1 ? I(2)
              : entry == 2 ? bounded<I>(1, 3)
                           : I(UNIVERSE);
    const I before(value);
    I_Result flags;
    if constexpr (upper) {
      flags = value.upper_extend(ignored);
    } else {
      flags = value.lower_extend(ignored);
    }
    const I_Result shape = entry == 0   ? I_EMPTY
                           : entry == 1 ? I_SINGLETON
                           : entry == 2 ? I_SOME
                                        : I_UNIVERSE;
    if (!value.OK() || value != before ||
        flags != (I_ANY | I_EXACT | I_UNCHANGED) ||
        !claims(flags, shape, true, true) ||
        value.check_empty(flags) != (entry == 0)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000720 Checks ignored V_NAN descriptors on empty and
   nonempty receivers without reading a cutoff.
    @verifies PPL-SPEC-000708 Checks deferred emptiness with exact/unchanged
   status flags.
*/
bool
ignored_descriptors_preserve_all_shapes() {
  if (!ignored_profile<Rational_Interval>() ||
      !ignored_profile<Integer_Interval>() ||
      !ignored_profile<Interval<int, Rational_Interval_Info>>()) {
    return false;
  }
  mpq_class source(7, 3);
  const auto integer = i_constraint(V_NAN, 0);
  const auto owned = i_constraint(V_NAN, source, By_Value());
  const auto borrowed = i_constraint(V_NAN, source, By_Ref());
  const auto selected = i_constraint(V_NAN, source);
  return ordinary_ignored_descriptor<Rational_Interval, false>(integer) &&
         ordinary_ignored_descriptor<Rational_Interval, true>(integer) &&
         ordinary_ignored_descriptor<Integer_Interval, false>(owned) &&
         ordinary_ignored_descriptor<Integer_Interval, true>(borrowed) &&
         ordinary_ignored_descriptor<Rational_Interval, false>(selected) &&
         ordinary_ignored_descriptor<Rational_Interval, true>(selected) &&
         ordinary_ignored_descriptor<Integer_Interval, false>(selected) &&
         ordinary_ignored_descriptor<Integer_Interval, true>(selected) &&
         ordinary_ignored_descriptor<Test::rt_r_oc, false>(selected) &&
         ordinary_ignored_descriptor<Test::rt_r_oc, true>(selected) &&
         source == mpq_class(7, 3) && owned.value() == source &&
         &borrowed.value() == &source && &selected.value() == &source;
}

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000720
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
ordinary_arithmetic_profile() {
  const I x = bounded<I>(2, 4), y(2);
  for (unsigned op = 0; op < 5; ++op) {
    const int lower = op == 0   ? -4
                      : op == 1 ? 4
                      : op == 2 ? 0
                      : op == 3 ? 4
                                : 1;
    const int upper = op == 0   ? -2
                      : op == 1 ? 6
                      : op == 2 ? 2
                      : op == 3 ? 8
                                : 2;
    for (unsigned alias = 0; alias < 3; ++alias) {
      I a(x), b(y), separate(-7);
      I& target = alias == 0 ? separate : alias == 1 ? a : b;
      I_Result flags;
      if (op == 0) {
        flags = target.neg_assign(a);
      } else if (op == 1) {
        flags = target.add_assign(a, b);
      } else if (op == 2) {
        flags = target.sub_assign(a, b);
      } else if (op == 3) {
        flags = target.mul_assign(a, b);
      } else {
        flags = target.div_assign(a, b);
      }
      if (!endpoints(target, lower, upper) ||
          !claims(flags, I_SOME, true,
                  (alias == 1 && lower == 2 && upper == 4) ||
                    (alias == 2 && lower == 2 && upper == 2))) {
        return false;
      }
      if (alias != 1 && !endpoints(a, 2, 4)) {
        return false;
      }
      if (alias != 2 && !endpoints(b, 2, 2)) {
        return false;
      }
    }
  }
  I same(2);
  I_Result flags = same.add_assign(same, same);
  if (!endpoints(same, 4, 4) || !claims(flags, I_SINGLETON, true, false)) {
    return false;
  }
  flags = same.sub_assign(same, same);
  if (!endpoints(same, 0, 0) || !claims(flags, I_SINGLETON, true, false)) {
    return false;
  }
  same.assign(2);
  flags = same.mul_assign(same, same);
  if (!endpoints(same, 4, 4) || !claims(flags, I_SINGLETON, true, false)) {
    return false;
  }
  flags = same.div_assign(same, same);
  return endpoints(same, 1, 1) && claims(flags, I_SINGLETON, true, false) &&
         endpoints(x, 2, 4) && endpoints(y, 2, 2);
}

/*! @verifies PPL-SPEC-000729 Checks additive-inverse result claims and
   aliases.
    @verifies PPL-SPEC-000730 Checks sum/difference claims and both receiver
   aliases.
    @verifies PPL-SPEC-000731 Checks product claims and all-source aliases.
    @verifies PPL-SPEC-000732 Checks exact ordinary quotient claims and
   aliases.
*/
bool
ordinary_arithmetic_results_and_aliases() {
  return ordinary_arithmetic_profile<Rational_Interval>() &&
         ordinary_arithmetic_profile<Integer_Interval>() &&
         ordinary_arithmetic_profile<
           Interval<int, Integer_Interval_Info>>() &&
         ordinary_arithmetic_profile<
           Interval<signed char, Rational_Interval_Info>>();
}

/*!
  @verifies PPL-SPEC-000681
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000720
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
singular_profile() {
  const I crossing = bounded<I>(-1, 1);
  for (unsigned numerator = 0; numerator < 3; ++numerator) {
    for (unsigned alias = 0; alias < 3; ++alias) {
      I x = numerator == 0   ? I(0)
            : numerator == 1 ? bounded<I>(1, 2)
                             : crossing;
      I y(crossing), separate(7);
      I& target = alias == 0 ? separate : alias == 1 ? x : y;
      const I_Result flags = target.div_assign(x, y);
      // Defined images are {0}, two separated rays, or the whole real line.
      if (!target.OK() || !target.is_universe() ||
          flags != (I_UNIVERSE | I_SINGULARITIES) ||
          !claims(flags, I_UNIVERSE, numerator == 2, false, true)) {
        return false;
      }
      if (alias != 1 && !(x == (numerator == 0   ? I(0)
                                : numerator == 1 ? bounded<I>(1, 2)
                                                 : crossing))) {
        return false;
      }
      if (alias != 2 && !(y == crossing)) {
        return false;
      }
    }
  }
  I same(crossing);
  const I_Result all_alias = same.div_assign(same, same);
  if (!same.is_universe() || all_alias != (I_UNIVERSE | I_SINGULARITIES)) {
    return false;
  }
  I value(7), zero(0);
  const I_Result no_defined_quotient = value.div_assign(I(2), zero);
  if (!value.OK() || !value.is_empty() ||
      !claims(no_defined_quotient, I_EMPTY, true, false)) {
    return false;
  }
  const I_Result empty = value.div_assign(I(EMPTY), crossing);
  return value.is_empty() && claims(empty, I_EMPTY, true, true);
}

/*! @verifies PPL-SPEC-000732 Checks singular crossing division with both
   exact and inexact universe images, empty/zero operands and every alias.
    @verifies PPL-SPEC-000681 Checks whole-operation facts instead of
   forwarding exactness of a universe assignment.
*/
bool
singular_division_reports_only_established_facts() {
  if (!singular_profile<Rational_Interval>() ||
      !singular_profile<Integer_Interval>() ||
      !singular_profile<Interval<int, Integer_Interval_Info>>() ||
      !singular_profile<Interval<signed char, Rational_Interval_Info>>()) {
    return false;
  }
  for (int numerator : {0, 2}) {
    const mpq_class scalar(numerator), saved(scalar);
    for (bool alias : {false, true}) {
      Rational_Interval divisor = bounded<Rational_Interval>(-1, 1);
      Rational_Interval separate(7);
      Rational_Interval& result = alias ? divisor : separate;
      const I_Result flags = result.div_assign(scalar, divisor);
      // Scalar zero has only zero defined quotients; scalar two has two rays.
      // Neither literal image is the returned conservative universe.
      if (!result.OK() || !result.is_universe() ||
          flags != (I_UNIVERSE | I_SINGULARITIES) ||
          !claims(flags, I_UNIVERSE, false, false, true) || scalar != saved ||
          (!alias && !endpoints(divisor, -1, 1))) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000681
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000720
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
wrap_profile() {
  for (unsigned example = 0; example < 6; ++example) {
    const int lower = example == 0                   ? 0
                      : example == 1 || example == 2 ? 254
                      : example == 3                 ? 2
                      : example == 4                 ? 257
                                                     : -130;
    const int upper = example == 0                   ? 256
                      : example == 1 || example == 2 ? 257
                      : example == 3                 ? 3
                      : example == 4                 ? 258
                                                     : -126;
    I value = bounded<I>(lower, upper);
    const I refinement = example < 2    ? value
                         : example == 5 ? bounded<I>(-128, 127)
                                        : bounded<I>(0, 255);
    const int expected_lower = example < 2    ? lower
                               : example == 2 ? 0
                               : example == 3 ? 2
                               : example == 4 ? 1
                                              : -128;
    const int expected_upper = example < 2    ? upper
                               : example == 2 ? 255
                               : example == 3 ? 3
                               : example == 4 ? 2
                                              : 127;
    const I_Result flags = value.wrap_assign(
      BITS_8, example == 5 ? SIGNED_2_COMPLEMENT : UNSIGNED, refinement);
    if (!endpoints(value, expected_lower, expected_upper) ||
        !claims(flags, I_SOME, false, example < 2 || example == 3) ||
        value.check_empty(flags) ||
        !(refinement == (example < 2    ? bounded<I>(lower, upper)
                         : example == 5 ? bounded<I>(-128, 127)
                                        : bounded<I>(0, 255)))) {
      return false;
    }
  }
  I value(257);
  const I_Result singleton = value.wrap_assign(BITS_8, UNSIGNED, 1);
  if (!endpoints(value, 1, 1) ||
      !claims(singleton, I_SINGLETON, true, false)) {
    return false;
  }
  value.assign(2);
  const I_Result self = value.wrap_assign(BITS_8, UNSIGNED, value);
  if (!endpoints(value, 2, 2) || !claims(self, I_SINGLETON, true, true)) {
    return false;
  }
  const I_Result borrowed =
    value.wrap_assign(BITS_8, UNSIGNED, value.lower());
  if (!endpoints(value, 2, 2) || !claims(borrowed, I_SINGLETON, true, true)) {
    return false;
  }
  value.assign(EMPTY);
  const I_Result empty = value.wrap_assign(BITS_8, UNSIGNED, 1);
  return value.is_empty() && claims(empty, I_EMPTY, true, true);
}

/*! @verifies PPL-SPEC-001042 Checks full-period assignment, split/join,
   ordinary intersections, signed residues, copied/self/borrowed refinements
   and empty inputs.
    @verifies PPL-SPEC-000681 Checks forwarded aggregate shape/change claims
   against independently known output intervals.
*/
bool
wrapping_forwards_truthful_results() {
  return wrap_profile<Rational_Interval>() &&
         wrap_profile<Integer_Interval>() &&
         wrap_profile<Interval<int, Integer_Interval_Info>>();
}

/*! @verifies PPL-SPEC-000716 Checks existential no-op and genuine refinement
   flags.
    @verifies PPL-SPEC-000717 Checks universal vacuity and alias no-op flags.
    @verifies PPL-SPEC-000718 Checks constructed interval results against
   literal constraint intersections.
*/
bool
constraint_results_keep_their_logical_meaning() {
  Rational_Interval value = bounded<Rational_Interval>(1, 3);
  I_Result flags = value.refine_existential(LESS_OR_EQUAL, mpq_class(4));
  if (!endpoints(value, 1, 3) || !claims(flags, I_SOME, true, true)) {
    return false;
  }
  flags = value.refine_existential(LESS_OR_EQUAL, mpq_class(2));
  if (!endpoints(value, 1, 2) || !claims(flags, I_SOME, true, false)) {
    return false;
  }
  flags = value.refine_universal(LESS_OR_EQUAL, Rational_Interval(EMPTY));
  if (!endpoints(value, 1, 2) || !claims(flags, I_SOME, true, true)) {
    return false;
  }
  flags = value.refine_universal(EQUAL, value);
  if (!value.is_empty() || !claims(flags, I_EMPTY, true, false)) {
    return false;
  }
  flags = value.build(i_constraint(GREATER_OR_EQUAL, 1),
                      i_constraint(LESS_OR_EQUAL, 3));
  return endpoints(value, 1, 3) && claims(flags, I_SOME, true, false) &&
         !value.check_empty(flags);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Restore hardware direction after interval result-claim controls.
  @verifies PPL-SPEC-000681
  @verifies PPL-SPEC-000732
*/
struct Upward_Rounding {
  fpu_rounding_control_word_type saved;

  /*!
    \brief Restore hardware direction after interval result-claim controls.
    @verifies PPL-SPEC-000681
    @verifies PPL-SPEC-000732
  */
  Upward_Rounding()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*!
    \brief Restore hardware direction after interval result-claim controls.
    @verifies PPL-SPEC-000681
    @verifies PPL-SPEC-000732
  */
  ~Upward_Rounding() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000720
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-001042
*/
template <typename T>
bool
floating_profile() {
  using I = Interval<T, Floating_Real_Open_Interval_Info>;
  if (!assignment_profile<I>() || !set_profile<I>() ||
      !ignored_profile<I>() || !ordinary_arithmetic_profile<I>() ||
      !singular_profile<I>() || !wrap_profile<I>()) {
    return false;
  }
  I converted(2);
  const mpq_class third(1, 3);
  const I_Result flags = converted.assign(third);
  return converted.OK() && exact(converted.lower()) < third &&
         exact(converted.upper()) > third &&
         claims(flags, I_SOME, false, false) &&
         !converted.check_empty(flags) && third == mpq_class(1, 3);
}
#endif

/*! @verifies PPL-SPEC-000711 Checks exact and rounded assignment for each
   available native format.
    @verifies PPL-SPEC-000712 Checks disconnected native hull results and
   aliases.
    @verifies PPL-SPEC-000715 Checks native difference result claims.
    @verifies PPL-SPEC-000720 Checks ignored descriptors for each native
   format, including empty receivers.
    @verifies PPL-SPEC-000729
    @verifies PPL-SPEC-000730
    @verifies PPL-SPEC-000731
    @verifies PPL-SPEC-000732 Checks native arithmetic and singular division
   flags with restored FPU state.
    @verifies PPL-SPEC-001042 Checks native wrap result forwarding.
*/
bool
native_floating_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const Upward_Rounding rounding;
#if PPL_SUPPORTED_FLOAT
  ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_profile<long double>() && ok;
#endif
#endif
  return ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(complete_logical_flag_words);
DO_TEST(numerical_pairs_leave_logical_facts_unknown);
DO_TEST(assignments_and_included_infinities);
DO_TEST(set_images_preserve_truthful_result_claims);
DO_TEST(ignored_descriptors_preserve_all_shapes);
DO_TEST(ordinary_arithmetic_results_and_aliases);
DO_TEST(singular_division_reports_only_established_facts);
DO_TEST(wrapping_forwards_truthful_results);
DO_TEST(constraint_results_keep_their_logical_meaning);
DO_TEST(native_floating_profiles);
END_MAIN
