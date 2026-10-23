/* Test BD_Shape::operator==().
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

/*! @verifies PPL-SPEC-001066 */
bool
different_dimensions_are_unequal() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBD_Shape bds1(3);
  TBD_Shape bds2(2);

  bds1.add_constraint(x <= 3);
  bds1.add_constraint(x - y <= 4);

  bds2.add_constraint(x - y <= 5);
  bds2.add_constraint(-y <= -2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool known_result = false;
  bool ok = ((bds1 == bds2) == known_result);

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
empty_zero_dimensional_shape_differs_from_universe() {
  TBD_Shape bds1(0, EMPTY);
  TBD_Shape bds2(0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool known_result = false;
  bool ok = ((bds1 == bds2) == known_result);

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
zero_dimensional_universe_differs_from_empty_shape() {
  TBD_Shape bds1(0);
  TBD_Shape bds2(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool known_result = false;
  bool ok = ((bds1 == bds2) == known_result);

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
negative_cycle_differs_from_feasible_strip() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A - B <= 1);
  bds1.add_constraint(B - A <= -2);

  TBD_Shape bds2(2);
  bds2.add_constraint(A - B <= 1);
  bds2.add_constraint(B - A <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool known_result = false;
  bool ok = ((bds1 == bds2) == known_result);

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
feasible_strip_differs_from_negative_cycle() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A - B <= 1);
  bds1.add_constraint(B - A <= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(A - B <= 1);
  bds2.add_constraint(B - A <= -2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool known_result = false;
  bool ok = ((bds1 == bds2) == known_result);

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(different_dimensions_are_unequal);
  DO_TEST(empty_zero_dimensional_shape_differs_from_universe);
  DO_TEST(zero_dimensional_universe_differs_from_empty_shape);
  DO_TEST(negative_cycle_differs_from_feasible_strip);
  DO_TEST(feasible_strip_differs_from_negative_cycle);
END_MAIN
