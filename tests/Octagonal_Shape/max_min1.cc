/* Test Octagonal_Shape::maximize(const Linear_Expression&, ...)
   and Octagonal_Shape::minimize(const Linear_Expression&, ...).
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
#include <limits>
#include <initializer_list>

namespace {

/*!
    @verifies PPL-SPEC-001160
*/
bool
weighted_difference_objective_attains_triangle_extrema() {
  Variable x1(0);
  Variable x2(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(-x1-x2 >= -5);
  oct.add_constraint(x1-x2 >= -5);
  oct.add_constraint(x1 >= 0);
  oct.add_constraint(x2 >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(x1-2*x2, num, den, included)
    && num == 5 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(x1-2*x2, num, den, included)
    && num == -10 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
difference_objective_attains_triangle_extrema() {
  Variable x1(0);
  Variable x2(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(-x1-x2 >= -5);
  oct.add_constraint(x1-x2 >= -5);
  oct.add_constraint(x1 >= 0);
  oct.add_constraint(x2 >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(x1-x2, num, den, included)
    && num == 5 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(x1-x2, num, den, included)
    && num == -5 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001160
*/
bool
three_axis_weighted_objective_uses_sum_facets() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(-x1 - x2 >= -10);
  oct.add_constraint(-10*x1 - 10*x3 >= -60);
  oct.add_constraint(x1 + x3 >= -150);
  oct.add_constraint(x1 >= 0);
  oct.add_constraint(x2 >= 0);
  oct.add_constraint(x3 >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(-10*x1-6*x2-4*x3+4, num, den, included)
    && num == 4 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(-10*x1-6*x2-4*x3+4, num, den, included)
    && num == -80 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001160
*/
bool
difference_with_constant_attains_coupled_polytope_extrema() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(-x1 - x2 >= -10);
  oct.add_constraint(-10*x1 - 10*x3 >= -60);
  oct.add_constraint(x1 + x3 >= -150);
  oct.add_constraint(x1 >= 0);
  oct.add_constraint(x2 >= 0);
  oct.add_constraint(x3 >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(x2-x3+5, num, den, included)
    && num == 15 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(x2-x3+5, num, den, included)
    && num == -1 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
unary_objective_uses_sum_and_difference_closure() {
  Variable x1(0);
  Variable x2(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x1 - x2 <= 6);
  oct.add_constraint(x1 + x2 <= 4);
  oct.add_constraint(x1 >= 1);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(x1-2, num, den, included)
    && num == 3 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(x1-2, num, den, included)
    && num == -1 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
positive_dimensional_empty_octagon_has_no_extrema() {
  Variable x1(0);

  TOctagonal_Shape oct(1, EMPTY);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = !oct.maximize(x1-2, num, den, included);

  if (!ok)
    return false;

  ok = !oct.minimize(x1-2, num, den, included);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
zero_dimensional_empty_octagon_has_no_constant_extrema() {

  TOctagonal_Shape oct(0, EMPTY);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = !oct.maximize(Linear_Expression(2), num, den, included);

  if (!ok)
    return false;

  ok = !oct.minimize(Linear_Expression(2), num, den, included);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
zero_dimensional_constant_objective_has_equal_extrema() {

  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(Linear_Expression(2), num, den, included)
    && num == 2 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(Linear_Expression(2), num, den, included);

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
reject_out_of_space_minimum_without_witness() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x1 <= x2 + 1);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Linear_Expression LE(x3);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::maximize(LE, num, den, included): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the OS.
    oct.minimize(LE, num, den, included);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
zero_objective_has_zero_dimensional_point_witness() {
  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE;
  bool ok = oct.maximize(LE, num, den, included, g)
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

  ok = oct.minimize(LE, num, den, included, g)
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
    @verifies PPL-SPEC-001160
*/
bool
nonnegative_sum_has_attained_minimum() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 1);
  oct.add_constraint(B >= 1);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A + B);
  bool ok = !oct.maximize(LE, num, den, included, g);

  if (!ok)
    return false;

  ok = oct.minimize(LE, num, den, included, g)
    && num == 2 && den == 1 && included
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
    @verifies PPL-SPEC-001160
*/
bool
nonpositive_difference_has_attained_maximum() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B >= 0);
  oct.add_constraint(A - B <= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A - B);
  bool ok = oct.maximize(LE, num, den, included, g)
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

  ok = !oct.minimize(LE, num, den, included, g);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
nonpositive_three_axis_expression_has_attained_maximum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B - C <= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A + B - C);
  bool ok = oct.maximize(LE, num, den, included, g)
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

  ok = !oct.minimize(LE, num, den, included, g);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
weighted_difference_sum_has_attained_maximum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B - C <= 0);
  oct.add_constraint(E - D <= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A + B - C + 2*E - 2*D);
  bool ok = oct.maximize(LE, num, den, included, g)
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

  ok = !oct.minimize(LE, num, den, included, g);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
constant_objective_has_equal_attained_extrema() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B - C >= 0);
  oct.add_constraint(E - D >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(Linear_Expression(3));
  bool ok = oct.maximize(LE, num, den, included, g)
    && num == 3 && den == 1 && included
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

  ok = oct.minimize(LE, num, den, included, g)
    && num == 3 && den == 1 && included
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
    @verifies PPL-SPEC-001160
*/
bool
reject_out_of_space_minimum_with_witness() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(z);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::minimize(LE, num, den, included, g): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the OS.
    oct.minimize(LE, num, den, included, g);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
positive_rational_objective_reduces_extrema_denominators() {
  Variable A(0);

  Octagonal_Shape<mpq_class> oct(1);
  oct.add_constraint(5*A <= 2);
  oct.add_constraint(5*A >= 1);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(3*A, num, den, included)
    && num == 6 && den == 5 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(3*A, num, den, included)
    && num == 3 && den == 5 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
negative_rational_objective_uses_opposite_endpoints() {
  Variable A(0);

  Octagonal_Shape<mpq_class> oct(1);
  oct.add_constraint(5*A <= 2);
  oct.add_constraint(3*A >= 1);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(-7*A, num, den, included)
    && num == -7 && den == 3 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(-7*A, num, den, included)
    && num == -14 && den == 5 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}


// Compare both overloads without assuming which feasible point is returned.
/*!
  @verifies PPL-SPEC-001160
*/
bool
check_constant_optimum(const TOctagonal_Shape& shape,
                       const Linear_Expression& objective,
                       const Coefficient& value) {
  C_Polyhedron reference(shape.space_dimension(), UNIVERSE);
  reference.add_constraints(shape.constraints());
  bool ok = true;
  for (unsigned direction = 0; direction != 2; ++direction) {
    Coefficient sn = 17, sd = 19, wn = 37, wd = 41;
    bool scalar_included = false, witness_included = false;
    Generator witness = point(13*Variable(0) - 7*Variable(1), 5);
    const bool scalar_ok = direction == 0
      ? shape.maximize(objective, sn, sd, scalar_included)
      : shape.minimize(objective, sn, sd, scalar_included);
    const bool witness_ok = direction == 0
      ? shape.maximize(objective, wn, wd, witness_included, witness)
      : shape.minimize(objective, wn, wd, witness_included, witness);
    const bool point_ok = witness_ok && witness.is_point()
      && witness.space_dimension() == shape.space_dimension()
      && reference.relation_with(witness)
           .implies(Poly_Gen_Relation::subsumes());
    bool value_ok = false;
    if (point_ok) {
      Coefficient numerator
        = objective.inhomogeneous_term()*witness.divisor();
      for (dimension_type i = 0; i < objective.space_dimension(); ++i)
        add_mul_assign(numerator, objective.coefficient(Variable(i)),
                       witness.coefficient(Variable(i)));
      value_ok = numerator*wd == wn*witness.divisor();
    }
    const bool result_ok = scalar_ok && witness_ok
      && scalar_included && witness_included
      && sn == value && sd == 1 && wn == value && wd == 1
      && point_ok && value_ok;
    nout << "dimension=" << shape.space_dimension()
         << ", objective_dimension=" << objective.space_dimension()
         << ", constant=" << value << ", direction=" << direction
         << ", scalar=" << scalar_ok << ", witness=" << witness_ok
         << ", point_ok=" << point_ok << ", value_ok=" << value_ok << '\n';
    ok = result_ok && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
constant_objectives_return_feasible_witnesses_in_all_dimensions() {
  bool ok = true;
  for (unsigned kind = 0; kind != 3; ++kind) {
    const dimension_type dim = kind == 0 ? 0 : 3;
    const TOctagonal_Shape universe(dim);
    for (int value = -42; value <= 42; value += 42) {
      Linear_Expression objective(value);
      if (kind == 2)
        objective.set_space_dimension(dim);
      ok = check_constant_optimum(universe, objective, value) && ok;
    }
  }
  Coefficient large = 1;
  mul_2exp_assign(large, large,
                  std::numeric_limits<Coefficient>::is_bounded
                    ? 2U : 80);
  ++large;
  Linear_Expression objective(large);
  objective.set_space_dimension(3);
  ok = check_constant_optimum(TOctagonal_Shape(3), objective, large) && ok;

  // A constant on a constrained shape still needs a feasible witness;
  // the origin is unsuitable here.
  TOctagonal_Shape constrained(3);
  constrained.add_constraint(Variable(0) >= 1);
  ok = check_constant_optimum(constrained, Linear_Expression(0), 0) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001160
*/
bool
check_optimization_failure(const TOctagonal_Shape& shape,
                           const Linear_Expression& objective,
                           bool dimension_error = false) {
  bool ok = true;
  for (unsigned kind = 0; kind != 4; ++kind) {
    // Each overload sees the original lazy state independently.
    const TOctagonal_Shape actual(shape);
    const bool with_witness = kind % 2 != 0;
    const Coefficient initial_n = with_witness ? 37 : 17;
    const Coefficient initial_d = with_witness ? 41 : 19;
    Coefficient n = initial_n, d = initial_d;
    const bool initial_included = !with_witness;
    bool included = initial_included;
    const Generator initial = point(13*Variable(0) - 7*Variable(1), 5);
    Generator witness(initial);
    bool rejected = false;
    try {
      const bool result = kind < 2
        ? (with_witness ? actual.maximize(objective, n, d, included, witness)
                        : actual.maximize(objective, n, d, included))
        : (with_witness ? actual.minimize(objective, n, d, included, witness)
                        : actual.minimize(objective, n, d, included));
      rejected = !result && !dimension_error;
    }
    catch (const std::invalid_argument&) {
      rejected = dimension_error;
    }
    const bool unchanged = n == initial_n && d == initial_d
      && included == initial_included && witness == initial
      && witness.space_dimension() == initial.space_dimension();
    nout << "dimension=" << shape.space_dimension()
         << ", kind=" << kind << ", dimension_error=" << dimension_error
         << ", rejected=" << rejected << ", unchanged=" << unchanged << '\n';
    ok = rejected && unchanged && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
failed_optimization_preserves_outputs_and_dimension_checks() {
  const Variable A(0), B(1);
  bool ok = check_optimization_failure(TOctagonal_Shape(0, EMPTY),
                                       Linear_Expression(42));
  ok = check_optimization_failure(TOctagonal_Shape(3, EMPTY),
                                  Linear_Expression(-42)) && ok;
  TOctagonal_Shape inconsistent(3);
  inconsistent.add_constraint(A >= 1);
  inconsistent.add_constraint(A <= 0);
  ok = check_optimization_failure(inconsistent, Linear_Expression(0)) && ok;
  ok = check_optimization_failure(TOctagonal_Shape(3), A+2*B) && ok;

  // A syntactically constant expression can still have an invalid dimension.
  Linear_Expression oversized(42);
  oversized.set_space_dimension(4);
  ok = check_optimization_failure(TOctagonal_Shape(3), oversized, true) && ok;
  return ok;
}


// Literal value and set oracles for both overloads and both directions.
// Failed empty/unbounded queries promise to leave these outputs untouched.
/*!
  @verifies PPL-SPEC-001160
*/
bool
check_literal_extrema_query(const TOctagonal_Shape& shape,
                            const C_Polyhedron& literal,
                            const Linear_Expression& expr,
                            bool expected_success, int value) {
  for (bool maximize : {false, true}) {
    for (bool with_witness : {false, true}) {
      for (bool initial_included : {false, true}) {
        Coefficient n = 17, d = 19;
        bool included = initial_included;
        Generator witness = point(2*Variable(0)+3*Variable(1)+5*Variable(2));
        const Generator saved_witness(witness);
        const bool success = with_witness
          ? (maximize ? shape.maximize(expr, n, d, included, witness)
                      : shape.minimize(expr, n, d, included, witness))
          : (maximize ? shape.maximize(expr, n, d, included)
                      : shape.minimize(expr, n, d, included));
        if (success != expected_success)
          return false;
        if (!success) {
          if (n != 17 || d != 19 || included != initial_included
              || (with_witness && witness != saved_witness))
            return false;
        }
        else {
          if (d <= 0 || n != value*d || !included)
            return false;
          if (with_witness) {
            if ((!witness.is_point() && !witness.is_closure_point())
                || witness.space_dimension() != shape.space_dimension()
                || witness.divisor() <= 0
                || !NNC_Polyhedron(literal).relation_with(witness)
                     .implies(Poly_Gen_Relation::subsumes()))
              return false;
            Coefficient evaluated = expr.inhomogeneous_term()*witness.divisor();
            for (dimension_type i = 0; i != shape.space_dimension(); ++i) {
              const Variable v(i);
              add_mul_assign(evaluated, expr.coefficient(v),
                             witness.coefficient(v));
            }
            if (evaluated != value*witness.divisor())
              return false;
          }
        }
        if (!shape.OK() || C_Polyhedron(shape) != literal)
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001160
*/
Constraint_System
constant_query_diagonal_rows() {
  const Variable A(0), B(1), C(2);
  Constraint_System rows;
  rows.insert(A-B == 1);
  rows.insert(B-C == 2);
  return rows;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
zero_dimensional_universe_has_every_constant_extremum() {
  const TOctagonal_Shape shape(0);
  const C_Polyhedron literal(0);
  for (int c : {-7, 0, 11})
    if (!check_literal_extrema_query(shape, literal, Linear_Expression(c),
                                     true, c))
      return false;
  return true;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
constant_extrema_fail_on_empty_histories_without_changing_outputs() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (bool pending : {false, true}) {
      if (dim == 0 && pending)
        continue;
      TOctagonal_Shape shape(dim, pending ? UNIVERSE : EMPTY);
      if (pending) {
        shape.add_constraint(Variable(0) >= 0);
        shape.add_constraint(Variable(0) <= -1);
      }
      const C_Polyhedron literal(dim, EMPTY);
      for (int c : {-7, 0, 11}) {
        Linear_Expression expr(c);
        expr.set_space_dimension(dim);
        if (!check_literal_extrema_query(shape, literal, expr, false, 0))
          return false;
      }
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
unbounded_diagonal_has_attained_constant_affine_objectives() {
  const Variable A(0), B(1), C(2);
  const Constraint_System rows = constant_query_diagonal_rows();
  const TOctagonal_Shape shape(rows);
  const C_Polyhedron literal(rows);
  // (A,B,C)=(t+3,t+2,t), hence 2A-3B+C=0 for every real t.
  for (int c : {-7, 0, 11}) {
    if (!check_literal_extrema_query(shape, literal, 2*A-3*B+C+c, true, c))
      return false;
    Linear_Expression constant(c);
    constant.set_space_dimension(3);
    if (!check_literal_extrema_query(shape, literal, constant, true, c))
      return false;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
constant_extrema_survive_free_projection_and_recovery_histories() {
  const Variable A(0), B(1), C(2);
  const Constraint_System rows = constant_query_diagonal_rows();
  TOctagonal_Shape shape(rows);
  const C_Polyhedron diagonal(rows);
  if (!check_literal_extrema_query(shape, diagonal, 2*A-3*B+C+7, true, 7))
    return false;
  shape.unconstrain(A);
  C_Polyhedron released(3);
  released.add_constraint(B-C == 2);
  if (!check_literal_extrema_query(shape, released, 2*A-3*B+C+7, false, 0)
      || !check_literal_extrema_query(shape, released, Linear_Expression(-7),
                                      true, -7))
    return false;
  shape.add_constraint(A-B == 1);
  if (!check_literal_extrema_query(shape, diagonal, 2*A-3*B+C+7, true, 7))
    return false;
  Variables_Set all;
  all.insert(A); all.insert(B); all.insert(C);
  shape.remove_space_dimensions(all);
  if (!check_literal_extrema_query(shape, C_Polyhedron(0),
                                   Linear_Expression(11), true, 11))
    return false;
  shape = TOctagonal_Shape(0, EMPTY);
  if (!check_literal_extrema_query(shape, C_Polyhedron(0, EMPTY),
                                   Linear_Expression(11), false, 0))
    return false;
  shape = TOctagonal_Shape(3);
  return check_literal_extrema_query(shape, C_Polyhedron(3),
                                     Linear_Expression(-7), true, -7);
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
constant_extrema_reject_declared_dimension_mismatch() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TOctagonal_Shape shape(dim, kind);
      const C_Polyhedron literal(dim, kind);
      Linear_Expression oversized(11);
      oversized.set_space_dimension(dim+1);
      for (bool maximize : {false, true}) {
        for (bool with_witness : {false, true}) {
          Coefficient n = 17, d = 19;
          bool included = false;
          Generator witness = point();
          bool caught = false;
          try {
            if (with_witness) {
              if (maximize) shape.maximize(oversized, n, d, included, witness);
              else shape.minimize(oversized, n, d, included, witness);
            }
            else {
              if (maximize) shape.maximize(oversized, n, d, included);
              else shape.minimize(oversized, n, d, included);
            }
          }
          catch (const std::invalid_argument&) { caught = true; }
          // Output preservation is not promised after this exception.
          // Do not inspect these output values; the next query uses fresh ones.
          if (!caught || !shape.OK() || C_Polyhedron(shape) != literal)
            return false;
        }
      }
      Linear_Expression valid(11);
      valid.set_space_dimension(dim);
      if (!check_literal_extrema_query(shape, literal, valid,
                                       kind == UNIVERSE, 11))
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(weighted_difference_objective_attains_triangle_extrema);
  DO_TEST(difference_objective_attains_triangle_extrema);
  DO_TEST_F8(three_axis_weighted_objective_uses_sum_facets);
  DO_TEST_F8(difference_with_constant_attains_coupled_polytope_extrema);
  DO_TEST(unary_objective_uses_sum_and_difference_closure);
  DO_TEST(positive_dimensional_empty_octagon_has_no_extrema);
  DO_TEST(zero_dimensional_empty_octagon_has_no_constant_extrema);
  DO_TEST(zero_dimensional_constant_objective_has_equal_extrema);
  DO_TEST(reject_out_of_space_minimum_without_witness);
  DO_TEST(zero_objective_has_zero_dimensional_point_witness);
  DO_TEST(nonnegative_sum_has_attained_minimum);
  DO_TEST(nonpositive_difference_has_attained_maximum);
  DO_TEST(nonpositive_three_axis_expression_has_attained_maximum);
  DO_TEST(weighted_difference_sum_has_attained_maximum);
  DO_TEST(constant_objective_has_equal_attained_extrema);
  DO_TEST(reject_out_of_space_minimum_with_witness);
  DO_TEST(positive_rational_objective_reduces_extrema_denominators);
  DO_TEST(negative_rational_objective_uses_opposite_endpoints);
  DO_TEST(constant_objectives_return_feasible_witnesses_in_all_dimensions);
  DO_TEST(failed_optimization_preserves_outputs_and_dimension_checks);
  DO_TEST(zero_dimensional_universe_has_every_constant_extremum);
  DO_TEST(constant_extrema_fail_on_empty_histories_without_changing_outputs);
  DO_TEST(unbounded_diagonal_has_attained_constant_affine_objectives);
  DO_TEST(constant_extrema_survive_free_projection_and_recovery_histories);
  DO_TEST(constant_extrema_reject_declared_dimension_mismatch);
END_MAIN
