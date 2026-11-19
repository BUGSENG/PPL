/* Bounded-difference convergence with independent transition models.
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
#include "bdshapeconvergenceoracle.hh"
#include <array>
#include <cstdint>
#include <forward_list>
#include <list>

namespace {

namespace W = BD_Shape_Convergence_Oracle;
namespace O = BD_Shape_Operation_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Hull;
using C::Linear;
/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
using Rows = std::vector<Linear>;

/*!
  @verifies PPL-SPEC-001120
*/
struct Pair {
  unsigned dimension;
  Rows previous, current;
};

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
std::vector<Pair>
pairs() {
  return {
    {0, {}, {}},
    {0, {{{}, -1, 1}}, {}},
    {0, {{{}, -1, 1}}, {{{}, -1, 1}}},
    {1, {{{1}, 1, 1}, {{-1}, 1, 1}}, {{{1}, 2, 1}, {{-1}, 3, 1}}},
    {1, {{{1}, 0, 0}}, {{{1}, 1, 1}, {{-1}, 3, 1}}},
    {1, {{{1}, -1, 1}, {{-1}, 0, 1}}, {{{1}, 1, 1}, {{-1}, 2, 1}}},
    {2,
     {{{1, 0}, 1, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 1, 1}, {{0, -1}, 1, 1}},
     {{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 1, 1}, {{0, -1}, 2, 1}}},
    {2,
     {{{1, -1}, 0, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 1, 1}},
     {{{1, -1}, 0, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}}},
    {2,
     {{{1, -1}, 0, 1}, {{-1, 1}, 1, 1}},
     {{{1, -1}, 0, 1}, {{-1, 1}, 2, 1}}},
    {2, {}, {}},
    {3,
     {{{1, -1, 0}, -1, 0},
      {{0, 1, -1}, -2, 0},
      {{1, 0, 0}, 0, 1},
      {{-1, 0, 0}, 1, 1}},
     {{{1, -1, 0}, -1, 0},
      {{0, 1, -1}, -2, 0},
      {{1, 0, 0}, 1, 1},
      {{-1, 0, 0}, 3, 1}}},
    {3,
     {{{1, 0, 0}, 0, 1},
      {{1, -1, 0}, 1, 1},
      {{0, 1, -1}, 1, 1},
      {{0, 0, -1}, 3, 1}},
     {{{1, 0, 0}, 0, 1},
      {{1, -1, 0}, 2, 1},
      {{0, 1, -1}, 3, 1},
      {{0, 0, -1}, 7, 1}}}};
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
Rows
limits(unsigned n) {
  if (n == 0) {
    return {};
  }
  std::vector<int> positive(n), negative(n);
  positive[0] = 1;
  negative[0] = -1;
  Rows result{{positive, 4, 1}, {negative, 5, 1}};
  auto scaled = negative;
  for (auto& a : scaled) {
    a *= 2;
  }
  result.push_back({scaled, 9, 1});
  if (n > 1) {
    std::vector<int> difference(n), sum(n);
    difference[0] = 1;
    difference[1] = -1;
    sum[0] = -1;
    sum[1] = -2;
    result.push_back({difference, -1, 0});
    result.push_back({sum, 12, 1});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
BD_Shape<T>
shape(unsigned n, Rows rows, unsigned history = 0) {
  if (history == 2) {
    std::reverse(rows.begin(), rows.end());
  }
  BD_Shape<T> value(V::constraints(n, rows));
  if (history == 1) {
    (void)value.is_empty();
    (void)value.minimized_constraints();
  }
  if (history == 2) {
    value.add_constraints(V::constraints(n, rows));
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
void
apply(unsigned operation, BD_Shape<T>& value, const BD_Shape<T>& previous,
      const Constraint_System& cs, const std::vector<mpq_class>& stops,
      unsigned* tokens) {
  switch (operation) {
  case 0:
    value.CC76_extrapolation_assign(previous, stops.begin(), stops.end(),
                                    tokens);
    break;
  case 1:
    value.CC76_extrapolation_assign(previous, tokens);
    break;
  case 2:
    value.BHMZ05_widening_assign(previous, tokens);
    break;
  case 3:
    value.limited_BHMZ05_extrapolation_assign(previous, cs, tokens);
    break;
  case 4:
    value.CC76_narrowing_assign(previous);
    break;
  case 5:
    value.limited_CC76_extrapolation_assign(previous, cs, tokens);
    break;
  case 6:
    value.H79_widening_assign(previous, tokens);
    break;
  case 7:
    value.widening_assign(previous, tokens);
    break;
  default:
    value.limited_H79_extrapolation_assign(previous, cs, tokens);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
std::optional<Hull>
base_model(unsigned operation, const Hull& current, const Hull& previous,
           const std::vector<mpq_class>& stops) {
  if (operation == 0) {
    return W::cc76<T>(current, previous, stops);
  }
  if (operation == 1 || operation == 5) {
    return W::cc76<T>(current, previous, W::default_stops());
  }
  if (operation == 2 || operation == 3) {
    return W::bhmz(current, previous);
  }
  if (operation == 4) {
    return W::narrowing(current, previous);
  }
  if (previous.empty) {
    return current;
  }
  return W::standard(current, previous);
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
bool
check(const Pair& pair, unsigned operation, unsigned history,
      const std::vector<mpq_class>& stops, int budget) {
  const bool descending = operation == 4;
  const Hull current = O::conjunction<T>(
               pair.dimension, descending ? pair.previous : pair.current),
             previous = O::conjunction<T>(
               pair.dimension, descending ? pair.current : pair.previous);
  if (!W::included(descending ? current : previous,
                   descending ? previous : current)) {
    return false;
  }
  const Rows supplied = limits(pair.dimension);
  const Constraint_System cs = V::constraints(pair.dimension, supplied);
  std::ostringstream before;
  cs.ascii_dump(before);
  BD_Shape<T> actual = shape<T>(
    pair.dimension, descending ? pair.previous : pair.current, history);
  const BD_Shape<T> donor = shape<T>(
    pair.dimension, descending ? pair.current : pair.previous, history);
  std::optional<Hull> base =
    base_model<T>(operation, current, previous, stops);
  // For numerical profiles, observe the permitted undelayed candidate and
  // evaluate the token predicate by exact mathematical set comparison.
  if (!std::numeric_limits<T>::is_exact || !base) {
    BD_Shape<T> undelayed(actual);
    const unsigned base_operation = operation == 3   ? 2
                                    : operation == 5 ? 1
                                    : operation == 8 ? 6
                                                     : operation;
    apply(base_operation, undelayed, donor, cs, stops, nullptr);
    base =
      C::projected_hull(pair.dimension, C::observe(undelayed.constraints()));
  }
  auto delayed =
    descending ? W::Delayed{*base, unsigned(budget < 0 ? 0 : budget)}
               : W::delay(current, *base, unsigned(budget < 0 ? 0 : budget));
  Hull expected = delayed.value;
  if ((operation == 3 || operation == 5) && !previous.empty &&
      !current.empty && pair.dimension != 0) {
    expected =
      O::intersection(expected, W::limiting_shape<T>(current, supplied));
  }
  if (operation == 8 && !previous.empty && !current.empty &&
      pair.dimension != 0) {
    expected =
      C::converted<T>(W::polyhedral_limit(current, expected, supplied));
  }
  if (!C::constraint_coefficients_fit(expected)) {
    return true;
  }
  unsigned counter = unsigned(budget < 0 ? 0 : budget);
  apply(operation, actual, donor, cs, stops, budget < 0 ? nullptr : &counter);
  if (!actual.OK() || !C::matches(donor, previous) ||
      !C::matches(actual, expected) ||
      (budget >= 0 && counter != delayed.tokens)) {
    return false;
  }
  std::ostringstream after;
  cs.ascii_dump(after);
  return before.str() == after.str();
}

/*! @verifies PPL-SPEC-001120 Checks the exact scalar stop rule with
    stable, increasing, infinite, relational and affine support bounds. */
bool
explicit_threshold_transitions() {
  const std::vector<std::vector<mpq_class>> thresholds{
    {},
    {-4, -2, 0, 1, 2, 4},
    {-2, -2, 0, 0, 2, 4},
    {mpq_class(-3, 2), mpq_class(-1, 2), mpq_class(1, 2), mpq_class(3, 2),
     mpq_class(7, 2)}};
  for (const auto& p : pairs()) {
    for (const auto& stops : thresholds) {
      for (unsigned history : {0U, 1U, 2U}) {
        if (!check<mpq_class>(p, 0, history, stops, -1)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001120 Checks pointer, forward-list and list ranges
    against the same independent ordered-value transition. */
bool
threshold_iterator_ranges() {
  const Pair p{2,
               {{{1, 0}, 1, 1}, {{-1, 0}, 1, 1}, {{1, -1}, 1, 1}},
               {{{1, 0}, 3, 1}, {{-1, 0}, 3, 1}, {{1, -1}, 3, 1}}};
  const std::vector<mpq_class> stops{-4, -2, 0, 2, 4};
  const Hull expected =
    W::cc76<mpq_class>(O::conjunction<mpq_class>(2, p.current),
                       O::conjunction<mpq_class>(2, p.previous), stops);
  const auto donor = shape<mpq_class>(2, p.previous);
  std::forward_list<mpq_class> forward(stops.begin(), stops.end());
  std::list<mpq_class> linked(stops.begin(), stops.end());
  std::array<mpq_class, 5> contiguous{-4, -2, 0, 2, 4};
  for (unsigned kind = 0; kind < 3; ++kind) {
    auto actual = shape<mpq_class>(2, p.current);
    if (kind == 0) {
      actual.CC76_extrapolation_assign(donor, forward.begin(), forward.end());
    } else if (kind == 1) {
      actual.CC76_extrapolation_assign(donor, linked.begin(), linked.end());
    } else {
      actual.CC76_extrapolation_assign(donor, contiguous.data(),
                                       contiguous.data() + contiguous.size());
    }
    if (!C::matches(actual, expected)) {
      return false;
    }
  }
  return std::vector<mpq_class>(forward.begin(), forward.end()) == stops &&
         std::vector<mpq_class>(linked.begin(), linked.end()) == stops &&
         std::vector<mpq_class>(contiguous.begin(), contiguous.end()) ==
           stops;
}

/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121 Checks null, zero and positive counters using
    independent undelayed geometry rather than query implementation results.
 */
bool
threshold_default_and_tokens() {
  for (const auto& p : pairs()) {
    for (unsigned operation : {0U, 1U}) {
      for (int budget : {-1, 0, 1, 3}) {
        if (!check<mpq_class>(p, operation, 0, W::default_stops(), budget)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001122 Checks irredundant previous restrictions,
    semantic guards, histories and precision-sensitive token decisions. */
bool
semantic_widening_transitions() {
  for (const auto& p : pairs()) {
    for (unsigned history : {0U, 1U, 2U}) {
      for (int budget : {-1, 0, 2}) {
        if (!check<mpq_class>(p, 2, history, W::default_stops(), budget)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001125 Checks recognized normalized limits and the
    base-operator token decision before applying those limits. */
bool
limited_relational_transitions() {
  for (const auto& p : pairs()) {
    for (unsigned operation : {3U, 5U}) {
      for (int budget : {-1, 0, 2}) {
        if (!check<mpq_class>(p, operation, 0, W::default_stops(), budget)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks finite previous bounds, newly finite
    relational restrictions and the descending operand order. */
bool
narrowing_transitions() {
  for (const auto& p : pairs()) {
    for (unsigned history : {0U, 1U, 2U}) {
      if (!check<mpq_class>(p, 4, history, W::default_stops(), -1)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001126 Checks equal-affine-dimension standard widening,
    the default alias, affine changes and token preservation. */
bool
polyhedral_standard_transitions() {
  for (const auto& p : pairs()) {
    for (unsigned operation : {6U, 7U}) {
      for (int budget : {-1, 0, 2}) {
        if (!check<mpq_class>(p, operation, 0, W::default_stops(), budget)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
std::vector<Pair>
face_pairs() {
  return {
    // A stable bound can still describe a codimension-two previous face.
    {2, {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1},
          {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
        {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1},
          {{0, 1}, 0, 1}, {{0, -1}, 2, 1}, {{-1, 1}, 1, 1}}},
    // Two current facets match one previous facet modulo its affine hull.
    {2, {{{1, -1}, 0, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 1, 1}},
        {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1},
          {{0, 1}, 0, 1}, {{0, -1}, 2, 1}}},
    {2, {{{1, -1}, -1, 0}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
        {{{1, 0}, -1, 1}, {{-1, 0}, 3, 1},
          {{0, 1}, 0, 1}, {{0, -1}, 2, 1}}},
    // An equality of the previous line supports a current halfspace.
    {2, {{{1, -1}, 0, 0}},
        {{{1, -1}, 0, 1}, {{-1, 1}, 1, 1}}},
    {2, {{{1, 0}, -1, 0}, {{0, 1}, 1, 0}},
        {{{1, 0}, -1, 1}, {{0, 1}, 1, 1}, {{-1, 1}, 4, 1}}},
    {3, {{{1, -1, 0}, 0, 0}, {{1, 0, 0}, 0, 1},
          {{-1, 0, 0}, 1, 1}, {{0, 0, 1}, 0, 1}, {{0, 0, -1}, 1, 1}},
        {{{1, 0, 0}, 0, 1}, {{-1, 0, 0}, 2, 1},
          {{0, 1, 0}, 0, 1}, {{0, -1, 0}, 2, 1},
          {{0, 0, 1}, 0, 1}, {{0, 0, -1}, 2, 1}, {{-1, 0, 1}, 1, 1}}}};
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
bool
face_profile() {
  const std::vector<mpq_class> stops;
  for (const Pair& p : face_pairs()) {
    const Hull current = O::conjunction<T>(p.dimension, p.current),
      previous = O::conjunction<T>(p.dimension, p.previous);
    const Hull widened = W::standard(current, previous);
    for (unsigned history : {0U, 1U, 2U}) {
      for (int budget : {-1, 0, 2}) {
        const auto delayed = W::delay(current, widened,
                                      unsigned(std::max(0, budget)));
        for (unsigned operation : {6U, 7U}) {
          auto value = shape<T>(p.dimension, p.current, history);
          const auto source = shape<T>(p.dimension, p.previous, history);
          unsigned tokens = unsigned(std::max(0, budget));
          apply(operation, value, source, Constraint_System(), stops,
                budget < 0 ? nullptr : &tokens);
          if (!C::matches(value, C::converted<T>(delayed.value))
              || !C::matches(source, previous) || tokens != delayed.tokens) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001126 Checks saturation faces with independent exact
 * elimination/rank, redundant stable bounds, affine offsets, equalities,
 * multiple current facets per previous facet and token decisions. */
bool
standard_widening_faces() {
  return face_profile<mpq_class>() && face_profile<mpz_class>()
    && face_profile<std::int8_t>() && face_profile<std::int32_t>()
    && face_profile<std::int64_t>();
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
bool
limited_exact_projection_profile() {
  const std::vector<Pair> inputs{
    {2, {{{-1, 0}, -1, 1}, {{0, 1}, -2, 1}},
        {{{-1, 0}, 0, 1}, {{0, 1}, -1, 1}}},
    {2, {{{-1, 0}, -1, 1}, {{0, 1}, -2, 0}},
        {{{-1, 0}, 0, 1}, {{0, 1}, -1, 1}, {{0, -1}, 2, 1}}},
    {2, {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}},
        {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}}},
    // This general implication needs the relational x<=y constraint;
    // independent unary intervals cannot certify x-2*y<=0.
    {2, {{{1, 0}, 0, 1}, {{0, 1}, 0, 1},
          {{0, -1}, 1, 1}, {{-1, 1}, 0, 1}},
        {{{1, 0}, 0, 1}, {{0, 1}, 0, 1},
          {{0, -1}, 2, 1}, {{-1, 1}, 0, 1}}}};
  const std::vector<Rows> supplied{
    {{{-2, 0}, 1, 1}, {{0, 2}, -1, 1}},
    {{{-3, -1}, 2, 1}, {{0, 2}, -1, 1}},
    {{{1, 1}, 0, 0}, {{1, 1}, 0, 1}, {{1, 1}, -1, 1}},
    {{{-1, 2}, 0, 1}, {{-2, -1}, 6, 1}, {{1, 1}, 0, 0}}};
  for (unsigned k = 0; k < inputs.size(); ++k) {
    const Pair& p = inputs[k];
    const auto current = O::conjunction<T>(p.dimension, p.current),
      previous = O::conjunction<T>(p.dimension, p.previous);
    const auto widened = W::standard(current, previous);
    const auto cs = V::constraints(p.dimension, supplied[k]);
    for (unsigned history : {0U, 1U, 2U}) {
      for (int budget : {-1, 0, 2}) {
        const auto delayed = W::delay(current, widened,
                                      unsigned(std::max(0, budget)));
        const auto expected = C::converted<T>(
          W::polyhedral_limit(current, delayed.value, supplied[k]));
        auto value = shape<T>(p.dimension, p.current, history);
        const auto source = shape<T>(p.dimension, p.previous, history);
        unsigned tokens = unsigned(std::max(0, budget));
        value.limited_H79_extrapolation_assign(source, cs,
                                                budget < 0 ? nullptr : &tokens);
        if (!C::matches(value, expected) || !C::matches(source, previous)
            || tokens != delayed.tokens) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001127 Checks native and general limits before outward
 * conversion, interacting fractional bounds, rejected general equalities
 * and token decisions before the limiting intersection. */
bool
limited_exact_projection() {
  return limited_exact_projection_profile<mpq_class>()
    && limited_exact_projection_profile<mpz_class>()
    && limited_exact_projection_profile<std::int8_t>()
    && limited_exact_projection_profile<std::int32_t>();
}

/*! @verifies PPL-SPEC-001127 Checks all supplied general limiting facets
    before taking the final bounded-difference support hull. */
bool
polyhedral_limited_transitions() {
  for (const auto& p : pairs()) {
    for (int budget : {-1, 0, 2}) {
      if (!check<mpq_class>(p, 8, 0, W::default_stops(), budget)) {
        return false;
      }
    }
  }
  const Variable a(0), b(1);
  Constraint_System cs;
  cs.insert(a + 2 * b <= 16);
  BD_Shape<mpq_class> actual(2), previous(2);
  actual.add_constraint(a >= 0);
  actual.add_constraint(a <= 4);
  actual.add_constraint(b >= 0);
  actual.add_constraint(b <= 6);
  previous.add_constraint(a >= 0);
  previous.add_constraint(a <= 3);
  previous.add_constraint(b >= 0);
  previous.add_constraint(b <= 5);
  actual.limited_H79_extrapolation_assign(previous, cs);
  return C::matches(actual, O::conjunction<mpq_class>(2, {{{1, 0}, 0, 1},
                                                          {{-1, 0}, 16, 1},
                                                          {{0, 1}, 0, 1},
                                                          {{0, -1}, 8, 1}}));
}

/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121
    @verifies PPL-SPEC-001122
    @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001124
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001126
    @verifies PPL-SPEC-001127 Checks self-aliasing and counter identity
   without imposing strict widening progress. */
bool
self_aliases() {
  for (const auto& p : pairs()) {
    for (unsigned operation = 0; operation < 9; ++operation) {
      const auto entry = O::conjunction<mpq_class>(p.dimension, p.current);
      auto value = shape<mpq_class>(p.dimension, p.current);
      const Constraint_System cs =
        V::constraints(p.dimension, limits(p.dimension));
      unsigned tokens = 2;
      apply(operation, value, value, cs, W::default_stops(), &tokens);
      if (!C::matches(value, entry) || tokens != 2) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121
    @verifies PPL-SPEC-001122
    @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001124
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001126
    @verifies PPL-SPEC-001127 Checks rejection before receiver/counter changes
    for incompatible operands, oversized limits and strict rows. */
bool
rejected_inputs_preserve_values() {
  for (unsigned operation = 0; operation < 9; ++operation) {
    for (unsigned n : {0U, 2U}) {
      for (bool empty : {false, true}) {
        BD_Shape<mpq_class> actual(n, empty ? EMPTY : UNIVERSE),
          donor(n + 1, empty ? EMPTY : UNIVERSE);
        unsigned tokens = 3;
        bool thrown = false;
        const Constraint_System cs;
        try {
          apply(operation, actual, donor, cs, W::default_stops(), &tokens);
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (!thrown || tokens != 3 || !C::matches(actual, {n, empty, {}}) ||
            !C::matches(donor, {n + 1, empty, {}})) {
          return false;
        }
      }
    }
  }
  for (unsigned operation : {3U, 5U, 8U}) {
    for (unsigned n : {0U, 2U}) {
      for (bool empty : {false, true}) {
        for (bool strict : {false, true}) {
          BD_Shape<mpq_class> actual(n, empty ? EMPTY : UNIVERSE),
            donor(actual);
          Constraint_System cs;
          if (strict) {
            cs.insert(Linear_Expression(0) > 0);
          } else {
            cs.set_space_dimension(n + 1);
          }
          unsigned tokens = 3;
          bool thrown = false;
          try {
            apply(operation, actual, donor, cs, W::default_stops(), &tokens);
          } catch (const std::invalid_argument&) {
            thrown = true;
          }
          if (!thrown || tokens != 3 || !C::matches(actual, {n, empty, {}}) ||
              !C::matches(donor, {n, empty, {}})) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121
    @verifies PPL-SPEC-001124 Independent literal controls check threshold
    quantization and finite versus infinite previous bounds. */
bool
transition_oracle_controls() {
  const Hull previous =
               O::conjunction<mpq_class>(1, {{{1}, 1, 1}, {{-1}, 1, 1}}),
             current =
               O::conjunction<mpq_class>(1, {{{1}, 3, 1}, {{-1}, 3, 1}});
  const Hull threshold = W::cc76<mpq_class>(current, previous, {-4, 0, 4});
  const Hull expected =
    O::conjunction<mpq_class>(1, {{{1}, 4, 1}, {{-1}, 4, 1}});
  if (!O::equivalent(threshold, expected) ||
      !W::cc76<mpq_class>(current, previous, {}).bounds.empty()) {
    return false;
  }
  return O::equivalent(W::narrowing(previous, current), current) &&
         O::equivalent(W::narrowing(previous, {1, false, {}}), previous);
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
bool
compact_profile() {
  const auto data = pairs();
  for (unsigned index : {3U, 6U, 7U, 8U}) {
    for (unsigned operation = 0; operation < 9; ++operation) {
      for (int budget : {0, 2}) {
        if (!check<T>(data[index], operation, 0, {-4, -2, 0, 2, 4},
                      operation == 4 ? -1 : budget)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121
    @verifies PPL-SPEC-001122
    @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001124
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001126
    @verifies PPL-SPEC-001127 Checks bounded and unbounded integral boundary
    profiles under their exact, in-range arithmetic prerequisites. */
bool
integral_profiles() {
  return compact_profile<mpz_class>() && compact_profile<std::int8_t>() &&
         compact_profile<std::int32_t>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001120
   @verifies PPL-SPEC-001121
   @verifies PPL-SPEC-001122
   @verifies PPL-SPEC-001123
   @verifies PPL-SPEC-001124
   @verifies PPL-SPEC-001125
   @verifies PPL-SPEC-001126
   @verifies PPL-SPEC-001127 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001120
     @verifies PPL-SPEC-001121
     @verifies PPL-SPEC-001122
     @verifies PPL-SPEC-001123
     @verifies PPL-SPEC-001124
     @verifies PPL-SPEC-001125
     @verifies PPL-SPEC-001126
     @verifies PPL-SPEC-001127 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001120
     @verifies PPL-SPEC-001121
     @verifies PPL-SPEC-001122
     @verifies PPL-SPEC-001123
     @verifies PPL-SPEC-001124
     @verifies PPL-SPEC-001125
     @verifies PPL-SPEC-001126
     @verifies PPL-SPEC-001127 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename F>
bool
native_scalar_limits() {
  const Variable x(0);
  const Hull current = O::conjunction<F>(1, {{{1}, 0, 1}, {{-4}, 1, 1}}),
             previous = O::conjunction<F>(1, {{{1}, 0, 1}, {{-8}, 1, 1}});
  const Rows rows{{{-3}, 1, 1}};
  const Hull clipped = O::intersection(O::conjunction<F>(1, {{{1}, 0, 1}}),
                                       W::limiting_shape<F>(current, rows));
  if (!C::constraint_coefficients_fit(clipped)) {
    return true;
  }
  Constraint_System limits = V::constraints(1, rows);
  for (unsigned operation : {3U, 5U, 8U}) {
    BD_Shape<F> actual(V::constraints(1, {{{1}, 0, 1}, {{-4}, 1, 1}}));
    const BD_Shape<F> donor(V::constraints(1, {{{1}, 0, 1}, {{-8}, 1, 1}}));
    apply(operation, actual, donor, limits, W::default_stops(), nullptr);
    if (!C::matches(actual, clipped) || !C::matches(donor, previous)) {
      return false;
    }
  }
  // Exact dyadic thresholds provide a literal native transition control.
  BD_Shape<F> actual(1), donor(1);
  actual.add_constraint(x >= -3);
  actual.add_constraint(x <= 3);
  donor.add_constraint(x >= -1);
  donor.add_constraint(x <= 1);
  const std::array<int, 3> stops{-4, 0, 4};
  actual.CC76_extrapolation_assign(donor, stops.begin(), stops.end());
  return C::matches(actual,
                    O::conjunction<F>(1, {{{1}, 4, 1}, {{-1}, 4, 1}}));
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename F>
bool
floating_profile() {
  Rounding_Scope rounding;
  return compact_profile<F>() && native_scalar_limits<F>()
    && face_profile<F>() && limited_exact_projection_profile<F>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121
    @verifies PPL-SPEC-001122
    @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001124
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001126
    @verifies PPL-SPEC-001127 Checks configured native formats, required UP
    rounding, exact dyadic stops and outward normalized scalar limits. */
bool
native_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_profile<long double>() && ok;
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001122
    @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001126
    @verifies PPL-SPEC-001127 Checks selected ascending recurrences with fixed
    limiting systems and an unreplenished finite token budget. */
bool
ascending_iteration_histories() {
  for (unsigned operation : {2U, 3U, 6U, 7U, 8U}) {
    for (unsigned budget : {0U, 2U}) {
      Hull previous =
        O::conjunction<mpq_class>(2, {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}});
      BD_Shape<mpq_class> value(
        V::constraints(2, {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}}));
      const Rows limit_rows{{{-1, 0}, 5, 1}, {{0, -1}, 5, 1}};
      const Constraint_System cs = V::constraints(2, limit_rows);
      unsigned tokens = budget;
      bool stable = false;
      for (int k = 1; k <= 12; ++k) {
        const Hull input = O::conjunction<mpq_class>(
          2,
          {{{1, 0}, 0, 1}, {{-1, 0}, k, 1}, {{0, 1}, 0, 1}, {{0, -1}, k, 1}});
        BD_Shape<mpq_class> donor(value);
        const Hull current = O::upper_bound(previous, input);
        value.upper_bound_assign(
          BD_Shape<mpq_class>(V::constraints(2, {{{1, 0}, 0, 1},
                                                 {{-1, 0}, k, 1},
                                                 {{0, 1}, 0, 1},
                                                 {{0, -1}, k, 1}})));
        apply(operation, value, donor, cs, W::default_stops(), &tokens);
        const Hull result =
          C::projected_hull(2, C::observe(value.constraints()));
        if (!value.OK() || !W::included(current, result) ||
            !C::matches(donor, previous) || tokens > budget) {
          return false;
        }
        if (k >= 8) {
          if (!O::equivalent(result, previous)) {
            return false;
          }
          stable = true;
        }
        previous = result;
      }
      if (!stable) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks finite-status recovery and subsequent
    stabilization without requiring every current improvement to survive. */
bool
descending_iteration_histories() {
  Hull previous{2, false, {}};
  BD_Shape<mpq_class> value(2);
  for (int k = 8; k >= 1; --k) {
    const Rows rows{
      {{1, 0}, 0, 1}, {{-1, 0}, k, 1}, {{0, 1}, 0, 1}, {{0, -1}, k, 1}};
    const Hull current = O::conjunction<mpq_class>(2, rows);
    const BD_Shape<mpq_class> donor(value);
    value = BD_Shape<mpq_class>(V::constraints(2, rows));
    value.CC76_narrowing_assign(donor);
    const Hull expected = W::narrowing(current, previous);
    if (!C::matches(value, expected) || !C::matches(donor, previous) ||
        !W::included(current, expected) || !W::included(expected, previous)) {
      return false;
    }
    if (k < 8 && !O::equivalent(expected, previous)) {
      return false;
    }
    previous = expected;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001127
*/
template <typename T>
bool
custom_limits(const Pair& pair, const Rows& supplied) {
  const Hull current = O::conjunction<T>(pair.dimension, pair.current),
             previous = O::conjunction<T>(pair.dimension, pair.previous);
  const Constraint_System cs = V::constraints(pair.dimension, supplied);
  for (unsigned operation : {3U, 5U, 8U}) {
    for (unsigned budget : {0U, 2U}) {
      auto base =
        base_model<T>(operation, current, previous, W::default_stops());
      if (!base) {
        return false;
      }
      const auto delayed = W::delay(current, *base, budget);
      Hull expected = delayed.value;
      if (!previous.empty && !current.empty && pair.dimension != 0) {
        expected = operation == 8
                     ? C::converted<T>(
                         W::polyhedral_limit(current, expected, supplied))
                     : O::intersection(
                         expected, W::limiting_shape<T>(current, supplied));
      }
      if (!C::constraint_coefficients_fit(expected)) {
        continue;
      }
      BD_Shape<T> value = shape<T>(pair.dimension, pair.current);
      const BD_Shape<T> donor = shape<T>(pair.dimension, pair.previous);
      unsigned tokens = budget;
      apply(operation, value, donor, cs, W::default_stops(), &tokens);
      if (!C::matches(value, expected) || !C::matches(donor, previous) ||
          tokens != delayed.tokens) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121
    @verifies PPL-SPEC-001122
    @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001124
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001126
    @verifies PPL-SPEC-001127 Checks classified/lazy empty states, positive
    affine-dimension growth and finite recovery from an unbounded previous
   set.
 */
bool
empty_and_affine_histories() {
  const Rows empty{{{0, 0}, -1, 1}}, lazy{{{1, 0}, -1, 1}, {{-1, 0}, 0, 1}};
  const Pair cases[]{
    {2, empty, empty},
    {2, lazy, lazy},
    {2, empty, {}},
    {2, lazy, {}},
    {2,
     {{{1, -1}, 0, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 1, 1}},
     {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}}}};
  for (const auto& pair : cases) {
    for (unsigned operation = 0; operation != 9; ++operation) {
      for (unsigned history : {0U, 1U, 2U}) {
        if (!check<mpq_class>(pair, operation, history, W::default_stops(),
                              2)) {
          return false;
        }
      }
    }
  }
  const Pair finite_to_universe{
    2,
    {{{1, 0}, 1, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 3, 1}, {{0, -1}, 4, 1}},
    {}};
  return check<mpq_class>(finite_to_universe, 4, 0, W::default_stops(), -1);
}

/*! @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001127 Checks unsatisfied opposite equality sides,
    empty/unselected systems, repeated bounds and paired normalized updates.
 */
bool
limiting_selection_histories() {
  const Pair interval{
    1, {{{1}, 0, 1}, {{-2}, 1, 1}}, {{{1}, 0, 1}, {{-1}, 1, 1}}};
  if (!custom_limits<mpq_class>(interval, {}) ||
      !custom_limits<mpq_class>(interval, {{{1}, -100, 1}}) ||
      !custom_limits<mpq_class>(interval, {{{1}, -1, 0}}) ||
      !custom_limits<mpq_class>(interval, {{{1}, 0, 0}})) {
    return false;
  }
  const Pair reflected{
    1, {{{2}, 1, 1}, {{-1}, 0, 1}}, {{{1}, 1, 1}, {{-1}, 0, 1}}};
  if (!custom_limits<mpq_class>(reflected, {{{1}, 1, 0}})) {
    return false;
  }
  const Pair singleton{1, {{{1}, -1, 0}}, {{{1}, -1, 0}}};
  if (!custom_limits<mpq_class>(singleton, {{{-1}, 1, 1},
                                            {{-2}, 2, 1},
                                            {{1}, -1, 0},
                                            {{2}, -2, 0},
                                            {{-1}, 2, 1}})) {
    return false;
  }
  const Pair zero{1, {{{1}, 0, 0}}, {{{1}, 0, 0}}};
  if (!custom_limits<std::int8_t>(
        zero, {{{-1}, 0, 1}, {{2}, -1, 0}, {{4}, -2, 0}})) {
    return false;
  }
  const Hull one = O::conjunction<std::int8_t>(1, singleton.current);
  const Rows equality_catalogs[] = {{{{1}, -1, 0}, {{2}, -1, 0}},
                                    {{{3}, -4, 0}, {{2}, -1, 0}}};
  for (const Rows& catalog : equality_catalogs) {
    for (bool reverse : {false, true}) {
      Rows ordered(catalog);
      if (reverse) {
        std::reverse(ordered.begin(), ordered.end());
      }
      const Constraint_System supplied = V::constraints(1, ordered);
      for (unsigned operation : {3U, 5U}) {
        const auto donor = shape<std::int8_t>(1, singleton.current);
        auto actual = donor;
        apply(operation, actual, donor, supplied, W::default_stops(),
              nullptr);
        if (!C::matches(actual, one) || !C::matches(donor, one)) {
          return false;
        }
      }
    }
  }
  const Pair rectangle{
    2,
    {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}}};
  return custom_limits<mpq_class>(rectangle, {{{-1, -2}, 12, 1}});
}

/*!
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001125
*/
template <typename T>
bool
dimensioned_constant_limit_case(const Pair& pair, unsigned stored_dimension,
                                unsigned kind, bool mixed, int budget) {
  const Linear constant{std::vector<int>(stored_dimension), kind < 2 ? -1 : 0,
                        kind % 2 == 0 ? 1U : 0U};
  Rows supplied{constant};
  Constraint_System cs = V::constraints(stored_dimension, supplied);
  unsigned stored_rows = 0;
  for (const auto& c : cs) {
    if (c.space_dimension() != stored_dimension) {
      return false;
    }
    ++stored_rows;
  }
  if (stored_rows != (kind < 2 ? 1U : 0U)) {
    return false;
  }
  if (mixed) {
    const bool constant_last = kind % 2 != 0;
    if (constant_last) {
      cs.clear();
      cs.set_space_dimension(stored_dimension);
    }
    const Rows other{{{-1, 0}, 5, 1},
                     {{0, -1}, 4, 1},
                     {{-1, 0}, 2, 1},
                     {{1, 0}, 0, 0},
                     {{1, 2}, 9, 1}};
    for (const auto& row : other) {
      cs.insert(V::constraint(row));
      supplied.push_back(row);
    }
    if (constant_last) {
      cs.insert(V::constraint(constant));
    }
  }
  const unsigned limits_dimension = PPL_Test::checked_integer_cast<unsigned>(cs.space_dimension());
  const auto limits_before = C::observe(cs);
  const Hull current = O::conjunction<T>(pair.dimension, pair.current),
             previous = O::conjunction<T>(pair.dimension, pair.previous);
  if (!W::included(previous, current)) {
    return false;
  }
  for (unsigned operation : {3U, 5U}) {
    const auto base =
      base_model<T>(operation, current, previous, W::default_stops());
    if (!base) {
      return false;
    }
    const auto delayed =
      W::delay(current, *base, unsigned(budget < 0 ? 0 : budget));
    Hull expected = delayed.value;
    if (pair.dimension != 0 && !current.empty && !previous.empty) {
      expected =
        O::intersection(expected, W::limiting_shape<T>(current, supplied));
    }
    BD_Shape<T> value = shape<T>(pair.dimension, pair.current);
    const BD_Shape<T> donor = shape<T>(pair.dimension, pair.previous);
    unsigned tokens = unsigned(budget < 0 ? 0 : budget);
    apply(operation, value, donor, cs, W::default_stops(),
          budget < 0 ? nullptr : &tokens);
    if (!value.OK() || value.space_dimension() != pair.dimension ||
        !C::matches(value, expected) || !C::matches(donor, previous) ||
        !W::included(current, expected) ||
        cs.space_dimension() != limits_dimension ||
        !C::subset(limits_dimension, limits_before, C::observe(cs)) ||
        !C::subset(limits_dimension, C::observe(cs), limits_before) ||
        (budget >= 0 && tokens != delayed.tokens)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001125
*/
template <typename T>
bool
dimensioned_constant_limits_profile() {
  const Pair rectangle{
    2,
    {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 0, 1}, {{0, -1}, 3, 1}}};
  for (unsigned kind = 0; kind != 4; ++kind) {
    for (int budget : {-1, 0, 2}) {
      if (!dimensioned_constant_limit_case<T>(rectangle, 0, kind, false,
                                              budget) ||
          !dimensioned_constant_limit_case<T>(rectangle, 2, kind, false,
                                              budget) ||
          !dimensioned_constant_limit_case<T>(rectangle, 2, kind, true,
                                              budget)) {
        return false;
      }
    }
  }
  const Rows empty2{{{0, 0}, -1, 1}}, empty0{{{}, -1, 1}};
  const Pair boundaries[]{{0, {}, {}},
                          {0, empty0, empty0},
                          {0, empty0, {}},
                          {2, empty2, empty2},
                          {2, empty2, rectangle.current}};
  for (const auto& pair : boundaries) {
    for (unsigned kind : {0U, 1U}) {
      for (int budget : {0, 2}) {
        if (!dimensioned_constant_limit_case<T>(pair, pair.dimension, kind,
                                                false, budget)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001125 Checks stored constant limits, mixed selected
   and ignored rows, token decisions, source values and zero/empty boundaries.
 */
bool
dimensioned_constant_limits() {
  return dimensioned_constant_limits_profile<mpq_class>() &&
         dimensioned_constant_limits_profile<mpz_class>() &&
         dimensioned_constant_limits_profile<std::int8_t>() &&
         dimensioned_constant_limits_profile<int>();
}

/*! @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001125 Checks small exact constant/mixed-limit
   histories in supported native profiles while preserving caller rounding
   direction. */
bool
native_dimensioned_constant_limits() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  okay = dimensioned_constant_limits_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = dimensioned_constant_limits_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = dimensioned_constant_limits_profile<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(transition_oracle_controls);
DO_TEST(explicit_threshold_transitions);
DO_TEST(threshold_iterator_ranges);
DO_TEST(threshold_default_and_tokens);
DO_TEST(semantic_widening_transitions);
DO_TEST(limited_relational_transitions);
DO_TEST(narrowing_transitions);
DO_TEST(polyhedral_standard_transitions);
DO_TEST(standard_widening_faces);
DO_TEST(limited_exact_projection);
DO_TEST(polyhedral_limited_transitions);
DO_TEST(self_aliases);
DO_TEST(rejected_inputs_preserve_values);
DO_TEST(integral_profiles);
DO_TEST(native_profiles);
DO_TEST(ascending_iteration_histories);
DO_TEST(descending_iteration_histories);
DO_TEST(empty_and_affine_histories);
DO_TEST(limiting_selection_histories);
DO_TEST(dimensioned_constant_limits);
DO_TEST(native_dimensioned_constant_limits);
END_MAIN
