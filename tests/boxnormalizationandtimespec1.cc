/* Box closure, time progression and integer-point normalization contracts.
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
#include "boxnormalizationoracle.hh"
#include <cfenv>

namespace {

using namespace Box_Normalization_Oracle;

/*! @verifies PPL-SPEC-001038 */
bool
exact_closures() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : normalization_models(n)) {
      for (bool cached : {false, true}) {
        Rational_Box value = box(input, cached);
        value.topological_closure_assign();
        const Product expected = closure(input);
        if (!value.OK() || value.space_dimension() != n ||
            !same(observe(value), expected) ||
            !value.is_topologically_closed()) {
          return false;
        }
        value.topological_closure_assign();
        if (!same(observe(value), expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001039 */
bool
exact_time_progression() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : normalization_models(n)) {
      for (const Product& rate : normalization_models(n)) {
        const Product expected = progression(input, rate);
        Rational_Box value = box(input);
        const Rational_Box source = box(rate);
        value.time_elapse_assign(source);
        if (!value.OK() || value.space_dimension() != n ||
            !same(observe(value), expected) || !source.OK() ||
            !same(observe(source), rate)) {
          return false;
        }
      }
    }
  }
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : normalization_models(n)) {
      Rational_Box value = box(input);
      value.time_elapse_assign(value);
      if (!value.OK() || !same(observe(value), progression(input, input))) {
        return false;
      }
    }
  }
  // A common time creates a diagonal ray; its least box deliberately fills
  // its interior.
  Rational_Box zero(2);
  zero.set_interval(Variable(0), Rational_Interval(0));
  zero.set_interval(Variable(1), Rational_Interval(0));
  Rational_Box rates(2);
  rates.set_interval(Variable(0), Rational_Interval(1));
  rates.set_interval(Variable(1), Rational_Interval(-1));
  zero.time_elapse_assign(rates);
  return member(observe(zero), {1, -2}) &&
         same(observe(zero),
              Product{{ray(0, true, false), ray(0, false, false)}, false});
}

/*! @verifies PPL-SPEC-001040 */
bool
exact_integer_tightening() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : normalization_models(n)) {
      for (unsigned mask = 0; mask < (1U << n); ++mask) {
        for (Complexity_Class complexity :
             {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
          Variables_Set selected;
          for (unsigned i = 0; i < n; ++i) {
            if (mask & (1U << i)) {
              selected.insert(Variable(i));
            }
          }
          const std::string saved = record(selected);
          const Product expected = lattice_hull(input, mask);
          Rational_Box value = box(input);
          value.drop_some_non_integer_points(selected, complexity);
          if (!value.OK() || !same(observe(value), expected) ||
              value.space_dimension() != n || record(selected) != saved) {
            return false;
          }
          value.drop_some_non_integer_points(selected, complexity);
          if (!same(observe(value), expected)) {
            return false;
          }
          if (mask + 1 == (1U << n)) {
            Rational_Box all = box(input);
            all.drop_some_non_integer_points(complexity);
            if (!all.OK() || !same(observe(all), expected)) {
              return false;
            }
          }
        }
      }
    }
  }
  // Interior fractions remain part of the real hull after endpoint
  // normalization.
  Rational_Box real(1);
  Rational_Interval i(0);
  i.join_assign(2);
  real.set_interval(Variable(0), i);
  real.drop_some_non_integer_points();
  return member(observe(real), {q(1, 2)});
}

/*! @verifies PPL-SPEC-001039
    @verifies PPL-SPEC-001040 */
