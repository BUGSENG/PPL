/* Box convergence contracts with independent threshold-set models.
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
#include "boxconvergenceoracle.hh"
#include <array>
#include <list>
#include <cfenv>

namespace {

using namespace Box_Convergence_Oracle;
/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
using B = Rational_Box;

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
B
value(const Product& p, bool classified = false) {
  return box<Rational_Interval>(p, classified);
}

/*!
  @verifies PPL-SPEC-001034
*/
const std::vector<std::vector<mpq_class>> threshold_sets = {
  {},
  {-2, -1, 0, 1, 2},
  {-4, 0, 4},
  {rational(-3, 2), rational(-1, 2), rational(1, 2), rational(3, 2)},
  {-2, -2, 0, 0, 2},
  {-8, -5, -1},
  {1, 4, 9}};

/*! @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
    @verifies PPL-SPEC-001036
    @verifies PPL-SPEC-001037 Checks the independent model against literal
   endpoint and token choices. */
bool
oracle_controls() {
  const Product previous{{bounded(-1, 1, true, false)}, false};
  const Product current{{bounded(-3, 3, false, true)}, false};
  if (!same(widening(current, previous, {-4, 0, 4}),
            Product{{bounded(-4, 4, false, true)}, false}) ||
      !same(widening(current, previous, {}), Product{{Axis{}}, false}) ||
      !same(narrowing(previous, current), current)) {
    return false;
  }
  unsigned tokens = 2;
  if (!same(delayed(current, previous, tokens), current) || tokens != 1) {
    return false;
  }
  const Product point{{bounded(0, 0)}, false};
  if (!same(delayed(point, point, tokens), point) || tokens != 1) {
    return false;
  }
  const Product input{{bounded(-3, 3)}, false};
  const std::vector<Row> limits = {
    {{1}, 5, false}, {{-1}, 5, false}, {{1}, -2, false}, {{0}, -1, false}};
  return same(limiting(input, limits), Product{{bounded(-5, 5)}, false});
}

/*! @verifies PPL-SPEC-001034 Checks independent threshold extrema over nested
 * open, closed, empty and unbounded products with vector, pointer and
 * bidirectional-list ranges. */
