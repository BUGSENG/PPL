/* Test Polyhedron::bounds_from_below() and Polyhedron::bounds_from_above().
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

  C_Polyhedron ph1;
  C_Polyhedron ph2(2, EMPTY);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  bool ok = ph1.bounds_from_above(Linear_Expression(3))
    && ph2.bounds_from_below(A);

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 1);
  ph.add_constraint(B >= 1);

  print_constraints(ph, "*** ph ***");

  bool ok = !ph.bounds_from_above(A + B) && ph.bounds_from_below(A + B);

  return ok;
}

// On this affine line A - B is constantly 1/6, while A + B varies
// without either bound.  Query the generator representation first.
bool
affine_line_bounds() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(3*A + 2*B, 6));
  gs.insert(line(A + B));
  C_Polyhedron ph(gs);

  const bool bounds = ph.bounds_from_above(A - B)
    && ph.bounds_from_below(A - B)
    && !ph.bounds_from_above(A + B)
    && !ph.bounds_from_below(A + B)
    && ph.bounds_from_above(Linear_Expression(3))
    && ph.bounds_from_below(Linear_Expression(3));

  C_Polyhedron known_result(2);
  known_result.add_constraint(6*A - 6*B == 1);
  const bool ok = bounds && ph == known_result && ph.OK();
  print_generators(ph, "*** affine line bounds ***");
  return ok;
}

// The ray starts at (-1/3, 2/3) and has direction (1, 2).
// A + B increases along it; 2*A - B is constantly -4/3.
bool
single_ray_bounds() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(-A + 2*B, 3));
  gs.insert(ray(A + 2*B));
  C_Polyhedron ph(gs);

  const bool bounds = ph.bounds_from_above(2*A - B + 13)
    && ph.bounds_from_below(2*A - B + 13)
    && !ph.bounds_from_above(A + B)
    && ph.bounds_from_below(A + B)
    && ph.bounds_from_above(-A - B)
    && !ph.bounds_from_below(-A - B);

  C_Polyhedron known_result(2);
  known_result.add_constraint(3*A >= -1);
  known_result.add_constraint(6*A - 3*B == -4);
  const bool ok = bounds && ph == known_result && ph.OK();
  print_generators(ph, "*** single ray bounds ***");
  return ok;
}

// Independent directions (1, 0) and (0, -1) generate the quadrant
// A >= -2/5, B <= 3/5.  Their effects on A + B have opposite signs.
bool
opposed_ray_bounds() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(-2*A + 3*B, 5));
  gs.insert(ray(A));
  gs.insert(ray(-B));
  C_Polyhedron ph(gs);

  const bool bounds = !ph.bounds_from_above(A)
    && ph.bounds_from_below(A)
    && ph.bounds_from_above(B)
    && !ph.bounds_from_below(B)
    && !ph.bounds_from_above(A + B)
    && !ph.bounds_from_below(A + B)
    && !ph.bounds_from_above(A - B)
    && ph.bounds_from_below(A - B)
    && ph.bounds_from_above(B - A)
    && !ph.bounds_from_below(B - A);

  C_Polyhedron known_result(2);
  known_result.add_constraint(5*A >= -2);
  known_result.add_constraint(5*B <= 3);
  const bool ok = bounds && ph == known_result && ph.OK();
  print_generators(ph, "*** opposed ray bounds ***");
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(affine_line_bounds);
  DO_TEST(single_ray_bounds);
  DO_TEST(opposed_ray_bounds);
END_MAIN
