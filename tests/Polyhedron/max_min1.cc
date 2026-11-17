/* Test Polyhedron::maximize(const Linear_Expression&, ...)
   and Polyhedron::minimize(const Linear_Expression&, ...).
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
#include <utility>
#include <initializer_list>

namespace {

/*!
 * @verifies PPL-SPEC-001336
 */
bool
polygon_extrema_return_exact_rational_witnesses() {
  Variable x1(0);
  Variable x2(1);

  C_Polyhedron ph(2);
  ph.add_constraint(-2*x1-x2 >= -5);
  ph.add_constraint(4*x1-4*x2 >= -5);
  ph.add_constraint(x1 >= 0);
  ph.add_constraint(x2 >= 0);

  print_constraints(ph, "*** ph ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  bool ok = ph.maximize(x1-2*x2, num, den, included, g)
    && num == 5 && den == 2 && included
    && g.is_point()
    && g.coefficient(x1) == 5 && g.coefficient(x2) == 0
    && g.divisor() == 2;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = ph.minimize(x1-2*x2, num, den, included, g)
    && num == -15 && den == 4 && included
    && g.is_point()
    && g.coefficient(x1) == 5 && g.coefficient(x2) == 10
    && g.divisor() == 4;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
three_variable_extrema_return_exact_witnesses() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  C_Polyhedron ph(3);
  ph.add_constraint(-x1-x2-x3 >= -100);
  ph.add_constraint(-10*x1-4*x2-5*x3 >= -600);
  ph.add_constraint(-x1-x2-3*x3 >= -150);
  ph.add_constraint(x1 >= 0);
  ph.add_constraint(x2 >= 0);
  ph.add_constraint(x3 >= 0);

  print_constraints(ph, "*** ph ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  bool ok = ph.maximize(-10*x1-6*x2-4*x3+4, num, den, included, g)
    && num == 4 && den == 1 && included
    && g.is_point()
    && g.coefficient(x1) == 0
    && g.coefficient(x2) == 0
    && g.coefficient(x3) == 0
    && g.divisor() == 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = ph.minimize(-10*x1-6*x2-4*x3+4, num, den, included, g)
    && num == -2188 && den == 3 && included
    && g.is_point()
    && g.coefficient(x1) == 100
    && g.coefficient(x2) == 200
    && g.coefficient(x3) == 0
    && g.divisor() == 3;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
zero_dimensional_constant_extrema() {
  C_Polyhedron ph(0);

  print_constraints(ph, "*** ph ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE;
  bool ok = ph.maximize(LE, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = ph.minimize(LE, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
empty_extrema_leave_witness_unchanged() {
  C_Polyhedron ph(2, EMPTY);

  print_constraints(ph, "*** ph ***");

  Coefficient num = 0;
  Coefficient den = 0;
  bool included = false;
  Generator g(point());
  Linear_Expression LE;
  bool ok = !ph.maximize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;
  ok = ok && !ph.minimize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;

  return ok;
}


// Evaluate the returned point against the literal reference constraints and
// objective.  All comparisons use integer cross-products of its divisor.
/*!
  @verifies PPL-SPEC-001336
*/
bool
literal_extremum_witness(const Generator& g,
                         const C_Polyhedron& expected,
                         const Linear_Expression& expression,
                         int value_n, int value_d, bool included) {
  if ((included && !g.is_point())
      || (!included && !g.is_closure_point())
      || g.space_dimension() > expected.space_dimension()) {
    return false;
  }
  const Coefficient& divisor = g.divisor();
  if (divisor <= 0) {
    return false;
  }
  const Constraint_System& cs = expected.constraints();
  for (const auto& constraint : std::as_const(cs)) {
    Coefficient value = constraint.inhomogeneous_term()*divisor;
    for (dimension_type j = 0; j < g.space_dimension()
           && j < constraint.space_dimension(); ++j) {
      const Variable var(j);
      value += constraint.coefficient(var)*g.coefficient(var);
    }
    if (constraint.is_equality() ? value != 0
        : ((included && constraint.is_strict_inequality()) ? value <= 0
                                                  : value < 0)) {
      return false;
    }
  }
  Coefficient value = expression.inhomogeneous_term()*divisor;
  for (dimension_type j = 0; j < g.space_dimension()
         && j < expression.space_dimension(); ++j) {
    const Variable var(j);
    value += expression.coefficient(var)*g.coefficient(var);
  }
  return value*Coefficient(value_d) == Coefficient(value_n)*divisor;
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
check_first_extremum(const C_Polyhedron& source,
                     const C_Polyhedron& expected,
                     const Linear_Expression& expression, bool maximize,
                     bool expected_success, int value_n, int value_d,
                     bool expected_included, const char* label,
                     bool expected_empty = false) {
  C_Polyhedron actual(source);
  Coefficient numerator;
  Coefficient denominator;
  bool included = false;
  Generator witness(point());
  // No equality, output or cache observer precedes this query on actual.
  const bool success = maximize
    ? actual.maximize(expression, numerator, denominator, included, witness)
    : actual.minimize(expression, numerator, denominator, included, witness);
  bool value_ok = success == expected_success;
  if (success) {
    value_ok = value_ok && denominator > 0
      && numerator*Coefficient(value_d) == Coefficient(value_n)*denominator
      && included == expected_included
      && literal_extremum_witness(witness, expected, expression,
                                  value_n, value_d, included);
  }
  // No result payload is inspected after an unsuccessful query.
  const bool emptiness = actual.is_empty() == expected_empty;
  const bool geometry = actual == expected;
  const bool valid = actual.OK();
  nout << label << ": maximize=" << maximize << ", success=" << success
       << ", value=" << value_ok << ", geometry=" << geometry
       << ", OK=" << valid << '\n';
  return value_ok && emptiness && geometry && valid;
}

/*!
  @verifies PPL-SPEC-001336
*/
bool
constraint_only_first_extrema() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  bool ok = true;
  for (int contradictory = 0; contradictory != 2; ++contradictory) {
    Constraint_System cs;
    cs.insert(2*C == 1);
    cs.insert(A + B >= 1);
    cs.insert(A + B <= (contradictory ? 0 : 1));
    const C_Polyhedron actual(cs);
    const C_Polyhedron expected(cs);
    for (int maximize = 0; maximize != 2; ++maximize) {
      // The nonempty affine line has A+B=1, hence this value is 5/2.
      ok = check_first_extremum(actual, expected, A + B + C + 1,
                               maximize != 0, contradictory == 0,
                               5, 2, true, "constraint-only affine level", contradictory != 0)
        && ok;
      // A-B is unbounded in either direction on the line; the empty
      // counterpart also has no successful optimization result.
      ok = check_first_extremum(actual, expected, A - B,
                               maximize != 0, false, 0, 1, false,
                               "constraint-only transverse direction", contradictory != 0)
        && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001336
*/
bool
cached_pending_triangle_extrema() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  bool ok = true;
  for (int contradictory = 0; contradictory != 2; ++contradictory) {
    Constraint_System cs;
    cs.insert(2*C == 1);
    cs.insert(A >= 0);
    cs.insert(B >= 0);
    cs.insert(A + B <= 2);
    C_Polyhedron actual(cs);
    (void) actual.minimized_generators();
    const Constraint cut = A + B >= (contradictory ? 3 : 1);
    actual.add_constraint(cut);
    cs.insert(cut);
    const C_Polyhedron expected(cs);
    // The surviving vertices (1,0),(0,1),(2,0),(0,2) give 2A+B
    // the minimum 1 and maximum 4, both attained.
    ok = check_first_extremum(actual, expected, 2*A + B,
                             false, contradictory == 0, 1, 1, true,
                             "pending triangle cut, minimum", contradictory != 0) && ok;
    ok = check_first_extremum(actual, expected, 2*A + B,
                             true, contradictory == 0, 4, 1, true,
                             "pending triangle cut, maximum", contradictory != 0) && ok;
    ok = check_first_extremum(actual, expected, -2*A - B,
                             true, contradictory == 0, -1, 1, true,
                             "pending triangle cut, reflected maximum", contradictory != 0)
      && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001336
*/
bool
strict_pending_segment_extrema() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
#ifdef DERIVED_TEST
  const bool nnc = true;
#else
  const bool nnc = false;
#endif // defined(DERIVED_TEST)
  Constraint_System cs;
  cs.insert(2*C == 1);
  cs.insert(B == 2*A + 1);
  cs.insert(3*A >= -1);
  cs.insert(3*A <= 2);
  C_Polyhedron actual(cs);
  (void) actual.minimized_generators();
  Constraint_System cuts;
  cuts.insert(nnc ? A > 0 : A >= 0);
  cuts.insert(nnc ? 2*A < 1 : 2*A <= 1);
  actual.add_constraints(cuts);
  for (const auto& constraint : std::as_const(cuts)) {
    cs.insert(constraint);
  }
  C_Polyhedron expected(cs);
  // 3A-B+5=A+4 on this segment.  NNC excludes both endpoints.
  bool ok = check_first_extremum(actual, expected, 3*A - B + 5,
                                false, true, 4, 1, !nnc,
                                "pending lower endpoint, infimum");
  ok = check_first_extremum(actual, expected, 3*A - B + 5,
                           true, true, 9, 2, !nnc,
                           "pending upper endpoint, supremum") && ok;
  ok = check_first_extremum(actual, expected, -3*A + B - 5,
                           true, true, -4, 1, !nnc,
                           "reflected infimum") && ok;

  (void) actual.minimized_generators();
  actual.add_constraint(A == 0);
  cs.insert(A == 0);
  expected = C_Polyhedron(cs);
  // The closed counterpart retains the endpoint (0,1,1/2).
  return check_first_extremum(actual, expected, 3*A - B + 5,
                             true, !nnc, 4, 1, true,
                             "pending equality selects the excluded face", nnc)
    && ok;
}

/*!
  @verifies PPL-SPEC-001336
*/
bool
pending_generator_recession_extrema() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Generator_System gs;
  gs.insert(point(-2*A + 4*B + 3*C, 6));
  C_Polyhedron actual(gs);
  (void) actual.minimized_constraints();
  actual.add_generator(ray(A + 2*B));
  Constraint_System cs;
  cs.insert(2*C == 1);
  cs.insert(6*A - 3*B == -4);
  cs.insert(3*A >= -1);
  C_Polyhedron expected(cs);
  bool ok = check_first_extremum(actual, expected, 2*A - B,
                                true, true, -4, 3, true,
                                "pending ray, constant affine level");
  ok = check_first_extremum(actual, expected, A + B,
                           false, true, 1, 3, true,
                           "pending ray, attained lower endpoint") && ok;
  ok = check_first_extremum(actual, expected, A + B,
                           true, false, 0, 1, false,
                           "pending ray, unbounded upper direction") && ok;

  (void) actual.minimized_constraints();
  actual.add_generator(ray(-A - 2*B));
  Constraint_System line_cs;
  line_cs.insert(2*C == 1);
  line_cs.insert(6*A - 3*B == -4);
  expected = C_Polyhedron(line_cs);
  ok = check_first_extremum(actual, expected, A + B,
                           false, false, 0, 1, false,
                           "opposing pending ray, no lower bound") && ok;
  ok = check_first_extremum(actual, expected, A + B,
                           true, false, 0, 1, false,
                           "opposing pending ray, no upper bound") && ok;
  return check_first_extremum(actual, expected, 2*A - B,
                             false, true, -4, 3, true,
                             "opposing rays preserve the affine level")
    && ok;
}


/*!
 * @verifies PPL-SPEC-001336
 */
bool
zero_dimensional_constants_distinguish_empty_from_origin() {
  for (const int value : {-7, 11}) {
    const Linear_Expression expression(value);
    for (const bool maximize : {false, true}) {
      for (const bool with_witness : {false, true}) {
        C_Polyhedron empty(0, EMPTY);
        Coefficient numerator(19), denominator(23);
        bool attained = false;
        Generator witness(point());
        const bool empty_success = maximize
          ? (with_witness
             ? empty.maximize(expression, numerator, denominator,
                              attained, witness)
             : empty.maximize(expression, numerator, denominator, attained))
          : (with_witness
             ? empty.minimize(expression, numerator, denominator,
                              attained, witness)
             : empty.minimize(expression, numerator, denominator, attained));
        // Failure outputs have no preservation contract: only the false
        // result and the empty domain are asserted here.
        if (empty_success || !empty.is_empty() || !empty.OK()) {
          nout << "An empty zero-dimensional polyhedron reported an "
               << "extremum for constant " << value << endl;
          return false;
        }
        C_Polyhedron origin(0);
        const bool origin_success = maximize
          ? (with_witness
             ? origin.maximize(expression, numerator, denominator,
                               attained, witness)
             : origin.maximize(expression, numerator, denominator, attained))
          : (with_witness
             ? origin.minimize(expression, numerator, denominator,
                               attained, witness)
             : origin.minimize(expression, numerator, denominator, attained));
        if (!origin_success || numerator != value || denominator != 1
            || !attained || !origin.OK()
            || (with_witness
                && (!witness.is_point() || witness.space_dimension() != 0
                    || !witness.OK()))) {
          nout << "Zero-dimensional constant " << value
               << ", maximize = " << maximize
               << ", with witness = " << with_witness
               << ": success = " << origin_success
               << ", value = " << numerator << "/" << denominator
               << ", attained = " << attained << endl;
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(polygon_extrema_return_exact_rational_witnesses);
  DO_TEST_F8(three_variable_extrema_return_exact_witnesses);
  DO_TEST(zero_dimensional_constant_extrema);
  DO_TEST(empty_extrema_leave_witness_unchanged);
  DO_TEST(constraint_only_first_extrema);
  DO_TEST(cached_pending_triangle_extrema);
  DO_TEST(strict_pending_segment_extrema);
  DO_TEST(pending_generator_recession_extrema);
  DO_TEST(zero_dimensional_constants_distinguish_empty_from_origin);
END_MAIN
