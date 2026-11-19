/* Interval constraint construction and endpoint enlargement contracts.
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
#include <array>
#include <cfenv>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
struct Model {
  int lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
const std::array<mpq_class, 11> samples{{-3, -2, mpq_class(-3, 2), -1,
                                         mpq_class(-1, 2), 0, mpq_class(1, 2),
                                         1, mpq_class(3, 2), 2, 3}};

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
bool
member(const Model& x, const mpq_class& q) {
  return !x.empty && (x.lo == -3 || q > x.lo || (q == x.lo && !x.open_lo)) &&
         (x.hi == 3 || q < x.hi || (q == x.hi && !x.open_hi));
}

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
*/
unsigned
mask(const Model& x) {
  unsigned result = 0;
  for (unsigned n = 0; n < samples.size(); ++n) {
    if (member(x, samples[n])) {
      result |= 1U << n;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
*/
Model
hull(unsigned bits) {
  if (!bits) {
    return {0, 0, false, false, true};
  }
  unsigned first = 0, last = 10;
  while (!(bits & (1U << first))) {
    ++first;
  }
  while (!(bits & (1U << last))) {
    --last;
  }
  const int lo = first == 0 ? -3 : static_cast<int>((first + 1) / 2) - 3;
  const int hi = last == 10 ? 3 : static_cast<int>(last / 2) - 2;
  return {lo, hi, first % 2 == 0, last % 2 == 0, false};
}

/*!
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
std::vector<Model>
models() {
  std::vector<Model> result{{0, 0, false, false, true}};
  for (int lo = -3; lo <= 2; ++lo) {
    for (int hi = lo; hi <= 3; ++hi) {
      if (hi == -3 || lo == 3) {
        continue;
      }
      for (bool ol : {false, true}) {
        for (bool oh : {false, true}) {
          if ((lo == -3 && ol) || (hi == 3 && oh)) {
            continue;
          }
          result.push_back({lo, hi, ol, oh, lo == hi && (ol || oh)});
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
Rational_Interval
interval(const Model& model) {
  Rational_Interval value(model.empty ? EMPTY : UNIVERSE);
  if (!model.empty) {
    if (model.lo != -3) {
      value.add_constraint(i_constraint(
        model.open_lo ? GREATER_THAN : GREATER_OR_EQUAL, model.lo));
    }
    if (model.hi != 3) {
      value.add_constraint(
        i_constraint(model.open_hi ? LESS_THAN : LESS_OR_EQUAL, model.hi));
    }
  }
  return value;
}

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
bool
matches(const Rational_Interval& value, const Model& model) {
  if (!value.OK() || value.is_empty() != model.empty) {
    return false;
  }
  if (model.empty) {
    return true;
  }
  if (value.lower_is_boundary_infinity() != (model.lo == -3) ||
      value.upper_is_boundary_infinity() != (model.hi == 3)) {
    return false;
  }
  if (model.lo != -3 &&
      (value.lower() != model.lo || value.lower_is_open() != model.open_lo)) {
    return false;
  }
  if (model.hi != 3 &&
      (value.upper() != model.hi || value.upper_is_open() != model.open_hi)) {
    return false;
  }
  for (const mpq_class& q : samples) {
    if (value.contains(q) != member(model, q)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
*/
constexpr std::array<Relation_Symbol, 6> relations{
  {LESS_THAN, LESS_OR_EQUAL, GREATER_THAN, GREATER_OR_EQUAL, EQUAL,
   NOT_EQUAL}};

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
*/
bool
relation_holds(unsigned r, const mpq_class& a, int cutoff) {
  switch (r) {
  case 0:
    return a < cutoff;
  case 1:
    return a <= cutoff;
  case 2:
    return a > cutoff;
  case 3:
    return a >= cutoff;
  case 4:
    return a == cutoff;
  case 5:
    return a != cutoff;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
*/
Model
predicate_hull(unsigned relation, int cutoff) {
  unsigned bits = 0;
  for (unsigned n = 0; n < samples.size(); ++n) {
    if (relation_holds(relation, samples[n], cutoff)) {
      bits |= 1U << n;
    }
  }
  return hull(bits);
}

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
struct Unread_Constraint : I_Constraint_Common<Unread_Constraint> {
  Result relation;

  /*!
    @verifies PPL-SPEC-000718
    @verifies PPL-SPEC-000719
    @verifies PPL-SPEC-000720
  */
  explicit Unread_Constraint(Result r) : relation(r) {
  }

  /*!
    @verifies PPL-SPEC-000718
    @verifies PPL-SPEC-000719
    @verifies PPL-SPEC-000720
  */
  Result
  rel() const {
    return relation;
  }

  /*!
    @verifies PPL-SPEC-000718
    @verifies PPL-SPEC-000719
    @verifies PPL-SPEC-000720
  */
  const mpq_class&
  value() const {
    throw 29;
  }
};

/*! @verifies PPL-SPEC-000718 Checks single/two-constraint interval
 * abstractions, all ordinary relations, operand order and preserved cutoffs.
 */
bool
constraint_construction() {
  for (int a = -2; a <= 2; ++a) {
    for (unsigned r = 0; r < relations.size(); ++r) {
      Rational_Interval value(19);
      value.build(i_constraint(relations[r], a));
      if (!matches(value, predicate_hull(r, a))) {
        return false;
      }
      for (int b = -2; b <= 2; ++b) {
        for (unsigned t = 0; t < relations.size(); ++t) {
          const Model first = predicate_hull(r, a),
                      second = predicate_hull(t, b);
          value.build(i_constraint(relations[r], a),
                      i_constraint(relations[t], b));
          if (!matches(value, hull(mask(first) & mask(second)))) {
            return false;
          }
        }
      }
    }
  }
  const I_Constraint<mpq_class> unbound;
  Rational_Interval value(19);
  value.build();
  if (!value.is_universe()) {
    return false;
  }
  value.build(unbound);
  if (!value.is_universe()) {
    return false;
  }
  for (Result truth : {V_LGE, V_GT_MINUS_INFINITY, V_LT_PLUS_INFINITY}) {
    value.build(Unread_Constraint(truth));
    if (!value.is_universe()) {
      return false;
    }
  }
  for (Result falsity : {V_EMPTY, V_NAN}) {
    value.build(Unread_Constraint(falsity));
    if (!value.is_empty()) {
      return false;
    }
  }
  value.build(unbound, i_constraint(EQUAL, 2));
  if (!matches(value, {2, 2, false, false, false})) {
    return false;
  }
  value.build(i_constraint(EQUAL, -2), unbound);
  if (!matches(value, {-2, -2, false, false, false})) {
    return false;
  }
  value.build(Unread_Constraint(V_NAN), Unread_Constraint(V_LGE));
  if (!value.is_empty()) {
    return false;
  }
  value.build(Unread_Constraint(V_LGE), Unread_Constraint(V_NAN));
  if (!value.is_empty()) {
    return false;
  }
  value.build(i_constraint(EQUAL, 2), Unread_Constraint(V_NAN));
  if (!value.is_empty()) {
    return false;
  }
  mpq_class cutoff(1, 3);
  const auto owned = i_constraint(LESS_OR_EQUAL, cutoff, By_Value());
  Integer_Interval integral(EMPTY);
  integral.build(owned);
  return integral.OK() && integral.lower_is_boundary_infinity() &&
         !integral.upper_is_boundary_infinity() && integral.upper() == 1 &&
         !integral.upper_is_open() && integral.contains(cutoff) &&
         !integral.contains(2) && cutoff == mpq_class(1, 3) &&
         owned.value() == cutoff;
}

/*!
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000719
  @verifies PPL-SPEC-000720
*/
bool
integer_bounds(const Integer_Interval& value, long lower, long upper) {
  return value.OK() && !value.is_empty() &&
         !value.lower_is_boundary_infinity() &&
         !value.upper_is_boundary_infinity() && value.lower() == lower &&
         value.upper() == upper && !value.lower_is_open() &&
         !value.upper_is_open();
}

/*! @verifies PPL-SPEC-000718 Checks exact outward integer bounds for
   canonical rational constraints.
    @verifies PPL-SPEC-000719 Checks mixed-cutoff refinement without enlarging
   the opposite endpoint.
    @verifies PPL-SPEC-000720 Checks directed endpoint extension under a
   closed policy with preserved cutoff sources.
*/
bool
outward_integer_cutoffs() {
  for (int numerator : {-1, 1}) {
    mpq_class cutoff(numerator, 3);
    cutoff.canonicalize();
    const mpq_class saved(cutoff);
    const long floor = numerator < 0 ? -1 : 0, ceil = numerator < 0 ? 0 : 1;
    for (bool strict : {false, true}) {
      const auto lower = i_constraint(
        strict ? GREATER_THAN : GREATER_OR_EQUAL, cutoff, By_Value());
      const auto upper =
        i_constraint(strict ? LESS_THAN : LESS_OR_EQUAL, cutoff, By_Ref());
      Integer_Interval built(EMPTY);
      built.build(lower);
      if (!built.OK() || built.lower_is_boundary_infinity() ||
          built.lower() != floor || built.lower_is_open() ||
          !built.upper_is_boundary_infinity() || !built.contains(cutoff)) {
        return false;
      }
      built.build(upper);
      if (!built.OK() || !built.lower_is_boundary_infinity() ||
          built.upper_is_boundary_infinity() || built.upper() != ceil ||
          built.upper_is_open() || !built.contains(cutoff)) {
        return false;
      }
      built.build(lower, upper);
      if (!integer_bounds(built, floor, ceil) || !built.contains(cutoff)) {
        return false;
      }
      Integer_Interval refined_lower(-2);
      refined_lower.join_assign(2);
      Integer_Interval refined_upper(refined_lower);
      refined_lower.add_constraint(lower);
      refined_upper.add_constraint(upper);
      if (!integer_bounds(refined_lower, floor, 2) ||
          !integer_bounds(refined_upper, -2, ceil)) {
        return false;
      }
      Integer_Interval extended_lower(1);
      extended_lower.join_assign(2);
      Integer_Interval extended_upper(-2);
      extended_upper.join_assign(-1);
      extended_lower.lower_extend(lower);
      extended_upper.upper_extend(upper);
      if (!integer_bounds(extended_lower, floor, 2) ||
          !integer_bounds(extended_upper, -2, ceil)) {
        return false;
      }
      extended_lower.lower_extend();
      extended_upper.upper_extend();
      if (!extended_lower.OK() ||
          !extended_lower.lower_is_boundary_infinity() ||
          extended_lower.upper_is_boundary_infinity() ||
          extended_lower.upper() != 2 || extended_lower.upper_is_open() ||
          !extended_upper.OK() ||
          !extended_upper.upper_is_boundary_infinity() ||
          extended_upper.lower_is_boundary_infinity() ||
          extended_upper.lower() != -2 || extended_upper.lower_is_open()) {
        return false;
      }
      if (cutoff != saved || lower.value() != saved ||
          upper.value() != saved || &upper.value() != &cutoff) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000719 Checks constraint refinement as intersection
 * with the predicate's interval abstraction, including empty/unconstrained
 * inputs. */
bool
constraint_refinement() {
  for (const Model& original : models()) {
    for (int n = -2; n <= 2; ++n) {
      for (unsigned r = 0; r < relations.size(); ++r) {
        Rational_Interval actual = interval(original);
        actual.add_constraint(i_constraint(relations[r], n));
        if (!matches(actual,
                     hull(mask(original) & mask(predicate_hull(r, n))))) {
          return false;
        }
      }
    }
  }
  Rational_Interval actual = interval({-1, 1, false, false, false});
  const I_Constraint<mpq_class> unbound;
  actual.add_constraint(unbound);
  if (!matches(actual, {-1, 1, false, false, false})) {
    return false;
  }
  actual.add_constraint(Unread_Constraint(V_NAN));
  return actual.OK() && actual.is_empty();
}

/*! @verifies PPL-SPEC-000720 Checks independent endpoint relaxation,
 * equal-cutoff topology, no-op constraints and unbounded extension. */
bool
endpoint_extension() {
  for (const Model& original : models()) {
    if (original.empty) {
      continue;
    }
    for (int n = -2; n <= 2; ++n) {
      for (bool strict : {false, true}) {
        Rational_Interval lower = interval(original), upper(lower);
        lower.lower_extend(
          i_constraint(strict ? GREATER_THAN : GREATER_OR_EQUAL, n));
        upper.upper_extend(
          i_constraint(strict ? LESS_THAN : LESS_OR_EQUAL, n));
        Model expected_lower = original, expected_upper = original;
        if (original.lo != -3 &&
            (n < original.lo || (n == original.lo && !strict))) {
          expected_lower.lo = n;
          expected_lower.open_lo =
            n == original.lo ? original.open_lo && strict : strict;
        }
        if (original.hi != 3 &&
            (n > original.hi || (n == original.hi && !strict))) {
          expected_upper.hi = n;
          expected_upper.open_hi =
            n == original.hi ? original.open_hi && strict : strict;
        }
        if (!matches(lower, expected_lower) ||
            !matches(upper, expected_upper)) {
          return false;
        }
        lower = interval(original);
        upper = lower;
        lower.lower_extend(Unread_Constraint(V_NAN));
        upper.upper_extend(Unread_Constraint(V_NAN));
        if (!matches(lower, original) || !matches(upper, original)) {
          return false;
        }
        lower.lower_extend();
        upper.upper_extend();
        Model lo = original, hi = original;
        lo.lo = -3;
        lo.open_lo = false;
        hi.hi = 3;
        hi.open_hi = false;
        if (!matches(lower, lo) || !matches(upper, hi)) {
          return false;
        }
      }
    }
  }
  Rational_Interval value = interval({0, 1, true, true, false});
  value.lower_extend(i_constraint(EQUAL, -1));
  value.upper_extend(i_constraint(EQUAL, 2));
  if (!matches(value, {-1, 2, false, false, false})) {
    return false;
  }
  value.lower_extend(Unread_Constraint(V_LGE));
  value.upper_extend(Unread_Constraint(V_LGE));
  return value.is_universe();
}

/*!
  \brief Payload policies for interval construction and ownership controls.
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000702
*/
struct Payload_Policy : Checked_Number_Transparent_Policy<int32_t> {
  [[maybe_unused]] static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR =
    ROUND_IGNORE;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_IGNORE;
};

/*!
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000706
*/
template <typename I>
bool
payload_bounds(const I& value, int lower, int upper) {
  return value.OK() && !value.is_empty() &&
         !value.lower_is_boundary_infinity() &&
         !value.upper_is_boundary_infinity() && value.lower() == lower &&
         value.upper() == upper && !value.lower_is_open() &&
         !value.upper_is_open();
}

/*!
  \brief Payload policies for interval construction and ownership controls.
  \tparam B Interval or geometric-domain type selected for the reference
    comparison.
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000702
*/
template <typename B>
struct Payload_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = !std::numeric_limits<B>::has_infinity;
};

/*!
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000706
*/
template <typename B>
bool
inactive_payload_type() {
  using I =
    Interval<B, Interval_Info_Bitset<unsigned, Payload_Info_Policy<B>>>;
  I universe(UNIVERSE), empty(EMPTY);
  I universe_copy(universe), empty_copy(empty);
  if (!universe_copy.OK() || !universe_copy.is_universe() ||
      !empty_copy.OK() || !empty_copy.is_empty()) {
    return false;
  }
  I finite(UNIVERSE);
  finite.add_constraint(i_constraint(GREATER_OR_EQUAL, 1));
  finite.add_constraint(i_constraint(LESS_OR_EQUAL, 4));
  universe.m_swap(finite);
  if (!payload_bounds(universe, 1, 4) || !finite.OK() ||
      !finite.is_universe()) {
    return false;
  }
  empty_copy.m_swap(universe_copy);
  if (!empty_copy.OK() || !empty_copy.is_universe() || !universe_copy.OK() ||
      !universe_copy.is_empty()) {
    return false;
  }
  finite.add_constraint(i_constraint(GREATER_OR_EQUAL, 2));
  finite.add_constraint(i_constraint(LESS_OR_EQUAL, 3));
  if (!payload_bounds(finite, 2, 3)) {
    return false;
  }
  I lower(UNIVERSE);
  lower.add_constraint(i_constraint(GREATER_OR_EQUAL, 2));
  I lower_copy(lower);
  if (!lower_copy.OK() || lower_copy.is_empty() ||
      lower_copy.lower_is_boundary_infinity() || lower_copy.lower() != 2 ||
      !lower_copy.upper_is_boundary_infinity()) {
    return false;
  }
  lower_copy.add_constraint(i_constraint(LESS_OR_EQUAL, 1));
  if (!lower_copy.OK() || !lower_copy.is_empty() || !lower.OK() ||
      lower.lower() != 2 || !lower.upper_is_boundary_infinity()) {
    return false;
  }
  I singleton(UNIVERSE);
  singleton.add_constraint(i_constraint(EQUAL, 0));
  return payload_bounds(singleton, 0, 0);
}

/*! @verifies PPL-SPEC-000701 Checks initialized interval copies and
   activation of finite bounds after empty, universe and ray construction.
    @verifies PPL-SPEC-000706 Checks swaps of independent interval values with
    inactive and active endpoint payloads. */
bool
inactive_payload_copy_swap_and_activation() {
  const int incoming = std::fegetround();

  struct Restore {
    int mode;

    ~Restore() {
      std::fesetround(mode);
    }
  } restore{incoming};

  if (incoming == -1 || std::fesetround(FE_UPWARD) != 0 ||
      !inactive_payload_type<char>() || !inactive_payload_type<int>() ||
      !inactive_payload_type<mpz_class>() ||
      !inactive_payload_type<mpq_class>() ||
      !inactive_payload_type<Checked_Number<int32_t, Payload_Policy>>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!inactive_payload_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!inactive_payload_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!inactive_payload_type<long double>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
}

} // namespace

/*!
  \brief Run the intervalconstructionspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000702
*/
int
main() {
  try {
    if (!constraint_construction()) {
      std::cerr << "constraint construction failed\n";
      return 1;
    }
    if (!constraint_refinement()) {
      std::cerr << "constraint refinement failed\n";
      return 1;
    }
    if (!endpoint_extension()) {
      std::cerr << "endpoint extension failed\n";
      return 1;
    }
    if (!outward_integer_cutoffs()) {
      std::cerr << "outward integer cutoffs failed\n";
      return 1;
    }
    if (!inactive_payload_copy_swap_and_activation()) {
      std::cerr << "inactive payload copy/swap failed\n";
      return 1;
    }
  } catch (...) {
    std::cerr
      << "unexpected constraint cutoff evaluation or numerical exception\n";
    return 1;
  }
  return 0;
}
