/* Test Octagonal_Shape::Octagonal_Shape(const Generator_System&).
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

/*! @verifies PPL-SPEC-001162 */
bool
empty_generator_system_constructs_zero_dimensional_empty() {
  Generator_System gs;
  TOctagonal_Shape oct(gs);

  Octagonal_Shape<mpq_class> known_result(0, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*! @verifies PPL-SPEC-001162 */
bool
closure_points_without_points_are_rejected() {
  Variable V(10);

  Generator_System gs;
  gs.insert(closure_point(V));

  try {
    // It is illegal to build a Octagonal_Shape starting from a non-empty
    // generator system having no points.
    TOctagonal_Shape oct(gs);

    // It is an error if the exception is not thrown.
    return false;
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
    return false;
  }
}

/*! @verifies PPL-SPEC-001162 */
bool
rays_without_points_are_rejected() {
  Variable V(10);

  Generator_System gs;
  gs.insert(ray(V));

  try {
    // It is illegal to build a Octagonal_Shape starting from a non-empty
    // generator system having no points.
    TOctagonal_Shape oct(gs);

    // It is an error if the exception is not thrown.
    return false;
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
    return false;
  }
}

/*! @verifies PPL-SPEC-001162 */
bool
two_points_and_a_diagonal_ray_preserve_bounded_and_linked_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs;
  gs.insert(ray(A + B));
  gs.insert(point(1*A + 2*B + 3*C + 4*D));
  gs.insert(point(2*A + 3*B + 4*C + 5*D));
  TOctagonal_Shape oct(gs);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 2);
  known_result.add_constraint(C >= 3);
  known_result.add_constraint(C <= 4);
  known_result.add_constraint(D >= 4);
  known_result.add_constraint(D <= 5);
  known_result.add_constraint(A == B-1);
  known_result.add_constraint(C == D-1);
  known_result.add_constraint(C <= A+2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*! @verifies PPL-SPEC-001162 */
bool
polyhedral_generators_produce_the_expected_octagonal_bounds() {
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

  TOctagonal_Shape oct(ph.generators());

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(C <= 30);
  known_result.add_constraint(D >= 4);
  known_result.add_constraint(D <= 10);
  known_result.add_constraint(B - A <= 0);
  known_result.add_constraint(A - D <= 50);
  known_result.add_constraint(B - C >= 12);
  known_result.add_constraint(C - D <= 23);
  known_result.add_constraint(C - D >= 8);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*! @verifies PPL-SPEC-001162 */
bool
oblique_rays_forget_nonoctagonal_relations_and_keep_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(2*A + B));
  gs.insert(ray(-3*A + D));

  TOctagonal_Shape oct(gs);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*! @verifies PPL-SPEC-001162 */
bool
negative_axis_rays_preserve_fixed_zero_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(-3*A + 4));
  gs.insert(ray(-2*D - 4));

  TOctagonal_Shape oct(gs);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D <= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*! @verifies PPL-SPEC-001162 */
bool
oblique_lines_keep_only_the_unaffected_fixed_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs;
  gs.insert(point());
  gs.insert(line(2*A + B));
  gs.insert(line(-3*A + D));

  TOctagonal_Shape oct(gs);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(C == 0);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*! @verifies PPL-SPEC-001162 */
bool
axis_lines_keep_the_other_coordinates_fixed() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs;
  gs.insert(point());
  gs.insert(line(2*A + 4));
  gs.insert(line(D - 3));

  TOctagonal_Shape oct(gs);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001162
*/
bool
matches_generator_hull(const Generator_System& gs,
                       const Octagonal_Shape<mpq_class>& expected) {
  const TOctagonal_Shape computed(gs);
  // Integer coefficients round each finite template support outwards.
  // Keep exact rational equality for the other configured coefficient types.
  const Octagonal_Shape<mpq_class> expected_in_representation
    = std::numeric_limits<OCTAGONAL_SHAPE_INSTANCE>::is_integer
      ? Octagonal_Shape<mpq_class>(TOctagonal_Shape(expected)) : expected;
  const bool ok
    = (computed.space_dimension() == expected.space_dimension()
       && Octagonal_Shape<mpq_class>(computed) == expected_in_representation);
  if (!ok) {
    print_generators(gs, "*** input generators ***");
    print_constraints(computed, "*** computed relational hull ***");
    print_constraints(expected_in_representation,
                      "*** expected relational hull in coefficient type ***");
  }
  return ok;
}

/*! @verifies PPL-SPEC-001162 */
bool
test_relational_point_extrema() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(-A + 3*B, 2));
  gs.insert(point(3*A - B + 2*C, 2));
  gs.set_space_dimension(3);

  // Every allowed normal attains its maximum at one of the two points.
  Octagonal_Shape<mpq_class> expected(3);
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
  expected.add_constraint(A + B == 1);
  expected.add_constraint(2*(A + C) >= -1);
  expected.add_constraint(2*(A + C) <= 5);
  expected.add_constraint(2*(B + C) >= 1);
  expected.add_constraint(2*(B + C) <= 3);
  return matches_generator_hull(gs, expected);
}

/*! @verifies PPL-SPEC-001162 */
bool
test_equal_direction_line_kernel() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(A + 3*B));
  gs.insert(line(A + B));
  gs.set_space_dimension(3);

  // The line annihilates B-A, but neither A nor B separately.
  Octagonal_Shape<mpq_class> expected(3);
  expected.add_constraint(B - A == 2);
  expected.add_constraint(C == 0);
  return matches_generator_hull(gs, expected);
}

