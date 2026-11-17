/* Box boundary, representation and affine-query contracts.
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
#include "boxallocationfixture.hh"
#include "ppl_test.hh"
#include "boxqueryoracle.hh"
#include <stdexcept>
#include <cfenv>

namespace {

using namespace Box_Query_Oracle;

/*! @verifies PPL-SPEC-001030 */
bool
coordinate_boundaries() {
  for (unsigned n = 1; n <= 3; ++n) {
    for (const Product& input : query_models(n)) {
      if (!empty(input)) {
        const Rational_Box value = box(input);
        for (unsigned i = 0; i < n; ++i) {
          for (bool upper : {false, true}) {
            for (bool initial_closed : {false, true}) {
              const Axis& a = input.axes[i];
              Coefficient numerator(17), denominator(19);
              bool closed = initial_closed;
              const bool finite =
                upper ? !a.upper_infinite : !a.lower_infinite;
              const bool success =
                upper ? value.has_upper_bound(Variable(i), numerator,
                                              denominator, closed)
                      : value.has_lower_bound(Variable(i), numerator,
                                              denominator, closed);
              if (success != finite) {
                return false;
              }
              if (finite) {
                if (!canonical_fraction(numerator, denominator,
                                        upper ? a.upper : a.lower) ||
                    closed == (upper ? a.upper_open : a.lower_open)) {
                  return false;
                }
              } else if (numerator != 17 || denominator != 19 ||
                         closed != initial_closed) {
                return false;
              }
            }
          }
        }
        if (!value.OK() || !same(observe(value), input)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001031
*/
bool
row_model(const Constraint& c, unsigned n, Linear& result) {
  result = {std::vector<int>(n), 0,
            c.is_equality()            ? 0U
            : c.is_strict_inequality() ? 2U
                                       : 1U};
  auto decode = [](const Coefficient& x, int& out) {
    const mpq_class q = coefficient_value(x);
    if (q.get_den() != 1 || !q.get_num().fits_sint_p()) {
      return false;
    }
    out = int(q.get_num().get_si());
    return true;
  };
  if (!decode(c.inhomogeneous_term(), result.b)) {
    return false;
  }
  for (unsigned i = 0; i < n && i < c.space_dimension(); ++i) {
    if (!decode(c.coefficient(Variable(i)), result.a[i])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001031
*/
bool
universally_true(const Product& input, const Linear& row) {
  const Range range = objective_range(input, row);
  if (range.empty) {
    return true;
  }
  const Axis& a = range.values;
  if (a.lower_infinite) {
    return false;
  }
  if (row.relation == 0) {
    return !a.upper_infinite && a.lower == 0 && a.upper == 0;
  }
  return row.relation == 1 ? a.lower >= 0
                           : (a.lower > 0 || (a.lower == 0 && a.lower_open));
}

/*!
  @verifies PPL-SPEC-001031
*/
bool
exact_constraints(const Constraint_System& cs, const Product& input) {
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(input.axes.size());
  if (cs.space_dimension() != n) {
    return false;
  }
  std::vector<Linear> rows;
  for (auto& element : cs) {
    Linear row;
    if (!row_model(element, n, row) || !universally_true(input, row)) {
      return false;
    }
    rows.push_back(row);
  }
  return same(exact_hull(Product{std::vector<Axis>(n), false}, rows), input);
}

/*!
  @verifies PPL-SPEC-001031
*/
bool
exact_equalities(const Congruence_System& cgs, const Product& input) {
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(input.axes.size());
  if (cgs.space_dimension() != n) {
    return false;
  }
  Product expected{std::vector<Axis>(n), empty(input)};
  std::vector<Linear> equalities;
  if (!empty(input)) {
    for (unsigned i = 0; i < n; ++i) {
      const Axis& a = input.axes[i];
      if (!a.lower_infinite && !a.upper_infinite && a.lower == a.upper) {
        expected.axes[i] = a;
      }
    }
  }
  bool inconsistent = false;
  for (auto& element : cgs) {
    Linear row{std::vector<int>(n), 0, 0};
    const mpq_class b = coefficient_value(element.inhomogeneous_term()),
                    modulus = coefficient_value(element.modulus());
    if (b.get_den() != 1 || !b.get_num().fits_sint_p()) {
      return false;
    }
    row.b = int(b.get_num().get_si());
    for (unsigned j = 0; j < n && j < element.space_dimension(); ++j) {
      const mpq_class a = coefficient_value(element.coefficient(Variable(j)));
      if (a.get_den() != 1 || !a.get_num().fits_sint_p()) {
        return false;
      }
      row.a[j] = int(a.get_num().get_si());
    }
    if (modulus == 0) {
      if (!universally_true(input, row)) {
        return false;
      }
      equalities.push_back(row);
    } else {
      if (std::any_of(row.a.begin(), row.a.end(), [](int a) {
            return a != 0;
          })) {
        return false;
      }
      mpq_class ratio = b / modulus;
      ratio.canonicalize();
      inconsistent |= ratio.get_den() != 1;
    }
  }
  Product actual =
    exact_hull(Product{std::vector<Axis>(n), inconsistent}, equalities);
  return same(actual, expected);
}

/*! @verifies PPL-SPEC-001031 */
bool
descriptor_exports() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : query_models(n)) {
      for (bool classified : {false, true}) {
        Rational_Box value = box(input, classified);
        Constraint_System ordinary = value.constraints();
        if (!exact_constraints(ordinary, input) || !value.OK() ||
            !same(observe(value), input)) {
          return false;
        }
        Constraint_System minimized =
          box(input, classified).minimized_constraints();
        if (!exact_constraints(minimized, input)) {
          return false;
        }
        unsigned count = 0;
        for (auto i = minimized.begin(); i != minimized.end(); ++i) {
          ++count;
        }
        unsigned expected = empty(input) ? 1 : 0;
        if (!empty(input)) {
          for (const Axis& a : input.axes) {
            expected += !a.lower_infinite;
            expected += !a.upper_infinite;
            if (!a.lower_infinite && !a.upper_infinite &&
                a.lower == a.upper) {
              --expected;
            }
          }
        }
        if (count != expected) {
          return false;
        }
        Congruence_System congruences = box(input, classified).congruences();
        Congruence_System reduced =
          box(input, classified).minimized_congruences();
        if (!exact_equalities(congruences, input) ||
            !exact_equalities(reduced, input)) {
          return false;
        }
        const std::string saved = record(ordinary),
                          cg_saved = record(congruences);
        value = Rational_Box(n, empty(input) ? UNIVERSE : EMPTY);
        if (record(ordinary) != saved || record(congruences) != cg_saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001032 */
bool
affine_bounds_and_values() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : query_models(n)) {
      for (const Linear& e : objectives(n)) {
        const Range expected = objective_range(input, e);
        const Rational_Box value = box(input);
        const Linear_Expression expr = expression(e);
        const std::string saved = record(expr);
        if (value.bounds_from_above(expr) !=
              (expected.empty || !expected.values.upper_infinite) ||
            value.bounds_from_below(expr) !=
              (expected.empty || !expected.values.lower_infinite)) {
          return false;
        }
        for (bool upper : {false, true}) {
          const Axis& a = expected.values;
          const bool success_expected =
            !expected.empty &&
            (upper ? !a.upper_infinite : !a.lower_infinite);
          for (bool initial : {false, true}) {
            Coefficient numerator(17), denominator(19);
            bool included = initial;
            const bool success =
              upper ? value.maximize(expr, numerator, denominator, included)
                    : value.minimize(expr, numerator, denominator, included);
            if (success != success_expected) {
              return false;
            }
            if (success) {
              if (!canonical_fraction(numerator, denominator,
                                      upper ? a.upper : a.lower) ||
                  included == (upper ? a.upper_open : a.lower_open)) {
                return false;
              }
            } else if (numerator != 17 || denominator != 19 ||
                       included != initial) {
              return false;
            }
          }
          if (!success_expected) {
            Coefficient numerator(17), denominator(19);
            bool included = true;
            Generator g(point(Variable(0), 3));
            const std::string generator = record(g);
            const bool success =
              upper
                ? value.maximize(expr, numerator, denominator, included, g)
                : value.minimize(expr, numerator, denominator, included, g);
            if (success || numerator != 17 || denominator != 19 ||
                !included || record(g) != generator) {
              return false;
            }
          }
        }
        if (!value.OK() || !same(observe(value), input) ||
            record(expr) != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001032 */
bool
attained_witness_coordinates() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : query_models(n)) {
      for (const Linear& e : objectives(n)) {
        const Range range = objective_range(input, e);
        if (range.empty) {
          continue;
        }
        const Linear_Expression expr = expression(e);
        const Rational_Box value = box(input);
        for (bool upper : {false, true}) {
          const Axis& a = range.values;
          if (upper ? (a.upper_infinite || a.upper_open)
                    : (a.lower_infinite || a.lower_open)) {
            continue;
          }
          Coefficient numerator(17), denominator(19);
          bool included = false;
          Generator g(point());
          const bool success =
            upper ? value.maximize(expr, numerator, denominator, included, g)
                  : value.minimize(expr, numerator, denominator, included, g);
          const mpq_class endpoint = upper ? a.upper : a.lower;
          if (!success || !included ||
              !canonical_fraction(numerator, denominator, endpoint) ||
              !witness(g, input, e, endpoint, true) || !value.OK() ||
              !same(observe(value), input)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001033 */
bool
constant_frequency() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& input : query_models(n)) {
      for (const Linear& e : objectives(n)) {
        const Range range = objective_range(input, e);
        const Axis& a = range.values;
        const bool expected = !range.empty && !a.lower_infinite &&
                              !a.upper_infinite && a.lower == a.upper;
        const Rational_Box value = box(input);
        const Linear_Expression expr = expression(e);
        const std::string saved = record(expr);
        Coefficient fn(17), fd(19), vn(23), vd(29);
        const bool success = value.frequency(expr, fn, fd, vn, vd);
        if (success != expected) {
          return false;
        }
        if (success) {
          if (fn != 0 || fd != 1 || !canonical_fraction(vn, vd, a.lower)) {
            return false;
          }
        } else if (fn != 17 || fd != 19 || vn != 23 || vd != 29) {
          return false;
        }
        if (!value.OK() || !same(observe(value), input) ||
            record(expr) != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001032
    @verifies PPL-SPEC-001033 */
bool
dimension_validation() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Rational_Box value(n, kind);
      Linear_Expression expr(3);
      expr.set_space_dimension(n + 1);
      Coefficient numerator(17), denominator(19), fn(23), fd(29);
      bool included = true;
      Generator g(point());
      const std::string saved = record(expr), generator = record(g);
      unsigned count = 0;
      try {
        value.bounds_from_above(expr);
      } catch (const std::invalid_argument&) {
        ++count;
      }
      try {
        value.bounds_from_below(expr);
      } catch (const std::invalid_argument&) {
        ++count;
      }
      try {
        value.maximize(expr, numerator, denominator, included);
      } catch (const std::invalid_argument&) {
        ++count;
      }
      try {
        value.minimize(expr, numerator, denominator, included);
      } catch (const std::invalid_argument&) {
        ++count;
      }
      try {
        value.maximize(expr, numerator, denominator, included, g);
      } catch (const std::invalid_argument&) {
        ++count;
      }
      try {
        value.minimize(expr, numerator, denominator, included, g);
      } catch (const std::invalid_argument&) {
        ++count;
      }
      try {
        value.frequency(expr, fn, fd, numerator, denominator);
      } catch (const std::invalid_argument&) {
        ++count;
      }
      if (count != 7 || numerator != 17 || denominator != 19 || fn != 23 ||
          fd != 29 || !included || record(g) != generator ||
          record(expr) != saved || value.space_dimension() != n ||
          value.is_empty() != (kind == EMPTY) || !value.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001031
    @verifies PPL-SPEC-001032 */
bool
allocation_failure_recovery() {
  const Product input{{bounded(1, 2, true, true), bounded(3, 4)}, false};
  for (unsigned operation = 0; operation < 2; ++operation) {
    Rational_Box value = box(input);
    const Linear_Expression expr = expression({{0, 1}, 0, 0});
    Coefficient n(17), d(19);
    bool included = false;
    Generator g(point());
    bool caught = false;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = 0;
      try {
        if (operation == 0) {
          (void)value.constraints();
        } else {
          (void)value.maximize(expr, n, d, included, g);
        }
      } catch (const std::bad_alloc&) {
        caught = true;
      }
      Box_Allocation::fail_after = -1;
    }
    if (!caught || !value.OK() || !same(observe(value), input)) {
      return false;
    }
    g = point();
    value = Rational_Box(0);
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001030
  @verifies PPL-SPEC-001031
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
bool
coefficient_components_fit(const mpq_class& value) {
#if PPL_COEFFICIENT_BITS == 0
  (void)value;
  return true;
#else
  mpz_class maximum = 1;
  maximum <<= PPL_COEFFICIENT_BITS - 1;
  const mpz_class minimum = -maximum;
  --maximum;
  return value.get_num() >= minimum && value.get_num() <= maximum &&
         value.get_den() <= maximum;
#endif
}

/*!
  @verifies PPL-SPEC-001030
  @verifies PPL-SPEC-001031
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
template <typename B>
bool
singleton_exports(const B& value, const mpq_class& expected) {
  for (bool minimal : {false, true}) {
    const Constraint_System cs =
      minimal ? value.minimized_constraints() : value.constraints();
    if (cs.space_dimension() != 1) {
      return false;
    }
    bool lower = false, upper = false;
    for (auto& element : cs) {
      const mpq_class a = element.space_dimension()
                            ? coefficient_value(
                                element.coefficient(Variable(0)))
                            : mpq_class(0);
      const mpq_class b = coefficient_value(element.inhomogeneous_term());
      if (a == 0) {
        if (element.is_equality()            ? b != 0
            : element.is_strict_inequality() ? b <= 0
                                        : b < 0) {
          return false;
        }
        continue;
      }
      if (a * expected + b != 0 || element.is_strict_inequality()) {
        return false;
      }
      lower |= element.is_equality() || a > 0;
      upper |= element.is_equality() || a < 0;
    }
    if (!lower || !upper) {
      return false;
    }
    const Congruence_System cgs =
      minimal ? value.minimized_congruences() : value.congruences();
    if (cgs.space_dimension() != 1) {
      return false;
    }
    bool fixed = false;
    for (auto& element : cgs) {
      const mpq_class a = element.space_dimension()
                            ? coefficient_value(
                                element.coefficient(Variable(0)))
                            : mpq_class(0);
      const mpq_class b = coefficient_value(element.inhomogeneous_term());
      if (element.modulus() != 0 || a * expected + b != 0) {
        return false;
      }
      fixed |= a != 0;
    }
    if (!fixed) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001030
  @verifies PPL-SPEC-001031
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
template <typename F>
bool
native_query_type() {
  using I = Interval<F, Floating_Real_Open_Interval_Info>;
  using B = Box<I>;
  const F values[] = {F(0),
                      F(-1),
                      F(1),
                      F(0.5),
                      std::nextafter(F(1), F(2)),
                      std::numeric_limits<F>::denorm_min(),
                      std::numeric_limits<F>::min(),
                      std::numeric_limits<F>::max()};
  for (F source : values) {
    for (int sign : {-1, 1}) {
      const F endpoint = sign < 0 ? -source : source;
      const mpq_class exact = binary_value(endpoint);
      B value(1);
      value.set_interval(Variable(0), I(endpoint));
      const Product input{{bounded(exact, exact)}, false};
      if (!coefficient_components_fit(exact)) {
#ifdef PPL_CHECKED_INTEGERS
        unsigned caught = 0;
        Coefficient n(17), d(19), fn(23), fd(29);
        bool closed = false;
        try {
          value.has_lower_bound(Variable(0), n, d, closed);
        } catch (const std::overflow_error&) {
          ++caught;
        }
        try {
          value.has_upper_bound(Variable(0), n, d, closed);
        } catch (const std::overflow_error&) {
          ++caught;
        }
        const Linear_Expression objective(Variable(0));
        try {
          value.maximize(objective, n, d, closed);
        } catch (const std::overflow_error&) {
          ++caught;
        }
        try {
          value.minimize(objective, n, d, closed);
        } catch (const std::overflow_error&) {
          ++caught;
        }
        try {
          value.frequency(objective, fn, fd, n, d);
        } catch (const std::overflow_error&) {
          ++caught;
        }
        try {
          (void)value.constraints();
        } catch (const std::overflow_error&) {
          ++caught;
        }
        try {
          (void)value.minimized_constraints();
        } catch (const std::overflow_error&) {
          ++caught;
        }
        try {
          (void)value.congruences();
        } catch (const std::overflow_error&) {
          ++caught;
        }
        try {
          (void)value.minimized_congruences();
        } catch (const std::overflow_error&) {
          ++caught;
        }
        if (caught != 9 || !value.OK() || !same(observe(value), input)) {
          return false;
        }
#endif
        continue;
      }
      for (bool upper : {false, true}) {
        Coefficient n(17), d(19);
        bool closed = false;
        const bool success =
          upper ? value.has_upper_bound(Variable(0), n, d, closed)
                : value.has_lower_bound(Variable(0), n, d, closed);
        if (!success || !closed || !canonical_fraction(n, d, exact)) {
          return false;
        }
        const Linear_Expression objective(Variable(0));
        Generator g(point());
        closed = false;
        const bool optimized = upper
                                 ? value.maximize(objective, n, d, closed, g)
                                 : value.minimize(objective, n, d, closed, g);
        if (!optimized || !closed || !canonical_fraction(n, d, exact) ||
            !witness(g, input, Linear{{1}, 0, 0}, exact, true)) {
          return false;
        }
      }
      Coefficient fn(17), fd(19), vn(23), vd(29);
      if (!singleton_exports(value, exact) ||
          !value.frequency(Linear_Expression(Variable(0)), fn, fd, vn, vd) ||
          fn != 0 || fd != 1 || !canonical_fraction(vn, vd, exact) ||
          !value.OK() || !same(observe(value), input)) {
        return false;
      }
    }
  }
  I nonsingleton(F(-1));
  nonsingleton.join_assign(F(1));
  nonsingleton.info().set_boundary_property(LOWER, OPEN, true);
  B interval(1);
  interval.set_interval(Variable(0), nonsingleton);
  Coefficient fn(17), fd(19), vn(23), vd(29);
  if (interval.frequency(Linear_Expression(Variable(0)), fn, fd, vn, vd) ||
      fn != 17 || fd != 19 || vn != 23 || vd != 29) {
    return false;
  }
  bool attained = true;
  if (!interval.minimize(Linear_Expression(Variable(0)), vn, vd, attained) ||
      vn != -1 || vd != 1 || attained) {
    return false;
  }
  return true;
}
#endif
/*! @verifies PPL-SPEC-001030
    @verifies PPL-SPEC-001031
    @verifies PPL-SPEC-001032
    @verifies PPL-SPEC-001033 */
bool
finite_native_endpoints() {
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
    ok = native_query_type<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
    ok = native_query_type<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    ok = native_query_type<long double>() && ok;
#endif
    ok = std::fegetround() == mode && ok;
  }
  ok = std::fesetenv(&saved) == 0 && ok;
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
unattained_witness_coordinates() {
  const std::vector<Product> inputs{
    Product{{bounded(0, 1, true, true)}, false},
    Product{{bounded(q(-1, 2), q(3, 2), false, true)}, false},
    Product{
      {bounded(q(1, 3), q(5, 3), true, true), bounded(2, 4, true, true)},
      false},
    Product{
      {bounded(0, 1, true, true), ray(1, true, true), ray(-1, false, true)},
      false},
    Product{{bounded(-1, 1, false, true), bounded(1, 2, true, false),
             bounded(3, 5, true, true)},
            false}};
  unsigned checked = 0;
  for (const Product& input : inputs) {
    const Rational_Box value = box(input);
    for (const Linear& e : objectives(PPL_Test::checked_integer_cast<unsigned>(input.axes.size()))) {
      const Range range = objective_range(input, e);
      const Linear_Expression expr = expression(e);
      const std::string saved = record(expr);
      for (bool upper : {false, true}) {
        const Axis& a = range.values;
        if (range.empty || (upper ? (a.upper_infinite || !a.upper_open)
                                  : (a.lower_infinite || !a.lower_open))) {
          continue;
        }
        const mpq_class endpoint = upper ? a.upper : a.lower;
        for (bool initially_closed : {false, true}) {
          Coefficient numerator(17), denominator(19);
          bool included = true;
          Generator g(initially_closed ? closure_point(Variable(0), 3)
                                       : point(Variable(0), 3));
          const bool success =
            upper ? value.maximize(expr, numerator, denominator, included, g)
                  : value.minimize(expr, numerator, denominator, included, g);
          if (!success || included || !g.OK() ||
              !canonical_fraction(numerator, denominator, endpoint) ||
              !witness(g, input, e, endpoint, false) || !value.OK() ||
              !same(observe(value), input) || record(expr) != saved) {
            return false;
          }
          ++checked;
        }
      }
    }
  }
  bool native_ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  auto native = []<typename N>() {
    using I = Interval<N, Floating_Real_Open_Interval_Info>;
    I factor(N(-1));
    factor.join_assign(N(1));
    factor.info().set_boundary_property(LOWER, OPEN, true);
    Box<I> value(1);
    value.set_interval(Variable(0), factor);
    const Product input{{bounded(-1, 1, true, false)}, false};
    for (int sign : {-1, 1}) {
      const Linear model{{sign}, 0, 0};
      const Linear_Expression expr = expression(model);
      const std::string saved = record(expr);
      for (bool upper : {false, true}) {
        Coefficient n(17), d(19);
        bool included = false;
        Generator g(point());
        const bool success = upper ? value.maximize(expr, n, d, included, g)
                                   : value.minimize(expr, n, d, included, g);
        const bool expected_included = (sign > 0) == upper;
        const mpq_class endpoint(upper ? 1 : -1);
        if (!success || included != expected_included || !g.OK() ||
            !canonical_fraction(n, d, endpoint) ||
            !witness(g, input, model, endpoint, expected_included) ||
            !value.OK() || !same(observe(value), input) ||
            record(expr) != saved) {
          return false;
        }
      }
    }
    return true;
  };
  std::fenv_t saved;
  if (std::fegetenv(&saved) != 0) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      native_ok = false;
      break;
    }
#if PPL_SUPPORTED_FLOAT
    native_ok = native.template operator()<float>() && native_ok;
#endif
#if PPL_SUPPORTED_DOUBLE
    native_ok = native.template operator()<double>() && native_ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    native_ok = native.template operator()<long double>() && native_ok;
#endif
    native_ok = std::fegetround() == mode && native_ok;
  }
  native_ok = std::fesetenv(&saved) == 0 && native_ok;
#endif
  return checked != 0 && native_ok;
}
} // namespace

BEGIN_MAIN
DO_TEST(coordinate_boundaries);
DO_TEST(descriptor_exports);
DO_TEST(affine_bounds_and_values);
DO_TEST(attained_witness_coordinates);
DO_TEST(constant_frequency);
DO_TEST(dimension_validation);
DO_TEST(allocation_failure_recovery);
DO_TEST(finite_native_endpoints);
DO_TEST(unattained_witness_coordinates);
END_MAIN
