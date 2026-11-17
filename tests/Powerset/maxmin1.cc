/* Test Pointset_Powerset<PH>::maximize().
        Pointset_Powerset<PH>::minimize().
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
#include <initializer_list>

namespace {

// Powerset of C polyhedra: maximize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
maximize_zero_dimensional_empty_and_universal_powersets() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);
  Coefficient num = 0;
  Coefficient den = 0;
  bool included = false;
  Generator g(point());
  Linear_Expression LE;
  bool ok = !ps.maximize(LE, num, den, included)
    && num == 0 && den == 0 && !included;
  ok = ok && !ps.maximize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;

  if (!ok)
    return false;

  ps.add_disjunct(C_Polyhedron(0));
  bool ok1 = ps.maximize(LE, num, den, included)
    && num == 0 && den == 1 && included;
  ok1 = ok1 && ps.maximize(LE, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok1;
}

// Powerset of NNC polyhedra: maximize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
maximize_nnc_disjunction_handles_open_and_closed_optima() {
  Variable x(0);
  Constraint_System cs;
  Linear_Expression LE = x;

  Coefficient max_n = 0;
  Coefficient max_d = 0;
  bool max_included = false;
  Generator max_g(point());
  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(x >= 3);
  cs.insert(x < 14);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool ok = ps.maximize(LE, max_n, max_d, max_included)
    && max_n == 14 && max_d == 1 && !max_included;
  ok = ok && ps.maximize(LE, max_n, max_d, max_included, max_g)
    && max_n == 14 && max_d == 1 && !max_included
    && max_g.is_closure_point()
    && max_g.divisor() == 1;

  nout << max_n << "/" << max_d;
  nout << " @ ";
  print_generator(max_g);
  nout << endl;

  if (!ok)
    return false;

  cs.clear();
  cs.insert(x >= 3);
  cs.insert(x <= 14);
  ps.add_disjunct(NNC_Polyhedron(cs));

  ok = ps.maximize(LE, max_n, max_d, max_included)
    && max_n == 14 && max_d == 1 && max_included;
  ok = ok && ps.maximize(LE, max_n, max_d, max_included, max_g)
    && max_n == 14 && max_d == 1 && max_included
    && max_g.is_point()
    && max_g.divisor() == 1;

  nout << max_n << "/" << max_d;
  nout << " @ ";
  print_generator(max_g);
  nout << endl;

  return ok;
}

// Powerset of C polyhedra: maximize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
maximize_polyhedral_disjunction_returns_rational_witness() {
  Variable x(0);
  Variable y(1);
  Constraint_System cs;
  Linear_Expression LE = 9*x + y;

  Coefficient num = 0;
  Coefficient den = 0;
  bool included = false;
  Generator g(point());
  Pointset_Powerset<C_Polyhedron> ps(2, EMPTY);

  cs.clear();
  cs.insert(x >= 3);
  cs.insert(3*x <= 14);
  cs.insert(y >= 5);
  cs.insert(11*y <= 87);
  ps.add_disjunct(C_Polyhedron(cs));

  bool ok = ps.maximize(LE, num, den, included)
    && num == 549 && den == 11 && included;
  ok = ok && ps.maximize(LE, num, den, included, g)
    && num == 549 && den == 11 && included
    && g.is_point()
    && g.divisor() == 33;

  nout << num << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  cs.clear();
  cs.insert(x - 3*y >= 5);
  cs.insert(x <= 28);
  cs.insert(y >= 5);
  cs.insert(4*y <= 85);
  ps.add_disjunct(C_Polyhedron(cs));

  ok = ps.maximize(LE, num, den, included)
    && num == 779 && den == 3 && included;
  ok = ok && ps.maximize(LE, num, den, included, g)
    && num == 779 && den == 3 && included
    && g.is_point()
    && g.divisor() == 3;

  nout << num << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

// Powerset of C polyhedra: maximize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
maximize_empty_or_unbounded_union_preserves_witness() {
  Variable x(0);
  Linear_Expression LE = x;

  Coefficient num = 0;
  Coefficient den = 0;
  bool included = false;
  Generator g(point());
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  bool ok = !ps.maximize(LE, num, den, included)
    && num == 0 && den == 0 && !included;
  ok = ok && !ps.maximize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;

  if (!ok)
    return false;

  ps.add_disjunct(C_Polyhedron(1));
  ok = !ps.maximize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;

  return ok;
}

// Powerset of C polyhedra: minimize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
minimize_zero_dimensional_empty_and_universal_powersets() {
  Linear_Expression LE;
  Coefficient num = 0;
  Coefficient den = 0;
  bool included = false;
  Generator g(point());
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);

  bool ok = !ps.minimize(LE, num, den, included)
    && num == 0 && den == 0 && !included;
  ok = ok && !ps.minimize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;

  if (!ok)
    return false;

  ps.add_disjunct(C_Polyhedron(0));
  ok = ps.minimize(LE, num, den, included)
    && num == 0 && den == 1 && included;
  ok = ok && ps.minimize(LE, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "minimum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

// Powerset of NNC polyhedra: minimize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
minimize_nnc_disjunction_handles_open_and_closed_optima() {
  Variable x(0);
  Constraint_System cs;
  Linear_Expression LE = x;

  Coefficient min_n = 0;
  Coefficient min_d = 0;
  bool min_included = false;
  Generator min_g(point());

  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(2*x > 3);
  cs.insert(x < 14);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool ok = ps.minimize(LE, min_n, min_d, min_included)
    && min_n == 3 && min_d == 2 && !min_included;
  ok = ok && ps.minimize(LE, min_n, min_d, min_included, min_g)
    && min_n == 3 && min_d == 2 && !min_included
    && min_g.is_closure_point()
    && min_g.divisor() == 2;

  nout << min_n << "/" << min_d;
  nout << " @ ";
  print_generator(min_g);
  nout << endl;

  if (!ok)
    return false;

  cs.clear();
  cs.insert(2*x >= 3);
  cs.insert(x < 14);
  ps.add_disjunct(NNC_Polyhedron(cs));

  ok = ps.minimize(LE, min_n, min_d, min_included)
    && min_n == 3 && min_d == 2 && min_included;
  ok = ok && ps.minimize(LE, min_n, min_d, min_included, min_g)
    && min_n == 3 && min_d == 2 && min_included
    && min_g.is_point()
    && min_g.divisor() == 2;

  nout << min_n << "/" << min_d;
  nout << " @ ";
  print_generator(min_g);
  nout << endl;

  return ok;
}

// Powerset of C polyhedra: minimize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
minimize_polyhedral_disjunction_returns_exact_witness() {
  Variable x(0);
  Variable y(1);
  Constraint_System cs;
  Linear_Expression LE = x + y;

  Coefficient num = 0;
  Coefficient den = 0;
  bool included = false;
  Generator g(point());
  Pointset_Powerset<C_Polyhedron> ps(2, EMPTY);

  cs.clear();
  cs.insert(x >= 3);
  cs.insert(x <= 4);
  cs.insert(y >= 5);
  cs.insert(y <= 8);
  ps.add_disjunct(C_Polyhedron(cs));

  bool ok = ps.minimize(LE, num, den, included)
    && num == 8 && den == 1 && included;
  ok = ok && ps.minimize(LE, num, den, included, g)
    && num == 8 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << num << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  cs.clear();
  cs.insert(x - y >= 1);
  cs.insert(x <= 8);
  cs.insert(y >= 2);
  cs.insert(y <= 10);
  ps.add_disjunct(C_Polyhedron(cs));

  ok = ps.minimize(LE, num, den, included)
    && num == 5 && den == 1 && included;
  ok = ok && ps.minimize(LE, num, den, included, g)
    && num == 5 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << num << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

// Powerset of C polyhedra: minimize().
/*!
 * @verifies PPL-SPEC-001405
 */
