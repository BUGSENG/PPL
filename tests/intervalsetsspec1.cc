/* Interval assignment and set operations against an independent real-set
model. Copyright (C) 2001-2010 Roberto Bagnara Copyright
(C) 2010-2026 BUGSENG srl (http://bugseng.com)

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
#include <array>
#include <iostream>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
*/
constexpr unsigned all_cells = (1U << 11) - 1;

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000713
*/
struct Model {
  int lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
*/
const std::array<mpq_class, 11> samples{{-3, -2, mpq_class(-3, 2), -1,
                                         mpq_class(-1, 2), 0, mpq_class(1, 2),
                                         1, mpq_class(3, 2), 2, 3}};

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
*/
bool
member(const Model& x, const mpq_class& q) {
  return !x.empty && (x.lo == -3 || q > x.lo || (q == x.lo && !x.open_lo)) &&
         (x.hi == 3 || q < x.hi || (q == x.hi && !x.open_hi));
}

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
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
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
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
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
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
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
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
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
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

/*! @verifies PPL-SPEC-000711 Checks exact same-profile assignment,
 * self-assignment and explicit degenerate values. */
bool
assignment_values() {
  for (const Model& model : models()) {
    Rational_Interval source = interval(model), value(19);
    value.assign(source);
    if (!matches(value, model) || !matches(source, model)) {
      return false;
    }
    value.assign(value);
    if (!matches(value, model)) {
      return false;
    }
    value.assign(EMPTY);
    if (!value.OK() || !value.is_empty()) {
      return false;
    }
    value.assign(UNIVERSE);
    if (!value.OK() || !value.is_universe()) {
      return false;
    }
  }
  Rational_Interval scalar(EMPTY);
  for (int n = -8; n <= 8; ++n) {
    mpq_class q(n, 3);
    q.canonicalize();
    scalar.assign(q);
    if (!scalar.OK() || !scalar.is_singleton() || scalar.lower() != q ||
        scalar.upper() != q) {
      return false;
    }
    if (&(scalar = q) != &scalar || scalar.lower() != q) {
      return false;
    }
  }
  Integer_Interval integral(EMPTY);
  integral.assign(mpq_class(1, 3));
  return integral.OK() && integral.lower() == 0 && integral.upper() == 1 &&
         integral.contains(mpq_class(1, 3));
}

/*!
  @verifies PPL-SPEC-000711
*/
struct Extended_Number_Policy : Checked_Number_Transparent_Policy<mpq_class> {
  static constexpr bool has_infinity = true;
  static constexpr bool has_nan = true;
};

/*!
  \brief Run exact interval set-operation controls.
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
*/
struct Extended_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
  static constexpr bool may_contain_infinity = true;
};

/*!
  @verifies PPL-SPEC-000711
*/
using Extended_Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000711
*/
using Extended_Interval =
  Interval<Extended_Number,
           Interval_Info_Bitset<unsigned, Extended_Info_Policy>>;

/*!
  @verifies PPL-SPEC-000711
*/
bool
included_bounds(const Extended_Interval& value, int lower, int upper) {
  return value.OK() && !value.is_empty() && !value.lower_is_open() &&
         !value.upper_is_open() && infinity_sign(value.lower()) == lower &&
         infinity_sign(value.upper()) == upper;
}

/*! @verifies PPL-SPEC-000711 Checks included-infinity assignment, finite
 * reset and complete-carrier restoration with exact GMP endpoints. */
