/* Test Box::Box(const Generator_System&).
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

/*! @verifies PPL-SPEC-001046 */
bool
empty_generator_system_constructs_empty_box() {
  Generator_System gs;
  TBox box(gs);

  Rational_Box known_result(0, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001046 */
bool
reject_closure_points_without_included_point() {
  Variable V(10);

  Generator_System gs;
  gs.insert(closure_point(V));

  try {
    // It is illegal to build a Box starting from a non-empty
    // generator system having no points.
    TBox box(gs);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001046 */
bool
reject_rays_without_included_point() {
  Variable V(10);

  Generator_System gs;
  gs.insert(ray(V));

  try {
    // It is illegal to build a Box starting from a non-empty
    // generator system having no points.
    TBox box(gs);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001046 */
bool
derive_coordinate_bounds_from_points_and_ray() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs;
  gs.insert(ray(A + B));
  gs.insert(point(1*A + 2*B + 3*C + 4*D));
  gs.insert(point(2*A + 3*B + 4*C + 5*D));
  TBox box(gs);

  Rational_Box known_result(4);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 2);
  known_result.add_constraint(C >= 3);
  known_result.add_constraint(C <= 4);
  known_result.add_constraint(D >= 4);
  known_result.add_constraint(D <= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001046 */
bool
derive_bounding_box_from_polyhedral_generators() {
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

  TBox box(ph.generators());

  Rational_Box known_result(4);
  known_result.add_constraint(A >= 24);
  known_result.add_constraint(A <= 60);
  known_result.add_constraint(B >= 24);
  known_result.add_constraint(B <= 60);
  known_result.add_constraint(C >= 12);
  known_result.add_constraint(C <= 30);
  known_result.add_constraint(D >= 4);
  known_result.add_constraint(D <= 10);


  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001046 */
bool
preserve_open_bounds_from_nnc_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  NNC_Polyhedron ph(4);
  ph.add_constraint(A == 7);
  ph.add_constraint(B < 3);
  ph.add_constraint(B >= 0);
  ph.add_constraint(C < 7);

  TBox box(ph.generators());

  Rational_Box known_result(4);
  known_result.add_constraint(A == 7);
  known_result.add_constraint(B < 3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C < 7);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001046 */
bool
empty_and_zero_dimensional_generators_preserve_dimension() {
  // An empty system retains its ambient dimension.  In dimension zero,
  // a point denotes the unique empty tuple, so its box is the universe.
  const dimension_type dims[] = {0, 1, 4, 9};
  for (const dimension_type dim : dims) {
    Generator_System gs;
    gs.set_space_dimension(dim);
    const Rational_Box box(gs);
    if (box.space_dimension() != dim || !box.is_empty()) {
      return false;
    }
  }
  Generator_System gs;
  gs.insert(point());
  gs.insert(closure_point());
  const Rational_Box box(gs);
  return box.space_dimension() == 0 && box.is_universe() && !box.is_empty();
}

/*! @verifies PPL-SPEC-001046 */
bool
fractional_singleton_preserves_coordinate_divisors() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Generator_System gs;
  gs.insert(point(-5*A + 7*B - 9*C, 6));
  const Rational_Box box(gs);
  Rational_Box expected(3);
  expected.add_constraint(6*A == -5);
  expected.add_constraint(6*B == 7);
  expected.add_constraint(2*C == -3);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
rational_point_hull_compares_unlike_divisors() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Generator_System gs;
  gs.insert(point(-9*A + 8*B - 4*C, 6));
  gs.insert(point(5*A - 12*B + 10*C, 4));
  gs.insert(point(-3*A + 4*B - 2*C, 2));
  gs.insert(point(-18*A + 16*B - 8*C, 12));
  gs.set_space_dimension(4);
  const Rational_Box box(gs);
  Rational_Box expected(4);
  expected.add_constraint(2*A >= -3);
  expected.add_constraint(4*A <= 5);
  expected.add_constraint(B >= -3);
  expected.add_constraint(B <= 2);
  expected.add_constraint(C >= -1);
  expected.add_constraint(2*C <= 5);
  expected.add_constraint(D == 0);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
closure_only_extrema_produce_open_endpoints() {
  // Only closure points attain these four extrema, hence all are open.
  Variable A(0);
  Variable B(1);
  Generator_System gs;
  gs.insert(point(A + 2*B, 2));
  gs.insert(closure_point(-3*A - 4*B, 2));
  gs.insert(closure_point(5*A + 8*B, 2));
  const Rational_Box box(gs);
  Rational_Box expected(2);
  expected.add_constraint(2*A > -3);
  expected.add_constraint(2*A < 5);
  expected.add_constraint(B > -2);
  expected.add_constraint(B < 4);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
included_point_witnesses_close_selected_endpoints() {
  // Each included endpoint has a point witness, even if a closure point
  // has the same coordinate.  The other two endpoints remain excluded.
  Variable A(0);
  Variable B(1);
  Generator_System gs;
  gs.insert(point(-3*A + 4*B, 2));
  gs.insert(point(A + 8*B, 2));
  gs.insert(closure_point(-3*A - 4*B, 2));
  gs.insert(closure_point(5*A + 8*B, 2));
  const Rational_Box box(gs);
  Rational_Box expected(2);
  expected.add_constraint(2*A >= -3);
  expected.add_constraint(2*A < 5);
  expected.add_constraint(B > -2);
  expected.add_constraint(B <= 4);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
redundant_closure_points_do_not_open_attained_endpoints() {
  // Redundant closure points cannot open an endpoint attained by a point.
  Variable A(0);
  Variable B(1);
  Generator_System gs;
  gs.insert(point(-2*A + 3*B));
  gs.insert(point(4*A - 5*B));
  gs.insert(closure_point(-2*A + 3*B));
  gs.insert(closure_point(4*A - 5*B));
  gs.insert(closure_point(A - B));
  const Rational_Box box(gs);
  Rational_Box expected(2);
  expected.add_constraint(A >= -2);
  expected.add_constraint(A <= 4);
  expected.add_constraint(B >= -5);
  expected.add_constraint(B <= 3);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
positive_ray_frees_only_increasing_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Generator_System gs;
  gs.insert(point(-2*A + 4*B + 6*C, 2));
  gs.insert(ray(A + 3*C));
  gs.set_space_dimension(4);
  const Rational_Box box(gs);
  Rational_Box expected(4);
  expected.add_constraint(A >= -1);
  expected.add_constraint(B == 2);
  expected.add_constraint(C >= 3);
  expected.add_constraint(D == 0);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
negative_ray_frees_only_decreasing_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Generator_System gs;
  gs.insert(point(-2*A + 4*B + 6*C, 2));
  gs.insert(ray(-2*A - 3*C));
  gs.set_space_dimension(4);
  const Rational_Box box(gs);
  Rational_Box expected(4);
  expected.add_constraint(A <= -1);
  expected.add_constraint(B == 2);
  expected.add_constraint(C <= 3);
  expected.add_constraint(D == 0);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
distinct_opposing_rays_free_shared_coordinates() {
  // Opposite coordinate signs in distinct rays free A and B in the box,
  // although the two rays are not opposites of one another.
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Generator_System gs;
  gs.insert(point(-5*C, 2));
  gs.insert(ray(A - 2*B));
  gs.insert(ray(-3*A + B));
  gs.set_space_dimension(4);
  const Rational_Box box(gs);
  Rational_Box expected(4);
  expected.add_constraint(2*C == -5);
  expected.add_constraint(D == 0);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
line_frees_only_its_nonzero_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Generator_System gs;
  gs.insert(point(2*A + B + 4*C, 2));
  gs.insert(point(-4*A + 3*B - 2*C, 2));
  gs.insert(line(A - 3*C));
  gs.set_space_dimension(4);
  const Rational_Box box(gs);
  Rational_Box expected(4);
  expected.add_constraint(2*B >= 1);
  expected.add_constraint(2*B <= 3);
  expected.add_constraint(D == 0);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
mixed_generators_preserve_open_and_fixed_endpoints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Generator_System gs;
  gs.insert(point(2*A - 6*B + 4*C + 8*D - 10*E, 2));
  gs.insert(closure_point(-2*A - 10*B + 8*C + 12*D - 6*E, 2));
  gs.insert(ray(A - 2*B));
  gs.insert(line(C + 3*D));
  const Rational_Box box(gs);
  Rational_Box expected(5);
  expected.add_constraint(A > -1);
  expected.add_constraint(B <= -3);
  expected.add_constraint(E >= -5);
  expected.add_constraint(E < -3);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
sparse_directions_preserve_zero_coordinates() {
  // Sparse directions leave their zero coordinates untouched.
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Generator_System gs;
  gs.insert(point(3*A - 2*D + 5*H, 2));
  gs.insert(closure_point(7*A + 2*D + 9*H, 2));
  gs.insert(ray(B - 3*F));
  gs.insert(line(E + H));
  const Rational_Box box(gs);
  Rational_Box expected(8);
  expected.add_constraint(2*A >= 3);
  expected.add_constraint(2*A < 7);
  expected.add_constraint(B >= 0);
  expected.add_constraint(C == 0);
  expected.add_constraint(D >= -1);
  expected.add_constraint(D < 1);
  expected.add_constraint(F <= 0);
  expected.add_constraint(G == 0);
  return check_result(box, expected);
}

/*! @verifies PPL-SPEC-001046 */
bool
reject_pointless_lines_and_mixed_directions() {
  Variable A(0);
  Variable B(1);
  // The documented rejection applies also to lines and mixtures of
  // lines, rays and closure points, not just a single closure point/ray.
  for (unsigned int kind = 0; kind != 3; ++kind) {
    Generator_System gs;
    gs.insert(line(A - B));
    if (kind >= 1) {
      gs.insert(ray(A + B));
    }
    if (kind == 2) {
      gs.insert(closure_point(-3*A + B, 2));
    }
    gs.set_space_dimension(7);
    try {
      const Rational_Box box(gs);
    }
    catch (const std::invalid_argument&) {
      continue;
    }
    catch (...) {
      return false;
    }
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001046 */
bool
different_points_can_attain_different_coordinate_endpoints() {
  // The endpoints can be attained by different points: their joint
  // attainment at a corner is not required for the coordinate hull.
  Variable A(0);
  Variable B(1);
  Generator_System gs;
  gs.insert(closure_point(-2*A - 2*B));
  gs.insert(point(-2*A + 2*B));
  gs.insert(point(2*A - 2*B));
  gs.insert(closure_point(2*A + 2*B));
  const Rational_Box box(gs);
  Rational_Box expected(2);
  expected.add_constraint(A >= -2);
  expected.add_constraint(A <= 2);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 2);
  return check_result(box, expected);
}


/*! @verifies PPL-SPEC-001046 */
bool
box_generator_endpoints_match_interval_topology() {
  const Variable A(0), B(1);
  Generator_System rows;
  rows.insert(closure_point(-2*A+B));
  rows.insert(point(B));
  rows.insert(point(2*A+B));
  rows.insert(closure_point(4*A+B));
  const TBox box(rows);
  NNC_Polyhedron literal(2);
  literal.add_constraint(B == 1);
  if (TBox::interval_type::is_always_topologically_closed()) {
    literal.add_constraint(A >= -2); literal.add_constraint(A <= 4);
  }
  else {
    literal.add_constraint(A > -2); literal.add_constraint(A < 4);
  }
  return box.OK() && NNC_Polyhedron(box) == literal;
}

/*! @verifies PPL-SPEC-001046 */
bool
box_generator_rays_and_lines_have_literal_one_sided_bounds() {
  const Variable A(0), B(1), C(2), D(3);
  for (int sign : {-1, 1}) {
    Generator_System rows;
    rows.insert(point(2*A-B+3*C));
    rows.insert(ray(sign*(A-2*B)));
    rows.insert(line(C));
    rows.set_space_dimension(4);
    const TBox box(rows);
    C_Polyhedron literal(4);
    if (sign > 0) {
      literal.add_constraint(A >= 2); literal.add_constraint(B <= -1);
    }
    else {
      literal.add_constraint(A <= 2); literal.add_constraint(B >= -1);
    }
    literal.add_constraint(D == 0);
    if (!box.OK() || C_Polyhedron(box) != literal || box.constrains(C))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001046 */
bool
box_rejects_nonpoint_systems_then_accepts_the_repaired_generators() {
  const Variable A(0), B(1);
  for (int kind : {0, 1, 2}) {
    Generator_System rows;
    if (kind == 0) rows.insert(closure_point(-2*A+B));
    else if (kind == 1) rows.insert(ray(A));
    else rows.insert(line(A));
    const Generator_System saved(rows);
    bool caught = false;
    try { const TBox invalid(rows); }
    catch (const std::invalid_argument&) { caught = true; }
    if (!caught || rows != saved || !rows.OK())
      return false;
    rows.insert(point(2*A+B));
    const TBox box(rows);
    NNC_Polyhedron literal(2);
    literal.add_constraint(B == 1);
    if (kind == 0) {
      if (TBox::interval_type::is_always_topologically_closed())
        literal.add_constraint(A >= -2);
      else literal.add_constraint(A > -2);
      literal.add_constraint(A <= 2);
    }
    else if (kind == 1) literal.add_constraint(A >= 2);
    if (!box.OK() || NNC_Polyhedron(box) != literal)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001046 */
bool
box_of_separated_points_is_the_coordinate_product_not_the_segment() {
  const Variable A(0), B(1), C(2), D(3);
  for (bool reverse : {false, true}) {
    Generator_System rows;
    const Generator p = point(2*B-C);
    const Generator q = point(4*A-2*B+3*C);
    rows.insert(reverse ? q : p); rows.insert(reverse ? p : q);
    rows.set_space_dimension(4);
    const TBox box(rows);
    C_Polyhedron literal(4);
    literal.add_constraint(A >= 0); literal.add_constraint(A <= 4);
    literal.add_constraint(B >= -2); literal.add_constraint(B <= 2);
    literal.add_constraint(C >= -1); literal.add_constraint(C <= 3);
    literal.add_constraint(D == 0);
    if (!box.OK() || C_Polyhedron(box) != literal)
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_generator_system_constructs_empty_box);
  DO_TEST(reject_closure_points_without_included_point);
  DO_TEST(reject_rays_without_included_point);
  DO_TEST(derive_coordinate_bounds_from_points_and_ray);
  DO_TEST(derive_bounding_box_from_polyhedral_generators);
  DO_TEST(preserve_open_bounds_from_nnc_generators);
  DO_TEST(empty_and_zero_dimensional_generators_preserve_dimension);
  DO_TEST(fractional_singleton_preserves_coordinate_divisors);
  DO_TEST(rational_point_hull_compares_unlike_divisors);
  DO_TEST(closure_only_extrema_produce_open_endpoints);
  DO_TEST(included_point_witnesses_close_selected_endpoints);
  DO_TEST(redundant_closure_points_do_not_open_attained_endpoints);
  DO_TEST(positive_ray_frees_only_increasing_coordinates);
  DO_TEST(negative_ray_frees_only_decreasing_coordinates);
  DO_TEST(distinct_opposing_rays_free_shared_coordinates);
  DO_TEST(line_frees_only_its_nonzero_coordinates);
  DO_TEST(mixed_generators_preserve_open_and_fixed_endpoints);
  DO_TEST(sparse_directions_preserve_zero_coordinates);
  DO_TEST(reject_pointless_lines_and_mixed_directions);
  DO_TEST(different_points_can_attain_different_coordinate_endpoints);
  DO_TEST(box_generator_endpoints_match_interval_topology);
  DO_TEST(box_generator_rays_and_lines_have_literal_one_sided_bounds);
  DO_TEST(box_rejects_nonpoint_systems_then_accepts_the_repaired_generators);
  DO_TEST(box_of_separated_points_is_the_coordinate_product_not_the_segment);
END_MAIN