bool
minimize_empty_or_unbounded_union_preserves_witness() {
  Variable x(0);
  Linear_Expression LE = x;

  Coefficient num = 0;
  Coefficient den = 0;
  bool included = false;
  Generator g(point());
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  bool ok = !ps.minimize(LE, num, den, included)
    && num == 0 && den == 0 && !included;
  ok = ok && !ps.minimize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;

  if (!ok)
    return false;

  ps.add_disjunct(C_Polyhedron(1));
  ok = !ps.minimize(LE, num, den, included, g)
    && num == 0 && den == 0 && !included
    && g.is_point()
    && g.divisor() == 1;

  return ok;
}

// Check both overloads against a hand-derived optimum.  The attainment flag
// describes the whole union; an attained NNC optimum must have a point witness.
/*!
  @verifies PPL-SPEC-001405
*/
bool
check_extremum(const Pointset_Powerset<NNC_Polyhedron>& ps,
               const Linear_Expression& expr, bool maximize,
               Coefficient_traits::const_reference expected_n,
               Coefficient_traits::const_reference expected_d,
               bool expected_attained) {
  Coefficient n;
  Coefficient d;
  bool attained;
  bool ok = maximize ? ps.maximize(expr, n, d, attained)
                     : ps.minimize(expr, n, d, attained);
  if (!ok || d <= 0 || n*expected_d != expected_n*d
      || attained != expected_attained) {
    return false;
  }

  Generator g(point());
  ok = maximize ? ps.maximize(expr, n, d, attained, g)
                : ps.minimize(expr, n, d, attained, g);
  if (!ok || d <= 0 || n*expected_d != expected_n*d
      || attained != expected_attained
      || !(g.is_point() || g.is_closure_point())
      || (expected_attained && !g.is_point())) {
    return false;
  }

  Pointset_Powerset<NNC_Polyhedron> closure(ps);
  closure.topological_closure_assign();
  if (!closure.relation_with(g).implies(Poly_Gen_Relation::subsumes())
      || (g.is_point()
          && !ps.relation_with(g).implies(Poly_Gen_Relation::subsumes()))) {
    return false;
  }
  Coefficient value = expr.inhomogeneous_term()*g.divisor();
  for (dimension_type i = 0; i < expr.space_dimension(); ++i) {
    value += expr.coefficient(Variable(i))*g.coefficient(Variable(i));
  }
  print_generator(g, maximize ? "*** maximum witness ***"
                             : "*** minimum witness ***");
  return value*expected_d == expected_n*g.divisor() && ps.OK();
}

