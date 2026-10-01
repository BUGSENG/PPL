/* Test Partially_Reduced_Product<>:: Shape_Preserving_Reduction()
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
typedef Domain_Product<Grid, Poly>::Shape_Preserving_Product SHPProduct;
#else
typedef Domain_Product<Poly, Grid>::Shape_Preserving_Product SHPProduct;
#endif
namespace {

// Shape_Preserving_Reduction with non-strict constraints and
// equality found. Positive coefficients.
bool
test01() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(4*A >= 6);
  cs.insert(4*A <= 17);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((A %= 0)/ 2);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A >= 2);
  known_shpp.refine_with_constraint(A <= 4);
  known_shpp.refine_with_congruence((A %= 0)/ 2);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// Shape_Preserving_Reduction with non-strict constraints and
// constraints tightened. Negative coefficients.
bool
test02() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(4*A >= -5);
  cs.insert(4*A <= -1);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((2*A %= 0)/ 1);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A >= -1);
  known_shpp.refine_with_constraint(2*A <= -1);
  known_shpp.refine_with_congruence((2*A %= 0)/ 1);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// Shape_Preserving_Reduction with strict bounds.
bool
test03() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(A > 1);
  cs.insert(A < 5);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((A %= 0)/ 2);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A >= 2);
  known_shpp.refine_with_constraint(A <= 4);
  known_shpp.refine_with_congruence((A %= 0)/ 2);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// Shape_Preserving_Reduction where an equality is found, not found
// by the congruences reduction.
bool
test04() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(A + B >= 1);
  cs.insert(A + B <= 3);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((A %= 0)/ 2);
  shpp.refine_with_congruence((B %= 0)/ 2);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A + B == 2);
  known_shpp.refine_with_congruence((A %= 0)/ 2);
  known_shpp.refine_with_congruence((B %= 0)/ 2);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// The rational congruence 2*A = 1 (mod 3) gives the points
// ..., -5/2, -1, 1/2, 2, 7/2, ... (BagnaraDHMZ05TR, Section 2.3).
// Inside (-2, 3) the extreme points are -1 and 2.  Shape-preserving
// reduction tightens the interval to those bounds and retains the grid.
bool
test05() {
  Variable A(0);
  SHPProduct shpp(1);
  shpp.refine_with_constraint(A > -2);
  shpp.refine_with_constraint(A < 3);
  shpp.refine_with_congruence((2*A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(A >= -1);
  known_poly.add_constraint(A <= 2);
  Grid known_grid(1);
  known_grid.add_congruence((2*A %= 1) / 3);

  // Compare the individual components with independent oracles, not
  // another product that would invoke the same reduction procedure.
#ifdef REVERSED_TESTS
  const Poly& poly = shpp.domain2();
  const Grid& grid = shpp.domain1();
#else
  const Poly& poly = shpp.domain1();
  const Grid& grid = shpp.domain2();
#endif
  print_constraints(poly, "*** reduced polyhedron ***");
  print_congruences(grid, "*** reduced grid ***");
  return shpp.OK() && poly == known_poly && grid == known_grid;
}

// Both components are nonempty, but no even integer lies strictly
// between 0 and 2.  Congruence reduction must empty both components.
bool
test06() {
  Variable A(0);
  Poly poly(2);
  poly.add_constraint(A > 0);
  poly.add_constraint(A < 2);
  Grid grid(2);
  grid.add_congruence((A %= 0) / 2);
  if (poly.is_empty() || grid.is_empty()) {
    return false;
  }

  SHPProduct shpp(2);
  shpp.refine_with_constraints(poly.constraints());
  shpp.refine_with_congruences(grid.congruences());
  return shpp.is_empty()
    && shpp.domain1().is_empty() && shpp.domain2().is_empty()
    && shpp.domain1().space_dimension() == 2
    && shpp.domain2().space_dimension() == 2 && shpp.OK();
}

// A nonconstant expression has no discrete frequency in the universe
// grid.  It cannot tighten this halfspace, so both components stay as is.
bool
test07() {
  Variable A(0);
  Variable B(1);
  Poly known_poly(2);
  known_poly.add_constraint(3*A - 2*B > 1);
  const Grid known_grid(2);

  SHPProduct shpp(2);
  shpp.refine_with_constraints(known_poly.constraints());
#ifdef REVERSED_TESTS
  const Poly& poly = shpp.domain2();
  const Grid& grid = shpp.domain1();
#else
  const Poly& poly = shpp.domain1();
  const Grid& grid = shpp.domain2();
#endif
  print_constraints(poly, "*** unchanged halfspace ***");
  print_congruences(grid, "*** unchanged universe grid ***");
  return poly == known_poly && grid == known_grid && shpp.OK();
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
END_MAIN
