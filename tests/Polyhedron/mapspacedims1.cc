/* Test Polyhedron::map_space_dimensions().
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
 * @verifies PPL-SPEC-001357
 */
bool
empty_dimension_map_projects_universe_to_zero() {
  Partial_Function function;

  C_Polyhedron ph1(3);

  print_function(function, "*** function ***");
  print_constraints(ph1, "*** ph1 ***");

  ph1.map_space_dimensions(function);

  C_Polyhedron known_result;

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.map_space_dimensions(function) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
empty_dimension_map_projects_empty_to_zero() {
  Partial_Function function;

  C_Polyhedron ph1(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(ph1, "*** ph1 ***");

  ph1.map_space_dimensions(function);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.map_space_dimensions(function) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
permute_generator_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Partial_Function function;
  function.insert(0, 2);
  function.insert(2, 0);
  function.insert(1, 1);

  Generator_System gs;
  gs.insert(point(2*C));
  gs.insert(line(A + B));
  gs.insert(ray(A + C));

  C_Polyhedron ph1(gs);

  print_function(function, "*** function ***");
  print_generators(ph1, "*** ph1 ***");

  ph1.map_space_dimensions(function);

  Generator_System known_gs;
  known_gs.insert(point(2*A));
  known_gs.insert(line(C + B));
  known_gs.insert(ray(C + A));
  C_Polyhedron known_result(known_gs);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.map_space_dimensions(function) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
project_and_permute_rays() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(2, 0);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A + B));
  gs.insert(ray(A - C));

  C_Polyhedron ph1(gs);

  print_function(function, "*** function ***");
  print_generators(ph1, "*** ph1 ***");

  ph1.map_space_dimensions(function);

  Generator_System known_gs;
  known_gs.insert(point());
  known_gs.insert(ray(B));
  known_gs.insert(ray(B - A));
  C_Polyhedron known_result(known_gs);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.map_space_dimensions(function) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
identity_dimension_map_preserves_square() {
  Variable A(0);
  Variable B(1);

  Partial_Function function;
  function.insert(0, 0);
  function.insert(1, 1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(A));
  gs.insert(point(B));
  gs.insert(point(A + B));

  C_Polyhedron ph1(gs);
  C_Polyhedron known_result(ph1);

  print_function(function, "*** function ***");
  print_generators(ph1, "*** ph1 ***");

  ph1.map_space_dimensions(function);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.map_space_dimensions(function) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
partial_swap_map_preserves_empty() {
  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  C_Polyhedron ph1(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(ph1, "*** ph1 ***");

  ph1.map_space_dimensions(function);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.map_space_dimensions(function) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
rotate_constraint_and_generator_representations_roundtrip() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Partial_Function rotate_right;
  rotate_right.insert(0, 1);
  rotate_right.insert(1, 2);
  rotate_right.insert(2, 0);

  Partial_Function rotate_left;
  rotate_left.insert(0, 2);
  rotate_left.insert(1, 0);
  rotate_left.insert(2, 1);

  C_Polyhedron ph(3);
  ph.add_constraint(-4*x - 2*y + z >= -8);
  ph.add_constraint(-4*x + 2*y + z >= 4);
  ph.add_constraint(-2*x - y + 2*z >= -1);
  ph.add_constraint(-2*x + y + 2*z >= 5);
  ph.add_constraint(-x - y - 2*z >= -13);
  ph.add_constraint(-x - z >= -5);
  ph.add_constraint(-x >= -1);
  ph.add_constraint(-x + y - 2*z >= -7);
  ph.add_constraint(-y >= -4);
  ph.add_constraint(y >= 2);
  ph.add_constraint(x >= 0);

  print_constraints(ph, "*** ph ***");
  print_function(rotate_right, "*** rotate_right ***");
  print_function(rotate_left, "*** rotate_left ***");

  C_Polyhedron rs[4];
  rs[0] = ph;

  print_constraints(rs[0], "*** rs[0] ***");

  for (int i = 1; i <= 3; ++i) {
    rs[i] = rs[i-1];
    rs[i].map_space_dimensions(rotate_right);

    print_constraints(rs[i], "*** rs[i] ***");

  }

  C_Polyhedron ls[4];
  ls[3] = ph;

  print_constraints(ls[3], "*** ls[3] ***");

  for (int i = 2; i >= 0; --i) {
    ls[i] = ls[i+1];
    // Force generators to be up-to-date, for a change.
    (void) ls[i].generators();
    ls[i].map_space_dimensions(rotate_left);

    print_constraints(ls[i], "*** ls[i] ***");

  }

  for (int i = 0; i <= 3; ++i)
    if (rs[i] != ls[i]) {
      nout << "rs[" << i << "] != ls[" << i << "]" << endl;
      return false;
    }

  return true;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
rotate_independent_lower_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(A >= 2);
  ph.add_constraint(B >= 1);
  ph.add_constraint(C >= 0);

  Partial_Function rotate_right;
  rotate_right.insert(0, 1);
  rotate_right.insert(1, 2);
  rotate_right.insert(2, 0);

  print_constraints(ph, "*** ph ***");
  print_function(rotate_right, "*** rotate_right ***");

  ph.map_space_dimensions(rotate_right);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 2);
  known_result.add_constraint(C >= 1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.map_space_dimensions(rotate_right) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
swap_equality_coordinates_normalizes_sign() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(-A + B == 0);

  Partial_Function rotate_right;
  rotate_right.insert(0, 1);
  rotate_right.insert(1, 0);

  print_constraints(ph, "*** ph ***");
  print_function(rotate_right, "*** rotate_right ***");

  ph.map_space_dimensions(rotate_right);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A == B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.map_space_dimensions(rotate_right) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
projection_removes_free_and_nonnegative_directions() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Partial_Function projection;
  projection.insert(0, 0);

  for (unsigned order = 0; order != 2; ++order) {
    Generator_System gs;
    gs.insert(point());
    if (order == 0) {
      gs.insert(line(C));
      gs.insert(ray(A));
      gs.insert(ray(B));
    }
    else {
      gs.insert(ray(B));
      gs.insert(ray(A));
      gs.insert(line(C));
    }
    C_Polyhedron ph(gs);
    // The free C direction and the nonnegative B direction disappear.
    ph.map_space_dimensions(projection);

    bool ok = ph.space_dimension() == 1
      && ph.relation_with(point()) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(A, 2)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(-A)) == Poly_Gen_Relation::nothing()
      && ph.relation_with(ray(A)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(ray(-A)) == Poly_Gen_Relation::nothing();
    C_Polyhedron known_result(1);
    known_result.add_constraint(A >= 0);
    ok = ok && ph == known_result && ph.OK();
    print_constraints(ph, "*** projection of pure recession directions ***");
    if (!ok) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
projection_preserves_mixed_line_as_free_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Partial_Function projection;
  projection.insert(0, 0);

  for (unsigned order = 0; order != 2; ++order) {
    Generator_System gs;
    gs.insert(point());
    if (order == 0) {
      gs.insert(line(A + C));
      gs.insert(ray(A));
      gs.insert(ray(B));
    }
    else {
      gs.insert(ray(B));
      gs.insert(ray(A));
      gs.insert(line(A + C));
    }
    C_Polyhedron ph(gs);
    // Every A value has a witness on the line A+C, including negative A.
    ph.map_space_dimensions(projection);

    bool ok = ph.space_dimension() == 1
      && ph.relation_with(point()) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(A)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(-A)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(line(A)) == Poly_Gen_Relation::subsumes();
    C_Polyhedron known_result(1);
    ok = ok && ph == known_result && ph.OK();
    print_constraints(ph, "*** projection retaining a coupled line ***");
    if (!ok) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
projection_preserves_strict_positive_ray() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Partial_Function projection;
  projection.insert(0, 0);

  for (unsigned order = 0; order != 2; ++order) {
    Generator_System gs;
    gs.insert(closure_point());
    gs.insert(point(A));
    if (order == 0) {
      gs.insert(line(C));
      gs.insert(ray(A));
      gs.insert(ray(B));
    }
    else {
      gs.insert(ray(B));
      gs.insert(ray(A));
      gs.insert(line(C));
    }
    NNC_Polyhedron ph(gs);
    // A remains strictly positive: only its zero endpoint is a closure point.
    ph.map_space_dimensions(projection);

    bool ok = ph.space_dimension() == 1
      && ph.relation_with(point()) == Poly_Gen_Relation::nothing()
      && ph.relation_with(closure_point()) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(A, 2)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(A)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(-A)) == Poly_Gen_Relation::nothing();
    NNC_Polyhedron known_result(1);
    known_result.add_constraint(A > 0);
    ok = ok && ph == known_result && ph.OK();
    print_constraints(ph, "*** open endpoint after recession projection ***");
    if (!ok) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001357
 */
bool
projection_preserves_rational_segment_endpoints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Partial_Function projection;
  projection.insert(0, 0);

  for (unsigned order = 0; order != 2; ++order) {
    Generator_System gs;
    gs.insert(point(B));
    gs.insert(point(A + 2*B, 3));
    if (order == 0) {
      gs.insert(line(C));
      gs.insert(ray(B));
    }
    else {
      gs.insert(ray(B));
      gs.insert(line(C));
    }
    C_Polyhedron ph(gs);
    // Neither recession direction changes A; its endpoint coordinates are
    // exactly zero and one third, regardless of the eliminated B values.
    ph.map_space_dimensions(projection);

    bool ok = ph.space_dimension() == 1
      && ph.relation_with(point()) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(A, 6)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(A, 3)) == Poly_Gen_Relation::subsumes()
      && ph.relation_with(point(2*A, 3)) == Poly_Gen_Relation::nothing()
      && ph.relation_with(ray(A)) == Poly_Gen_Relation::nothing();
    C_Polyhedron known_result(1);
    known_result.add_constraint(A >= 0);
    known_result.add_constraint(3*A <= 1);
    ok = ok && ph == known_result && ph.is_bounded() && ph.OK();
    print_constraints(ph, "*** bounded projection preserving point divisors ***");
    if (!ok) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_dimension_map_projects_universe_to_zero);
  DO_TEST(empty_dimension_map_projects_empty_to_zero);
  DO_TEST(permute_generator_coordinates);
  DO_TEST(project_and_permute_rays);
  DO_TEST(identity_dimension_map_preserves_square);
  DO_TEST(partial_swap_map_preserves_empty);
  // rotate_constraint_and_generator_representations_roundtrip() only fails when using C_Polyhedron and 8 bit coefficients.
#ifdef DERIVED_TEST
  DO_TEST(rotate_constraint_and_generator_representations_roundtrip);
#else
  DO_TEST_F8(rotate_constraint_and_generator_representations_roundtrip);
#endif // !defined(DERIVED_TEST)
  DO_TEST(rotate_independent_lower_bounds);
  DO_TEST(swap_equality_coordinates_normalizes_sign);
  DO_TEST(projection_removes_free_and_nonnegative_directions);
  DO_TEST(projection_preserves_mixed_line_as_free_coordinate);
  DO_TEST(projection_preserves_strict_positive_ray);
  DO_TEST(projection_preserves_rational_segment_endpoints);
END_MAIN