// Rational extrema on different disjuncts, with different attainment.
/*!
  @verifies PPL-SPEC-001405
*/
bool
extrema_on_distinct_disjuncts_have_distinct_attainment() {
  Variable x(0);
  Variable y(1);
  NNC_Polyhedron a(2);
  a.add_constraint(y == 0);
  a.add_constraint(3*x >= 1);
  a.add_constraint(2*x <= 3);
  NNC_Polyhedron b(2);
  b.add_constraint(y == 1);
  b.add_constraint(5*x > -2);
  b.add_constraint(3*x < 7);
  Linear_Expression expr = 2*x - 3*y + 1;

  for (unsigned reverse = 0; reverse < 2; ++reverse) {
    Pointset_Powerset<NNC_Polyhedron> ps(2, EMPTY);
    ps.add_disjunct(reverse ? b : a);
    ps.add_disjunct(reverse ? a : b);
    // The distinct y coordinates prevent either disjunct from being removed
    // by omega-reduction before optimization reaches the aggregation loop.
    ps.omega_reduce();
    if (ps.size() != 2
        || !check_extremum(ps, expr, true, 4, 1, true)
        || !check_extremum(ps, expr, false, -14, 5, false)
        || ps.size() != 2) {
      return false;
    }
  }
  return true;
}

// Equal rational optima, with every combination of endpoint inclusion.
// An attaining point must be selected whether its disjunct comes before or
// after a disjunct with an equal but unattained optimum.
/*!
  @verifies PPL-SPEC-001405
*/
bool
tied_rational_optima_prefer_attaining_disjunct() {
  Variable x(0);
  Variable y(1);
  for (unsigned closed = 0; closed < 4; ++closed) {
    NNC_Polyhedron a(2);
    a.add_constraint(y == 0);
    a.add_constraint((closed & 1) ? 3*x >= 1 : 3*x > 1);
    a.add_constraint((closed & 1) ? 3*x <= 7 : 3*x < 7);
    NNC_Polyhedron b(2);
    b.add_constraint(y == 1);
    b.add_constraint((closed & 2) ? 3*x >= 1 : 3*x > 1);
    b.add_constraint((closed & 2) ? 3*x <= 7 : 3*x < 7);
    for (unsigned reverse = 0; reverse < 2; ++reverse) {
      Pointset_Powerset<NNC_Polyhedron> ps(2, EMPTY);
      ps.add_disjunct(reverse ? b : a);
      ps.add_disjunct(reverse ? a : b);
      ps.omega_reduce();
      if (ps.size() != 2
          || !check_extremum(ps, 2*x - 1, true, 11, 3, closed != 0)
          || !check_extremum(ps, 2*x - 1, false, -1, 3, closed != 0)
          || ps.size() != 2) {
        return false;
      }
    }
  }
  return true;
}

