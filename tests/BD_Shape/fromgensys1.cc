/* Test BD_Shape::BD_Shape(const Generator_System&).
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
#include "generatorconstructionfixture.hh"

namespace {

/*! @verifies PPL-SPEC-001072 */
bool
empty_generator_system_constructs_empty_shape() {
  Generator_System gs;
  TBD_Shape bds(gs);

  BD_Shape<mpq_class> known_result(0, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001072 */
bool
reject_closure_points_without_included_point() {
  Variable V(10);

  Generator_System gs;
  gs.insert(closure_point(V));

  try {
    // It is illegal to build a BD_Shape starting from a non-empty
    // generator system having no points.
    TBD_Shape bds(gs);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001072 */
bool
reject_rays_without_included_point() {
  Variable V(10);

  Generator_System gs;
  gs.insert(ray(V));

  try {
    // It is illegal to build a BD_Shape starting from a non-empty
    // generator system having no points.
    TBD_Shape bds(gs);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001072 */
bool
derive_difference_bounds_from_points_and_ray() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs;
  gs.insert(ray(A + B));
  gs.insert(point(1*A + 2*B + 3*C + 4*D));
  gs.insert(point(2*A + 3*B + 4*C + 5*D));
  TBD_Shape bds(gs);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 2);
  known_result.add_constraint(C >= 3);
  known_result.add_constraint(C <= 4);
  known_result.add_constraint(D >= 4);
  known_result.add_constraint(D <= 5);
  known_result.add_constraint(A == B-1);
  known_result.add_constraint(C == D-1);
  known_result.add_constraint(C <= A+2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001072 */
bool
derive_difference_hull_from_polyhedral_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  C_Polyhedron ph(4);
  ph.add_constraint(A >= B);
  ph.add_constraint(B >= 2*C);
  ph.add_constraint(C >= 3*D);
  ph.add_constraint(D >= 4);
  ph.add_constraint(A-D <= 50);

  TBD_Shape bds(ph.generators());

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(C <= 30);
  known_result.add_constraint(D >= 4);
  known_result.add_constraint(D <= 10);
  known_result.add_constraint(B - A <= 0);
  known_result.add_constraint(A - D <= 50);
  known_result.add_constraint(B - C >= 12);
  known_result.add_constraint(C - D <= 23);
  known_result.add_constraint(C - D >= 8);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001072
*/
bool
matches_generator_hull(const Generator_System& gs,
                       const BD_Shape<mpq_class>& expected) {
  const TBD_Shape computed(gs);
  // Integer coefficients round each finite template support outwards.
  // Keep exact rational equality for the other configured coefficient types.
  const BD_Shape<mpq_class> expected_in_representation
    = std::numeric_limits<BD_SHAPE_INSTANCE>::is_integer
      ? BD_Shape<mpq_class>(TBD_Shape(expected)) : expected;
  const bool ok
    = (computed.space_dimension() == expected.space_dimension()
       && BD_Shape<mpq_class>(computed) == expected_in_representation);
  if (!ok) {
    print_generators(gs, "*** input generators ***");
    print_constraints(computed, "*** computed relational hull ***");
    print_constraints(expected_in_representation,
                      "*** expected relational hull in coefficient type ***");
  }
  return ok;
}

/*! @verifies PPL-SPEC-001072 */
bool
test_relational_point_extrema() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(-A + 3*B, 2));
  gs.insert(point(3*A - B + 2*C, 2));
  gs.set_space_dimension(3);

  // Every allowed normal attains its maximum at one of the two points.
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(2*A >= -1);
  expected.add_constraint(2*A <= 3);
  expected.add_constraint(2*B >= -1);
  expected.add_constraint(2*B <= 3);
  expected.add_constraint(C >= 0);
  expected.add_constraint(C <= 1);
  expected.add_constraint(A - B >= -2);
  expected.add_constraint(A - B <= 2);
  expected.add_constraint(2*(A - C) >= -1);
  expected.add_constraint(2*(A - C) <= 1);
  expected.add_constraint(2*(B - C) >= -3);
  expected.add_constraint(2*(B - C) <= 3);
  return matches_generator_hull(gs, expected);
}

/*! @verifies PPL-SPEC-001072 */
bool
test_equal_direction_line_kernel() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(A + 3*B));
  gs.insert(line(A + B));
  gs.set_space_dimension(3);

  // The line annihilates B-A, but neither A nor B separately.
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(B - A == 2);
  expected.add_constraint(C == 0);
  return matches_generator_hull(gs, expected);
}

/*! @verifies PPL-SPEC-001072 */
bool
test_opposite_direction_line_kernel() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(A + 3*B));
  gs.insert(line(A - B));
  gs.set_space_dimension(3);

  // All difference normals involving A or B have unbounded support.
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(C == 0);
  return matches_generator_hull(gs, expected);
}

