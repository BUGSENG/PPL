/* Test BD_Shape::BD_Shape(const C_Polyhedron&).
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
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + 2*B <= 5);
  cs.insert(A + 2*B >= -10);
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(3*A - 5*B <= 18);
  C_Polyhedron ph(cs);

  TBD_Shape bds1(ph, SIMPLEX_COMPLEXITY);
  TBD_Shape bds2(ph, ANY_COMPLEXITY);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(11*A <= 61);
  known_result.add_constraint(2*B <= 5);
  known_result.add_constraint(5*B >= -18);
  known_result.add_constraint(11*A - 11*B <= 64);

  bool ok = (bds1 == bds2
             && check_result(bds1, known_result,
                             "7.50e-7", "4.89e-7", "4.34e-7"));

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  return ok;
}


// Literal rational hulls distinguish exact conversion from conservative
// complexity-limited conversion without using a second domain as the oracle.
typedef BD_Shape<mpq_class> Rational_BD_Shape;

bool
check_constructor_hull(const Polyhedron& source,
                       const Rational_BD_Shape& expected) {
  bool ok = true;
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY,
                                     SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    const Rational_BD_Shape actual(source, complexity);
    const bool match = actual == expected;
    print_constraints(actual, "*** converted rational BD shape ***");
    ok = match && ok;
  }
  return ok;
}

bool
constructor_zero_dimension() {
  return check_constructor_hull(C_Polyhedron(0, UNIVERSE),
                                Rational_BD_Shape(0, UNIVERSE))
    && check_constructor_hull(C_Polyhedron(0, EMPTY),
                              Rational_BD_Shape(0, EMPTY))
    && check_constructor_hull(NNC_Polyhedron(0, UNIVERSE),
                              Rational_BD_Shape(0, UNIVERSE))
    && check_constructor_hull(NNC_Polyhedron(0, EMPTY),
                              Rational_BD_Shape(0, EMPTY));
}

bool
constructor_fractional_strip() {
  const Variable A(0), B(1);
  C_Polyhedron source(3);
  source.add_constraint(2*A - 2*B >= 1);
  source.add_constraint(3*A - 3*B <= 4);
  Rational_BD_Shape expected(3);
  expected.add_constraint(2*A - 2*B >= 1);
  expected.add_constraint(3*A - 3*B <= 4);
  return check_constructor_hull(source, expected);
}

bool
constructor_nnc_triangle_closure() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A > 0);
  source.add_constraint(B >= 0);
  source.add_constraint(A + B < 3);
  Rational_BD_Shape expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 3);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  const Rational_BD_Shape simplex(source, SIMPLEX_COMPLEXITY);
  const Rational_BD_Shape unrestricted(source, ANY_COMPLEXITY);
  const Rational_BD_Shape polynomial(source, POLYNOMIAL_COMPLEXITY);
  // The complexity-limited algorithm may ignore A+B<3.  Its result must
  // contain the exact hull; it is not required to compute that hull.
  return simplex == expected && unrestricted == expected
    && polynomial.contains(expected);
}

bool
constructor_inconsistent_simplex() {
  const Variable A(0), B(1);
  C_Polyhedron source(2);
  source.add_constraint(2*A + B <= 0);
  source.add_constraint(2*A + B >= 1);
  // No individual constraint is inconsistent: infeasibility requires
  // combining the two bounds.  Do not first populate the generator cache.
  const Rational_BD_Shape simplex(source, SIMPLEX_COMPLEXITY);
  const Rational_BD_Shape unrestricted(source, ANY_COMPLEXITY);
  return simplex.is_empty() && unrestricted.is_empty();
}

bool
constructor_diagonal_ray() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(A, 2));
  generators.insert(ray(A + B));
  const C_Polyhedron source(generators);
  Rational_BD_Shape expected(2);
  expected.add_constraint(2*A - 2*B == 1);
  expected.add_constraint(B >= 0);
  return check_constructor_hull(source, expected);
}

bool
constructor_cached_bounds() {
  const Variable A(0), B(1);
  C_Polyhedron source(3);
  source.add_constraint(2*A - 2*B == 1);
  source.add_constraint(B >= -2);
  source.add_constraint(B <= 1);
  Rational_BD_Shape expected(3);
  expected.add_constraint(2*A - 2*B == 1);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 1);
  bool ok = check_constructor_hull(source, expected);
  source.minimized_constraints();
  ok = check_constructor_hull(source, expected) && ok;
  source.minimized_generators();
  return check_constructor_hull(source, expected) && ok;
}

bool
constructor_nnc_mixed_slice() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(3*A > 1);
  source.add_constraint(2*A < 3);
  source.add_constraint(2*B == 1);
  Rational_BD_Shape expected(2);
  expected.add_constraint(3*A >= 1);
  expected.add_constraint(2*A <= 3);
  expected.add_constraint(2*B == 1);
  return check_constructor_hull(source, expected);
}

} // namespace

BEGIN_MAIN
  DO_TEST_F8(test01);
  DO_TEST(constructor_zero_dimension);
  DO_TEST(constructor_fractional_strip);
  DO_TEST(constructor_nnc_triangle_closure);
  DO_TEST(constructor_inconsistent_simplex);
  DO_TEST(constructor_diagonal_ray);
  DO_TEST(constructor_cached_bounds);
  DO_TEST(constructor_nnc_mixed_slice);
END_MAIN