// Failed optimization leaves all output parameters untouched, even if an
// earlier disjunct supplied a finite candidate optimum.
/*!
  @verifies PPL-SPEC-001405
*/
bool
check_failure(const Pointset_Powerset<NNC_Polyhedron>& ps,
              const Linear_Expression& expr, bool maximize) {
  Variable x(0);
  Variable y(1);
  Coefficient n = 37;
  Coefficient d = 11;
  bool attained = true;
  const Generator original = point(2*x - 3*y, 5);
  Generator g(original);
  bool result = maximize ? ps.maximize(expr, n, d, attained)
                         : ps.minimize(expr, n, d, attained);
  if (result || n != 37 || d != 11 || !attained) {
    return false;
  }
  result = maximize ? ps.maximize(expr, n, d, attained, g)
                    : ps.minimize(expr, n, d, attained, g);
  return !result && n == 37 && d == 11 && attained && g == original
    && ps.OK();
}

// Empty unions and unbounded disjuncts in either iteration order.
/*!
  @verifies PPL-SPEC-001405
*/
bool
empty_and_unbounded_disjunct_order_does_not_affect_extrema() {
  Variable x(0);
  Variable y(1);
  Pointset_Powerset<NNC_Polyhedron> empty(2, EMPTY);
  empty.add_disjunct(NNC_Polyhedron(2, EMPTY));
  if (!check_failure(empty, x, true) || !check_failure(empty, x, false)) {
    return false;
  }

  NNC_Polyhedron bounded(2);
  bounded.add_constraint(y == 0);
  bounded.add_constraint(x >= 0);
  bounded.add_constraint(x <= 1);
  for (unsigned upper = 0; upper < 2; ++upper) {
    NNC_Polyhedron unbounded(2);
    unbounded.add_constraint(y == 1);
    unbounded.add_constraint(upper ? x >= 2 : x <= -2);
    for (unsigned reverse = 0; reverse < 2; ++reverse) {
      Pointset_Powerset<NNC_Polyhedron> ps(2, EMPTY);
      ps.add_disjunct(reverse ? unbounded : bounded);
      ps.add_disjunct(reverse ? bounded : unbounded);
      ps.omega_reduce();
      if (ps.size() != 2
          || !check_failure(ps, x, upper != 0)
          || !check_extremum(ps, x, upper == 0, upper ? 0 : 1, 1, true)
          || !check_extremum(ps, Linear_Expression(7), true, 7, 1, true)
          || !check_extremum(ps, Linear_Expression(7), false, 7, 1, true)
          || ps.size() != 2) {
        return false;
      }
    }
  }
  return true;
}