bool
validation_before_mutation() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Rational_Box value(n, kind);
      const Product saved = observe(value);
      const Rational_Box other(n + 1, EMPTY);
      bool caught = false;
      try {
        value.time_elapse_assign(other);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !value.OK() || !same(observe(value), saved) ||
          value.space_dimension() != n) {
        return false;
      }
      Variables_Set vars{Variable(n)};
      const std::string selected = record(vars);
      caught = false;
      try {
        value.drop_some_non_integer_points(vars);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !value.OK() || !same(observe(value), saved) ||
          record(vars) != selected || value.space_dimension() != n) {
        return false;
      }
      using Closed = Box<Interval<int, Integer_Interval_Info>>;
      Closed closed(n, kind);
      caught = false;
      try {
        closed.drop_some_non_integer_points(vars);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || closed.space_dimension() != n ||
          closed.is_empty() != (kind == EMPTY) || !closed.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001038
  @verifies PPL-SPEC-001039
  @verifies PPL-SPEC-001040
*/
template <typename Boundary, typename Info>
bool
native_profile() {
  using I = Interval<Boundary, Info>;
  using B = Box<I>;
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      if (!Info::store_open && (lower_open || upper_open)) {
        continue;
      }
      I source(Boundary(-2));
      source.join_assign(Boundary(3));
      if (Info::store_open) {
        source.info().set_boundary_property(LOWER, OPEN, lower_open);
        source.info().set_boundary_property(UPPER, OPEN, upper_open);
      }
      const Product input{{bounded(-2, 3, lower_open, upper_open)}, false};
      B closed(1);
      closed.set_interval(Variable(0), source);
      closed.topological_closure_assign();
      if (!closed.OK() || !same(observe(closed), closure(input))) {
        return false;
      }
      B integers(1);
      integers.set_interval(Variable(0), source);
      integers.drop_some_non_integer_points();
      if (!integers.OK() ||
          !same(observe(integers), lattice_hull(input, 1))) {
        return false;
      }
      const Variables_Set selected{Variable(0)};
      const std::string saved_selection = record(selected);
      B selected_value(1);
      selected_value.set_interval(Variable(0), source);
      selected_value.drop_some_non_integer_points(selected,
                                                  POLYNOMIAL_COMPLEXITY);
      if (!selected_value.OK() ||
          !same(observe(selected_value), lattice_hull(input, 1)) ||
          record(selected) != saved_selection) {
        return false;
      }
      for (int direction : {-1, 0, 1}) {
        B rate(1);
        rate.set_interval(Variable(0), I(Boundary(direction)));
        B value(1);
        value.set_interval(Variable(0), source);
        value.time_elapse_assign(rate);
        if (!value.OK() ||
            !same(observe(value),
                  progression(input, Product{{bounded(direction, direction)},
                                             false}))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001038
    @verifies PPL-SPEC-001039
    @verifies PPL-SPEC-001040 */
bool
integral_profiles() {
  return native_profile<int, Rational_Interval_Info>() &&
         native_profile<int, Integer_Interval_Info>() &&
         native_profile<mpz_class, Integer_Interval_Info>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001038
  @verifies PPL-SPEC-001039
  @verifies PPL-SPEC-001040
*/
template <typename F>
bool
floating_profile() {
  if (!native_profile<F, Floating_Real_Open_Interval_Info>()) {
    return false;
  }
  if (std::fegetround() != FE_UPWARD) {
    return true;
  }
  using I = Interval<F, Floating_Real_Open_Interval_Info>;
  using B = Box<I>;
  for (bool lo : {false, true}) {
    for (bool up : {false, true}) {
      I source(F(-2.5));
      source.join_assign(F(2.5));
      source.info().set_boundary_property(LOWER, OPEN, lo);
      source.info().set_boundary_property(UPPER, OPEN, up);
      B value(1);
      value.set_interval(Variable(0), source);
      value.drop_some_non_integer_points();
      if (!value.OK() ||
          !same(observe(value), Product{{bounded(-2, 2)}, false})) {
        return false;
      }
    }
  }
  return true;
}
#endif
/*! @verifies PPL-SPEC-001038
    @verifies PPL-SPEC-001039
    @verifies PPL-SPEC-001040 */
bool
floating_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::fegetenv(&saved) != 0) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      ok = false;
      break;
    }
#if PPL_SUPPORTED_FLOAT
    ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
    ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    ok = floating_profile<long double>() && ok;
#endif
    if (std::fegetround() != mode) {
      ok = false;
    }
  }
  if (std::fesetenv(&saved) != 0) {
    ok = false;
  }
#endif
  return ok;
}
} // namespace

BEGIN_MAIN
DO_TEST(exact_closures);
DO_TEST(exact_time_progression);
DO_TEST(exact_integer_tightening);
DO_TEST(validation_before_mutation);
DO_TEST(integral_profiles);
DO_TEST(floating_profiles);
END_MAIN
