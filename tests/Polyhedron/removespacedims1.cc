/* Removing space dimensions from a polyhedron.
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
#include <initializer_list>

namespace {

/*!
 * @verifies PPL-SPEC-001356
 */
bool
remove_selected_coordinates_from_singleton() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);
  Generator_System gs;
  gs.insert(point(0*x + y +0*z + 2*w));
  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(y);
  to_be_removed.insert(z);
  ph.remove_space_dimensions(to_be_removed);

  Generator_System known_result_gs;
  known_result_gs.insert(point(0*x +2*y));
  C_Polyhedron known_result(known_result_gs);

  bool ok = (known_result == ph);

  print_generators(ph, "*** ph ***");
  print_generators(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
remove_alternating_coordinates_from_high_dimensional_singleton() {
  Generator_System gs;

  // Creating 10 points.
  for (int i = 0; i < 10; i++) {
    Linear_Expression e;
    for (int j = 0; j < 10; j++)
      e += (10*i + j) * Variable(j);
    gs.insert(point(e));
  }

  C_Polyhedron ph(gs);

  print_generators(ph, "*** before ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(Variable(0));
  to_be_removed.insert(Variable(5));
  to_be_removed.insert(Variable(3));
  to_be_removed.insert(Variable(4));
  to_be_removed.insert(Variable(8));

  ph.remove_space_dimensions(to_be_removed);

  // Useless, but much clearer.
  gs.clear();

  Variable a(0);
  Variable b(1);
  Variable c(2);
  Variable d(3);
  Variable e(4);

  Linear_Expression expr01 = (1*a + 2*b + 6*c + 7*d + 9*e);
  Linear_Expression expr10 = 10 * (a + b + c + d + e);

  for (int i = 0; i < 10; i++) {
    Linear_Expression expr = i * expr10 + expr01;
    gs.insert(point(expr));
  }

  C_Polyhedron known_result(gs);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ***");
  print_generators(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
removing_coordinates_preserves_empty() {
  Variable y(1);
  Variable z(2);
  Variable w(6);

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(y);
  to_be_removed.insert(z);
  to_be_removed.insert(w);

  // A 10-dim space, empty polyhedron.
  C_Polyhedron ph(10, EMPTY);
  ph.remove_space_dimensions(to_be_removed);

  // A 7-dim space, empty polyhedron.
  C_Polyhedron known_result(7, EMPTY);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
truncate_singleton_suffix() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Generator_System gs;
  gs.insert(point(x + y + 2*z - w));

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  ph.remove_higher_space_dimensions(2);

  Generator_System gs_known_result;
  gs_known_result.insert(point(x + y));
  C_Polyhedron known_result(gs_known_result);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after remove_higher_space_dimensions(2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
truncate_empty_to_zero_dimensions() {
  C_Polyhedron ph(4, EMPTY);

  print_constraints(ph, "*** ph ***");

  ph.remove_higher_space_dimensions(0);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph after remove_higher_space_dimensions(0) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
remove_all_coordinates_by_both_public_methods() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  C_Polyhedron ph1(3);
  ph1.add_constraint(x >= 3);
  ph1.add_constraint(x - y >= 0);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2 = ph1;

  print_constraints(ph2, "*** ph2 ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(y);
  to_be_removed.insert(z);
  to_be_removed.insert(x);

  ph1.remove_space_dimensions(to_be_removed);
  ph2.remove_higher_space_dimensions(0);

  bool ok = (ph1 == ph2);

  print_generators(ph1, "*** ph1 after remove_space_dimensions ***");
  print_generators(ph2, "*** ph2 after remove_higher_space_dimensions ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
empty_coordinate_removal_preserves_ray() {
  Variable A(0);
  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A));
  C_Polyhedron ph(gs);
  ph.add_constraint(A >= 2);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;

  ph.remove_space_dimensions(to_be_removed);

  bool ok = (ph == known_result);

  print_constraints(ph,
                    "*** after ph.remove_space_dimensions(to_be_removed) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
unchanged_higher_dimension_limit_is_noop() {
  Variable A(0);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 3);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  ph.remove_higher_space_dimensions(2);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.remove_higher_space_dimensions(2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
truncate_rational_singleton_preserves_divisor() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(2*A + B, 4));

  print_constraints(ph, "*** ph ***");

  ph.remove_higher_space_dimensions(1);

  C_Polyhedron known_result(1, EMPTY);
  known_result.add_generator(point(A, 2));

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.remove_higher_space_dimensions(1) ***");

  return ok;
}


/*!
 * @verifies PPL-SPEC-001356
 */
bool
projection_nonsuffix_equalities_and_free_coordinate() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  C_Polyhedron actual(5), expected(3);
  actual.add_constraint(A-C == 1);
  actual.add_constraint(B == 2*C);
  actual.add_constraint(D+E == C);
  actual.add_constraint(C >= -1);
  actual.add_constraint(C <= 3);
  actual.minimized_constraints();
  actual.minimized_generators();
  Variables_Set removed(A);
  removed.insert(D);
  actual.remove_space_dimensions(removed);
  // Old B,C,E survive. Old A,D can always be reconstructed as C+1,C-E.
  expected.add_constraint(A == 2*B);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 3);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
projection_pending_constraint_affine_chain() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron actual(3), expected(2);
  actual.add_constraint(A-B == 1);
  actual.add_constraint(B-C == 2);
  actual.add_constraint(C >= 0);
  actual.add_constraint(C <= 3);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_constraint(A <= 4);
  actual.remove_space_dimensions(Variables_Set(B));
  expected.add_constraint(A-B == 3);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 1);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
projection_pending_generator_cone_and_line() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(C));
  gs.insert(ray(A+B));
  gs.insert(ray(D-C));
  gs.insert(line(B-D));
  C_Polyhedron actual(gs), expected(2);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_generator(point(2*C));
  Variables_Set removed(A);
  removed.insert(D);
  actual.remove_space_dimensions(removed);
  // Rays project to +oldB and -oldC; the line projects to oldB.
  // The two retained coordinates are therefore oldB free, oldC<=2.
  expected.add_constraint(B <= 2);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
projection_pending_contradiction_remains_empty() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(4), expected(2, EMPTY);
  actual.add_constraint(A-B == 0);
  actual.add_constraint(C-D == 1);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_constraint(A-B == 1);
  Variables_Set removed(A);
  removed.insert(C);
  actual.remove_space_dimensions(removed);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
projection_strict_polyhedron_to_zero_dimensions() {
  const Variable A(0), B(1);
  NNC_Polyhedron nonempty(2), empty(2);
  nonempty.add_constraint(A > 0);
  nonempty.add_constraint(A < 1);
  nonempty.add_constraint(B-A == 2);
  empty = nonempty;
  nonempty.minimized_generators();
  empty.minimized_constraints();
  empty.minimized_generators();
  empty.add_constraint(A >= 2);
  const Variables_Set all(A, B);
  nonempty.remove_space_dimensions(all);
  empty.remove_space_dimensions(all);
  return nonempty == NNC_Polyhedron(0, UNIVERSE)
    && empty == NNC_Polyhedron(0, EMPTY) && nonempty.OK() && empty.OK();
}

/*!
 * @verifies PPL-SPEC-001356
 */
bool
projection_compacts_cached_fixed_coordinates() {
  bool ok = true;
  for (dimension_type dimension : {31u, 32u, 33u, 63u, 64u, 65u}) {
    C_Polyhedron actual(dimension);
    Variables_Set removed;
    dimension_type retained = 0;
    for (dimension_type i = 0; i < dimension; ++i) {
      actual.add_constraint(3*Variable(i) == static_cast<int>(i % 5)-2);
      if (i % 3 == 0) {
        ++retained;
      }
      else {
        removed.insert(Variable(i));
      }
    }
    actual.minimized_constraints();
    actual.minimized_generators();
    actual.remove_space_dimensions(removed);
    C_Polyhedron expected(retained);
    dimension_type destination = 0;
    for (dimension_type i = 0; i < dimension; i += 3) {
      expected.add_constraint(3*Variable(destination++)
                              == static_cast<int>(i % 5)-2);
    }
    // Projection retains precisely the selected rational singleton coordinates.
    ok = actual == expected && actual.OK() && ok;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(remove_selected_coordinates_from_singleton);
#ifdef DERIVED_TEST
  DO_TEST_F8A(remove_alternating_coordinates_from_high_dimensional_singleton);
#else
  DO_TEST_F8(remove_alternating_coordinates_from_high_dimensional_singleton);
#endif // !defined(DERIVED_TEST)
  DO_TEST(removing_coordinates_preserves_empty);
  DO_TEST(truncate_singleton_suffix);
  DO_TEST(truncate_empty_to_zero_dimensions);
  DO_TEST(remove_all_coordinates_by_both_public_methods);
  DO_TEST(empty_coordinate_removal_preserves_ray);
  DO_TEST(unchanged_higher_dimension_limit_is_noop);
  DO_TEST(truncate_rational_singleton_preserves_divisor);
  DO_TEST(projection_nonsuffix_equalities_and_free_coordinate);
  DO_TEST(projection_pending_constraint_affine_chain);
  DO_TEST(projection_pending_generator_cone_and_line);
  DO_TEST(projection_pending_contradiction_remains_empty);
  DO_TEST(projection_strict_polyhedron_to_zero_dimensions);
  DO_TEST(projection_compacts_cached_fixed_coordinates);
END_MAIN
