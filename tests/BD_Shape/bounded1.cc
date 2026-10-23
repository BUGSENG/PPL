/* Test BD_Shape::is_bounded().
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

/*! @verifies PPL-SPEC-001065 */
bool
unary_halfspace_is_unbounded() {
  Variable x(0);

  // This is a non-bounded BDS.
  TBD_Shape bds(2);
  bds.add_constraint(x >= 0);

  print_constraints(bds, "*** bds ***");

  return !bds.is_bounded();
}

/*! @verifies PPL-SPEC-001065 */
bool
square_is_bounded() {
  Variable x(0);
  Variable y(1);

  // This is a bounded BDS (it is a square);
  TBD_Shape bds(2);
  bds.add_constraint(x >= 2);
  bds.add_constraint(y >= 2);
  bds.add_constraint(x <= 4);
  bds.add_constraint(y <= 4);

  print_constraints(bds, "*** bds ***");

  return bds.is_bounded();
}

/*! @verifies PPL-SPEC-001065 */
bool
zero_dimensional_universe_is_bounded() {
  // This is a universal, zero-dimensional BDS.
  TBD_Shape bds;

  print_constraints(bds, "*** bds ***");

  return bds.is_bounded();
}

/*! @verifies PPL-SPEC-001065 */
bool
inconsistent_zero_dimensional_shape_is_bounded() {
  // This is an empty, zero-dimensional BDS.
  TBD_Shape bds;
  bds.add_constraint(Linear_Expression(-3) >= 0);

  print_constraints(bds, "*** bds ***");

  return bds.is_bounded();
}

/*! @verifies PPL-SPEC-001065 */
bool
empty_shape_is_bounded() {
  // This is an empty BDS.
  TBD_Shape bds(4, EMPTY);

  print_constraints(bds, "*** bds ***");

  return bds.is_bounded();
}

} // namespace

BEGIN_MAIN
  DO_TEST(unary_halfspace_is_unbounded);
  DO_TEST(square_is_bounded);
  DO_TEST(zero_dimensional_universe_is_bounded);
  DO_TEST(inconsistent_zero_dimensional_shape_is_bounded);
  DO_TEST(empty_shape_is_bounded);
END_MAIN
