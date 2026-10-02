/* Test Octagonal_Shape::maximize(const Linear_Expression&, ...)
   and Octagonal_Shape::minimize(const Linear_Expression&, ...).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

bool
test01() {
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

bool
test02() {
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

bool
test03() {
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

bool
test04() {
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

bool
test05() {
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

bool
test06() {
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

bool
test07() {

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

bool
test08() {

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

bool
test09() {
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

bool
test10() {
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

bool
test11() {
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

bool
test12() {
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

bool
test13() {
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

bool
test14() {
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

bool
test15() {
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

bool
test16() {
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

bool
test17() {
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

bool
test18() {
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

bool
test19() {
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
  large <<= 80;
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

bool
test20() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST_F8(test03);
  DO_TEST_F8(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(test17);
  DO_TEST(test18);
  DO_TEST(test19);
  DO_TEST(test20);
END_MAIN
