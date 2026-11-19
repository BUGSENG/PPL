/* Octagonal convergence with independent rational set models.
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
#include "ppl_test.hh"
#include "octagonalshapevalueoracle.hh"
#include <forward_list>
#include <optional>
#include <cstdint>

namespace {

namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Linear;
/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
using B = Octagonal_Shape<mpq_class>;

// The model eliminates real variables over rationals; it does not invoke a
// PPL geometric operation to predict another PPL geometric operation.
/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
std::vector<std::vector<int>>
forms(unsigned n) {
  auto result = O::normals(n);
  for (auto& a : result) {
    if (std::count_if(a.begin(), a.end(), [](int v) {
          return v != 0;
        }) == 1) {
      for (int& v : a) {
        v *= 2;
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
std::optional<mpq_class>
support(unsigned n, const Halfspaces& rows, const std::vector<int>& a) {
  const auto range =
    C::project(n, rows, std::vector<mpq_class>(a.begin(), a.end()));
  if (range.empty) {
    throw std::logic_error("Empty support-model input.");
  }
  return range.axis.upper_infinite
           ? std::nullopt
           : std::optional<mpq_class>(range.axis.upper);
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001219
*/
Halfspaces
cc76(unsigned n, const Halfspaces& current, const Halfspaces& previous,
     const std::vector<mpq_class>& stops) {
  if (n == 0 || O::empty(n, previous)) {
    return current;
  }
  Halfspaces result;
  for (const auto& a : forms(n)) {
    auto x = support(n, current, a), y = support(n, previous, a);
    if (!x) {
      continue;
    }
    if (y && *y < *x) {
      const auto next =
        std::find_if(stops.begin(), stops.end(), [&](const auto& stop) {
          return stop >= *x;
        });
      if (next == stops.end()) {
        continue;
      }
      x = *next;
    }
    result.push_back({std::vector<mpq_class>(a.begin(), a.end()), *x, false});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001219
*/
Halfspaces
semantic(unsigned n, const Halfspaces& current, const Halfspaces& previous) {
  if (O::empty(n, previous) || O::affine_dimension(n, previous) == 0 ||
      O::affine_dimension(n, previous) != O::affine_dimension(n, current)) {
    return current;
  }
  Halfspaces basis = previous;
  for (std::size_t i = 0; i < basis.size();) {
    auto without = basis;
    without.erase(without.begin() + i);
    if (C::subset(n, without, {basis[i]})) {
      basis.swap(without);
    } else {
      ++i;
    }
  }
  Halfspaces kept;
  for (const auto& row : basis) {
    if (C::subset(n, current, {row})) {
      kept.push_back(row);
    }
  }
  return kept;
}

/*!
  @verifies PPL-SPEC-001218
*/
Halfspaces
narrow(unsigned n, const Halfspaces& current, const Halfspaces& previous) {
  if (n == 0 || O::empty(n, current)) {
    return current;
  }
  Halfspaces result;
  for (const auto& a : forms(n)) {
    auto bound = support(n, previous, a);
    if (!bound) {
      bound = support(n, current, a);
    }
    if (bound) {
      result.push_back(
        {std::vector<mpq_class>(a.begin(), a.end()), *bound, false});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001219
*/
Halfspaces
joined(Halfspaces first, const Halfspaces& second) {
  first.insert(first.end(), second.begin(), second.end());
  return first;
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
Halfspaces
rows(unsigned n, const std::vector<Linear>& system) {
  return V::halfspaces(n, system);
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
B
shape(unsigned n, const std::vector<Linear>& system) {
  return B(V::constraints(n, system));
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
bool
matches(const B& actual, unsigned n, const Halfspaces& expected) {
  return O::matches(actual, n, expected);
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
const std::vector<mpq_class> default_stops{-2, -1, 0, 1, 2};

/*! @verifies PPL-SPEC-001214
    @verifies PPL-SPEC-001215 Checks doubled unary thresholds and independent
    relational supports, including stable and absent bounds. */
bool
threshold_models() {
  const std::vector<std::vector<Linear>> previous{
    {{{-2}, 0, 1}},
    {{{-2}, -1, 1}},
    {{{2}, 2, 1}, {{-2}, 0, 1}},
    {{{-1, -1}, 1, 1}, {{1, -1}, 0, 1}},
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 1, 1}}};
  const std::vector<std::vector<Linear>> current{
    {{{-2}, 1, 1}},
    {{{-2}, 0, 1}},
    {{{2}, 2, 1}, {{-2}, 3, 1}},
    {{{-1, -1}, 2, 1}, {{1, -1}, 0, 1}},
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 2, 1}}};
  const std::vector<std::vector<mpq_class>> ranges{
    {}, {-2, -1, 0, 1, 2}, {-3, -1, 0, 2, 2, 5}};
  for (unsigned k = 0; k < previous.size(); ++k) {
    const unsigned n = PPL_Test::checked_integer_cast<unsigned>(previous[k][0].a.size());
    const auto x = rows(n, current[k]), y = rows(n, previous[k]);
    if (!C::subset(n, y, x)) {
      return false;
    }
    const B old = shape(n, previous[k]);
    B actual = shape(n, current[k]);
    actual.CC76_extrapolation_assign(old);
    if (!matches(actual, n, cc76(n, x, y, default_stops)) ||
        !matches(old, n, y)) {
      return false;
    }
    for (const auto& stops : ranges) {
      actual = shape(n, current[k]);
      const std::forward_list<mpq_class> forward(stops.begin(), stops.end());
      actual.CC76_extrapolation_assign(old, forward.begin(), forward.end());
      if (!matches(actual, n, cc76(n, x, y, stops)) ||
          !C::subset(n, x, O::observe(actual).rows)) {
        return false;
      }
    }
  }
  // A stop at 1 bounds 2*x, hence x<=1/2 rather than x<=1.
  B half = shape(1, {{{-2}, 1, 1}});
  half.CC76_extrapolation_assign(shape(1, {{{-2}, 0, 1}}));
  return matches(half, 1, rows(1, {{{-2}, 1, 1}}));
}

/*! @verifies PPL-SPEC-001216 Checks stable facets, affine-dimension growth,
    singleton predecessors and equivalent redundant/cache histories. */
bool
semantic_models() {
  const std::vector<std::vector<Linear>> previous{
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 1, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
    {{{1, 0}, 0, 0}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
    {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}}};
  const std::vector<std::vector<Linear>> current{
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 2, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}}};
  for (unsigned k = 0; k < previous.size(); ++k) {
    const auto x = rows(2, current[k]), y = rows(2, previous[k]);
    const auto expected = semantic(2, x, y);
    if (!C::subset(2, y, x) || !C::subset(2, x, expected)) {
      return false;
    }
    for (unsigned history = 0; history != 3; ++history) {
      B actual = shape(2, current[k]), old = shape(2, previous[k]);
      if (history == 1) {
        (void) actual.constraints();
        (void) old.minimized_constraints();
      }
      if (history == 2) {
        old.add_constraint(Variable(0) + Variable(1) <= 2);
        (void) old.affine_dimension();
      }
      if (history == 1) {
        actual.widening_assign(old);
      } else {
        actual.BHMZ05_widening_assign(old);
      }
      if (!matches(actual, 2, expected) || !matches(old, 2, y)) {
        return false;
      }
    }
  }
  // Widening of the increasing intervals [0,k] reaches the stable ray
  // [0,+inf).
  B last = shape(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
  for (int step = 2; step <= 6; ++step) {
    B next = step == 2 ? shape(1, {{{1}, 0, 1}, {{-1}, step, 1}}) : last;
    next.BHMZ05_widening_assign(last);
    if (!matches(next, 1, rows(1, {{{1}, 0, 1}}))) {
      return false;
    }
    last = next;
  }
  return true;
}

/*! @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001219 Checks selected supported limits, unsupported
    rows/equalities, outward normalization and base-before-limit tokens. */
bool
limited_models() {
  const std::vector<Linear> previous{
    {{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, 0}, 3, 1}, {{0, -1}, 5, 1}};
  const std::vector<Linear> current{
    {{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, 0}, 4, 1}, {{0, -1}, 6, 1}};
  const auto x = rows(2, current), y = rows(2, previous);
  Constraint_System limits;
  limits.insert(Variable(0) <= 5);
  limits.insert(Variable(1) <= 7);
  limits.insert(Variable(0) + 2 * Variable(1) <= 16);
  limits.insert(Variable(0) >= 8); // Unsatisfied, so not selected.
  limits.insert(Variable(0) ==
                1); // Equalities are not limiting inequalities.
  const auto saved_limits = V::record(limits);
  const auto selected = rows(2, {{{-1, 0}, 5, 1}, {{0, -1}, 7, 1}});
  for (unsigned method = 0; method < 2; ++method) {
    for (unsigned tokens : {0U, 1U, 3U}) {
      B actual = shape(2, current), old = shape(2, previous);
      unsigned count = tokens;
      if (method == 0) {
        actual.limited_BHMZ05_extrapolation_assign(old, limits, &count);
      } else {
        actual.limited_CC76_extrapolation_assign(old, limits, &count);
      }
      const auto base =
        method == 0 ? semantic(2, x, y) : cc76(2, x, y, default_stops);
      const auto expected = tokens ? x : joined(base, selected);
      if (!matches(actual, 2, expected) || !matches(old, 2, y) ||
          V::record(limits) != saved_limits ||
          count != (tokens ? tokens - 1 : 0)) {
        return false;
      }
    }
  }
  // The limit can recover every bound discarded by the base widening;
  // the base precision loss still consumes its delay token.
  for (unsigned method = 0; method != 2; ++method) {
    B actual = shape(1, {{{1}, 0, 1}, {{-1}, 2, 1}});
    const B old = shape(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
    Constraint_System exact_limit;
    exact_limit.insert(Variable(0) <= 2);
    unsigned tokens = 1;
    if (method == 0) {
      actual.limited_BHMZ05_extrapolation_assign(old, exact_limit, &tokens);
    } else {
      actual.limited_CC76_extrapolation_assign(old, exact_limit, &tokens);
    }
    if (tokens != 0 ||
        !matches(actual, 1, rows(1, {{{1}, 0, 1}, {{-1}, 2, 1}}))) {
      return false;
    }
  }
  // The integer-bound profile still denotes real points; 4*x<=1 supplies
  // the outward doubled-unary bound 2*x<=1, not x<=0 or x<=1/4.
  Octagonal_Shape<mpz_class> old(1), actual(1);
  old.add_constraint(Variable(0) >= -1);
  old.add_constraint(2 * Variable(0) <= -1);
  actual.add_constraint(Variable(0) >= -1);
  actual.add_constraint(Variable(0) <= 0);
  Constraint_System quarter;
  quarter.insert(4 * Variable(0) <= 1);
  actual.limited_BHMZ05_extrapolation_assign(old, quarter);
  return O::matches(actual, 1, rows(1, {{{1}, 1, 1}, {{-2}, 1, 1}}));
}

/*! @verifies PPL-SPEC-001218 Checks the current<=previous operand order,
    finite previous bounds and recovery where previous bounds were infinite.
 */
bool
narrowing_models() {
  const std::vector<std::vector<Linear>> current{
    {{{1}, 0, 1}, {{-1}, 1, 1}},
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 2, 1}},
    {{{-1, 0}, 2, 1}, {{0, 1}, -2, 0}}};
  const std::vector<std::vector<Linear>> previous{
    {{{1}, 0, 1}},
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 4, 1}},
    {{{-1, 0}, 3, 1}, {{-1, -1}, 5, 1}}};
  for (unsigned k = 0; k < current.size(); ++k) {
    const unsigned n = PPL_Test::checked_integer_cast<unsigned>(current[k][0].a.size());
    const auto x = rows(n, current[k]), y = rows(n, previous[k]);
    const auto expected = narrow(n, x, y);
    B actual = shape(n, current[k]), old = shape(n, previous[k]);
    if (!C::subset(n, x, y)) {
      return false;
    }
    actual.CC76_narrowing_assign(old);
    if (!matches(actual, n, expected) || !matches(old, n, y) ||
        !C::subset(n, x, O::observe(actual).rows) ||
        !C::subset(n, O::observe(actual).rows, y)) {
      return false;
    }
  }
  // The first descending step recovers an absent finite bound. A later
  // tighter current bound does not overwrite that finite previous bound.
  B previous_ray = shape(1, {{{1}, 0, 1}});
  B next = shape(1, {{{1}, 0, 1}, {{-1}, 2, 1}});
  next.CC76_narrowing_assign(previous_ray);
  if (!matches(next, 1, rows(1, {{{1}, 0, 1}, {{-1}, 2, 1}}))) {
    return false;
  }
  previous_ray = next;
  next = shape(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
  next.CC76_narrowing_assign(previous_ray);
  return matches(next, 1, rows(1, {{{1}, 0, 1}, {{-1}, 2, 1}}));
}

/*! @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001219 Checks that an equality's satisfied half and
    a satisfied nonoctagonal row do not become limiting facets. */
bool
ignored_limiting_rows() {
  const auto x = rows(
    2, {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, 0}, 4, 1}, {{0, -1}, 6, 1}});
  const B old = shape(
    2, {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, 0}, 3, 1}, {{0, -1}, 5, 1}});
  Constraint_System ignored;
  ignored.insert(Variable(0) == 5);
  ignored.insert(Variable(0) == 0);
  ignored.insert(Variable(0) + 2 * Variable(1) <= 16);
  const auto expected = rows(2, {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}});
  for (unsigned method = 0; method != 2; ++method) {
    B actual = shape(
      2, {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, 0}, 4, 1}, {{0, -1}, 6, 1}});
    if (method == 0) {
      actual.limited_BHMZ05_extrapolation_assign(old, ignored);
    } else {
      actual.limited_CC76_extrapolation_assign(old, ignored);
    }
    if (!matches(actual, 2, expected) ||
        !C::subset(2, x, O::observe(actual).rows)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001219 Checks that tautological and inconsistent
    constant limits contribute no facet, including dimensioned systems. */
template <typename T>
bool
constant_limiting_rows() {
  for (unsigned method = 0; method != 2; ++method) {
    for (unsigned n : {0U, 1U, 2U}) {
      for (bool empty : {false, true}) {
        for (int truth : {-1, 1}) {
          const unsigned dimension_cases = n == 0 ? 1 : 2;
          for (unsigned k = 0; k != dimension_cases; ++k) {
            Octagonal_Shape<T> actual(n, empty ? EMPTY : UNIVERSE);
            Octagonal_Shape<T> old(n, empty ? EMPTY : UNIVERSE);
            Halfspaces expected, previous;
            if (empty) {
              expected.push_back({std::vector<mpq_class>(n), -1, false});
              previous = expected;
            } else if (n != 0) {
              const Variable x(0);
              actual.add_constraint(x >= 0);
              actual.add_constraint(x <= 2);
              old.add_constraint(x >= 0);
              old.add_constraint(x <= 1);
              std::vector<int> positive(n), negative(n);
              positive[0] = 1;
              negative[0] = -1;
              // The stable lower bound is retained. The growing upper
              // bound exceeds every default CC76 stopping point.
              expected = rows(n, {{positive, 0, 1}});
              previous = rows(n, {{positive, 0, 1}, {negative, 1, 1}});
            }
            Constraint_System limits;
            limits.insert(Linear_Expression(truth) >= 0);
            limits.set_space_dimension(k == 0 ? 0 : n);
            const auto saved_limits = V::record(limits);
            if (method == 0) {
              actual.limited_BHMZ05_extrapolation_assign(old, limits);
            } else {
              actual.limited_CC76_extrapolation_assign(old, limits);
            }
            if (!O::matches(actual, n, expected) ||
                !O::matches(old, n, previous) ||
                V::record(limits) != saved_limits) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001219 Checks duplicate and reordered limiting
    inequalities, including distinct inequalities with one rounded bound. */
template <typename T>
bool
repeated_limiting_rows() {
  const Variable x(0), y(1);
  for (unsigned method = 0; method != 2; ++method) {
    for (unsigned ordering = 0; ordering != 7; ++ordering) {
      Octagonal_Shape<T> actual(2), old(2);
      actual.add_constraint(x == 0);
      old.add_constraint(x == 0);
      if (method == 0) {
        actual.add_constraint(y >= 2);
        actual.add_constraint(y <= 3);
        old.add_constraint(2 * y >= 5);
        old.add_constraint(y <= 3);
      } else {
        actual.add_constraint(y >= 3);
        actual.add_constraint(y <= 4);
        old.add_constraint(y == 4);
      }
      const int bound = method == 0 ? 5 : 7;
      const Constraint limit = 2 * x + 2 * y <= bound;
      const Constraint weaker = 2 * x + 2 * y <= bound + 2;
      const Constraint stronger = 4 * x + 4 * y <= 2 * bound - 1;
      Constraint_System limits;
      if (ordering == 3) {
        limits.insert(weaker);
      }
      if (ordering == 5) {
        limits.insert(stronger);
      }
      limits.insert(limit);
      if (ordering == 1 || ordering == 6) {
        limits.insert(limit);
      }
      if (ordering == 2) {
        limits.insert(weaker);
      }
      if (ordering == 4 || ordering == 6) {
        limits.insert(stronger);
      }
      const auto saved_limits = V::record(limits);
      if (method == 0) {
        actual.limited_BHMZ05_extrapolation_assign(old, limits);
      } else {
        actual.limited_CC76_extrapolation_assign(old, limits);
      }
      // BHMZ05 loses the unstable lower bound and retains y<=3. CC76
      // sends the binary lower bound -3 to stop -2, retaining 2<=y<=4.
      // Rational and native floating profiles reject the tight fractional
      // limits; integral profiles round them to the retained upper bound.
      const auto expected =
        method == 0
          ? rows(2, {{{1, 0}, 0, 0}, {{0, -1}, 3, 1}})
          : rows(2, {{{1, 0}, 0, 0}, {{0, -1}, 4, 1}, {{0, 1}, -2, 1}});
      const auto previous =
        method == 0
          ? rows(2, {{{1, 0}, 0, 0}, {{0, 2}, -5, 1}, {{0, -1}, 3, 1}})
          : rows(2, {{{1, 0}, 0, 0}, {{0, 1}, -4, 0}});
      if (!O::matches(actual, 2, expected) || !O::matches(old, 2, previous) ||
          V::record(limits) != saved_limits) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001217
   @verifies PPL-SPEC-001219 */
template <typename T>
bool
limiting_rows_profile(bool constants) {
  return constants ? constant_limiting_rows<T>()
                   : repeated_limiting_rows<T>();
}

/* @verifies PPL-SPEC-001217
   @verifies PPL-SPEC-001219 */
bool
limiting_rows_profiles(bool constants) {
  bool okay = limiting_rows_profile<mpq_class>(constants) &&
              limiting_rows_profile<mpz_class>(constants) &&
              limiting_rows_profile<std::int8_t>(constants) &&
              limiting_rows_profile<std::int32_t>(constants) &&
              limiting_rows_profile<std::int64_t>(constants);
#if PPL_SUPPORTED_FLOAT
  okay = limiting_rows_profile<float>(constants) && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = limiting_rows_profile<double>(constants) && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = limiting_rows_profile<long double>(constants) && okay;
#endif
  return okay;
}

/*!
  \brief Check constant limits all profiles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001219
*/
bool
constant_limits_all_profiles() {
  return limiting_rows_profiles(true);
}

/*!
  \brief Check repeated limits all profiles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001219
*/
bool
repeated_limits_all_profiles() {
  return limiting_rows_profiles(false);
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
template <typename T>
void
apply(unsigned method, Octagonal_Shape<T>& current,
      const Octagonal_Shape<T>& previous, unsigned* tokens,
      const Constraint_System& limits) {
  switch (method) {
  case 0:
    current.CC76_extrapolation_assign(previous, tokens);
    break;
  case 1:
    current.CC76_extrapolation_assign(previous, default_stops.begin(),
                                      default_stops.end(), tokens);
    break;
  case 2:
    current.BHMZ05_widening_assign(previous, tokens);
    break;
  case 3:
    current.limited_BHMZ05_extrapolation_assign(previous, limits, tokens);
    break;
  case 4:
    current.CC76_narrowing_assign(previous);
    break;
  case 5:
    current.limited_CC76_extrapolation_assign(previous, limits, tokens);
    break;
  }
}

/*! @verifies PPL-SPEC-001214
    @verifies PPL-SPEC-001215
    @verifies PPL-SPEC-001216
    @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001218
    @verifies PPL-SPEC-001219 Checks no-effect tokens, self-aliasing,
    zero-dimensional empty/universe and lazy inconsistent entry values. */
bool
identity_empty_and_delay() {
  const Constraint_System limits;
  for (unsigned method = 0; method != 6; ++method) {
    for (unsigned n : {0U, 1U, 2U}) {
      for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
        B actual(n, kind), old(n, kind);
        unsigned tokens = 2;
        apply(method, actual, old, &tokens, limits);
        if (tokens != 2 || actual.space_dimension() != n ||
            actual.is_empty() != (kind == EMPTY)) {
          return false;
        }
      }
    }
    B actual = shape(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
    const auto before = rows(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
    unsigned tokens = 2;
    apply(method, actual, actual, &tokens, limits);
    if (tokens != 2 || !matches(actual, 1, before)) {
      return false;
    }
    B lazy = shape(1, {{{1}, -1, 1}, {{-1}, 0, 1}});
    B empty(1, EMPTY);
    apply(method, lazy, empty, &tokens, limits);
    if (!lazy.is_empty() || !lazy.OK() || tokens != 2) {
      return false;
    }
    B mixed = method == 4 ? B(1, EMPTY) : shape(1, {{{1}, 0, 1}});
    const B other = method == 4 ? B(1, UNIVERSE) : B(1, EMPTY);
    const auto mixed_before = O::observe(mixed).rows;
    apply(method, mixed, other, &tokens, limits);
    if (!matches(mixed, 1, mixed_before) || tokens != 2) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001214
    @verifies PPL-SPEC-001215
    @verifies PPL-SPEC-001216
    @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001218
    @verifies PPL-SPEC-001219 Checks rejected dimensions and strict limits
    before any represented-state or token change. */
template <typename T>
bool
invalid_arguments() {
  for (unsigned method = 0; method != 6; ++method) {
    Octagonal_Shape<T> actual(V::constraints(1, {{{1}, 0, 1}, {{-1}, 1, 1}})),
      old(2);
    const auto before = O::observe(actual).rows;
    unsigned tokens = 2;
    bool caught = false;
    try {
      apply(method, actual, old, &tokens, Constraint_System());
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    if (!caught || tokens != 2 || !O::matches(actual, 1, before)) {
      return false;
    }
  }
  for (unsigned method : {3U, 5U}) {
    for (unsigned invalid : {0U, 1U}) {
      Octagonal_Shape<T> actual(
        V::constraints(1, {{{1}, 0, 1}, {{-1}, 1, 1}})),
        old(actual);
      Constraint_System limits;
      if (invalid) {
        limits.insert(Variable(0) < 2);
      } else {
        limits.set_space_dimension(2);
      }
      unsigned tokens = 2;
      bool caught = false;
      try {
        apply(method, actual, old, &tokens, limits);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || tokens != 2 ||
          !O::matches(actual, 1, rows(1, {{{1}, 0, 1}, {{-1}, 1, 1}}))) {
        return false;
      }
    }
  }
  // A forward iterator is a distinct public threshold overload instance.
  Octagonal_Shape<T> actual(V::constraints(1, {{{1}, 0, 1}, {{-1}, 1, 1}})),
    old(2);
  const auto before = O::observe(actual).rows;
  const std::forward_list<mpq_class> stops{-2, -1, 0, 1, 2};
  unsigned tokens = 2;
  bool caught = false;
  try {
    actual.CC76_extrapolation_assign(old, stops.begin(), stops.end(),
                                     &tokens);
  } catch (const std::invalid_argument&) {
    caught = true;
  }
  if (!caught || tokens != 2 || !O::matches(actual, 1, before)) {
    return false;
  }
  old = actual;
  actual.CC76_extrapolation_assign(old, stops.begin(), stops.end(), &tokens);
  return tokens == 2 && O::matches(actual, 1, before);
}

/*!
  \brief Check invalid arguments all profiles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
bool
invalid_arguments_all_profiles() {
  bool okay =
    invalid_arguments<mpq_class>() && invalid_arguments<mpz_class>() &&
    invalid_arguments<std::int8_t>() && invalid_arguments<std::int32_t>() &&
    invalid_arguments<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = invalid_arguments<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = invalid_arguments<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = invalid_arguments<long double>() && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001214
  @verifies PPL-SPEC-001215
  @verifies PPL-SPEC-001216
  @verifies PPL-SPEC-001217
  @verifies PPL-SPEC-001218
  @verifies PPL-SPEC-001219
*/
template <typename T>
bool
profile() {
  const auto expected = rows(1, {{{1}, 0, 1}});
  for (unsigned method = 0; method != 3; ++method) {
    Octagonal_Shape<T> actual(V::constraints(1, {{{1}, 0, 1}, {{-1}, 2, 1}}));
    const Octagonal_Shape<T> old(
      V::constraints(1, {{{1}, 0, 1}, {{-1}, 1, 1}}));
    unsigned tokens = 1;
    if (method == 0) {
      actual.BHMZ05_widening_assign(old, &tokens);
    } else if (method == 1) {
      actual.widening_assign(old, &tokens);
    } else {
      actual.CC76_extrapolation_assign(old, &tokens);
    }
    if (tokens != 0 ||
        !O::matches(actual, 1, rows(1, {{{1}, 0, 1}, {{-1}, 2, 1}}))) {
      return false;
    }
    if (method == 0) {
      actual.BHMZ05_widening_assign(old, &tokens);
    } else if (method == 1) {
      actual.widening_assign(old, &tokens);
    } else {
      actual.CC76_extrapolation_assign(old, &tokens);
    }
    if (!O::matches(actual, 1, expected) || tokens != 0) {
      return false;
    }
  }
  const Octagonal_Shape<T> previous(
    V::constraints(1, {{{1}, 0, 1}, {{-1}, 1, 1}}));
  Constraint_System limits;
  limits.insert(Variable(0) <= 3);
  for (unsigned method = 0; method != 2; ++method) {
    Octagonal_Shape<T> actual(V::constraints(1, {{{1}, 0, 1}, {{-1}, 2, 1}}));
    if (method == 0) {
      actual.limited_BHMZ05_extrapolation_assign(previous, limits);
    } else {
      actual.limited_CC76_extrapolation_assign(previous, limits);
    }
    if (!O::matches(actual, 1, rows(1, {{{1}, 0, 1}, {{-1}, 3, 1}}))) {
      return false;
    }
    actual = previous;
    actual.CC76_narrowing_assign(Octagonal_Shape<T>(1));
    if (!O::matches(actual, 1, rows(1, {{{1}, 0, 1}, {{-1}, 1, 1}}))) {
      return false;
    }
  }
  // A fractional stop is assigned outward in the selected coefficient type.
  Octagonal_Shape<T> fractional(V::constraints(1, {{{-2}, 1, 1}}));
  const Octagonal_Shape<T> zero(V::constraints(1, {{{-1}, 0, 1}}));
  const std::vector<mpq_class> stop{V::q(3, 2)};
  fractional.CC76_extrapolation_assign(zero, stop.begin(), stop.end());
  const Halfspaces rounded{{{2}, C::upper_bound<T>(V::q(3, 2)), false}};
  return O::matches(fractional, 1, rounded);
}

/*! @verifies PPL-SPEC-001214
    @verifies PPL-SPEC-001215
    @verifies PPL-SPEC-001216
    @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001218
    @verifies PPL-SPEC-001219 Checks token-enabled transitions in exact,
    bounded and enabled native coefficient profiles without rounding drift. */
bool
coefficient_profiles() {
  bool ok = profile<mpq_class>() && profile<mpz_class>() &&
            profile<signed char>() && profile<std::int32_t>() &&
            profile<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  ok = ok && profile<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = ok && profile<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = ok && profile<long double>();
#endif
  return ok;
}
} // namespace

BEGIN_MAIN
DO_TEST(threshold_models);
DO_TEST(semantic_models);
DO_TEST(limited_models);
DO_TEST(narrowing_models);
DO_TEST(ignored_limiting_rows);
DO_TEST(repeated_limits_all_profiles);
DO_TEST(constant_limits_all_profiles);
DO_TEST(identity_empty_and_delay);
DO_TEST(invalid_arguments_all_profiles);
DO_TEST(coefficient_profiles);
END_MAIN
