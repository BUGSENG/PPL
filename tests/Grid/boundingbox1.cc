/* Test Grid::Grid(const Box<Interval>&).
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

// This constructor is also tested via coveringbox2.cc.

#include "ppl_test.hh"

namespace {

// Universe box.
bool
universe_box_has_universe_grid_hull() {
  Rational_Box box(2);

  Grid gr(box);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// A 2D box which is a line parallel to the x axis.
bool
box_with_fixed_coordinate_has_line_grid_hull() {
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(3*B == 2);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_congruence(3*B == 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// A 2D box that is a point, with divisors.
bool
rational_box_singleton_has_point_grid_hull() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(3*A == -2);
  box.add_constraint(B == -10);

  Grid gr(box);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-2*A - 30*B, 3));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// A 3D box which is a 2D plane.
bool
box_with_fixed_height_has_plane_grid_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Rational_Box box(3);
  box.add_constraint(5*C == 15);

  Grid gr(box);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*C));
  known_gr.add_grid_generator(grid_line(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// Zero-dimensional box.
bool
zero_dimensional_box_has_zero_dimensional_grid_hull() {
  Rational_Box box(0);

  Grid gr(box);

  Grid known_gr;

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Empty box in 2D.
bool
empty_box_has_empty_grid_hull() {
  Rational_Box box(2);
  box.set_empty();

  Grid gr(box);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// A 4D box containing a single 3D space.
bool
box_with_fixed_fourth_coordinate_has_hyperplane_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Rational_Box box(4);
  box.add_constraint(D == 4);

  Grid gr(box);

  Grid known_gr(4);
  known_gr.add_constraint(D == 4);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Unit square.
bool
unit_square_has_universe_grid_hull() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 1);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 1);

  Grid gr(box);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Simple box with divisor and an interval bounded only from below.
bool
lower_bounded_box_retains_only_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(2*B == 1);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_congruence(2*B == 1);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Box with a dimension bounded only from above.
bool
upper_bounded_box_retains_only_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A <= 3);
  box.add_constraint(2*B == 1);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_congruence(2*B == 1);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// A box having a dimension with an open bound, where
// the open bound makes the box empty.
bool
inconsistent_open_box_has_empty_grid_hull() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A == 3);
  box.add_constraint(2*B > 1);
  box.add_constraint(2*B <= 0);

  Grid gr(box);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Zero-dimensional empty box.
bool
empty_zero_dimensional_box_has_empty_grid_hull() {
  Rational_Box box(0);
  box.set_empty();

  Grid gr(box);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// A box from a higher dimension.
bool
rational_six_dimensional_box_retains_its_free_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);

  Rational_Box box(6);
  box.add_constraint(3*A == -2);
  box.add_constraint(4*B == -11);
  box.add_constraint(3*D == 18);
  box.add_constraint(7*E == 15);
  box.add_constraint(7*F == -15);

  Grid gr(box);

  Grid known_gr(6, EMPTY);
  known_gr.add_grid_generator(grid_point(-56*A - 231*B + 504*D + 180*E - 180*F, 84));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(box) ***");

  return ok;
}

// A box having a dimension with an open bound, where
// the open bound does not make the box empty.
bool
nonempty_open_box_retains_only_coordinate_equality() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A == 3);
  box.add_constraint(2*B > 1);
  box.add_constraint(B >= 1);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_congruence(7*A == 3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(universe_box_has_universe_grid_hull);
  DO_TEST(box_with_fixed_coordinate_has_line_grid_hull);
  DO_TEST(rational_box_singleton_has_point_grid_hull);
  DO_TEST(box_with_fixed_height_has_plane_grid_hull);
  DO_TEST(zero_dimensional_box_has_zero_dimensional_grid_hull);
  DO_TEST(empty_box_has_empty_grid_hull);
  DO_TEST(box_with_fixed_fourth_coordinate_has_hyperplane_hull);
  DO_TEST(unit_square_has_universe_grid_hull);
  DO_TEST(lower_bounded_box_retains_only_fixed_coordinate);
  DO_TEST(upper_bounded_box_retains_only_fixed_coordinate);
  DO_TEST(inconsistent_open_box_has_empty_grid_hull);
  DO_TEST(empty_zero_dimensional_box_has_empty_grid_hull);
  DO_TEST_F8(rational_six_dimensional_box_retains_its_free_axis);
  DO_TEST(nonempty_open_box_retains_only_coordinate_equality);
END_MAIN
