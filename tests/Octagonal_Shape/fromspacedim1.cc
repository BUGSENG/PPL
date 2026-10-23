/* Test Octagonal_Shape::Octagonal_Shape(dimension_type, Degenerate_Element).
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

/*!
    @verifies PPL-SPEC-001147
*/
bool
construct_zero_dimensional_empty_octagon() {
  TOctagonal_Shape oc(0, EMPTY);

  bool ok = (oc.OK() && oc.is_empty() && oc.space_dimension() == 0);

  print_constraints(oc, "*** oc ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001147
*/
bool
construct_zero_dimensional_universe() {
  TOctagonal_Shape oc(0, UNIVERSE);

  bool ok = (oc.OK() && oc.is_universe() && oc.space_dimension() == 0);

  print_constraints(oc, "*** oc ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001147
*/
bool
construct_positive_dimensional_empty_octagon() {
  TOctagonal_Shape oc(4, EMPTY);

  bool ok = (oc.OK() && oc.is_empty() && oc.space_dimension() == 4);

  print_constraints(oc, "*** oc ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001147
*/
bool
construct_positive_dimensional_universe() {
  TOctagonal_Shape oc(4, UNIVERSE);

  bool ok = (oc.OK() && oc.is_universe() && oc.space_dimension() == 4);

  print_constraints(oc, "*** oc ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
contradictory_bounds_preserve_ambient_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(4);
  oc.add_constraint(A <= -1);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B <= 1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C <= 2);
  oc.add_constraint(C >= 1);

  bool ok = (oc.OK() && oc.is_empty() && oc.space_dimension() == 4);

  print_constraints(oc, "*** oc ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
bounded_box_preserves_ambient_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= 1);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B <= 1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C <= 2);
  oc.add_constraint(C >= 1);

  bool ok = (oc.OK() && oc.space_dimension() == 3);

  print_constraints(oc, "*** oc ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(construct_zero_dimensional_empty_octagon);
  DO_TEST(construct_zero_dimensional_universe);
  DO_TEST(construct_positive_dimensional_empty_octagon);
  DO_TEST(construct_positive_dimensional_universe);
  DO_TEST(contradictory_bounds_preserve_ambient_dimension);
  DO_TEST(bounded_box_preserves_ambient_dimension);
END_MAIN
