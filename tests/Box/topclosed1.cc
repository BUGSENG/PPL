/* Test Box::is_topologically_closed().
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

namespace {

/* unbounded 2-dimensional box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
closed_halfspaces_form_topologically_closed_box() {
  Variable x(0);
  Variable y(1);

  TBox box(3);

  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/* bounded 5-dimensional box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
bounded_mixed_singleton_box_is_topologically_closed() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);

  box.add_constraint(A <= 5);
  box.add_constraint(A >= 3);
  box.add_constraint(B == 0);
  box.add_constraint(C <= 2);
  box.add_constraint(C >= 1);
  box.add_constraint(D == -7);
  box.add_constraint(E == 1);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/* 0-dimensional universe box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
zero_dimensional_universe_is_topologically_closed() {
  TBox box(0);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/* 2-dimensional empty box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
strict_contradiction_is_topologically_closed_empty_box() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 3);
  box.add_constraint(B <= -5);
  box.add_constraint(A >= 3);
  box.add_constraint(B > -5);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/* 2-dimensional empty box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
explicit_empty_box_is_topologically_closed() {
  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/* 2-dimensional universe box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
positive_dimensional_universe_is_topologically_closed() {
  TBox box(2);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/* 4-dimensional topologically open box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
strict_finite_endpoint_prevents_topological_closure() {
  Variable A(0);
  Variable B(1);
  Variable D(3);

  TBox box(4);
  box.add_constraint(A < 1);
  box.add_constraint(B <= 7);

  print_constraints(box, "*** box ***");

  bool ok = !box.is_topologically_closed();

  return ok;
}

/* 0-dimensional empty box */
/*!
  @verifies PPL-SPEC-000959
*/
bool
zero_dimensional_empty_box_is_topologically_closed() {

  TBox box(0, EMPTY);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
singleton_is_topologically_closed() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 0);
  box.add_constraint(B == 2);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
inconsistent_coordinate_bounds_are_topologically_closed() {
  Variable A(0);
  Variable B(1);

  TBox box(7);
  box.add_constraint(A <= 1);
  box.add_constraint(B == 2);
  box.add_constraint(A >= 6);

  print_constraints(box, "*** box ***");

  bool ok = box.is_topologically_closed();

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(closed_halfspaces_form_topologically_closed_box);
  DO_TEST(bounded_mixed_singleton_box_is_topologically_closed);
  DO_TEST(zero_dimensional_universe_is_topologically_closed);
  DO_TEST(strict_contradiction_is_topologically_closed_empty_box);
  DO_TEST(explicit_empty_box_is_topologically_closed);
  DO_TEST(positive_dimensional_universe_is_topologically_closed);
  DO_TEST(strict_finite_endpoint_prevents_topological_closure);
  DO_TEST(zero_dimensional_empty_box_is_topologically_closed);
  DO_TEST(singleton_is_topologically_closed);
  DO_TEST(inconsistent_coordinate_bounds_are_topologically_closed);
END_MAIN


