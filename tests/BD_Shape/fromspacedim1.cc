/* Test BD_Shape::BD_Shape(dimension_type, Degenerate_Element).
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

/*! @verifies PPL-SPEC-001057 */
bool
construct_zero_dimensional_empty_shape() {
  TBD_Shape bds(0, EMPTY);

  bool ok = (bds.OK() && bds.is_empty() && bds.space_dimension() == 0);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001057 */
bool
construct_zero_dimensional_universe() {
  TBD_Shape bds(0, UNIVERSE);

  bool ok = (bds.OK() && bds.is_universe() && bds.space_dimension() == 0);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001057 */
bool
construct_positive_dimensional_empty_shape() {
  TBD_Shape bds(4, EMPTY);

  bool ok = (bds.OK() && bds.is_empty() && bds.space_dimension() == 4);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001057 */
bool
construct_positive_dimensional_universe() {
  TBD_Shape bds(4, UNIVERSE);

  bool ok = (bds.OK() && bds.is_universe() && bds.space_dimension() == 4);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001057 */
bool
contradictory_bounds_preserve_ambient_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(4);
  bds.add_constraint(A <= -1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(B >= 0);
  bds.add_constraint(C <= 2);
  bds.add_constraint(C >= 1);

  bool ok = (bds.OK() && bds.is_empty() && bds.space_dimension() == 4);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001057 */
bool
bounded_rectangle_preserves_ambient_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= 1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(B >= 0);
  bds.add_constraint(C <= 2);
  bds.add_constraint(C >= 1);

  bool ok = (bds.OK() && bds.space_dimension() == 3);

  print_constraints(bds, "*** bds ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(construct_zero_dimensional_empty_shape);
  DO_TEST(construct_zero_dimensional_universe);
  DO_TEST(construct_positive_dimensional_empty_shape);
  DO_TEST(construct_positive_dimensional_universe);
  DO_TEST(contradictory_bounds_preserve_ambient_dimension);
  DO_TEST(bounded_rectangle_preserves_ambient_dimension);
END_MAIN
