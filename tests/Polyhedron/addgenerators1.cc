/* Test Polyhedron::add_generators().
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
 * @verifies PPL-SPEC-001340
 */
bool
add_origin_to_line_and_vertex_strip() {
  Variable x(0);
  Variable y(1);

  Generator_System gs1;
  gs1.insert(point(x));
  gs1.insert(point(y));
  gs1.insert(line(x));
  C_Polyhedron ph1(gs1);

  print_generators(ph1, "*** before ***");

  Generator_System gs2;
  gs2.insert(point());

  ph1.add_generators(gs2);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point());
  known_result.add_generator(point(y));
  known_result.add_generator(line(x));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
populate_empty_with_origin_and_line() {
  Variable x(0);

  C_Polyhedron ph1(2, EMPTY);

  print_generators(ph1, "*** before ***");

  Generator_System gs;
  gs.insert(point());
  gs.insert(line(x));

  ph1.add_generators(gs);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point());
  known_result.add_generator(line(x));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
zero_dimensional_origin_is_idempotent() {
  C_Polyhedron ph;
  ph.add_generator(point());

  print_generators(ph, "*** ph ***");

  Generator_System gs;
  gs.insert(point());

  print_generators(gs, "*** gs ***");

  ph.add_generators(gs);

  C_Polyhedron known_result;

  bool ok = (ph == known_result);

  print_generators(ph, "*** after add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
generators_revive_inconsistent_axis_bounds() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(x >= 1);
  ph.add_constraint(x <= 0);

  print_constraints(ph, "*** ph ***");

  Generator_System gs;
  gs.insert(ray(x));
  gs.insert(point());

  print_generators(gs, "*** gs ***");

  ph.add_generators(gs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(y == 0);
  known_result.add_constraint(x >= 0);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
generators_revive_empty_as_diagonal_ray() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(x >= 0);
  ph.add_constraint(x <= -1);

  print_constraints(ph, "*** ph ***");

  Generator_System gs;
  gs.insert(ray(x + y));
  gs.insert(point());

  print_generators(gs, "*** gs ***");

  ph.add_generators(gs);

  Generator_System gs_known_result;
  gs_known_result.insert(point());
  gs_known_result.insert(ray(x + y));
  C_Polyhedron known_result(gs_known_result);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
combine_horizontal_and_diagonal_rays() {
  Variable x(0);
  Variable y(1);

  Generator_System gs1;
  gs1.insert(ray(x + y));
  gs1.insert(point());

  C_Polyhedron ph(gs1);

  print_generators(ph, "*** ph ***");

  Generator_System gs2;
  gs2.insert(ray(x));
  gs2.insert(point());

  print_generators(gs2, "*** gs2 ***");

  ph.add_generators(gs2);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point());
  known_result.add_generator(ray(x));
  known_result.add_generator(ray(x + y));

  bool ok = (ph == known_result);

  print_generators(ph, "*** after add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
empty_generator_system_preserves_halfspace() {
  Variable A(0);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 3);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  Generator_System gs;
  ph.add_generators(gs);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph .add_generators(gs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
origin_revives_zero_dimensional_empty() {
  C_Polyhedron ph(0, EMPTY);

  print_generators(ph, "*** ph ***");

  Generator_System gs;
  gs.insert(point());

  print_generators(gs, "*** gs ***");

  ph.add_generators(gs);

  C_Polyhedron known_result;

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.add_generators(gs); ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
copied_pending_constraints_accept_same_generators() {
  Variable A(0);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 0);
  C_Polyhedron copy_ph(ph);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(-A));
  Generator_System gs2(gs1);

  ph.add_generators(gs1);
  copy_ph.add_generators(gs2);

  bool ok = (ph == copy_ph);

  print_generators(ph, "*** after ph.add_generators(gs1) ***");
  print_generators(copy_ph, "*** after copy_ph.add_generators(gs2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
copied_pending_lines_accept_same_generator_system() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(line(A + B));
  C_Polyhedron copy_ph1 = ph1;

  C_Polyhedron ph2(2, EMPTY);
  ph2.add_generator(point());
  ph2.constraints();
  ph2.add_generator(ray(A));
  ph2.add_generator(ray(B));

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  Generator_System gs1 = ph2.generators();
  Generator_System gs2 = ph2.generators();

  ph1.add_generators(gs1);
  copy_ph1.add_generators(gs2);

  bool ok = (ph1 == copy_ph1);

  print_generators(ph1, "*** after add_generators ***");
  print_generators(copy_ph1, "*** after add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
origin_revives_one_dimensional_empty() {
  C_Polyhedron ph(1, EMPTY);
  Generator_System gs(point());

  print_generators(gs, "*** gs ***");

  ph.add_generators(gs);

  C_Polyhedron known_result(1, EMPTY);
  known_result.add_generator(point());

  bool ok = (ph == known_result);

  print_generators(ph, "*** add_generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
singleton_system_revives_zero_dimensional_empty() {
  C_Polyhedron ph(0, EMPTY);
  print_constraints(ph, "*** ph ***");

  Generator_System gs(point());
  print_generators(gs, "*** gs ***");

  C_Polyhedron known_result(0, UNIVERSE);

  ph.add_generators(gs);

  bool ok = (ph == known_result);
  print_constraints(ph, "*** ph.add_generators(gs) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(add_origin_to_line_and_vertex_strip);
  DO_TEST(populate_empty_with_origin_and_line);
  DO_TEST(zero_dimensional_origin_is_idempotent);
  DO_TEST(generators_revive_inconsistent_axis_bounds);
  DO_TEST(generators_revive_empty_as_diagonal_ray);
  DO_TEST(combine_horizontal_and_diagonal_rays);
  DO_TEST(empty_generator_system_preserves_halfspace);
  DO_TEST(origin_revives_zero_dimensional_empty);
  DO_TEST(copied_pending_constraints_accept_same_generators);
  DO_TEST(copied_pending_lines_accept_same_generator_system);
  DO_TEST(origin_revives_one_dimensional_empty);
  DO_TEST(singleton_system_revives_zero_dimensional_empty);
END_MAIN
