/* Interval widening and context operation contracts.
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

#include "checked_test_conversions.hh"
#include "ppl-config.h"
#include <ranges>
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include <array>
#include <iostream>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
*/
struct Model {
  int lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
*/
const std::array<mpq_class, 11> samples{{-3, -2, mpq_class(-3, 2), -1,
                                         mpq_class(-1, 2), 0, mpq_class(1, 2),
                                         1, mpq_class(3, 2), 2, 3}};

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
*/
bool
member(const Model& x, const mpq_class& q) {
  return !x.empty && (x.lo == -3 || q > x.lo || (q == x.lo && !x.open_lo)) &&
         (x.hi == 3 || q < x.hi || (q == x.hi && !x.open_hi));
}

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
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
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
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
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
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
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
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

/*! @verifies PPL-SPEC-000721 Checks threshold selection, endpoint topology,
 * stable operands and aliasing. */
bool
threshold_widening() {
  const std::vector<std::vector<mpq_class>> ranges{
    {}, {0}, {-2, 0, 2}, {-2, -2, -1, 1, 2}, {-1, 1}, {-2, -1}};
  for (const Model& x : models()) {
    if (!x.empty) {
      for (const Model& y : models()) {
        if (!y.empty && !(mask(y) & ~mask(x))) {
          for (const auto& stops : ranges) {
            Model expected = x;
            if (x.lo != -3 && y.lo > x.lo) {
              expected.lo = -3;
              for (const auto& q : stops) {
                if (q <= x.lo) {
                  expected.lo = PPL_Test::checked_int(q.get_num());
                }
              }
              if (expected.lo == -3) {
                expected.open_lo = false;
              }
            }
            if (x.hi != 3 && y.hi < x.hi) {
              expected.hi = 3;
              for (auto& element : std::views::reverse(stops)) {
                if (element >= x.hi) {
                  expected.hi = PPL_Test::checked_int(element.get_num());
                }
              }
              if (expected.hi == 3) {
                expected.open_hi = false;
              }
            }
            auto actual = interval(x);
            const auto previous = interval(y);
            const auto stops_before = stops;
            actual.CC76_widening_assign(previous, stops.begin(), stops.end());
            if (!matches(actual, expected) || !matches(previous, y) ||
                stops != stops_before || (mask(x) & ~mask(expected))) {
              return false;
            }
          }
        }
      }
    }
  }
  const std::vector<mpq_class> stops{-2, 0, 2};
  for (const Model& x : models()) {
    if (!x.empty) {
      auto value = interval(x);
      value.CC76_widening_assign(value, stops.begin(), stops.end());
      if (!matches(value, x)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000721 Exercises the prescribed ascending recurrence
 * across threshold exhaustion. */
bool
widening_recurrence() {
  const std::vector<mpq_class> stops{-4, -2, 0, 2, 4};
  auto previous = interval({-1, 1, false, false, false});
  unsigned changes = 0;
  for (int n = 2; n < 30; ++n) {
    Rational_Interval input;
    input.build(i_constraint(GREATER_OR_EQUAL, -n),
                i_constraint(LESS_OR_EQUAL, n));
    auto current = previous;
    current.join_assign(input);
    const auto enclosure = current;
    current.CC76_widening_assign(previous, stops.begin(), stops.end());
    if (!current.contains(enclosure) || !current.contains(previous)) {
      return false;
    }
    if (!(current == previous)) {
      ++changes;
    }
    if (n > 5 && !current.is_universe()) {
      return false;
    }
    previous = current;
  }
  return changes <= 2 * stops.size() + 2;
}

/*! @verifies PPL-SPEC-000722 Compares meet preservation and return truth with
 * independent real-set cells. */
bool
context_simplification() {
  for (const Model& a : models()) {
    for (const Model& c : models()) {
      auto value = interval(a);
      const auto context = interval(c);
      const bool nonempty = value.simplify_using_context_assign(context);
      const unsigned before = mask(a) & mask(c);
      unsigned after = 0;
      for (unsigned n = 0; n < samples.size(); ++n) {
        if (value.contains(samples[n])) {
          after |= 1U << n;
        }
      }
      if (!value.OK() || nonempty != (before != 0) ||
          (after & mask(c)) != before || (mask(a) & ~after) ||
          !matches(context, c)) {
        return false;
      }
      if ((a.empty || c.empty) && !matches(value, a)) {
        return false;
      }
    }
  }
  for (const Model& a : models()) {
    auto value = interval(a);
    if (value.simplify_using_context_assign(value) == a.empty) {
      return false;
    }
    for (const auto& q : samples) {
      if (member(a, q) && !value.contains(q)) {
        return false;
      }
    }
  }
  for (bool open : {false, true}) {
    const Model original{-2, 2, open, open, false};
    const Model upper_context{-3, 2, false, open, false};
    auto actual = interval(original);
    const auto upper = interval(upper_context);
    if (!actual.simplify_using_context_assign(upper) ||
        !matches(actual, {-2, 3, open, false, false}) ||
        !matches(upper, upper_context)) {
      return false;
    }
    const Model lower_context{-2, 3, open, false, false};
    actual = interval(original);
    const auto lower = interval(lower_context);
    if (!actual.simplify_using_context_assign(lower) ||
        !matches(actual, {-3, 2, false, open, false}) ||
        !matches(lower, lower_context)) {
      return false;
    }
  }
  auto value = interval({-2, 2, false, false, false});
  const auto stronger = interval({-1, 1, false, false, false});
  if (!value.simplify_using_context_assign(stronger) ||
      !value.is_universe()) {
    return false;
  }
  value = interval({-2, -1, false, true, false});
  if (value.simplify_using_context_assign(stronger) ||
      !matches(value, {-3, -1, false, true, false})) {
    return false;
  }
  value = interval({1, 2, true, false, false});
  if (value.simplify_using_context_assign(stronger) ||
      !matches(value, {1, 3, true, false, false})) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 Checks the selected literal complement component
 * and aliased contexts. */
bool
disjoint_construction() {
  for (const Model& c : models()) {
    Model expected{0, 0, false, false, true};
    if (c.empty) {
      expected = {-3, 3, false, false, false};
    } else if (c.lo != -3) {
      expected = {-3, c.lo, false, !c.open_lo, false};
    } else if (c.hi != 3) {
      expected = {c.hi, 3, !c.open_hi, false, false};
    }
    const auto context = interval(c);
    for (const Model& original : models()) {
      auto value = interval(original);
      value.empty_intersection_assign(context);
      if (!matches(value, expected) || !matches(context, c) ||
          (mask(expected) & mask(c))) {
        return false;
      }
    }
    auto alias = context;
    alias.empty_intersection_assign(alias);
    if (!matches(alias, expected)) {
      return false;
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the intervalcontextspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000722
  @verifies PPL-SPEC-000723
*/
int
main() {
  const std::array<bool (*)(), 4> groups{
    {threshold_widening, widening_recurrence, context_simplification,
     disjoint_construction}};
  for (unsigned n = 0; n < groups.size(); ++n) {
    if (!groups[n]()) {
      std::cerr << "interval context group " << n + 1 << " failed\n";
      return 1;
    }
  }
  std::cout << "PASS interval context contracts: " << groups.size()
            << " groups\n";
}
