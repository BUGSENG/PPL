/* Test Polyhedron::add_generator().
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
horizontal_ray_removes_redundant_vertices() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(A + 2*B));
  gs.insert(point(A + B));
  gs.insert(point(2*A + 2*B));
  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  ph.add_generator(ray(A));

  Generator_System known_gs;
  known_gs.insert(point());
  known_gs.insert(point(A + 2*B));
  known_gs.insert(ray(A));
  C_Polyhedron known_result(known_gs);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.add_generator(ray(A)) ***");

  return ok;
}

bool
empty_generator_system_retains_space_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph_empty(2, EMPTY);
  Generator_System gs1 = ph_empty.generators();
  assert(gs1.space_dimension() == ph_empty.space_dimension());

  gs1.insert(point());
  gs1.insert(ray(A));
  C_Polyhedron ph1(gs1);

  print_generators(ph1, "*** ph1 ***");

  C_Polyhedron known_result1(2);
  known_result1.add_constraint(A >= 0);
  known_result1.add_constraint(B == 0);

  Generator_System gs2 = ph_empty.generators();
  assert(gs2.space_dimension() == ph_empty.space_dimension());

  gs2.insert(point(C));
  gs2.insert(line(C));
  gs2.insert(ray(A));
  C_Polyhedron ph2(gs2);

  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron known_result2(3);
  known_result2.add_constraint(A >= 0);
  known_result2.add_constraint(B == 0);

  bool ok = (ph1 == known_result1 && ph2 == known_result2);

  return ok;
}

bool
origin_makes_zero_dimensional_empty_universal() {
  C_Polyhedron ph(0, EMPTY);
  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(0, UNIVERSE);
  print_constraints(known_result, "*** known_result ***");

  ph.add_generator(point());

  bool ok = (ph == known_result);
  print_constraints(ph, "*** ph.add_generator(point()) ***");

  return ok;
}


bool
add_nnc_generator(C_Polyhedron& target, const NNC_Polyhedron& donor,
                  Generator::Type kind) {
  const Generator_System& generators = donor.minimized_generators();
  for (Generator_System::const_iterator i = generators.begin(),
         end = generators.end(); i != end; ++i) {
    if (i->type() == kind) {
      target.add_generator(*i);
      return true;
    }
  }
  return false;
}

bool
import_rational_nnc_point_into_closed_segment() {
  const Variable A(0), B(1);
  NNC_Polyhedron donor(2);
  donor.add_constraint(3*A == 1);
  donor.add_constraint(B == 0);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  const bool added = add_nnc_generator(ph, donor, Generator::POINT);

  // Import the included point (1/3,0), preserving its rational divisor.
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(3*A <= 1);
  expected.add_constraint(B == 0);
  const bool ok = added && ph == expected && ph.OK();
  print_constraints(ph, "*** imported NNC point extends pending segment ***");
  return ok;
}

bool
import_nnc_diagonal_line() {
  const Variable A(0), B(1);
  NNC_Polyhedron donor(2);
  donor.add_constraint(A == B);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  const bool added = add_nnc_generator(ph, donor, Generator::LINE);

  // Either orientation of the diagonal line spans exactly A == B.
  C_Polyhedron expected(2);
  expected.add_constraint(A == B);
  const bool ok = added && ph == expected && ph.OK();
  print_constraints(ph, "*** imported NNC line spans pending diagonal ***");
  return ok;
}

bool
import_nnc_vertical_ray_after_horizontal_line() {
  const Variable A(0), B(1);
  NNC_Polyhedron donor(2);
  donor.add_constraint(A == 0);
  donor.add_constraint(B >= 0);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  ph.add_generator(line(A));
  (void) ph.minimized_generators();
  const bool added = add_nnc_generator(ph, donor, Generator::RAY);

  // A full horizontal line and the positive vertical ray give B >= 0.
  C_Polyhedron expected(2);
  expected.add_constraint(B >= 0);
  const bool ok = added && ph == expected && ph.OK();
  print_constraints(ph, "*** imported NNC ray extends pending half-plane ***");
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(horizontal_ray_removes_redundant_vertices);
  DO_TEST(empty_generator_system_retains_space_dimension);
  DO_TEST(origin_makes_zero_dimensional_empty_universal);
  DO_TEST(import_rational_nnc_point_into_closed_segment);
  DO_TEST(import_nnc_diagonal_line);
  DO_TEST(import_nnc_vertical_ray_after_horizontal_line);
END_MAIN
