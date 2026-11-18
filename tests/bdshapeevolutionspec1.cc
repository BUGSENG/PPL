/* Bounded-difference evolution and integer-coordinate preservation.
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
#include "bdshapeevolutionoracle.hh"
#include <cstdint>

namespace {

namespace E = BD_Shape_Evolution_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace O = BD_Shape_Operation_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Hull;
using C::Linear;
/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
using Rows = std::vector<Linear>;

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001131
*/
struct Model {
  unsigned n;
  Rows rows;
};

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001128
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001128
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001128
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};
#endif

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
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
          {2, {{{2, -2}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 2, 1}}},
          {3,
           {{{1, 0, 0}, 0, 1},
            {{-1, 0, 0}, 2, 1},
            {{0, 2, 0}, -1, 0},
            {{0, 0, 1}, 1, 1},
            {{0, 0, -1}, 2, 1}}},
          {2, {{{1, 0}, -1, 1}, {{-1, 0}, 0, 1}}}};
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
BD_Shape<T>
shape(const Model& m, unsigned history = 0) {
  auto rows = m.rows;
  if (history == 2) {
    std::reverse(rows.begin(), rows.end());
  }
  BD_Shape<T> value(V::constraints(m.n, rows));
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
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
bool
time_case(const Model& states, const Model& rates, unsigned history,
          bool alias = false) {
  const Hull x = O::conjunction<T>(states.n, states.rows),
             y = alias ? x : O::conjunction<T>(rates.n, rates.rows);
  const Hull expected = C::converted<T>(E::time(x, y));
  auto value = shape<T>(states, history), source = shape<T>(rates, history);
  value.time_elapse_assign(alias ? value : source);
  if (!value.OK() || value.space_dimension() != states.n || !source.OK() ||
      source.space_dimension() != rates.n) {
    return false;
  }
  const Hull source_model = O::conjunction<T>(rates.n, rates.rows);
  if (C::constraint_coefficients_fit(source_model) &&
      !C::matches(source, source_model)) {
    return false;
  }
  return !C::constraint_coefficients_fit(expected) ||
         C::matches(value, expected);
}

/*! @verifies PPL-SPEC-001128 Checks a separate common-time elimination model
 * against primitive support evolution. */
bool
independent_time_models() {
  const Model states{
    2, {{{1, 0}, 1, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}}};
  const Model rates{2, {{{1, -1}, 0, 0}, {{1, 0}, -1, 1}, {{-1, 0}, 2, 1}}};
  const auto x = O::conjunction<mpq_class>(2, states.rows),
             y = O::conjunction<mpq_class>(2, rates.rows);
  return O::equivalent(E::time(x, y), E::homogenized_time(x, y));
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
bool
time_profiles() {
  const std::vector<Model> states{
    {0, {}},
    {0, {{{}, -1, 1}}},
    {1, {{{2}, -1, 1}, {{-2}, 3, 1}}},
    {2, {{{1, -1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 2, 1}}},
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

/*! @verifies PPL-SPEC-001128 Checks exact supports, all rate signs,
 * correlation, emptiness, aliases and cache histories. */
bool
exact_time_evolution() {
  return time_profiles<mpq_class>() && time_profiles<mpz_class>() &&
         time_profiles<std::int32_t>();
}

// These paths have exact sum zero. Descending native closure can overflow
// a positive partial sum, or round it upward before the cancellation.
/*!
  @verifies PPL-SPEC-001128
*/
template <typename T>
bool
cancelling_time_path(const mpq_class& a, const mpq_class& b,
                     bool close_first, bool path_is_state = false) {
  const std::vector<mpq_class> weights{a, b, -a, -b};
  C::Halfspaces rows;
  std::ostringstream dump;
  // A cold matrix has the zero status word, serialized as +ZE.
  dump << "+ZE -EM -SPC -SPR\n5\n";
  for (unsigned i = 0; i < 5; ++i) {
    for (unsigned j = 0; j < 5; ++j) {
      const unsigned edge = i == 0 ? 0 : 5 - i;
      const bool finite = (i == 0 && j == 4) || (i > 1 && j == i - 1);
      if (finite) {
        dump << weights[edge] << ' ';
        C::Halfspace row{std::vector<mpq_class>(4), weights[edge], false};
        if (i != 0) {
          row.a[i - 1] = -1;
        }
        row.a[j - 1] = 1;
        rows.push_back(row);
      }
      else {
        dump << "+inf ";
      }
    }
    dump << '\n';
  }
  dump << "0 x 0\n";
  std::istringstream input(dump.str());
  BD_Shape<T> path(0);
  if (!path.ascii_load(input)) {
    return false;
  }
  if (close_first) {
    (void)path.is_empty();
  }
  const auto states = C::projected_hull(4, rows);
  // When the path is the state, evolve only the other coordinates. The
  // sole retained finite support is zero, within every native profile.
  const Model stationary_axis{4, {{{1, 0, 0, 0}, 0, 0}}};
  const Model unit{4, {{{1, 0, 0, 0}, 0, 1}, {{-1, 0, 0, 0}, 1, 1},
                        {{0, 1, 0, 0}, 0, 1}, {{0, -1, 0, 0}, 1, 1},
                        {{0, 0, 1, 0}, 0, 1}, {{0, 0, -1, 0}, 1, 1},
                        {{0, 0, 0, 1}, 0, 1}, {{0, 0, 0, -1}, 1, 1}}};
  auto value = path_is_state ? path : shape<T>(unit);
  auto rates = path_is_state ? shape<T>(stationary_axis) : path;
  const BD_Shape<mpq_class> saved{BD_Shape<T>(rates)};
  const auto expected = C::converted<T>(E::time(
    path_is_state ? states : O::conjunction<T>(4, unit.rows),
    path_is_state ? O::conjunction<T>(4, stationary_axis.rows) : states));
  value.time_elapse_assign(rates);
  // Observe exact matrix bounds without exporting through Coefficient:
  // the checked-int8 library also supports shapes with much larger T bounds.
  const BD_Shape<mpq_class> rational(value);
  std::ostringstream text;
  rational.ascii_dump(text);
  std::istringstream actual(text.str());
  std::string token;
  unsigned size;
  for (unsigned k = 0; k < 4; ++k) {
    if (!(actual >> token) || token == "+EM") {
      return false;
    }
  }
  if (!(actual >> size) || size != 5) {
    return false;
  }
  C::Halfspaces observed;
  for (unsigned i = 0; i < size; ++i) {
    for (unsigned j = 0; j < size; ++j) {
      if (!(actual >> token)) {
        return false;
      }
      if (token != "+inf") {
        C::Halfspace row{std::vector<mpq_class>(size - 1), mpq_class(token),
                          false};
        if (i != 0) {
          row.a[i - 1] -= 1;
        }
        if (j != 0) {
          row.a[j - 1] += 1;
        }
        observed.push_back(row);
      }
    }
  }
  return actual && value.OK() && rates.OK()
    && BD_Shape<mpq_class>(rates) == saved
    && C::subset(4, observed, C::denotation(expected))
    && C::subset(4, C::denotation(expected), observed);
}

/*! @verifies PPL-SPEC-001128 Checks cancellation beyond native path range,
 * both as a rate-sign query and as an outward-rounded state support. */
bool
bounded_time_supports() {
  for (bool cached : {false, true}) {
    if (!cancelling_time_path<std::int8_t>(100, 100, cached)
        || !cancelling_time_path<std::int8_t>(100, 100, cached, true)) {
      return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001128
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
#endif

/*! @verifies PPL-SPEC-001128 Checks a true zero support obscured by native
 * upward rounding, including already classified operand histories. */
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
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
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
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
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
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
bool
integer_case(const Model& m, const std::vector<unsigned>& selected,
             bool global, Complexity_Class complexity, unsigned history) {
  const Hull entry = O::conjunction<T>(m.n, m.rows);
  auto value = shape<T>(m, history);
  const auto vars = variables(selected);
  const auto saved = vars;
  if (global) {
    value.drop_some_non_integer_points(complexity);
  } else {
    value.drop_some_non_integer_points(vars, complexity);
  }
  return value.OK() && value.space_dimension() == m.n && vars == saved &&
         E::integer_restriction(entry, C::observe(value.constraints()),
                                selected);
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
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

/*! @verifies PPL-SPEC-001129 Checks every integer point in bounded models
   without requiring complete fractional-point removal.
    @verifies PPL-SPEC-001130 Checks exact real fibers above selected integer
   coordinates, all complexity classes and histories. */
bool
exact_integer_restrictions() {
  return integer_profiles<mpq_class>() && integer_profiles<mpz_class>() &&
         integer_profiles<std::int8_t>();
}

/*! @verifies PPL-SPEC-001129 Checks integral unbounded models whose integer
   convex hull is already the entry value.
    @verifies PPL-SPEC-001130 Checks empty selections and unbounded free
   fibers without making them integer. */
bool
unbounded_integer_restrictions() {
  const Model integral{2, {{{1, 0}, 0, 1}, {{1, -1}, -1, 0}}};
  for (auto complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    auto value = shape<mpq_class>(integral);
    value.drop_some_non_integer_points(complexity);
    if (!C::matches(value, O::conjunction<mpq_class>(2, integral.rows))) {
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
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
bool
machine_arithmetic(Bounded_Integer_Type_Width width) {
  return !std::numeric_limits<Coefficient>::is_bounded ||
         unsigned(width) + 2U <
           unsigned(std::numeric_limits<Coefficient>::digits);
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
bool
wrap_case(const Model& m, const std::vector<unsigned>& selected,
          Bounded_Integer_Type_Representation repr,
          Bounded_Integer_Type_Overflow overflow, const Rows& guard,
          unsigned threshold, bool individual) {
  const Hull entry = O::conjunction<T>(m.n, m.rows);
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
         E::wrapping(entry, C::observe(value.constraints()), selected, BITS_8,
                     repr, overflow, V::halfspaces(m.n, guard));
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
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
    {2, {{{1, 0}, -255, 1}, {{-1, 0}, 257, 1}, {{0, 2}, -1, 0}}}};
  for (const auto& m : bounded) {
    for (auto repr : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      for (auto overflow :
           {OVERFLOW_WRAPS, OVERFLOW_IMPOSSIBLE, OVERFLOW_UNDEFINED}) {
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
    2, {{{1, 0}, -255, 1}, {{-1, 0}, 257, 1}, {{1, -1}, -1, 0}}};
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

/*! @verifies PPL-SPEC-001131 Checks exact integer residues, undefined-result
 * choices, impossible overflow, guarded fibers and precision controls. */
bool
exact_wrapping() {
  return wrapping_profiles<mpq_class>() && wrapping_profiles<mpz_class>() &&
         wrapping_profiles<std::int32_t>();
}

/*! @verifies PPL-SPEC-001131 Checks modeled wide periods without assuming a
 * native128-bit scalar. */
bool
wide_wrapping() {
#if PPL_GMP_INTEGERS
  const Variable x(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto repr : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const mpz_class period = E::M::period(width), input = period + 1;
      BD_Shape<mpq_class> value(1);
      value.add_constraint(x == Coefficient(input));
      const BD_Shape<mpq_class> source(value);
      value.wrap_assign(Variables_Set(x), width, repr, OVERFLOW_WRAPS);
      const Hull expected{1, false, {{{1}, 1, false}, {{-1}, -1, false}}};
      const Hull input_model{
        1,
        false,
        {{{1}, mpq_class(input), false}, {{-1}, -mpq_class(input), false}}};
      if (!C::encloses(value, expected) || !C::matches(source, input_model)) {
        return false;
      }
    }
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
bool
topology_profiles() {
  for (const auto& m : models()) {
    for (unsigned h : {0U, 1U, 2U}) {
      auto value = shape<T>(m, h);
      const auto entry = O::conjunction<T>(m.n, m.rows);
      value.topological_closure_assign();
      value.topological_closure_assign();
      if (!C::matches(value, entry)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001132 Checks closed-set identity across dimensions,
 * affine fibers and unclassified emptiness. */
bool
exact_topological_identity() {
  return topology_profiles<mpq_class>() && topology_profiles<mpz_class>() &&
         topology_profiles<std::int8_t>();
}

/*! @verifies PPL-SPEC-001128 Checks dimension errors before mutation.
    @verifies PPL-SPEC-001130 Checks selected-index errors before
   integral-profile and empty shortcuts.
    @verifies PPL-SPEC-001131 Checks guard/selection dimensions and
   empty-selection behavior before machine arithmetic. */
bool
invalid_inputs_and_empty_selection() {
  for (bool empty : {false, true}) {
    for (unsigned n : {0U, 2U}) {
      BD_Shape<mpq_class> value(n, empty ? EMPTY : UNIVERSE), source(n + 1);
      const auto entry =
        C::projected_hull(n, C::observe(value.constraints()));
      bool caught = false;
      try {
        value.time_elapse_assign(source);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !C::matches(value, entry) ||
          source.space_dimension() != n + 1) {
        return false;
      }
      caught = false;
      try {
        value.drop_some_non_integer_points(Variables_Set(Variable(n)));
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !C::matches(value, entry)) {
        return false;
      }
      caught = false;
      try {
        value.wrap_assign(Variables_Set(Variable(n)), BITS_8, UNSIGNED,
                          OVERFLOW_WRAPS);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !C::matches(value, entry)) {
        return false;
      }
      const Variables_Set none;
      value.wrap_assign(none, BITS_128, UNSIGNED, OVERFLOW_WRAPS);
      if (!C::matches(value, entry)) {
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
      if (!caught || !C::matches(value, entry)) {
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
  BD_Shape<std::int8_t> value(1, EMPTY);
  try {
    value.drop_some_non_integer_points(Variables_Set(Variable(1)));
  } catch (const std::invalid_argument&) {
    return value.is_empty();
  }
  return false;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE


/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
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
/*! @verifies PPL-SPEC-001128
    @verifies PPL-SPEC-001129
    @verifies PPL-SPEC-001130
    @verifies PPL-SPEC-001131
    @verifies PPL-SPEC-001132 Checks supported native profiles under required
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

/*! @verifies PPL-SPEC-001131 Checks simultaneous independent undefined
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
      if (!C::encloses(value, cube) ||
          !C::matches(source, O::conjunction<mpq_class>(2, point.rows))) {
        return false;
      }
    }
  }
  const Model paired{
    2, {{{1, 0}, -255, 1}, {{-1, 0}, 257, 1}, {{1, -1}, -1, 0}}};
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
  @verifies PPL-SPEC-001128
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
/*! @verifies PPL-SPEC-001128 Checks inexact native state supports while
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
DO_TEST(bounded_time_supports);
DO_TEST(inexact_time_supports);
DO_TEST(exact_integer_restrictions);
DO_TEST(unbounded_integer_restrictions);
DO_TEST(exact_wrapping);
DO_TEST(wide_wrapping);
DO_TEST(exact_topological_identity);
DO_TEST(invalid_inputs_and_empty_selection);
DO_TEST(native_profiles);
DO_TEST(simultaneous_overflow_and_strict_guards);
DO_TEST(inexact_native_states);
END_MAIN
