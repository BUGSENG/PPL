/* Octagonal evolution and integer-coordinate preservation.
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
#include "octagonalshapeevolutionoracle.hh"
#include <cstdint>

namespace {

namespace E = Octagonal_Shape_Evolution_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Hull;
using C::Linear;
/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
using Rows = std::vector<Linear>;

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
struct Model {
  unsigned n;
  Rows rows;
};

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
std::vector<Model>
models() {
  return {{0, {}},
          {0, {{{}, -1, 1}}},
          {1, {{{2}, -1, 1}, {{-2}, 3, 1}}},
          {1, {{{2}, -1, 0}}},
          {2,
           {{{2, 0}, -1, 1},
            {{-2, 0}, 7, 1},
            {{0, 2}, 3, 1},
            {{0, -2}, 5, 1},
            {{2, -2}, 3, 1}}},
          {2, {{{2, 2}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 2, 1}}},
          {3,
           {{{1, 0, 0}, 0, 1},
            {{-1, 0, 0}, 2, 1},
            {{0, 2, 0}, -1, 0},
            {{0, 0, 1}, 1, 1},
            {{0, 0, -1}, 2, 1}}},
          {2, {{{1, 0}, -1, 1}, {{-1, 0}, 0, 1}}}};
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
Octagonal_Shape<T>
shape(const Model& m, unsigned history = 0) {
  auto rows = m.rows;
  if (history == 2) {
    std::reverse(rows.begin(), rows.end());
  }
  Octagonal_Shape<T> value(V::constraints(m.n, rows));
  if (history == 1) {
    (void)value.is_empty();
    (void)value.minimized_constraints();
  }
  if (history == 2) {
    value.add_constraints(V::constraints(m.n, rows));
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
time_case(const Model& states, const Model& rates, unsigned history,
          bool alias = false) {
  const Hull x = E::conjunction<T>(states.n, states.rows),
             y = alias ? x : E::conjunction<T>(rates.n, rates.rows);
  const Hull expected = E::converted<T>(E::time(x, y));
  auto value = shape<T>(states, history), source = shape<T>(rates, history);
  value.time_elapse_assign(alias ? value : source);
  if (!value.OK() || value.space_dimension() != states.n || !source.OK() ||
      source.space_dimension() != rates.n) {
    return false;
  }
  const Hull source_model = E::conjunction<T>(rates.n, rates.rows);
  if (C::constraint_coefficients_fit(source_model) &&
      !E::matches(source, source_model)) {
    return false;
  }
  return !C::constraint_coefficients_fit(expected) ||
         E::matches(value, expected);
}

/*! @verifies PPL-SPEC-001222 Checks a separate common-time elimination model
 * against primitive support evolution. */