/*! @verifies PPL-SPEC-001162 */
bool
test_opposite_direction_line_kernel() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(A + 3*B));
  gs.insert(line(A - B));
  gs.set_space_dimension(3);

  // All difference normals involving A or B have unbounded support.
  Octagonal_Shape<mpq_class> expected(3);
  expected.add_constraint(C == 0);
  expected.add_constraint(A + B == 4);
  return matches_generator_hull(gs, expected);
}

/*! @verifies PPL-SPEC-001162 */
bool
test_signed_recession_bounds() {
  const Variable A(0), B(1), C(2);
  for (int sign : {-1, 1}) {
    Generator_System gs;
    gs.insert(point(A + 3*B));
    gs.insert(ray(sign*(A - B)));
    gs.set_space_dimension(3);
    Octagonal_Shape<mpq_class> expected(3);
    expected.add_constraint(C == 0);
    expected.add_constraint(A + B == 4);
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

/*! @verifies PPL-SPEC-001162 */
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
    Octagonal_Shape<mpq_class> expected(3);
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

/*! @verifies PPL-SPEC-001162 */
bool
test_opposing_and_independent_rays() {
  const Variable A(0), B(1), C(2);
  Octagonal_Shape<mpq_class> expected(3);
  expected.add_constraint(A + B == 0);
  expected.add_constraint(C >= 0);
  for (bool use_line : {false, true}) {
    Generator_System gs;
    gs.insert(point());
    gs.insert(ray(C));
    if (use_line) {
      gs.insert(line(A - B));
    }
    else {
      gs.insert(ray(A - B));
      gs.insert(ray(B - A));
    }
    if (!matches_generator_hull(gs, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001162 */
bool
test_closure_point_relational_extrema() {
  const Variable A(0), B(1);
  Octagonal_Shape<mpq_class> expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B >= 0);
  expected.add_constraint(A + B <= 2);
  for (bool reverse : {false, true}) {
    Generator_System gs;
    gs.insert(closure_point(reverse ? 2*B : 2*A));
    gs.insert(point());
    gs.insert(closure_point(reverse ? 2*A : 2*B));
    gs.insert(point());
    // The closed template hull includes both closure-point vertices.
    if (!matches_generator_hull(gs, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001162 */
bool
test_ambient_empty_and_zero_dimensions() {
  Generator_System empty;
  empty.set_space_dimension(5);
  if (!matches_generator_hull(empty, Octagonal_Shape<mpq_class>(5, EMPTY))) {
    return false;
  }
  Generator_System origin;
  origin.insert(point());
  return matches_generator_hull(origin, Octagonal_Shape<mpq_class>(0, UNIVERSE));
}

/*! @verifies PPL-SPEC-001162 */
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
      const TOctagonal_Shape shape(gs);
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

/*! @verifies PPL-SPEC-001162 */
bool
test_sparse_relational_frame() {
  const Variable A(0), C(2), F(5);
  Generator_System gs;
  gs.insert(point(-A + C + 3*F, 2));
  gs.insert(line(A + F));
  gs.insert(ray(C));

  // The untouched coordinates remain zero. The line preserves F-A while
  // removing the unary bounds on A and F. The C ray removes its upper bound.
  Octagonal_Shape<mpq_class> expected(6);
  expected.add_constraint(F - A == 2);
  expected.add_constraint(2*C >= 1);
  expected.add_constraint(Variable(1) == 0);
  expected.add_constraint(Variable(3) == 0);
  expected.add_constraint(Variable(4) == 0);
  return matches_generator_hull(gs, expected);
}


/*! @verifies PPL-SPEC-001162 */
bool
test_octagonal_generator_point_support() {
  return Generator_Construction_Fixture::point_cases<TOctagonal_Shape>();
}

/*! @verifies PPL-SPEC-001162 */
bool
test_octagonal_generator_point_source_lifetime() {
  return Generator_Construction_Fixture::source_lifetime<TOctagonal_Shape>();
}

/*! @verifies PPL-SPEC-001162 */
bool
test_octagonal_generator_point_float_state() {
  return Generator_Construction_Fixture::floating_state<Octagonal_Shape<double>>();
}


/*! @verifies PPL-SPEC-001162 */
bool
test_octagonal_generator_direction_support() {
  return Generator_Construction_Fixture::direction_cases<TOctagonal_Shape>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_generator_system_constructs_zero_dimensional_empty);
  DO_TEST(closure_points_without_points_are_rejected);
  DO_TEST(rays_without_points_are_rejected);
  DO_TEST(two_points_and_a_diagonal_ray_preserve_bounded_and_linked_coordinates);
  DO_TEST(polyhedral_generators_produce_the_expected_octagonal_bounds);
  DO_TEST(oblique_rays_forget_nonoctagonal_relations_and_keep_fixed_coordinates);
  DO_TEST(negative_axis_rays_preserve_fixed_zero_coordinates);
  DO_TEST(oblique_lines_keep_only_the_unaffected_fixed_coordinate);
  DO_TEST(axis_lines_keep_the_other_coordinates_fixed);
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
  DO_TEST(test_octagonal_generator_point_support);
  DO_TEST(test_octagonal_generator_point_source_lifetime);
  DO_TEST(test_octagonal_generator_point_float_state);
  DO_TEST(test_octagonal_generator_direction_support);
END_MAIN
