/* Cartesian box values and independent coordinate-set models.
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
#include "Rational_Box.hh"
#include "Init_defs.hh"
#include <memory>
#include <limits>
#include <type_traits>
#include <array>
#include <iostream>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000960
*/
struct Model {
  int lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
const std::array<mpq_class, 11> samples{{-3, -2, mpq_class(-3, 2), -1,
                                         mpq_class(-1, 2), 0, mpq_class(1, 2),
                                         1, mpq_class(3, 2), 2, 3}};

/*!
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
bool
member(const Model& x, const mpq_class& q) {
  return !x.empty && (x.lo == -3 || q > x.lo || (q == x.lo && !x.open_lo)) &&
         (x.hi == 3 || q < x.hi || (q == x.hi && !x.open_hi));
}

/*!
  @verifies PPL-SPEC-000960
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
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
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
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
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
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
using Core_Box = Box<Rational_Interval>;

/*!
  @verifies PPL-SPEC-000960
*/
struct Product {
  std::vector<Model> axes;
  bool forced_empty = false;
};

/*!
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
bool
empty(const Product& x) {
  if (x.forced_empty) {
    return true;
  }
  for (const auto& a : x.axes) {
    if (a.empty) {
      return true;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
const std::array<Model, 9> alphabet{{{0, 0, false, false, true},
                                     {0, 0, false, false, false},
                                     {-1, 1, false, false, false},
                                     {-1, 1, true, true, false},
                                     {-3, 1, false, false, false},
                                     {0, 3, false, false, false},
                                     {-3, 3, false, false, false},
                                     {-1, -1, false, false, false},
                                     {0, 1, true, true, false}}};

/*!
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
std::vector<Product>
products() {
  std::vector<Product> result{{{}, false}, {{}, true}};
  for (const auto& x : alphabet) {
    result.push_back({{x}, false});
    for (const auto& y : alphabet) {
      result.push_back({{x, y}, false});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
Core_Box
box(const Product& x) {
  Core_Box result(x.axes.size(), empty(x) ? EMPTY : UNIVERSE);
  if (!empty(x)) {
    for (unsigned i = 0; i < x.axes.size(); ++i) {
      result.set_interval(Variable(i), interval(x.axes[i]));
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
bool
matches(const Core_Box& x, const Product& expected) {
  if (!x.OK() || x.space_dimension() != expected.axes.size() ||
      x.is_empty() != empty(expected)) {
    return false;
  }
  for (unsigned i = 0; i < expected.axes.size(); ++i) {
    const auto& axis = x.get_interval(Variable(i));
    if (empty(expected)) {
      if (!axis.is_empty()) {
        return false;
      }
    } else if (!matches(axis, expected.axes[i])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
subset(const Product& x, const Product& y) {
  if (empty(x)) {
    return true;
  }
  if (empty(y)) {
    return false;
  }
  for (unsigned n = 0; n < x.axes.size(); ++n) {
    if (mask(x.axes[n]) & ~mask(y.axes[n])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
disjoint(const Product& x, const Product& y) {
  if (empty(x) || empty(y)) {
    return true;
  }
  for (unsigned n = 0; n < x.axes.size(); ++n) {
    if (!(mask(x.axes[n]) & mask(y.axes[n]))) {
      return true;
    }
  }
  return false;
}

/*! @verifies PPL-SPEC-000951
    @verifies PPL-SPEC-000952 Checks Cartesian/zero-dimensional construction,
   interval aliases and allocation-independent limit rejection. */
bool
constructors_and_limits() {
  static_assert(
    std::is_same<Core_Box::interval_type, Rational_Interval>::value);
  static_assert(std::is_same<Core_Box, Rational_Box>::value);
  const Core_Box default_value;
  if (default_value.space_dimension() != 0 || default_value.is_empty() ||
      !default_value.is_universe()) {
    return false;
  }
  for (dimension_type n : {0U, 1U, 2U, 9U}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      const Core_Box value(n, kind);
      if (!value.OK() || value.space_dimension() != n ||
          value.is_empty() != (kind == EMPTY) ||
          value.is_universe() != (kind == UNIVERSE)) {
        return false;
      }
      for (dimension_type k = 0; k < n; ++k) {
        const auto& axis = value.get_interval(Variable(k));
        if (kind == EMPTY ? !axis.is_empty() : !axis.is_universe()) {
          return false;
        }
      }
    }
  }
  const Box<Integer_Interval> integral_universe(2);
  if (!integral_universe.is_universe()) {
    return false;
  }
  const auto limit = Core_Box::max_space_dimension();
  if (limit >= std::numeric_limits<dimension_type>::max()) {
    return false;
  }
  bool caught = false;
  try {
    Core_Box invalid(limit + 1);
  } catch (const std::length_error&) {
    caught = true;
  }
  return caught;
}

/*! @verifies PPL-SPEC-000953
    @verifies PPL-SPEC-000955 Checks independent copies, assignment identity,
   dimensions, self histories and both exchange forms. */
