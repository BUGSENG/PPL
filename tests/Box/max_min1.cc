/* Test Box::maximize(const Linear_Expression&, ...)
   and Box::minimize(const Linear_Expression&, ...).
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

  TBox box(2);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  bool ok = !box.maximize(x1-2*x2, num, den, included, g);

  if (!ok)
    return false;

  ok = !box.minimize(x1-2*x2, num, den, included, g);

  return ok;
}

bool
test02() {
  Variable x1(0);
  Variable x2(1);

  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  bool ok = !box.maximize(-10*x1-6*x2+4, num, den, included, g);

  if (!ok)
    return false;

  ok = !box.minimize(-10*x1-6*x2+4, num, den, included, g);

  return ok;
}

bool
test03() {

  TBox box(0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le;
  bool ok = box.maximize(le, num, den, included, g)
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

  ok = box.minimize(le, num, den, included, g)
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
test04() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(B >= 1);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A + B);
  bool ok = !box.maximize(le, num, den, included, g);

  if (!ok)
    return false;

  ok = box.minimize(le, num, den, included, g)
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
test05() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 0);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A - B);
  bool ok = box.maximize(le, num, den, included, g)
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

  ok = !box.minimize(le, num, den, included, g);

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 0);
  box.add_constraint(B <= 0);
  box.add_constraint(C >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A + B - C);
  bool ok = box.maximize(le, num, den, included, g)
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

  ok = !box.minimize(le, num, den, included, g);

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(3*A == 1);
  box.add_constraint(B < 5);
  box.add_constraint(B > 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(12*A);
  bool ok = box.maximize(le, num, den, included, g)
      // FIXME: check the result for floating point computations.
      //    && num == 4 && den == 1 && included
      && g.is_point()
      && g.divisor() != 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(le, num, den, included, g);

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(3*A == 1);
  box.add_constraint(B > 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(12*A);

  bool ok = box.maximize(le, num, den, included, g);

  if (!ok)
    return false;

  ok = box.minimize(le, num, den, included, g)
    // FIXME: check the result for floating point computations.
    //    && num == 4 && den == 1 && included
    && g.is_point()
    && g.divisor() != 1;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

bool
test09() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A + B - C + 2*E - 2*D);
  bool ok = !box.maximize(le, num, den, included, g)
    && ! box.minimize(le, num, den, included, g);

  return ok;
}

bool
test10() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(Linear_Expression(3));
  bool ok = box.maximize(le, num, den, included, g)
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

  ok = box.minimize(le, num, den, included, g)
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
test11() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(z);

  try {
    // This is an incorrect use of the method
    // Box::minimize(le, num, den, included, g): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the BOXS.
    box.minimize(le, num, den, included, g);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

bool
test12() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(z);

  try {
    // This is an incorrect use of the method
    // Box::maximize(le, num, den, included, g): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the BOXS.
    box.maximize(le, num, den, included, g);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

bool
test13() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A-2, num, den, included)
    && num == 3 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A-2, num, den, included)
    && num == -1 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

bool
test14() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A+2, num, den, included)
    && num == 7 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A+2, num, den, included)
    && num == 3 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

bool
test15() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A+2, num, den, included)
    && num == 2 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A+2, num, den, included)
    && num == -98 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

bool
test16() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A-2, num, den, included)
    && num == -2 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A-2, num, den, included)
    && num == -102 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

bool
test17() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A - B - 2, num, den, included)
    && num == 8 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A - B - 2, num, den, included)
    && num == -4 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

bool
test18() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A - B + 2, num, den, included)
    && num == 12 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A - B + 2, num, den, included)
    && num == 0 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

bool
test19() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A + B + 2, num, den, included)
    && num == 57 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A + B + 2, num, den, included)
    && num == -98 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

bool
test20() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A + B - 2, num, den, included)
    && num == 53 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A + B - 2, num, den, included)
    && num == -102 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

// Coordinates absent from the objective still need a feasible value in
// the returned witness, including when their intervals exclude zero.
bool
test21() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);

  TBox box(8);
  box.add_constraint(2*A >= 1);
  box.add_constraint(2*A <= 3);
  // Closed lower endpoint, excluding zero.
  box.add_constraint(4*B >= 1);
  box.add_constraint(4*B <= 3);
  // Open lower endpoint and closed upper endpoint.
  box.add_constraint(4*C > 1);
  box.add_constraint(4*C <= 3);
  // Two open finite endpoints.
  box.add_constraint(4*D > 1);
  box.add_constraint(4*D < 3);
  // Half-lines excluding zero, with open and closed endpoints.
  box.add_constraint(4*E > 1);
  box.add_constraint(4*F <= -1);
  box.add_constraint(4*G < -1);
  // The last coordinate is unconstrained and may be zero.
  const Linear_Expression expr(2*A + 3);

  print_constraints(box, "*** box ***");
  for (unsigned direction = 0; direction != 2; ++direction) {
    const bool maximize = direction != 0;
    Coefficient num;
    Coefficient den;
    bool included = false;
    Generator g(point());
    const bool success = maximize
      ? box.maximize(expr, num, den, included, g)
      : box.minimize(expr, num, den, included, g);
    nout << (maximize ? "maximum" : "minimum") << " witness: ";
    print_generator(g);
    nout << endl;
    const int expected = maximize ? 6 : 4;
    if (!success || !included || den <= 0 || num != expected*den
        || !g.is_point()
        || !box.relation_with(g).implies(Poly_Gen_Relation::subsumes())
        || (2*g.coefficient(A) + 3*g.divisor())*den != num*g.divisor()) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(test07, TBox);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(test08, TBox);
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
  DO_TEST(test21);
END_MAIN