bool
explicit_threshold_ranges() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& current : products(n)) {
      for (const Product& previous : products(n)) {
        if (subset(previous, current)) {
          for (bool classified : {false, true}) {
            for (const auto& thresholds : threshold_sets) {
              const Product expected =
                widening(current, previous, thresholds);
              const B source = value(previous, classified);
              B vector_result = value(current, classified);
              auto vector_range = thresholds;
              vector_result.CC76_widening_assign(source, vector_range.begin(),
                                                 vector_range.end());
              std::list<mpq_class> list_range(thresholds.begin(),
                                              thresholds.end());
              B list_result = value(current, classified);
              list_result.CC76_widening_assign(source, list_range.begin(),
                                               list_range.end());
              std::array<mpq_class, 16> pointer_range{};
              std::copy(thresholds.begin(), thresholds.end(),
                        pointer_range.begin());
              B pointer_result = value(current, classified);
              pointer_result.CC76_widening_assign(
                source, pointer_range.data(),
                pointer_range.data() + thresholds.size());
              if (!matches(vector_result, expected) ||
                  !matches(list_result, expected) ||
                  !matches(pointer_result, expected) ||
                  !matches(source, previous) || vector_range != thresholds ||
                  std::vector<mpq_class>(list_range.begin(),
                                         list_range.end()) != thresholds ||
                  !std::equal(thresholds.begin(), thresholds.end(),
                              pointer_range.begin())) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000721 Checks the direct interval interface with a
 * multipass bidirectional list and a non-first predecessor threshold. */
bool
interval_bidirectional_range() {
  const Axis before = bounded(-3, 3, true, false), old = bounded(-1, 1);
  Rational_Interval current = interval<Rational_Interval>(before),
                    previous = interval<Rational_Interval>(old);
  const std::list<mpq_class> thresholds = {-4, -2, 0, 2, 4};
  current.CC76_widening_assign(previous, thresholds.begin(),
                               thresholds.end());
  B result(1);
  result.set_interval(Variable(0), current);
  return matches(result, Product{{bounded(-4, 4, true, false)}, false}) &&
         previous == interval<Rational_Interval>(old) &&
         thresholds == std::list<mpq_class>({-4, -2, 0, 2, 4});
}

/*! @verifies PPL-SPEC-001035 Checks default thresholds, wrapper agreement,
 * exact calls, precision-loss calls and unchanged receivers under every
 * positive token budget. */
bool
default_and_delay_tokens() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& current : products(n)) {
      for (const Product& previous : products(n)) {
        if (subset(previous, current)) {
          for (bool classified : {false, true}) {
            const B source = value(previous, classified);
            B direct = value(current, classified), wrapper(direct);
            direct.CC76_widening_assign(source);
            wrapper.widening_assign(source);
            const Product ordinary = widening(current, previous, defaults());
            if (!matches(direct, ordinary) || !matches(wrapper, ordinary) ||
                !matches(source, previous)) {
              return false;
            }
            for (unsigned budget : {0U, 1U, 4U}) {
              unsigned expected_tokens = budget;
              const Product expected =
                delayed(current, previous, expected_tokens);
              for (bool use_wrapper : {false, true}) {
                unsigned tokens = budget;
                B result = value(current, classified);
                if (use_wrapper) {
                  result.widening_assign(source, &tokens);
                } else {
                  result.CC76_widening_assign(source, &tokens);
                }
                if (tokens != expected_tokens || !matches(result, expected) ||
                    !matches(source, previous)) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
    @verifies PPL-SPEC-001036
    @verifies PPL-SPEC-001037 Checks idempotent self-aliasing across endpoint
   profiles, token budgets and dimensions. */
bool
self_aliasing() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& entry : products(n)) {
      for (bool classified : {false, true}) {
        B explicit_result = value(entry, classified);
        auto thresholds = defaults();
        explicit_result.CC76_widening_assign(
          explicit_result, thresholds.begin(), thresholds.end());
        if (!matches(explicit_result, entry)) {
          return false;
        }
        for (unsigned budget : {0U, 3U}) {
          unsigned tokens = budget;
          B result = value(entry, classified);
          result.CC76_widening_assign(result, &tokens);
          if (tokens != budget || !matches(result, entry)) {
            return false;
          }
          result = value(entry, classified);
          result.widening_assign(result, &tokens);
          if (tokens != budget || !matches(result, entry)) {
            return false;
          }
          const auto rows = limits(n);
          const Constraint_System cs = constraints(n, rows);
          B limited_result = value(entry, true);
          limited_result.limited_CC76_extrapolation_assign(limited_result, cs,
                                                           &tokens);
          if (tokens != budget || !matches(limited_result, entry)) {
            return false;
          }
        }
        B narrowed = value(entry, classified);
        narrowed.CC76_narrowing_assign(narrowed);
        if (!matches(narrowed, entry)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001036 Checks mathematical selection of satisfied unary
 * limits, ignored constant/relational rows, scaling, exact intersections,
 * delayed widening and unchanged inputs. */
bool
selected_limiting_constraints() {
  for (unsigned n = 0; n <= 3; ++n) {
    const auto rows = limits(n);
    const Constraint_System cs = constraints(n, rows);
    const std::string saved = record(cs);
    for (const Product& current : products(n)) {
      for (const Product& previous : products(n)) {
        if (!empty(current) && subset(previous, current)) {
          for (bool classified : {false, true}) {
            for (unsigned budget : {0U, 1U, 4U}) {
              unsigned tokens = budget, expected_tokens = budget;
              const Product expected =
                limited(current, previous, rows, expected_tokens);
              B result = value(current, classified);
              const B source = value(previous, classified);
              result.limited_CC76_extrapolation_assign(source, cs, &tokens);
              if (tokens != expected_tokens || !matches(result, expected) ||
                  !matches(source, previous) || record(cs) != saved ||
                  !subset(current, observe(result)) ||
                  !subset(previous, observe(result))) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001036 Checks empty-identity calls with distinct and
 * aliased operands, both cache states, one unary limit and unchanged delay
 * counters. */
bool
empty_limited_identity() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& entry : products(n)) {
      if (empty(entry)) {
        for (bool classified : {false, true}) {
          for (bool alias : {false, true}) {
            for (unsigned budget : {0U, 3U}) {
              B result = value(entry, classified);
              const B source = value(entry, classified);
              Constraint_System limits;
              limits.set_space_dimension(n);
              if (n) {
                limits.insert(Variable(0) >= 0);
              }
              unsigned tokens = budget;
              result.limited_CC76_extrapolation_assign(
                alias ? result : source, limits, &tokens);
              if (tokens != budget || !matches(result, entry) ||
                  !matches(source, entry)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001036 Checks outward integral conversion of exact
 * nonintegral limiting boundaries, preserving both entry sets without
 * requiring the original rational limits to remain exact. */
bool
inexact_integral_limits() {
  const Product current{{bounded(-3, 3)}, false},
    previous{{bounded(-2, 2)}, false};
  const Constraint_System cs =
    constraints(1, {{{3}, 10, false}, {{-3}, 10, false}});
  Box<Integer_Interval> result = box<Integer_Interval>(current),
                        source = box<Integer_Interval>(previous);
  result.limited_CC76_extrapolation_assign(source, cs);
  return matches(result, Product{{bounded(-4, 4)}, false}) &&
         matches(source, previous);
}

/*! @verifies PPL-SPEC-001037 Checks both inclusions and complete previous
 * endpoint descriptors over nested rational products, including all endpoint
 * membership and unbounded-side combinations. */
bool
complete_previous_boundaries() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& previous : products(n)) {
      for (const Product& current : products(n)) {
        if (subset(current, previous)) {
          for (bool classified : {false, true}) {
            const Product expected = narrowing(current, previous);
            B result = value(current, classified);
            const B source = value(previous, classified);
            result.CC76_narrowing_assign(source);
            if (!matches(result, expected) || !matches(source, previous) ||
                !subset(current, observe(result)) ||
                !subset(observe(result), previous)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001036
    @verifies PPL-SPEC-001037 Checks the supported dimension rejections before
   receiver, source or token replacement. */
bool
rejected_dimensions() {
  for (unsigned n : {0U, 1U, 2U}) {
    for (unsigned m : {0U, 1U, 2U}) {
      if (n != m) {
        for (bool is_empty : {false, true}) {
          const Product entry{std::vector<Axis>(n), is_empty},
            other{std::vector<Axis>(m), is_empty};
          B result = value(entry);
          const B source = value(other);
          unsigned tokens = 3;
          try {
            result.CC76_narrowing_assign(source);
            return false;
          } catch (const std::invalid_argument&) {
          }
          if (!matches(result, entry) || !matches(source, other)) {
            return false;
          }
          const Constraint_System cs;
          try {
            result.limited_CC76_extrapolation_assign(source, cs, &tokens);
            return false;
          } catch (const std::invalid_argument&) {
          }
          if (tokens != 3 || !matches(result, entry) ||
              !matches(source, other)) {
            return false;
          }
        }
      }
    }
  }
  for (unsigned n : {0U, 1U, 2U}) {
    for (bool is_empty : {false, true}) {
      const Product entry{std::vector<Axis>(n), is_empty};
      B result = value(entry);
      const B source(result);
      Constraint_System oversized;
      oversized.set_space_dimension(n + 1);
      unsigned tokens = 3;
      try {
        result.limited_CC76_extrapolation_assign(source, oversized, &tokens);
        return false;
      } catch (const std::invalid_argument&) {
      }
      if (tokens != 3 || !matches(result, entry) || !matches(source, entry)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035 Checks ascending enclosures through fixed finite
   thresholds, delayed precision losses and token exhaustion. */
bool
ascending_histories() {
  const std::vector<mpq_class> thresholds = {-4, -2, 0, 2, 4};
  for (bool custom : {false, true}) {
    for (unsigned budget : {0U, 1U, 4U}) {
      Product state{{bounded(-1, 1), bounded(0, 0)}, false};
      B actual = value(state);
      unsigned tokens = budget, expected_tokens = budget;
      for (int step = 1; step <= 24; ++step) {
        const Product input{
          {bounded(-step, step), bounded(-step / 2, step / 2, true, true)},
          false};
        const Product current = hull(state, input), previous = state;
        B old(actual);
        actual = value(current);
        if (custom) {
          state = widening(current, previous, thresholds);
          actual.CC76_widening_assign(old, thresholds.begin(),
                                      thresholds.end());
        } else {
          state = delayed(current, previous, expected_tokens);
          actual.widening_assign(old, &tokens);
        }
        if (!matches(actual, state) || !subset(previous, state) ||
            !subset(input, state) || tokens != expected_tokens) {
          return false;
        }
      }
      if (!same(state, Product{{Axis{}, Axis{}}, false}) ||
          (!custom && tokens != 0)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001036 Checks fixed limiting systems and budgets in an
 * ascending recurrence against independently modeled selection and
 * intersections. */
bool
limited_histories() {
  const std::vector<Row> rows = {{{1, 0}, 5, false},
                                 {{-1, 0}, 5, false},
                                 {{0, 1}, 5, false},
                                 {{0, -1}, 5, false}};
  const Constraint_System cs = constraints(2, rows);
  for (unsigned budget : {0U, 1U, 4U}) {
    Product state{{bounded(-1, 1), bounded(-1, 1)}, false};
    B actual = value(state);
    unsigned tokens = budget, expected_tokens = budget;
    for (int step = 1; step <= 16; ++step) {
      const mpq_class extent =
        4 - rational(1, static_cast<unsigned>(step + 1));
      const Axis factor{false, false, -extent, extent, false, false};
      const Product current = hull(state, Product{{factor, factor}, false}),
                    previous = state;
      B old(actual);
      actual = value(current);
      state = limited(current, previous, rows, expected_tokens);
      actual.limited_CC76_extrapolation_assign(old, cs, &tokens);
      if (!matches(actual, state) || tokens != expected_tokens ||
          !subset(previous, state) || !subset(current, state)) {
        return false;
      }
    }
    if (!same(state, Product{{bounded(-5, 5), bounded(-5, 5)}, false}) ||
        tokens != 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001037 Checks descending histories, one-time recovery
 * of finite boundaries, subsequent retention, and terminal emptiness. */
bool
descending_histories() {
  Product state{{Axis{}, Axis{}}, false};
  B actual = value(state);
  for (int step = 0; step < 12; ++step) {
    Product input = state;
    if (step < 8) {
      input.axes[0] =
        bounded(-10 + step, 10 - step, step % 2 != 0, step % 2 == 0);
      if (step >= 2) {
        input.axes[1] = bounded(-8 + step, 8 - step);
      }
    } else {
      input.forced_empty = true;
    }
    const Product current = intersect(state, input), previous = state;
    B old(actual);
    actual = value(current);
    state = narrowing(current, previous);
    actual.CC76_narrowing_assign(old);
    if (!matches(actual, state) || !subset(current, state) ||
        !subset(state, previous)) {
      return false;
    }
    if (step >= 8 && !actual.is_empty()) {
      return false;
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
template <typename Number>
bool
native_profile() {
  using I = Interval<Number, Floating_Real_Open_Interval_Info>;
  using Native_Box = Box<I>;
  const Product current{{bounded(-3, 3, true, false), Axis{}}, false};
  const Product previous{{bounded(-1, 1), bounded(1, 2)}, false};
  const Native_Box source = box<I>(previous);
  const std::list<Number> thresholds = {Number(-4), Number(-2), Number(0),
                                        Number(2), Number(4)};
  Native_Box explicit_result = box<I>(current);
  explicit_result.CC76_widening_assign(source, thresholds.begin(),
                                       thresholds.end());
  if (!matches(explicit_result,
               widening(current, previous, {-4, -2, 0, 2, 4}))) {
    return false;
  }
  Native_Box delayed_result = box<I>(current);
  Product delayed_model = current;
  unsigned tokens = 1, expected_tokens = 1;
  for (unsigned step = 0; step < 3; ++step) {
    delayed_model = delayed(delayed_model, previous, expected_tokens);
    delayed_result.widening_assign(source, &tokens);
    if (tokens != expected_tokens ||
        !matches(delayed_result, delayed_model)) {
      return false;
    }
  }
  const std::vector<Row> rows = {{{1, 0}, 5, false}, {{-1, 0}, 5, false}};
  const Constraint_System cs = constraints(2, rows);
  Native_Box limited_result = box<I>(current);
  unsigned no_tokens = 0;
  const Product limited_model = limited(current, previous, rows, no_tokens);
  limited_result.limited_CC76_extrapolation_assign(source, cs);
  if (!matches(limited_result, limited_model)) {
    return false;
  }
  const Product descending{{bounded(-3, 3, true, false), bounded(-1, 1)},
                           false};
  const Product enclosing{{bounded(-5, 5, true, true), Axis{}}, false};
  Native_Box narrowed = box<I>(descending);
  const Native_Box upper = box<I>(enclosing);
  narrowed.CC76_narrowing_assign(upper);
  return matches(narrowed, narrowing(descending, enclosing)) &&
         matches(source, previous) && matches(upper, enclosing);
}
#endif
/*! @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
    @verifies PPL-SPEC-001036
    @verifies PPL-SPEC-001037 Checks every supported native boundary format on
   exact dyadic threshold, delay, limit and complete-boundary histories. */
bool
native_boundary_profiles() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = native_profile<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = native_profile<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = native_profile<long double>() && result;
#endif
  return result;
}

/*! @verifies PPL-SPEC-001036 Checks asymmetric unary systems, scaled
 * nonintegral limits and one-sided outward integral conversion against
 * independent selection. */
bool
asymmetric_limiting_systems() {
  const Product current{{bounded(-3, 3), bounded(-1, 3)}, false};
  const Product previous{{bounded(-1, 1), bounded(0, 1)}, false};
  const std::vector<std::vector<Row>> systems = {
    {{{1, 0}, 4, false}, {{1, -2}, -1, false}},
    {{{0, -1}, 5, false}},
    {{{2, 0}, 7, false}, {{0, -3}, 10, false}},
    {{{1, 0}, 4, false}, {{-1, 0}, 10, false}, {{0, 1}, 1, false}}};
  for (const auto& rows : systems) {
    for (unsigned budget : {0U, 1U, 3U}) {
      const Constraint_System cs = constraints(2, rows);
      const B source = value(previous);
      B actual = value(current);
      unsigned tokens = budget, expected_tokens = budget;
      const Product expected =
        limited(current, previous, rows, expected_tokens);
      actual.limited_CC76_extrapolation_assign(source, cs, &tokens);
      if (!matches(actual, expected) || tokens != expected_tokens ||
          !matches(source, previous)) {
        return false;
      }
    }
  }
  const Product integral_current{{bounded(-1, 3)}, false},
    integral_previous{{bounded(0, 2)}, false};
  const Constraint_System one_sided = constraints(1, {{{-3}, 10, false}});
  Box<Integer_Interval> actual = box<Integer_Interval>(integral_current),
                        source = box<Integer_Interval>(integral_previous);
  actual.limited_CC76_extrapolation_assign(source, one_sided);
  return matches(actual, Product{{bounded(-1, 4)}, false}) &&
         matches(source, integral_previous);
}

/*!
  \brief Reject unintended threshold access during widening no-op and delay
    checks.
  \tparam N Compile-time reference extent or scalar family.
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
*/
template <typename N>
struct Unread_Threshold_Iterator {
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = N;
  using difference_type = std::ptrdiff_t;
  using pointer = const N*;
  using reference = const N&;
  pointer position;
  unsigned* visits;

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  void
  accessed() const {
    ++*visits;
    throw std::runtime_error("dimension rejection accessed thresholds");
  }

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  reference
  operator*() const {
    accessed();
    return *position;
  }

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  Unread_Threshold_Iterator&
  operator++() {
    accessed();
    return *this;
  }

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  Unread_Threshold_Iterator
  operator++(int) {
    auto old = *this;
    ++*this;
    return old;
  }

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  Unread_Threshold_Iterator&
  operator--() {
    accessed();
    return *this;
  }

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  Unread_Threshold_Iterator
  operator--(int) {
    auto old = *this;
    --*this;
    return old;
  }

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    \param a First exact input of the independent arithmetic model.
    \param b Second exact input of the independent arithmetic model.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  friend bool
  operator==(const Unread_Threshold_Iterator& a,
             const Unread_Threshold_Iterator& b) {
    a.accessed();
    return a.position == b.position;
  }

  /*!
    \brief Reject unintended threshold access during widening no-op and delay
      checks.
    \param a First exact input of the independent arithmetic model.
    \param b Second exact input of the independent arithmetic model.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035
  */
  friend bool
  operator!=(const Unread_Threshold_Iterator& a,
             const Unread_Threshold_Iterator& b) {
    return !(a == b);
  }
};

// States: stale nonempty, fresh lazy empty, classified empty, inactive empty,
// and classified nonempty. Empty factors are installed last.
/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
*/
template <typename I>
void
install_convergence_state(Box<I>& result, unsigned state) {
  if (state == 3) {
    return;
  }
  for (dimension_type i = 0; i < result.space_dimension(); ++i) {
    result.set_interval(Variable(i), interval<I>(bounded(-2, 2)));
  }
  if ((state == 1 || state == 2) && result.space_dimension() != 0) {
    result.set_interval(Variable(result.space_dimension() - 1), I(EMPTY));
  }
  if (state == 2 || state == 4) {
    (void)result.is_empty();
  }
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
*/
Degenerate_Element
convergence_kind(unsigned n, unsigned state) {
  return state == 3 || (n == 0 && (state == 1 || state == 2)) ? EMPTY
                                                              : UNIVERSE;
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
*/
Product
convergence_entry(unsigned n, unsigned state) {
  return {std::vector<Axis>(n, bounded(-2, 2)), state >= 1 && state <= 3};
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
*/
template <typename I>
bool
widening_dimension_profile() {
  const unsigned states[][2] = {{0, 0}, {1, 1}, {2, 2}, {3, 3},
                                {4, 4}, {0, 3}, {3, 0}};
  for (unsigned n : {0U, 1U, 2U}) {
    for (unsigned m : {0U, 1U, 2U}) {
      if (n != m) {
        for (const auto& state : states) {
          for (unsigned operation = 0; operation < 3; ++operation) {
            for (unsigned token_mode = 0;
                 token_mode < (operation == 0 ? 1U : 3U); ++token_mode) {
              Box<I> result(n, convergence_kind(n, state[0]));
              Box<I> source(m, convergence_kind(m, state[1]));
              install_convergence_state(result, state[0]);
              install_convergence_state(source, state[1]);
              unsigned tokens = token_mode == 1 ? 0U : 3U, visits = 0;
              unsigned* pointer = token_mode == 0 ? nullptr : &tokens;
              typename I::boundary_type thresholds[] = {
                typename I::boundary_type(-4), typename I::boundary_type(4)};
              using Iterator =
                Unread_Threshold_Iterator<typename I::boundary_type>;
              bool rejected = false;
              try {
                if (operation == 0) {
                  result.CC76_widening_assign(
                    source, Iterator{thresholds, &visits},
                    Iterator{thresholds + 2, &visits});
                } else if (operation == 1) {
                  result.CC76_widening_assign(source, pointer);
                } else {
                  result.widening_assign(source, pointer);
                }
              } catch (const std::invalid_argument&) {
                rejected = true;
              }
              if (!rejected || visits != 0 ||
                  tokens != (token_mode == 1 ? 0U : 3U) ||
                  !matches(result, convergence_entry(n, state[0])) ||
                  !matches(source, convergence_entry(m, state[1]))) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
*/
template <typename I>
bool
limited_empty_profile() {
  for (unsigned n : {1U, 2U}) {
    Constraint_System cs;
    cs.set_space_dimension(n);
    cs.insert(Variable(n - 1) >= 1);
    cs.insert(Variable(n - 1) <= 0);
    cs.insert(Variable(n - 1) >= -1);
    const std::string saved = record(cs);
    for (unsigned left : {1U, 2U, 3U, 0U, 4U}) {
      for (unsigned right : {1U, 2U, 3U}) {
        for (unsigned token_mode = 0; token_mode < 3; ++token_mode) {
          Box<I> result(n, convergence_kind(n, left));
          Box<I> source(n, convergence_kind(n, right));
          unsigned tokens = token_mode == 1 ? 0U : 3U;
          unsigned* pointer = token_mode == 0 ? nullptr : &tokens;
          install_convergence_state(result, left);
          install_convergence_state(source, right);
          result.limited_CC76_extrapolation_assign(source, cs, pointer);
          if (tokens != (token_mode == 1 ? 0U : 3U) || record(cs) != saved ||
              !matches(result, convergence_entry(n, left)) ||
              !matches(source, convergence_entry(n, right))) {
            return false;
          }
        }
      }
    }
    for (unsigned state : {1U, 2U, 3U}) {
      for (unsigned budget : {0U, 3U}) {
        Box<I> result(n, convergence_kind(n, state));
        unsigned tokens = budget;
        install_convergence_state(result, state);
        result.limited_CC76_extrapolation_assign(result, cs, &tokens);
        if (tokens != budget ||
            !matches(result, convergence_entry(n, state)) ||
            record(cs) != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
*/
template <typename I>
bool
strict_limit_profile() {
  const bool open = !I::is_always_topologically_closed();
  for (bool saturated : {false, true}) {
    if (saturated && !open) {
      continue;
    }
    const Product current{
      {saturated ? bounded(-5, 5, true, true) : bounded(-4, 4)}, false};
    const Product previous{{bounded(-1, 1)}, false};
    Constraint_System cs;
    cs.insert(Variable(0) > -5);
    cs.insert(Variable(0) < 5);
    cs.insert(Variable(0) < 3);
    cs.insert(Linear_Expression(1) > 0);
    cs.insert(Linear_Expression(-1) > 0);
    const std::string saved = record(cs);
    for (bool classified : {false, true}) {
      for (unsigned token_mode = 0; token_mode < 3; ++token_mode) {
        Box<I> result = box<I>(current, classified);
        const Box<I> source = box<I>(previous, classified);
        unsigned tokens = token_mode == 2 ? 3U : 0U;
        const Product expected =
          token_mode == 2 ? current
                          : Product{{bounded(-5, 5, open, open)}, false};
        result.limited_CC76_extrapolation_assign(
          source, cs, token_mode == 0 ? nullptr : &tokens);
        if (tokens != (token_mode == 2 ? 2U : 0U) ||
            !matches(result, expected) || !matches(source, previous) ||
            record(cs) != saved) {
          return false;
        }
      }
    }
  }
  for (unsigned n : {0U, 1U}) {
    for (Degenerate_Element kind : {UNIVERSE, EMPTY}) {
      if (n != 0 && kind != EMPTY) {
        continue;
      }
      Constraint_System cs;
      cs.set_space_dimension(n);
      cs.insert(Linear_Expression(-1) > 0);
      if (n) {
        cs.insert(Variable(0) > 1);
        cs.insert(Variable(0) < 0);
      }
      const std::string saved = record(cs);
      Box<I> result(n, kind);
      const Box<I> source(n, kind);
      unsigned tokens = 3;
      result.limited_CC76_extrapolation_assign(source, cs, &tokens);
      if (tokens != 3 || result.space_dimension() != n ||
          result.is_empty() != (kind == EMPTY) || !result.OK() ||
          !source.OK() || source.is_empty() != (kind == EMPTY) ||
          record(cs) != saved) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
*/
template <typename Check>
bool
convergence_profiles(Check check) {
  bool okay = check.template operator()<Rational_Interval>();
  okay = check.template operator()<Integer_Interval>() && okay;
  okay =
    check.template operator()<Interval<int, Integer_Interval_Info>>() && okay;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::fegetenv(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  try {
#if PPL_SUPPORTED_FLOAT
    okay = check.template
           operator()<Interval<float, Floating_Real_Open_Interval_Info>>() &&
           okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay = check.template
           operator()<Interval<double, Floating_Real_Open_Interval_Info>>() &&
           okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay =
      check.template
      operator()<Interval<long double, Floating_Real_Open_Interval_Info>>() &&
      okay;
#endif
  } catch (...) {
    std::fesetenv(&saved);
    throw;
  }
  okay = std::fegetround() == FE_UPWARD && okay;
  okay = std::fesetenv(&saved) == 0 && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001034
    @verifies PPL-SPEC-001035 */
bool
widening_entry_dimensions() {
  return convergence_profiles([]<typename I>() {
    return widening_dimension_profile<I>();
  });
}

/*! @verifies PPL-SPEC-001036 */
bool
fresh_limited_empty_inputs() {
  return convergence_profiles([]<typename I>() {
    return limited_empty_profile<I>();
  });
}

/*! @verifies PPL-SPEC-001036 */
bool
strict_limiting_boundaries() {
  return convergence_profiles([]<typename I>() {
    return strict_limit_profile<I>();
  });
}
} // namespace

BEGIN_MAIN
DO_TEST(oracle_controls);
DO_TEST(explicit_threshold_ranges);
DO_TEST(interval_bidirectional_range);
DO_TEST(default_and_delay_tokens);
DO_TEST(self_aliasing);
DO_TEST(selected_limiting_constraints);
DO_TEST(empty_limited_identity);
DO_TEST(inexact_integral_limits);
DO_TEST(complete_previous_boundaries);
DO_TEST(rejected_dimensions);
DO_TEST(ascending_histories);
DO_TEST(limited_histories);
DO_TEST(descending_histories);
DO_TEST(native_boundary_profiles);
DO_TEST(asymmetric_limiting_systems);
DO_TEST(widening_entry_dimensions);
DO_TEST(fresh_limited_empty_inputs);
DO_TEST(strict_limiting_boundaries);
END_MAIN