bool
included_infinity_assignment() {
  const Extended_Number minus(MINUS_INFINITY), plus(PLUS_INFINITY);
  Extended_Interval value(-2);
  value.join_assign(3);
  value.remove_inf();
  value.remove_sup();
  for (unsigned origin = 0; origin != 5; ++origin) {
    value.set_infinities();
    if (!included_bounds(value, -1, 1) || !value.is_universe() ||
        value.is_singleton() || !value.contains(minus) ||
        !value.contains(plus)) {
      return false;
    }
    for (int n : {-100, 0, 100}) {
      if (!value.contains(n)) {
        return false;
      }
    }
    value.remove_inf();
    value.remove_sup();
    value.assign(MINUS_INFINITY);
    if (!included_bounds(value, -1, -1) || !value.is_singleton() ||
        !value.contains(minus) || value.contains(plus) || value.contains(0)) {
      return false;
    }
    value.assign(-2);
    value.join_assign(3);
    value.remove_inf();
    value.remove_sup();
    value.assign(PLUS_INFINITY);
    if (!included_bounds(value, 1, 1) || !value.is_singleton() ||
        !value.contains(plus) || value.contains(minus) || value.contains(0)) {
      return false;
    }
    value.assign(mpq_class(-7, 3));
    if (!included_bounds(value, 0, 0) || !value.is_singleton() ||
        value.lower() != mpq_class(-7, 3) ||
        value.upper() != mpq_class(-7, 3)) {
      return false;
    }
    if (origin == 0) {
      value.assign(EMPTY);
    } else if (origin == 1) {
      value.assign(UNIVERSE);
    } else if (origin == 2) {
      value.assign(MINUS_INFINITY);
    } else {
      value.assign(PLUS_INFINITY);
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
*/
bool
set_matrix(unsigned operation) {
  const auto values = models();
  for (const Model& xm : values) {
    for (const Model& ym : values) {
      const unsigned xb = mask(xm), yb = mask(ym);
      const Model expected = hull(operation == 0   ? xb | yb
                                  : operation == 1 ? xb & yb
                                                   : xb & ~yb & all_cells);
      for (unsigned owner = 0; owner != 4; ++owner) {
        Rational_Interval left = interval(xm), right = interval(ym),
                          separate(19);
        Rational_Interval& out = owner == 1   ? left
                                 : owner == 2 ? right
                                              : separate;
        I_Result status = I_ANY;
        if (owner == 3) {
          separate.assign(left);
          if (operation == 0) {
            status = out.join_assign(right);
          } else if (operation == 1) {
            status = out.intersect_assign(right);
          } else {
            status = out.difference_assign(right);
          }
        } else {
          if (operation == 0) {
            status = out.join_assign(left, right);
          } else if (operation == 1) {
            status = out.intersect_assign(left, right);
          } else {
            status = out.difference_assign(left, right);
          }
        }
        if (!matches(out, expected) || (owner != 1 && !matches(left, xm)) ||
            (owner != 2 && !matches(right, ym))) {
          std::cerr << "operation=" << operation << " owner=" << owner
                    << " x=" << xb << " y=" << yb << '\n';
          return false;
        }
        if (operation == 1 &&
            status != (expected.empty ? I_EMPTY : I_NOT_EMPTY)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000712 Checks least interval hulls against literal
 * endpoint-and-cell union, with receiver aliases. */
bool
joins() {
  return set_matrix(0);
}

/*! @verifies PPL-SPEC-000714 Checks exact intersections, shape result and
 * aliases against literal endpoint-and-cell intersection. */
bool
intersections() {
  return set_matrix(1);
}

/*! @verifies PPL-SPEC-000715 Checks interval hulls of literal differences,
 * asymmetric operands and receiver aliases. */
bool
differences() {
  return set_matrix(2);
}

/*! @verifies PPL-SPEC-000713 Checks union gap detection, all touching
 * topologies and preserved sources. */
bool
geometric_joinability() {
  const auto values = models();
  for (const Model& xm : values) {
    for (const Model& ym : values) {
      if (xm.empty || ym.empty) {
        continue;
      }
      const unsigned joined = mask(xm) | mask(ym);
      const bool expected = mask(hull(joined)) == joined;
      const Rational_Interval left = interval(xm), right = interval(ym);
      if (left.can_be_exactly_joined_to(right) != expected ||
          !matches(left, xm) || !matches(right, ym)) {
        return false;
      }
    }
  }
  Integer_Interval left(0);
  left.join_assign(1);
  Rational_Interval right(1);
  right.join_assign(mpq_class(3, 2));
  return left.can_be_exactly_joined_to(right) &&
         right.can_be_exactly_joined_to(left) && left.lower() == 0 &&
         left.upper() == 1 && right.upper() == mpq_class(3, 2);
}

/*! @verifies PPL-SPEC-000711 Checks mixed-policy singleton conversion and
   scalar assignment.
    @verifies PPL-SPEC-000712 Checks scalar operands, triple aliasing and
   inexact hull enclosure.
    @verifies PPL-SPEC-000714 Checks scalar operands, triple aliasing and
   inexact intersection enclosure.
    @verifies PPL-SPEC-000715 Checks scalar subtraction, triple aliasing and
   complementary topology.
*/
bool
scalar_policy_and_alias_cases() {
  for (const Model& model : models()) {
    Rational_Interval value = interval(model);
    value.join_assign(value, value);
    if (!matches(value, model)) {
      return false;
    }
    value.intersect_assign(value, value);
    if (!matches(value, model)) {
      return false;
    }
    value.difference_assign(value, value);
    if (!value.OK() || !value.is_empty()) {
      return false;
    }
  }
  const Model model{-1, 1, false, false, false};
  const Rational_Interval base = interval(model);
  Rational_Interval result(EMPTY);
  result.join_assign(base, 2);
  if (!matches(result, {-1, 2, false, false, false})) {
    return false;
  }
  result.join_assign(-2, base);
  if (!matches(result, {-2, 1, false, false, false})) {
    return false;
  }
  result.intersect_assign(base, 0);
  if (!matches(result, {0, 0, false, false, false})) {
    return false;
  }
  result.intersect_assign(2, base);
  if (!result.is_empty()) {
    return false;
  }
  result.difference_assign(base, -1);
  if (!matches(result, {-1, 1, true, false, false})) {
    return false;
  }
  result.difference_assign(0, base);
  if (!result.is_empty()) {
    return false;
  }
  result.assign(base);
  result.difference_assign(1);
  if (!matches(result, {-1, 1, false, true, false})) {
    return false;
  }
  result.assign(base);
  result.join_assign(2);
  if (!matches(result, {-1, 2, false, false, false})) {
    return false;
  }
  result.assign(base);
  result.intersect_assign(1);
  if (!matches(result, {1, 1, false, false, false})) {
    return false;
  }
  Integer_Interval coarse(EMPTY);
  const mpq_class third(1, 3), two_thirds(2, 3);
  coarse.join_assign(third, two_thirds);
  if (!coarse.OK() || !coarse.contains(third) ||
      !coarse.contains(two_thirds)) {
    return false;
  }
  Rational_Interval rational(third);
  rational.join_assign(two_thirds);
  Integer_Interval integral(0);
  integral.join_assign(2);
  coarse.intersect_assign(integral, rational);
  return coarse.OK() && coarse.contains(third) &&
         coarse.contains(two_thirds) && matches(base, model);
}
} // namespace

/*!
  \brief Run the intervalsetsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
*/
int
main() {
  const std::array<bool (*)(), 7> checks{
    {assignment_values, included_infinity_assignment, joins,
     geometric_joinability, intersections, differences,
     scalar_policy_and_alias_cases}};
  for (unsigned n = 0; n < checks.size(); ++n) {
    if (!checks[n]()) {
      std::cerr << "interval set contract group " << n + 1 << " failed\n";
      return 1;
    }
  }
  return 0;
}