bool
independent_time_models() {
  const Model states{
    2, {{{1, 0}, 1, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}}};
  const Model rates{2, {{{1, 1}, 0, 0}, {{1, 0}, -1, 1}, {{-1, 0}, 2, 1}}};
  const auto x = E::conjunction<mpq_class>(2, states.rows),
             y = E::conjunction<mpq_class>(2, rates.rows);
  return E::equivalent(E::time(x, y), E::homogenized_time(x, y));
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
time_profiles() {
  const std::vector<Model> states{
    {0, {}},
    {0, {{{}, -1, 1}}},
    {1, {{{2}, -1, 1}, {{-2}, 3, 1}}},
    {2, {{{1, 1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 2, 1}}},
    {2, {{{1, 0}, -1, 1}, {{-1, 0}, 0, 1}}}};
  for (const auto& x : states) {
    std::vector<Model> rates;
    if (x.n == 0) {
      rates = {{0, {}}, {0, {{{}, -1, 1}}}};
    }
    if (x.n == 1) {
      rates = {{1, {}},
               {1, {{{1}, 0, 0}}},
               {1, {{{1}, -1, 0}}},
               {1, {{{1}, 1, 0}}},
               {1, {{{1}, 0, 1}}},
               {1, {{{-1}, 0, 1}}},
               {1, {{{1}, -1, 1}, {{-1}, 0, 1}}}};
    }
    if (x.n == 2) {
      rates = {{2, {}},
               {2, {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}}},
               {2, {{{1, -1}, 0, 0}, {{1, 0}, -1, 0}}},
               {2, {{{1, 1}, 0, 0}, {{1, 0}, -1, 0}}},
               {2, {{{1, 1}, 0, 0}, {{1, 0}, 1, 0}}},
               {2, {{{1, -1}, 0, 0}, {{1, 0}, 1, 0}}},
               {2, {{{1, -1}, 0, 1}}},
               {2, {{{1, 0}, -1, 1}, {{-1, 0}, 0, 1}}}};
    }
    for (const auto& y : rates) {
      for (unsigned h : {0U, 1U, 2U}) {
        if (!time_case<T>(x, y, h)) {
          return false;
        }
      }
    }
    for (unsigned h : {0U, 1U, 2U}) {
      if (!time_case<T>(x, x, h, true)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001222 Checks exact supports, all rate signs,
 * correlation, emptiness, aliases and cache histories. */
bool
exact_time_evolution() {
  return time_profiles<mpq_class>() && time_profiles<mpz_class>() &&
         time_profiles<std::int8_t>() && time_profiles<std::int32_t>() &&
         time_profiles<std::int64_t>();
}

/*!
  @verifies PPL-SPEC-001222
*/
template <typename T>
bool
half_integral_time_profile() {
  const Model state{2, {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1},
                         {{0, 1}, 0, 1}, {{0, -1}, 1, 1}}};
  for (const int y_bound : {-2, -1, 0}) {
    const Model rates{2, {{{-2, 0}, 1, 1}, {{0, -2}, y_bound, 1}}};
    for (unsigned h : {0U, 1U, 2U}) {
      if (!time_case<T>(state, rates, h) || !time_case<T>(rates, rates, h, true)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001222 Checks exact zero, positive half and negative
 * half rate supports with odd doubled unary bounds over real coordinates. */
bool
half_integral_time_supports() {
  return half_integral_time_profile<mpq_class>()
    && half_integral_time_profile<mpz_class>()
    && half_integral_time_profile<std::int8_t>();
}

// A unary anchor followed by three difference edges has exact support zero
// for the first coordinate, despite an out-of-range or rounded partial sum.
/*!
  @verifies PPL-SPEC-001222
*/
template <typename T>
bool
cancelling_time_path(const mpq_class& a, const mpq_class& b,
                     bool close_first, bool path_is_state = false) {
  std::ostringstream dump;
  // A cold matrix has the zero status word, serialized as +ZE.
  dump << "space_dim 4\n+ZE -EM -SC\n4\n";
  for (unsigned i = 0; i < 8; ++i) {
    for (unsigned j = 0; j < i + 2 - i % 2; ++j) {
      if (i == 7 && j == 6) {
        dump << 2 * a << ' ';
      }
      else if (i == 6 && j == 4) {
        dump << b << ' ';
      }
      else if (i == 4 && j == 2) {
        dump << -a << ' ';
      }
      else if (i == 2 && j == 0) {
        dump << -b << ' ';
      }
      else {
        dump << "+inf ";
      }
    }
    dump << '\n';
  }
  std::istringstream input(dump.str());
  Octagonal_Shape<T> path(0);
  if (!path.ascii_load(input)) {
    return false;
  }
  if (close_first) {
    (void)path.is_empty();
  }
  const C::Halfspaces rows{
    {{0, 0, 0, 1}, a, false}, {{0, 0, 1, -1}, b, false},
    {{0, 1, -1, 0}, -a, false}, {{1, -1, 0, 0}, -b, false}};
  const Hull states{4, false, rows};
  // When the path is the state, evolve only the other coordinates. The
  // sole retained finite support is zero, within every native profile.
  const Model stationary_axis{4, {{{1, 0, 0, 0}, 0, 0}}};
  const Model unit{4, {{{1, 0, 0, 0}, 0, 1}, {{-1, 0, 0, 0}, 1, 1},
                        {{0, 1, 0, 0}, 0, 1}, {{0, -1, 0, 0}, 1, 1},
                        {{0, 0, 1, 0}, 0, 1}, {{0, 0, -1, 0}, 1, 1},
                        {{0, 0, 0, 1}, 0, 1}, {{0, 0, 0, -1}, 1, 1}}};
  auto value = path_is_state ? path : shape<T>(unit);
  auto rates = path_is_state ? shape<T>(stationary_axis) : path;
  const Octagonal_Shape<mpq_class> saved{Octagonal_Shape<T>(rates)};
  const auto expected = E::converted<T>(E::time(
    path_is_state ? states : E::conjunction<T>(4, unit.rows),
    path_is_state ? E::conjunction<T>(4, stationary_axis.rows) : states));
  value.time_elapse_assign(rates);
  return value.OK() && rates.OK() && Octagonal_Shape<mpq_class>(rates) == saved
    && E::matches(value, expected);
}

/*! @verifies PPL-SPEC-001222 Checks native overflow in signed shortest paths
 * without exporting an out-of-range constraint coefficient. */
bool
bounded_time_supports() {
  for (bool cached : {false, true}) {
    if (!cancelling_time_path<std::int8_t>(50, 100, cached)
        || !cancelling_time_path<std::int8_t>(50, 100, cached, true)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
std::vector<unsigned>
all(unsigned n) {
  std::vector<unsigned> r;
  for (unsigned i = 0; i < n; ++i) {
    r.push_back(i);
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
Variables_Set
variables(const std::vector<unsigned>& indices) {
  Variables_Set r;
  for (unsigned i : indices) {
    r.insert(i);
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
integer_case(const Model& m, const std::vector<unsigned>& selected,
             bool global, Complexity_Class complexity, unsigned history) {
  const Hull entry = E::conjunction<T>(m.n, m.rows);
  auto value = shape<T>(m, history);
  const auto vars = variables(selected);
  const auto saved = vars;
  if (global) {
    value.drop_some_non_integer_points(complexity);
  } else {
    value.drop_some_non_integer_points(vars, complexity);
  }
  return value.OK() && value.space_dimension() == m.n && vars == saved &&
         E::integer_restriction(entry, O::observe(value).rows, selected);
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
integer_profiles() {
  for (const auto& m : models()) {
    for (auto complexity :
         {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
      for (unsigned history : {0U, 1U, 2U}) {
        if (!integer_case<T>(m, all(m.n), true, complexity, history)) {
          return false;
        }
        std::vector<std::vector<unsigned>> selections{{}, all(m.n)};
        if (m.n) {
          selections.push_back({0});
        }
        if (m.n > 2) {
          selections.push_back({0, 2});
        }
        for (const auto& s : selections) {
          if (!integer_case<T>(m, s, false, complexity, history)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001223 Checks every integer point in bounded models
   without requiring complete fractional-point removal.
    @verifies PPL-SPEC-001224 Checks exact real fibers above selected integer
   coordinates, all complexity classes and histories. */
bool
exact_integer_restrictions() {
  return integer_profiles<mpq_class>() && integer_profiles<mpz_class>() &&
         integer_profiles<std::int8_t>() &&
         integer_profiles<std::int32_t>() && integer_profiles<std::int64_t>();
}

/*! @verifies PPL-SPEC-001223 Checks integral unbounded models whose integer
   convex hull is already the entry value.
    @verifies PPL-SPEC-001224 Checks empty selections and unbounded free
   fibers without making them integer. */
bool
unbounded_integer_restrictions() {
  const Model integral{2, {{{1, 0}, 0, 1}, {{1, 1}, -1, 0}}};
  for (auto complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    auto value = shape<mpq_class>(integral);
    value.drop_some_non_integer_points(complexity);
    if (!E::matches(value, E::conjunction<mpq_class>(2, integral.rows))) {
      return false;
    }
    const Model free{2, {{{2, 0}, -1, 1}, {{-2, 0}, 5, 1}, {{0, 0}, 0, 1}}};
    if (!integer_case<mpq_class>(free, {0}, false, complexity, 0)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
template <typename T>
bool
half_integral_profile() {
  const Model half{1, {{{2}, -1, 0}}};
  const auto entry = E::conjunction<T>(1, half.rows);
  auto initial = shape<T>(half);
  if (initial.is_empty() ||
      !O::member(O::observe(initial).rows, {V::q(1, 2)})) {
    return false;
  }
  for (auto complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    for (bool global : {false, true}) {
      auto actual = shape<T>(half);
      const Variables_Set selected(Variable(0));
      if (global) {
        actual.drop_some_non_integer_points(complexity);
      } else {
        actual.drop_some_non_integer_points(selected, complexity);
      }
      // There is no integer point to preserve. Both identity and an empty
      // refinement are admitted; integral storage does not change the
      // carrier.
      if (!actual.OK() ||
          !E::integer_restriction(entry, O::observe(actual).rows, {0})) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001223
    @verifies PPL-SPEC-001224 Checks half-integral real points under integral
    storage without demanding tight closure or strict refinement. */
bool
half_integral_integer_profiles() {
  return half_integral_profile<mpz_class>() &&
         half_integral_profile<std::int8_t>() &&
         half_integral_profile<std::int32_t>() &&
         half_integral_profile<std::int64_t>();
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
bool
machine_arithmetic(Bounded_Integer_Type_Width width) {
  return !std::numeric_limits<Coefficient>::is_bounded ||
         unsigned(width) + 2U <
           unsigned(std::numeric_limits<Coefficient>::digits);
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
wrap_case(const Model& m, const std::vector<unsigned>& selected,
          Bounded_Integer_Type_Representation repr,
          Bounded_Integer_Type_Overflow overflow, const Rows& guard,
          unsigned threshold, bool individual) {
  const Hull entry = E::conjunction<T>(m.n, m.rows);
  const auto vars = variables(selected), saved_vars = vars;
  Constraint_System cs = V::constraints(m.n, guard);
  if (selected.empty()) {
    cs.set_space_dimension(0);
  }
  const std::string saved = V::record(cs);
  auto value = shape<T>(m);
  value.wrap_assign(vars, BITS_8, repr, overflow,
                    guard.empty() ? nullptr : &cs, threshold, individual);
  return value.OK() && value.space_dimension() == m.n && vars == saved_vars &&
         V::record(cs) == saved &&
         E::wrapping(entry, O::observe(value).rows, selected, BITS_8, repr,
                     overflow, V::halfspaces(m.n, guard));
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
wrapping_profiles() {
  if (!machine_arithmetic(BITS_8)) {
    return true;
  }
  const std::vector<Model> bounded{
    {1, {{{1}, 3, 1}, {{-1}, 1, 1}}},
    {1, {{{1}, -254, 1}, {{-1}, 257, 1}}},
    {2, {{{1, 0}, -255, 1}, {{-1, 0}, 257, 1}, {{2, 2}, -513, 0}}}};
  for (const auto& m : bounded) {
    for (auto repr : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_IMPOSSIBLE}) {
        for (unsigned threshold : {0U, 1U, 16U}) {
          for (bool individual : {false, true}) {
            if (!wrap_case<T>(m, {0}, repr, overflow, {}, threshold,
                              individual)) {
              return false;
            }
            Rows guard{{{-1}, 2, 1}};
            for (auto& r : guard) {
              r.a.resize(m.n);
            }
            // Padded zeros are admitted as long as the guard's ambient
            // dimension does not exceed the selected set's dimension.
            if (m.n == 1 && !wrap_case<T>(m, {0}, repr, overflow, guard,
                                          threshold, individual)) {
              return false;
            }
          }
        }
      }
    }
  }
  const Model paired{
    2, {{{1, 0}, -255, 1}, {{-1, 0}, 257, 1}, {{1, 1}, -512, 0}}};
  for (bool individual : {false, true}) {
    for (unsigned threshold : {0U, 1U, 16U}) {
      if (!wrap_case<T>(paired, {0, 1}, UNSIGNED, OVERFLOW_WRAPS,
                        {{{-1, -1}, 4, 1}}, threshold, individual)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001225 Checks exact integer residues, impossible
 * overflow, guarded fibers and precision controls. */
bool
exact_wrapping() {
  return wrapping_profiles<mpq_class>() && wrapping_profiles<mpz_class>() &&
         wrapping_profiles<std::int32_t>() &&
         wrapping_profiles<std::int64_t>();
}

/*! @verifies PPL-SPEC-001225 Checks modeled wide periods without assuming a
 * native128-bit scalar. */
bool
wide_wrapping() {
#if PPL_GMP_INTEGERS
  const Variable x(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto repr : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const mpz_class period = E::M::period(width), input = period + 1;
      Octagonal_Shape<mpq_class> value(1);
      value.add_constraint(x == Coefficient(input));
      const Octagonal_Shape<mpq_class> source(value);
      value.wrap_assign(Variables_Set(x), width, repr, OVERFLOW_WRAPS);
      const Hull expected{1, false, {{{1}, 1, false}, {{-1}, -1, false}}};
      const Hull input_model{
        1,
        false,
        {{{1}, mpq_class(input), false}, {{-1}, -mpq_class(input), false}}};
      if (!E::encloses(value, expected) || !E::matches(source, input_model)) {
        return false;
      }
    }
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
unbounded_wrapping_profile() {
  if (!machine_arithmetic(BITS_8)) {
    return true;
  }
  const Variable x(0);
  const Variables_Set selected(x);
  const auto selected_before = selected;
  const Model fiber{2, {{{0, 2}, -1, 0}}};
  for (auto repr : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (auto overflow :
         {OVERFLOW_WRAPS, OVERFLOW_IMPOSSIBLE, OVERFLOW_UNDEFINED}) {
      for (bool individual : {false, true}) {
        for (bool guarded : {false, true}) {
          auto actual = shape<T>(fiber);
          Constraint_System guard;
          guard.insert(x < 2);
          const auto guard_before = V::record(guard);
          actual.wrap_assign(selected, BITS_8, repr, overflow,
                             guarded ? &guard : nullptr, individual ? 0 : 16,
                             individual);
          const auto range = E::M::machine_range(BITS_8, repr);
          const mpq_class upper = guarded ? mpq_class(1) : range.upper;
          // Every machine integer has an input witness because x is free;
          // the entire real fiber y=1/2 must accompany each permitted result.
          const Hull required{2,
                              false,
                              {{{1, 0}, upper, false},
                               {{-1, 0}, -range.lower, false},
                               {{0, 2}, 1, false},
                               {{0, -2}, -1, false}}};
          if (!E::encloses(actual, required) || selected != selected_before ||
              V::record(guard) != guard_before ||
              !C::subset(2, O::observe(actual).rows,
                         V::halfspaces(2, {{{0, 2}, -1, 0}}))) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001225 Checks unbounded integer witnesses, all overflow
    modes and a fractional real frame using an analytic range oracle. */
bool
unbounded_wrapping_profiles() {
  bool okay = unbounded_wrapping_profile<mpq_class>() &&
              unbounded_wrapping_profile<mpz_class>() &&
              unbounded_wrapping_profile<std::int8_t>() &&
              unbounded_wrapping_profile<std::int32_t>() &&
              unbounded_wrapping_profile<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = unbounded_wrapping_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = unbounded_wrapping_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = unbounded_wrapping_profile<long double>() && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
topology_profiles() {
  for (const auto& m : models()) {
    for (unsigned h : {0U, 1U, 2U}) {
      auto value = shape<T>(m, h);
      const auto entry = E::conjunction<T>(m.n, m.rows);
      const auto representation = V::record(value);
      value.topological_closure_assign();
      value.topological_closure_assign();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
      const auto saved =
        fpu_save_rounding_direction(round_fpu_dir(ROUND_DOWN));
      value.topological_closure_assign();
      const bool rounding_preserved =
        fpu_get_rounding_direction() == round_fpu_dir(ROUND_DOWN);
      fpu_restore_rounding_direction(saved);
      if (!rounding_preserved) {
        return false;
      }
#endif
      if (V::record(value) != representation || !E::matches(value, entry)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001226 Checks closed-set identity across dimensions,
 * affine fibers and unclassified emptiness. */
bool
exact_topological_identity() {
  return topology_profiles<mpq_class>() && topology_profiles<mpz_class>() &&
         topology_profiles<std::int8_t>() &&
         topology_profiles<std::int32_t>() &&
         topology_profiles<std::int64_t>();
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
invalid_profile() {
  for (bool empty : {false, true}) {
    for (unsigned n : {0U, 2U}) {
      Octagonal_Shape<T> value(n, empty ? EMPTY : UNIVERSE), source(n + 1);
      const auto entry = E::observed(value);
      bool caught = false;
      try {
        value.time_elapse_assign(source);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !E::matches(value, entry) ||
          source.space_dimension() != n + 1) {
        return false;
      }
      caught = false;
      try {
        value.drop_some_non_integer_points(Variables_Set(Variable(n)));
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !E::matches(value, entry)) {
        return false;
      }
      caught = false;
      try {
        value.wrap_assign(Variables_Set(Variable(n)), BITS_8, UNSIGNED,
                          OVERFLOW_WRAPS);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !E::matches(value, entry)) {
        return false;
      }
      const Variables_Set none;
      value.wrap_assign(none, BITS_128, UNSIGNED, OVERFLOW_WRAPS);
      if (!E::matches(value, entry)) {
        return false;
      }
      Constraint_System oversized;
      oversized.insert(Variable(0) <= 1);
      caught = false;
      try {
        value.wrap_assign(none, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &oversized);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !E::matches(value, entry)) {
        return false;
      }
      Constraint_System contradiction;
      contradiction.insert(Linear_Expression(0) >= 1);
      value.wrap_assign(none, BITS_128, UNSIGNED, OVERFLOW_WRAPS,
                        &contradiction);
      if (!value.is_empty() || value.space_dimension() != n) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001222 Checks dimension errors before mutation.
    @verifies PPL-SPEC-001224 Checks selected-index errors before
   integral-profile and empty shortcuts.
    @verifies PPL-SPEC-001225 Checks guard/selection dimensions and
   empty-selection behavior before machine arithmetic. */
bool
invalid_inputs_and_empty_selection() {
  bool okay = invalid_profile<mpq_class>() && invalid_profile<mpz_class>() &&
              invalid_profile<std::int8_t>() &&
              invalid_profile<std::int32_t>() &&
              invalid_profile<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = invalid_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = invalid_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = invalid_profile<long double>() && okay;
#endif
  return okay;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001222
    @verifies PPL-SPEC-001225
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001222
    @verifies PPL-SPEC-001225
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001222
*/
template <typename T>
bool
rounded_time_supports() {
  Rounding_Scope rounding;
  mpz_class large = 1;
  large <<= std::numeric_limits<T>::digits;
  for (bool cached : {false, true}) {
    if (!cancelling_time_path<T>(mpq_class(large), 1, cached)
        || !cancelling_time_path<T>(mpq_class(large), 1, cached, true)) {
      return false;
    }
  }
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
native_profile() {
  Rounding_Scope rounding;
  return time_profiles<T>() && integer_profiles<T>() &&
         wrapping_profiles<T>() && topology_profiles<T>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001222
    @verifies PPL-SPEC-001223
    @verifies PPL-SPEC-001224
    @verifies PPL-SPEC-001225
    @verifies PPL-SPEC-001226 Checks supported native profiles under required
   caller-UP mode and preserves that mode. */
bool
native_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = ok && native_profile<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = ok && native_profile<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = ok && native_profile<long double>();
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001222 Checks exact rate signs and outward state
 * supports when native path addition loses a cancelling unit. */
bool
inexact_time_supports() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT
  okay = rounded_time_supports<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = rounded_time_supports<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = rounded_time_supports<long double>() && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
template <typename T>
bool
one_sided_integer_profile() {
  for (int sign : {-1, 1}) {
    for (auto complexity :
         {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
      for (unsigned history : {0U, 1U}) {
        // The convex hull of the integer x-fibers is this whole real ray.
        const Model fiber{2, {{{sign, 0}, 0, 1}, {{0, 2}, -1, 0}}};
        auto selected_value = shape<T>(fiber, history);
        const Variables_Set selected(Variable(0)), saved(selected);
        selected_value.drop_some_non_integer_points(selected, complexity);
        if (selected != saved || !selected_value.OK() ||
            !E::matches(selected_value, E::conjunction<T>(2, fiber.rows))) {
          return false;
        }
        const Model integral{2, {{{sign, 0}, 0, 1}, {{0, 1}, 0, 0}}};
        auto global_value = shape<T>(integral, history);
        global_value.drop_some_non_integer_points(complexity);
        if (!global_value.OK() ||
            !E::matches(global_value, E::conjunction<T>(2, integral.rows))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001223 Checks unbounded integral rays analytically.
    @verifies PPL-SPEC-001224 Checks both missing selected unary endpoints
   while preserving the complete real frame above every selected integer. */
bool
one_sided_integer_fibers() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#endif
  bool okay = one_sided_integer_profile<mpq_class>() &&
              one_sided_integer_profile<mpz_class>() &&
              one_sided_integer_profile<std::int8_t>() &&
              one_sided_integer_profile<std::int32_t>() &&
              one_sided_integer_profile<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = one_sided_integer_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = one_sided_integer_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = one_sided_integer_profile<long double>() && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
additional_wrapping_profile() {
  const Variable x(0), y(1);
  const Variables_Set one(x);
  for (bool guarded : {false, true}) {
    Octagonal_Shape<T> empty(2, EMPTY);
    Constraint_System guard;
    guard.insert(x <= 1);
    const auto saved = V::record(guard);
    empty.wrap_assign(one, BITS_128, UNSIGNED, OVERFLOW_WRAPS,
                      guarded ? &guard : nullptr);
    if (!empty.OK() || !empty.is_empty() || empty.space_dimension() != 2 ||
        V::record(guard) != saved) {
      return false;
    }
  }
  if (!machine_arithmetic(BITS_8)) {
    return true;
  }
  for (int sign : {-1, 1}) {
    for (auto repr : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      for (bool individual : {false, true}) {
        const Model fiber{2, {{{sign, 0}, 0, 1}, {{0, 2}, -1, 0}}};
        auto value = shape<T>(fiber);
        value.wrap_assign(one, BITS_8, repr, OVERFLOW_WRAPS, nullptr, 16,
                          individual);
        const auto range = E::M::machine_range(BITS_8, repr);
        // Each machine integer has a congruent witness in either input ray.
        const Hull required{2,
                            false,
                            {{{1, 0}, range.upper, false},
                             {{-1, 0}, -range.lower, false},
                             {{0, 2}, 1, false},
                             {{0, -2}, -1, false}}};
        if (!E::encloses(value, required) ||
            !C::subset(2, O::observe(value).rows,
                       V::halfspaces(2, {{{0, 2}, -1, 0}}))) {
          return false;
        }
      }
    }
  }
  // Both translations have two quadrants; their product exceeds two.
  const Model square{
    2, {{{1, 0}, 1, 1}, {{-1, 0}, 0, 1}, {{0, 1}, 1, 1}, {{0, -1}, 0, 1}}};
  for (bool guarded : {false, true}) {
    auto value = shape<T>(square);
    const Variables_Set selected(x, y), saved(selected);
    Constraint_System guard;
    guard.insert(x <= 1);
    const auto guard_before = V::record(guard);
    value.wrap_assign(selected, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                      guarded ? &guard : nullptr, 2, false);
    // The four integer images are {0,255}^2. The guard retains x=0.
    const Hull required{2,
                        false,
                        {{{1, 0}, guarded ? 0 : 255, false},
                         {{-1, 0}, 0, false},
                         {{0, 1}, 255, false},
                         {{0, -1}, 0, false}}};
    if (!E::encloses(value, required) || selected != saved ||
        V::record(guard) != guard_before ||
        (guarded && !C::subset(2, O::observe(value).rows,
                               V::halfspaces(2, {{{-1, 0}, 1, 1}})))) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
short_guard_wrapping_profile() {
  if (!machine_arithmetic(BITS_8)) {
    return true;
  }
  const Model cube{3,
                   {{{1, 0, 0}, 1, 1},
                    {{-1, 0, 0}, 0, 1},
                    {{0, 1, 0}, 1, 1},
                    {{0, -1, 0}, 0, 1},
                    {{0, 0, 1}, 1, 1},
                    {{0, 0, -1}, 0, 1},
                    {{1, 1, 0}, 1, 1}}};
  auto guarded = shape<T>(cube);
  const Variables_Set all_three(Variable(0), Variable(2)), saved(all_three);
  // Only the first two translated coordinates occur in this guard.
  Constraint_System guard =
    V::constraints(2, {{{-1, -1}, 1, 1}, {{-1, 0}, 1, 1}});
  const auto guard_before = V::record(guard);
  guarded.wrap_assign(all_three, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &guard, 16,
                      true);
  auto guard_rows = C::observe(guard);
  for (auto& row : guard_rows) {
    row.a.resize(3);
  }
  return guarded.OK() && guarded.space_dimension() == 3 &&
         all_three == saved && V::record(guard) == guard_before &&
         E::wrapping(E::conjunction<T>(3, cube.rows),
                     O::observe(guarded).rows, {0, 1, 2}, BITS_8, UNSIGNED,
                     OVERFLOW_WRAPS, guard_rows);
}

/*!
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
collective_counter_profile() {
  if (!machine_arithmetic(BITS_8)) {
    return true;
  }
  // The product of these two-quadrant ranges exceeds unsigned, before
  // any of the exponentially many translations can be enumerated.
  const unsigned n = std::numeric_limits<unsigned>::digits + 1;
  Octagonal_Shape<T> value(n);
  Variables_Set selected;
  for (unsigned i = 0; i < n; ++i) {
    const Variable x(i);
    value.add_constraint(x >= -1);
    value.add_constraint(x <= 0);
    selected.insert(x);
  }
  const auto saved = selected;
  value.wrap_assign(selected, BITS_8, UNSIGNED, OVERFLOW_WRAPS, nullptr,
                    std::numeric_limits<unsigned>::max(), false);
  if (!value.OK() || value.is_empty() || value.space_dimension() != n ||
      selected != saved) {
    return false;
  }
  // The image of the integer corners is {0,255}^n. Check every observed
  // halfspace against its analytic cube support, without corner enumeration.
  for (const auto& row : O::observe(value).rows) {
    mpq_class support = 0;
    for (const auto& a : row.a) {
      if (a > 0) {
        support += 255 * a;
      }
    }
    if (support > row.b || (support == row.b && row.strict)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
wide_quadrant_extent_profile() {
#if PPL_GMP_INTEGERS
  constexpr unsigned exponent = std::numeric_limits<unsigned>::digits + 8;
  if constexpr (std::numeric_limits<T>::is_bounded &&
                ((std::numeric_limits<T>::is_integer &&
                  std::numeric_limits<T>::digits <= exponent + 1) ||
                 (!std::numeric_limits<T>::is_integer &&
                  std::numeric_limits<T>::max_exponent <= exponent + 1))) {
    return true;
  } else {
    const Variable x(0);
    Coefficient upper = 1;
    mul_2exp_assign(upper, upper, exponent);
    Octagonal_Shape<T> value(1);
    value.add_constraint(x >= 0);
    value.add_constraint(x <= upper);
    value.wrap_assign(Variables_Set(x), BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                      nullptr, std::numeric_limits<unsigned>::max(), false);
    const Hull interval{1, false, {{{1}, 255, false}, {{-1}, 0, false}}};
    // The entry interval contains all machine integers; every residue is a
    // witness and finite wrapping cannot leave the machine interval.
    return E::matches(value, interval);
  }
#else
  return true;
#endif
}

/*!
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
wrapping_branch_profile() {
  return additional_wrapping_profile<T>() &&
         collective_counter_profile<T>() && wide_quadrant_extent_profile<T>();
}

/*! @verifies PPL-SPEC-001225 Checks empty and one-sided receivers, guarded
   collective bounds and overflowing complexity counters against
   independent residue slices and analytic machine-cube supports. */
bool
additional_wrapping_histories() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#endif
  bool okay = wrapping_branch_profile<mpq_class>() &&
              wrapping_branch_profile<mpz_class>() &&
              wrapping_branch_profile<std::int8_t>() &&
              wrapping_branch_profile<std::int32_t>() &&
              wrapping_branch_profile<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = wrapping_branch_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = wrapping_branch_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = wrapping_branch_profile<long double>() && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001225 Checks translated guard dependencies and
   padded zero coefficients while preserving signed-sum input constraints. */
bool
short_dimensional_guard_wrapping() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#endif
  bool okay = short_guard_wrapping_profile<mpq_class>() &&
              short_guard_wrapping_profile<mpz_class>() &&
              short_guard_wrapping_profile<std::int8_t>() &&
              short_guard_wrapping_profile<std::int32_t>() &&
              short_guard_wrapping_profile<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = short_guard_wrapping_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = short_guard_wrapping_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = short_guard_wrapping_profile<long double>() && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001225 Checks simultaneous independent undefined
 * results and strict guards on translated coordinates. */
bool
simultaneous_overflow_and_strict_guards() {
  if (!machine_arithmetic(BITS_8)) {
    return true;
  }
  const Variable x(0), y(1);
  const Model point{2, {{{1, 0}, -256, 0}, {{0, 1}, -257, 0}}};
  const Hull cube{2,
                  false,
                  {{{-1, 0}, 0, false},
                   {{1, 0}, 255, false},
                   {{0, -1}, 0, false},
                   {{0, 1}, 255, false}}};
  const auto source = shape<mpq_class>(point);
  for (bool individual : {false, true}) {
    for (unsigned threshold : {0U, 16U}) {
      auto value = source;
      value.wrap_assign(Variables_Set(x, y), BITS_8, UNSIGNED,
                        OVERFLOW_UNDEFINED, nullptr, threshold, individual);
      if (!E::encloses(value, cube) ||
          !E::matches(source, E::conjunction<mpq_class>(2, point.rows))) {
        return false;
      }
    }
  }
  const Model paired{
    2, {{{1, 0}, -255, 1}, {{-1, 0}, 257, 1}, {{1, 1}, -512, 0}}};
  for (bool individual : {false, true}) {
    if (!wrap_case<mpq_class>(paired, {0, 1}, UNSIGNED, OVERFLOW_WRAPS,
                              {{{-1, 0}, 2, 2}, {{-1, 1}, 0, 1}}, 16,
                              individual)) {
      return false;
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001222
*/
template <typename T>
bool
inexact_native_time() {
  Rounding_Scope rounding;
  const Model state{1, {{{3}, -1, 1}, {{-3}, 2, 1}}}, zero{1, {{{1}, 0, 0}}};
  return time_case<T>(state, zero, 0) &&
         time_case<T>(state, state, 1, true) &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001222 Checks inexact native state supports while
 * preserving required caller rounding. */
bool
inexact_native_states() {
  bool ok = true;
#if PPL_GMP_INTEGERS && PPL_SUPPORTED_FLOAT
  ok = ok && inexact_native_time<float>();
#endif
#if PPL_GMP_INTEGERS && PPL_SUPPORTED_DOUBLE
  ok = ok && inexact_native_time<double>();
#endif
#if PPL_GMP_INTEGERS && PPL_SUPPORTED_LONG_DOUBLE
  ok = ok && inexact_native_time<long double>();
#endif
  return ok;
}
} // namespace

BEGIN_MAIN
DO_TEST(independent_time_models);
DO_TEST(exact_time_evolution);
DO_TEST(half_integral_time_supports);
DO_TEST(bounded_time_supports);
DO_TEST(inexact_time_supports);
DO_TEST(exact_integer_restrictions);
DO_TEST(unbounded_integer_restrictions);
DO_TEST(half_integral_integer_profiles);
DO_TEST(exact_wrapping);
DO_TEST(wide_wrapping);
DO_TEST(unbounded_wrapping_profiles);
DO_TEST(exact_topological_identity);
DO_TEST(invalid_inputs_and_empty_selection);
DO_TEST(native_profiles);
DO_TEST(simultaneous_overflow_and_strict_guards);
DO_TEST(inexact_native_states);
DO_TEST(one_sided_integer_fibers);
DO_TEST(additional_wrapping_histories);
DO_TEST(short_dimensional_guard_wrapping);
END_MAIN
