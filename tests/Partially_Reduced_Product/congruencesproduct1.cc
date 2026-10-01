/* Test Partially_Reduced_Product<>:: Congruences_Reduction()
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

using namespace Parma_Polyhedra_Library::IO_Operators;

typedef NNC_Polyhedron Poly;

#ifdef REVERSED_TESTS
typedef Domain_Product<Grid, Poly>::Congruences_Product CGProduct;
#else
typedef Domain_Product<Poly, Grid>::Congruences_Product CGProduct;
#endif
namespace {

// Check the documented reduction result against independent domain
// elements, without reducing another product to obtain the oracle.
bool
check_components(const CGProduct& cgp,
                 const Poly& known_poly, const Grid& known_grid) {
#ifdef REVERSED_TESTS
  const Poly& poly = cgp.domain2();
  const Grid& grid = cgp.domain1();
#else
  const Poly& poly = cgp.domain1();
  const Grid& grid = cgp.domain2();
#endif
  print_constraints(poly, "*** reduced polyhedron ***");
  print_congruences(grid, "*** reduced grid ***");
  return cgp.OK() && poly == known_poly && grid == known_grid;
}

// Congruences_Reduction with non-strict constraints and
// equality found. Positive coefficients.
bool
test01() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(3*A >= 7);
  cs.insert(3*A <= 16);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == 4);
  known_cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;
    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with non-strict constraints and
// equality found. Negative coefficients.
bool
test02() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(3*A >= -10);
  cs.insert(2*A <= -3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == -2);
  known_cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with non-strict constraints and
// equality found.
bool
test03() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraints(cs);
  known_cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with strict lower bound and an equality
// is found.
bool
test04() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A > 0);
  cs.insert(A <= 3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with strict upper bound and an equality
// is found.
bool
test05() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A < 3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction where emptiness is found.
bool
test06() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A < 2);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2, EMPTY);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction that calls constraints()
// and hence reduce().
bool
test07() {
  Variable A(0);

  CGProduct cgp(1);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 2);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  Constraint_System cs1 = cgp.constraints();

  CGProduct known_cgp(1);
  known_cgp.refine_with_constraints(cs1);

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = (cgp == known_cgp);
    print_constraints(cgp,
                      "*** after known_cgp check: cgp constraints ***");
    print_congruences(cgp,
                      "*** after known_cgp check: cgp congruences ***");
    if (!ok) {
      print_constraints(known_cgp,
                        "*** known_cgp constraints ***");
      print_congruences(known_cgp,
                        "*** known_cgp congruences ***");
    }
  }

  return ok;
}

// A congruence denotes the hyperplanes A = 1 + 3*k for integral k
// (BagnaraDHMZ05TR, Section 2.3).  Neither adjacent hyperplane meets
// this open interval, so both product components must become empty.
bool
test08() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A > -2);
  cgp.refine_with_constraint(A < 1);
  cgp.refine_with_congruence((A %= 1) / 3);

  const Poly known_poly(1, EMPTY);
  const Grid known_grid(1, EMPTY);
  return check_components(cgp, known_poly, known_grid);
}

// Of the three hyperplanes at -2, 1 and 4, the strict bounds exclude
// exactly the two endpoints.  The reduction must share A = 1 with
// both components, including when their order is reversed.
bool
test09() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A > -2);
  cgp.refine_with_constraint(A < 4);
  cgp.refine_with_congruence((A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(A == 1);
  Grid known_grid(1);
  known_grid.add_congruence((A == 1) / 0);
  return check_components(cgp, known_poly, known_grid);
}

// Closing the same endpoints admits three hyperplanes.  Congruences
// reduction must then retain the interval and the original grid;
// it must not select a single plane or replace the grid by an equality.
bool
test10() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A >= -2);
  cgp.refine_with_constraint(A <= 4);
  cgp.refine_with_congruence((A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(A >= -2);
  known_poly.add_constraint(A <= 4);
  Grid known_grid(1);
  known_grid.add_congruence((A %= 1) / 3);
  return check_components(cgp, known_poly, known_grid);
}

// Rational grid points must not be rounded to integers: the solutions
// are A = (1 + 3*k)/2, and only 1/2 lies strictly between -1 and 2.
bool
test11() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A > -1);
  cgp.refine_with_constraint(A < 2);
  cgp.refine_with_congruence((2*A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(2*A == 1);
  Grid known_grid(1);
  known_grid.add_congruence((2*A == 1) / 0);
  return check_components(cgp, known_poly, known_grid);
}

// A half-open interval of width twice the modulus retains two grid
// hyperplanes: {-2,1} in [-2,4), or {1,4} in (-2,4].  Neither case
// justifies replacing the congruence by a single equality.
bool
test12() {
  Variable A(0);
  for (unsigned lower_open = 0; lower_open != 2; ++lower_open) {
    const Constraint lower = lower_open ? A > -2 : A >= -2;
    const Constraint upper = lower_open ? A <= 4 : A < 4;
    CGProduct cgp(1);
    cgp.refine_with_constraint(lower);
    cgp.refine_with_constraint(upper);
    cgp.refine_with_congruence((A %= 1) / 3);

    Poly known_poly(1);
    known_poly.add_constraint(lower);
    known_poly.add_constraint(upper);
    Grid known_grid(1);
    known_grid.add_congruence((A %= 1) / 3);
    if (!check_components(cgp, known_poly, known_grid)) {
      return false;
    }
  }
  return true;
}

// A one-sided bound leaves infinitely many of the planes A = 1+3*k.
// Congruences reduction must retain both components, including when
// maximization succeeds but minimization is unbounded.
bool
test13() {
  Variable A(0);
  for (unsigned upper_bound = 0; upper_bound != 2; ++upper_bound) {
    const Constraint bound = upper_bound ? A <= 4 : A >= -2;
    CGProduct cgp(1);
    cgp.refine_with_constraint(bound);
    cgp.refine_with_congruence((A %= 1) / 3);

    Poly known_poly(1);
    known_poly.add_constraint(bound);
    Grid known_grid(1);
    known_grid.add_congruence((A %= 1) / 3);
    if (!check_components(cgp, known_poly, known_grid)) {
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
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
END_MAIN