// Closed disjuncts have attained extrema. Check both overloads and the
// returned point against the literal rational optimum and actual union.
/*!
  @verifies PPL-SPEC-001405
*/
bool
check_closed_extremum(const Pointset_Powerset<C_Polyhedron>& ps,
                      const Linear_Expression& expr, bool maximum,
                      Coefficient_traits::const_reference expected_n,
                      Coefficient_traits::const_reference expected_d) {
  Coefficient n = 37;
  Coefficient d = 11;
  bool attained = false;
  if (!(maximum ? ps.maximize(expr, n, d, attained)
                : ps.minimize(expr, n, d, attained))
      || d <= 0 || n*expected_d != expected_n*d || !attained) {
    return false;
  }
  Generator g(point());
  if (!(maximum ? ps.maximize(expr, n, d, attained, g)
                : ps.minimize(expr, n, d, attained, g))
      || d <= 0 || n*expected_d != expected_n*d || !attained
      || !g.is_point()
      || !ps.relation_with(g).implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  Coefficient value = expr.inhomogeneous_term()*g.divisor();
  for (dimension_type i = 0; i < expr.space_dimension(); ++i) {
    value += expr.coefficient(Variable(i))*g.coefficient(Variable(i));
  }
  return value*expected_d == expected_n*g.divisor() && ps.OK();
}

/*!
  @verifies PPL-SPEC-001405
*/
bool
closed_rational_maximum_order() {
  const Variable A(0), B(1);
  C_Polyhedron a(2);
  a.add_constraint(B == 0);
  a.add_constraint(A >= -1);
  a.add_constraint(3*A <= 1);
  C_Polyhedron b(2);
  b.add_constraint(B == 1);
  b.add_constraint(A >= -2);
  b.add_constraint(5*A <= 2);
  for (const bool reverse : {false, true}) {
    Pointset_Powerset<C_Polyhedron> ps(2, EMPTY);
    ps.add_disjunct(reverse ? b : a);
    ps.add_disjunct(reverse ? a : b);
    ps.omega_reduce();
    // 2/5>1/3, by cross multiplication 6>5.
    if (ps.size() != 2 || !check_closed_extremum(ps, 3*A + 1, true, 11, 5)
        || ps.size() != 2) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001405
*/
bool
closed_rational_minimum_order() {
  const Variable A(0), B(1);
  C_Polyhedron a(2);
  a.add_constraint(B == 0);
  a.add_constraint(3*A >= -2);
  a.add_constraint(A <= 1);
  C_Polyhedron b(2);
  b.add_constraint(B == 1);
  b.add_constraint(5*A >= -3);
  b.add_constraint(A <= 2);
  for (const bool reverse : {false, true}) {
    Pointset_Powerset<C_Polyhedron> ps(2, EMPTY);
    ps.add_disjunct(reverse ? b : a);
    ps.add_disjunct(reverse ? a : b);
    ps.omega_reduce();
    // -2/3<-3/5, by cross multiplication -10<-9.
    if (ps.size() != 2 || !check_closed_extremum(ps, 3*A - 1, false, -3, 1)
        || ps.size() != 2) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001405
*/
bool
closed_equal_rational_optima() {
  const Variable A(0), B(1);
  C_Polyhedron a(2);
  a.add_constraint(B == 0);
  a.add_constraint(3*A >= -2);
  a.add_constraint(3*A <= 7);
  C_Polyhedron b(a);
  b.unconstrain(B);
  b.add_constraint(B == 1);
  for (const bool reverse : {false, true}) {
    Pointset_Powerset<C_Polyhedron> ps(2, EMPTY);
    ps.add_disjunct(reverse ? b : a);
    ps.add_disjunct(reverse ? a : b);
    ps.omega_reduce();
    if (ps.size() != 2 || !check_closed_extremum(ps, A, true, 7, 3)
        || !check_closed_extremum(ps, A, false, -2, 3) || ps.size() != 2) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001405
*/
bool
check_closed_failure(const Pointset_Powerset<C_Polyhedron>& ps,
                     const Linear_Expression& expr, bool maximum) {
  const Variable A(0), B(1);
  Coefficient n = 37;
  Coefficient d = 11;
  bool attained = false;
  const Generator sentinel = point(2*A - 3*B, 5);
  Generator g(sentinel);
  const bool scalar = maximum ? ps.maximize(expr, n, d, attained)
                             : ps.minimize(expr, n, d, attained);
  if (scalar || n != 37 || d != 11 || attained) {
    return false;
  }
  const bool witness = maximum ? ps.maximize(expr, n, d, attained, g)
                              : ps.minimize(expr, n, d, attained, g);
  return !witness && n == 37 && d == 11 && !attained
    && g == sentinel && ps.OK();
}

/*!
  @verifies PPL-SPEC-001405
*/
bool
closed_unbounded_disjunct_orders() {
  const Variable A(0), B(1);
  C_Polyhedron bounded(2);
  bounded.add_constraint(B == 0);
  bounded.add_constraint(A >= 0);
  bounded.add_constraint(A <= 1);
  for (const bool upper : {false, true}) {
    C_Polyhedron unbounded(2);
    unbounded.add_constraint(B == 1);
    unbounded.add_constraint(upper ? A >= 2 : A <= -2);
    for (const bool reverse : {false, true}) {
      Pointset_Powerset<C_Polyhedron> ps(2, EMPTY);
      ps.add_disjunct(reverse ? unbounded : bounded);
      ps.add_disjunct(reverse ? bounded : unbounded);
      ps.omega_reduce();
      if (ps.size() != 2 || !check_closed_failure(ps, A, upper)
          || !check_closed_extremum(ps, A, !upper, upper ? 0 : 1, 1)
          || ps.size() != 2) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(maximize_zero_dimensional_empty_and_universal_powersets);
  DO_TEST(maximize_nnc_disjunction_handles_open_and_closed_optima);
  DO_TEST_F8(maximize_polyhedral_disjunction_returns_rational_witness);
  DO_TEST(maximize_empty_or_unbounded_union_preserves_witness);
  DO_TEST(minimize_zero_dimensional_empty_and_universal_powersets);
  DO_TEST(minimize_nnc_disjunction_handles_open_and_closed_optima);
  DO_TEST(minimize_polyhedral_disjunction_returns_exact_witness);
  DO_TEST(minimize_empty_or_unbounded_union_preserves_witness);
  DO_TEST(extrema_on_distinct_disjuncts_have_distinct_attainment);
  DO_TEST(tied_rational_optima_prefer_attaining_disjunct);
  DO_TEST(empty_and_unbounded_disjunct_order_does_not_affect_extrema);
  DO_TEST(closed_rational_maximum_order);
  DO_TEST(closed_rational_minimum_order);
  DO_TEST(closed_equal_rational_optima);
  DO_TEST(closed_unbounded_disjunct_orders);
END_MAIN