/*! @verifies PPL-SPEC-001072 */
bool
test_signed_recession_bounds() {
  const Variable A(0), B(1), C(2);
  for (int sign : {-1, 1}) {
    Generator_System gs;
    gs.insert(point(A + 3*B));
    gs.insert(ray(sign*(A + B)));
    gs.set_space_dimension(3);
    BD_Shape<mpq_class> expected(3);
    expected.add_constraint(C == 0);
    expected.add_constraint(B - A == 2);
    if (sign > 0) {
      expected.add_constraint(A >= 1);
    }
    else {
      expected.add_constraint(A <= 1);
    }
    if (!matches_generator_hull(gs, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072 */
bool
test_unequal_speed_ray_supports() {
  const Variable A(0), B(1), C(2);
  for (unsigned int variant = 0; variant != 3; ++variant) {
    Generator_System gs;
    gs.insert(point());
    if (variant == 0) {
      gs.insert(ray(2*A + B));
    }
    else if (variant == 1) {
      gs.insert(ray(-2*A - B));
    }
    else {
      gs.insert(ray(A + 2*B));
    }
    gs.set_space_dimension(3);

    // The exact slope is outside these templates. Retain precisely the
    // order and unary bounds whose normals have nonpositive ray products.
    BD_Shape<mpq_class> expected(3);
    expected.add_constraint(C == 0);
    if (variant == 0) {
      expected.add_constraint(A >= B);
      expected.add_constraint(B >= 0);
    }
    else if (variant == 1) {
      expected.add_constraint(A <= B);
      expected.add_constraint(B <= 0);
    }
    else {
      expected.add_constraint(B >= A);
      expected.add_constraint(A >= 0);
    }
    if (!matches_generator_hull(gs, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072 */
bool
test_opposing_and_independent_rays() {
  const Variable A(0), B(1), C(2);
  for (bool same_kernel : {true, false}) {
    Generator_System gs;
    gs.insert(point());
    gs.insert(ray(A + B));
    gs.insert(same_kernel ? ray(-A - B) : ray(-A));
    gs.insert(ray(C));
    BD_Shape<mpq_class> expected(3);
    expected.add_constraint(C >= 0);
    if (same_kernel) {
      expected.add_constraint(A == B);
    }
    else {
      expected.add_constraint(A <= B);
      expected.add_constraint(B >= 0);
    }
    if (!matches_generator_hull(gs, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072 */
bool
test_closure_point_relational_extrema() {
  const Variable A(0), B(1);
  BD_Shape<mpq_class> expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 2);
  expected.add_constraint(B == 2);
  for (bool reverse : {false, true}) {
    Generator_System gs;
    gs.insert(closure_point((reverse ? 2*A : 0*A) + 2*B));
    gs.insert(point(A + 2*B));
    gs.insert(closure_point((reverse ? 0*A : 2*A) + 2*B));
    gs.insert(point(A + 2*B));
    // The result is closed, so the closure-point extrema are included.
    if (!matches_generator_hull(gs, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072 */
bool
test_ambient_empty_and_zero_dimensions() {
  Generator_System empty;
  empty.set_space_dimension(5);
  if (!matches_generator_hull(empty, BD_Shape<mpq_class>(5, EMPTY))) {
    return false;
  }
  Generator_System origin;
  origin.insert(point());
  return matches_generator_hull(origin, BD_Shape<mpq_class>(0, UNIVERSE));
}

/*! @verifies PPL-SPEC-001072 */
bool
test_nonempty_system_requires_actual_point() {
  const Variable A(0), F(5);
  for (unsigned int variant = 0; variant != 3; ++variant) {
    Generator_System gs;
    gs.insert(line(A - F));
    if (variant >= 1) {
      gs.insert(ray(F));
    }
    if (variant >= 2) {
      gs.insert(closure_point(A + 2*F));
    }
    try {
      const TBD_Shape shape(gs);
      print_constraints(shape, "*** unexpected no-point hull ***");
      return false;
    }
    catch (const std::invalid_argument&) {
      if (gs.space_dimension() != 6) {
        return false;
      }
    }
    catch (...) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072 */
bool
test_sparse_relational_frame() {
  const Variable A(0), C(2), F(5);
  Generator_System gs;
  gs.insert(point(-A + C + 3*F, 2));
  gs.insert(line(A + F));
  gs.insert(ray(C));

  // The untouched coordinates remain zero. The line preserves F-A while
  // removing the unary bounds on A and F. The C ray removes its upper bound.
  BD_Shape<mpq_class> expected(6);
  expected.add_constraint(F - A == 2);
  expected.add_constraint(2*C >= 1);
  expected.add_constraint(Variable(1) == 0);
  expected.add_constraint(Variable(3) == 0);
  expected.add_constraint(Variable(4) == 0);
  return matches_generator_hull(gs, expected);
}


/*! @verifies PPL-SPEC-001072 */
bool
test_bd_generator_point_support() {
  return Generator_Construction_Fixture::point_cases<TBD_Shape>();
}

/*! @verifies PPL-SPEC-001072 */
bool
test_bd_generator_point_source_lifetime() {
  return Generator_Construction_Fixture::source_lifetime<TBD_Shape>();
}

/*! @verifies PPL-SPEC-001072 */
bool
test_bd_generator_point_float_state() {
  return Generator_Construction_Fixture::floating_state<BD_Shape<double>>();
}


/*! @verifies PPL-SPEC-001072 */
bool
test_bd_generator_direction_support() {
  return Generator_Construction_Fixture::direction_cases<TBD_Shape>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_generator_system_constructs_empty_shape);
  DO_TEST(reject_closure_points_without_included_point);
  DO_TEST(reject_rays_without_included_point);
  DO_TEST(derive_difference_bounds_from_points_and_ray);
  DO_TEST(derive_difference_hull_from_polyhedral_generators);
  DO_TEST(test_relational_point_extrema);
  DO_TEST(test_equal_direction_line_kernel);
  DO_TEST(test_opposite_direction_line_kernel);
  DO_TEST(test_signed_recession_bounds);
  DO_TEST(test_unequal_speed_ray_supports);
  DO_TEST(test_opposing_and_independent_rays);
  DO_TEST(test_closure_point_relational_extrema);
  DO_TEST(test_ambient_empty_and_zero_dimensions);
  DO_TEST(test_nonempty_system_requires_actual_point);
  DO_TEST(test_sparse_relational_frame);
  DO_TEST(test_bd_generator_point_support);
  DO_TEST(test_bd_generator_point_source_lifetime);
  DO_TEST(test_bd_generator_point_float_state);
  DO_TEST(test_bd_generator_direction_support);
END_MAIN