bool
ownership_and_exchange() {
  for (const auto& model : products()) {
    const auto source = box(model);
    for (auto complexity :
         {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
      Core_Box copy(source, complexity);
      if (!matches(copy, model) || !matches(source, model)) {
        return false;
      }
      copy = Core_Box(3, EMPTY);
      if (!matches(source, model)) {
        return false;
      }
    }
    Core_Box assigned(3, UNIVERSE);
    if (&(assigned = source) != &assigned || !matches(assigned, model)) {
      return false;
    }
    auto* self = &assigned;
    if (&(*self = assigned) != self || !matches(assigned, model)) {
      return false;
    }
    const Product other{{{-1, 1, true, false, false},
                         {0, 0, false, false, false},
                         {0, 1, false, true, false}},
                        false};
    auto swapped = box(other);
    assigned.m_swap(swapped);
    if (!matches(assigned, other) || !matches(swapped, model)) {
      return false;
    }
    swap(assigned, swapped);
    if (!matches(assigned, model) || !matches(swapped, other)) {
      return false;
    }
    assigned.m_swap(assigned);
    swap(assigned, assigned);
    if (!matches(assigned, model)) {
      return false;
    }
  }
  Core_Box retained = []() {
    Core_Box local(1);
    local.set_interval(Variable(0), Rational_Interval(7));
    return Core_Box(local);
  }();
  return retained.get_interval(Variable(0)).contains(7) &&
         retained.get_interval(Variable(0)).is_singleton();
}

/*! @verifies PPL-SPEC-000956
    @verifies PPL-SPEC-000959 Checks affine dimension, topology, integer
   witnesses and all empty/zero-dimensional conventions. */
bool
classification() {
  for (const auto& model : products()) {
    const auto value = box(model);
    const bool is_empty = empty(model);
    bool universe = !is_empty, closed = true, bounded = true, discrete = true,
         integer = !is_empty;
    unsigned affine = 0;
    for (const auto& a : model.axes) {
      universe = universe && a.lo == -3 && a.hi == 3;
      if (!is_empty) {
        closed =
          closed && (a.lo == -3 || !a.open_lo) && (a.hi == 3 || !a.open_hi);
        bounded = bounded && a.lo != -3 && a.hi != 3;
        discrete = discrete && a.lo == a.hi;
        affine += a.lo != a.hi;
        bool witness = false;
        for (int n = -4; n <= 4; ++n) {
          witness = witness || member(a, mpq_class(n));
        }
        integer = integer && witness;
      }
    }
    if (value.affine_dimension() != affine || value.is_empty() != is_empty ||
        value.is_universe() != universe ||
        value.is_topologically_closed() != closed ||
        value.is_bounded() != bounded || value.is_discrete() != discrete ||
        value.contains_integer_point() != integer || !matches(value, model)) {
      return false;
    }
    for (unsigned n = 0; n < model.axes.size(); ++n) {
      const bool constrained =
        is_empty || model.axes[n].lo != -3 || model.axes[n].hi != 3;
      if (value.constrains(Variable(n)) != constrained) {
        return false;
      }
    }
    bool caught = false;
    try {
      value.constrains(Variable(model.axes.size()));
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    if (!caught) {
      return false;
    }
  }
  Core_Box no_integer(2);
  Rational_Interval fractional;
  mpq_class lower(1, 3), upper(2, 3);
  fractional.build(i_constraint(GREATER_OR_EQUAL, lower),
                   i_constraint(LESS_OR_EQUAL, upper));
  no_integer.set_interval(Variable(0), fractional);
  return !no_integer.contains_integer_point() &&
         no_integer.affine_dimension() == 2;
}

/*! @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958 Checks factor views, aliasing replacements,
   invalid coordinates and dimension-specific empty recovery. */
bool
interval_views_and_replacement() {
  const Variable A(0), B(1);
  Core_Box value(2);
  const auto first = interval({-1, 1, true, false, false});
  const auto second = interval({0, 1, false, true, false});
  value.set_interval(A, first);
  value.set_interval(B, second);
  const auto& borrowed = value.get_interval(A);
  if (&borrowed != &value.get_interval(A) ||
      !matches(borrowed, {-1, 1, true, false, false})) {
    return false;
  }
  value.set_interval(B, borrowed);
  if (!matches(value.get_interval(A), {-1, 1, true, false, false}) ||
      !matches(value.get_interval(B), {-1, 1, true, false, false})) {
    return false;
  }
  value.set_interval(A, value.get_interval(A));
  if (!matches(value.get_interval(A), {-1, 1, true, false, false})) {
    return false;
  }
  for (auto kind : {EMPTY, UNIVERSE}) {
    for (unsigned d : {0U, 1U, 2U}) {
      Core_Box target(d, kind);
      const auto old = target;
      bool read = false, write = false;
      try {
        target.get_interval(Variable(d));
      } catch (const std::invalid_argument&) {
        read = true;
      }
      try {
        target.set_interval(Variable(d), first);
      } catch (const std::invalid_argument&) {
        write = true;
      }
      if (!read || !write || !(target == old)) {
        return false;
      }
      if (d > 0) {
        target.set_interval(A, first);
        if (kind == EMPTY && d >= 2) {
          if (!target.is_empty()) {
            return false;
          }
        } else if (target.is_empty() ||
                   !matches(target.get_interval(A),
                            {-1, 1, true, false, false})) {
          return false;
        }
        target.set_interval(A, Rational_Interval(EMPTY));
        if (!target.is_empty() || !target.get_interval(A).is_empty()) {
          return false;
        }
      }
    }
  }
  return matches(first, {-1, 1, true, false, false}) &&
         matches(second, {0, 1, false, true, false});
}

/*! @verifies PPL-SPEC-000960 Checks independently modeled Cartesian
 * relations, dimensional mismatch conventions and equal-value hashes. */
bool
set_relations() {
  const auto cases = products();
  for (const auto& a : cases) {
    for (const auto& b : cases) {
      const auto x = box(a), y = box(b);
      if (a.axes.size() != b.axes.size()) {
        if (x == y || !(x != y)) {
          return false;
        }
        unsigned caught = 0;
        try {
          x.contains(y);
        } catch (const std::invalid_argument&) {
          ++caught;
        }
        try {
          x.strictly_contains(y);
        } catch (const std::invalid_argument&) {
          ++caught;
        }
        try {
          x.is_disjoint_from(y);
        } catch (const std::invalid_argument&) {
          ++caught;
        }
        if (caught != 3) {
          return false;
        }
      } else {
        const bool xy = subset(b, a), yx = subset(a, b), equal = xy && yx;
        if (x.contains(y) != xy || x.strictly_contains(y) != (xy && !yx) ||
            x.is_disjoint_from(y) != disjoint(a, b) || (x == y) != equal ||
            (x != y) == equal) {
          return false;
        }
        if (equal && x.hash_code() != y.hash_code()) {
          return false;
        }
      }
      if (!matches(x, a) || !matches(y, b)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000954
    @verifies PPL-SPEC-000959 Checks directed cross-profile conversion,
   always-closed classification, relaxed openness, zero-dimensional and lazy
   empty states. */
bool
profile_conversion() {
  using Integral_Box = Box<Integer_Interval>;
  for (auto kind : {EMPTY, UNIVERSE}) {
    for (unsigned d : {0U, 1U, 2U}) {
      const Core_Box source(d, kind);
      const Integral_Box converted(source);
      if (converted.space_dimension() != d ||
          converted.is_empty() != (kind == EMPTY) ||
          converted.is_universe() != (kind == UNIVERSE) ||
          !converted.is_topologically_closed()) {
        return false;
      }
      const Integral_Box direct(d, kind);
      if (!direct.is_topologically_closed() ||
          direct.is_empty() != (kind == EMPTY) ||
          direct.is_universe() != (kind == UNIVERSE)) {
        return false;
      }
    }
  }
  Core_Box source(2);
  Rational_Interval fractional;
  mpq_class lower(-1, 3), upper(2, 3);
  fractional.build(i_constraint(GREATER_THAN, lower),
                   i_constraint(LESS_THAN, upper));
  source.set_interval(Variable(0), fractional);
  source.set_interval(Variable(1), Rational_Interval(0));
  for (auto complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    Integral_Box converted(source, complexity);
    const auto& axis = converted.get_interval(Variable(0));
    if (converted.is_empty() || converted.space_dimension() != 2 ||
        axis.lower() != -1 || axis.upper() != 1 || axis.lower_is_open() ||
        axis.upper_is_open() || !converted.is_topologically_closed() ||
        !converted.is_bounded() || converted.is_discrete() ||
        !converted.contains_integer_point()) {
      return false;
    }
    const Core_Box restored(converted);
    if (!restored.contains(source)) {
      return false;
    }
    converted.set_interval(Variable(0), Integer_Interval(7));
    if (source.get_interval(Variable(0)).lower() != mpq_class(-1, 3) ||
        source.get_interval(Variable(0)).upper() != mpq_class(2, 3)) {
      return false;
    }
  }
  Core_Box lazy(2);
  lazy.set_interval(Variable(0), Rational_Interval(EMPTY));
  const Integral_Box lazy_converted(lazy);
  return lazy_converted.is_empty() && lazy_converted.space_dimension() == 2;
}
} // namespace

/*!
  \brief Run the boxvaluesspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-000955
  @verifies PPL-SPEC-000956
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-000960
*/
int
main() {
  const std::array<bool (*)(), 6> groups{
    {constructors_and_limits, ownership_and_exchange, classification,
     interval_views_and_replacement, set_relations, profile_conversion}};
  std::unique_ptr<Init> initialized;
  for (unsigned n = 0; n < groups.size(); ++n) {
    if (n == 2) {
      initialized.reset(new Init);
    }
    if (!groups[n]()) {
      std::cerr << "box value group " << n + 1 << " failed\n";
      return 1;
    }
  }
  std::cout << "PASS box value contracts: " << groups.size() << " groups\n";
}
