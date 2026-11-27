/* Test construction of grids from polyhedron.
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

// Grid(ph) - non-empty polyhedron
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
polyhedron_grid_hull_retains_only_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(B == 0);
  cs.insert(A >= 0);
  cs.insert(C > 0);

  NNC_Polyhedron ph(cs);
  Grid gr(ph);

  Grid known_gr(3);
  known_gr.add_constraint(B == 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}

// Grid(ph) - empty polyhedron
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
empty_polyhedron_has_empty_grid_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(B == 0);
  cs.insert(A >= 0);
  cs.insert(B >= 1);
  cs.insert(C > 0);

  NNC_Polyhedron ph(cs);
  Grid gr(ph);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}

// Grid(ph) - zero dimension universe polyhedron
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
zero_dimensional_universe_polyhedron_has_universe_grid_hull() {

  NNC_Polyhedron ph(0);
  Grid gr(ph);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}

// Grid(ph) - zero dimension empty polyhedron
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
zero_dimensional_empty_polyhedron_has_empty_grid_hull() {

  NNC_Polyhedron ph(0, EMPTY);
  Grid gr(ph);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}

// Grid(ph) - non-empty polyhedron constructed from generators
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
point_and_ray_polyhedron_grid_hull_is_affine_plane() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System cs;
  cs.insert(point(A + B, 3));
  cs.insert(ray(A - C));
  cs.insert(point());

  C_Polyhedron ph(cs);
  Grid gr(ph);

  Grid known_gr(3);
  known_gr.add_constraint(A - B + C == 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");
  print_generators(gr, "*** gr(ph) ***");

  return ok;
}

/* Grid(ph) - non-empty and non-universe grid built from
   C_polyhedron constructed from generators */
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
rational_points_and_line_determine_shifted_affine_plane() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System cs;
  cs.insert(point(A + B, 3));
  cs.insert(line(A - C));
  cs.insert(point(3 * C, 2));

  C_Polyhedron ph(cs);

  Grid gr(ph);

  print_constraints(ph, "*** ph ***");

  Grid known_gr(3);
  known_gr.add_constraint(2*A + 7*B + 2*C == 3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");
  print_generators(gr, "*** gr(ph) ***");

  print_congruences(known_gr, "*** known_gr(ph) ***");
  print_generators(known_gr, "*** known_gr(ph) ***");

  return ok;
}

/* Grid(ph) - universe grid built from
   non-universe C_polyhedron constructed from generators */
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
affinely_independent_points_have_universe_grid_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System cs;
  if constexpr (PPL_COEFFICIENT_BITS == 8) {
    // The first three points are noncollinear in the A-B plane, and
    // the fourth leaves that plane. The common denominator is six.
    cs.insert(point(A + B, 2));
    cs.insert(point(A, 2));
    cs.insert(point(B, 3));
    cs.insert(point(C));
  }
  else {
    cs.insert(point(A + B, 3));
    cs.insert(point(3 * A, 2));
    cs.insert(point(B, 7));
    cs.insert(point(5 * C));
  }

  C_Polyhedron ph(cs);

  Grid gr(ph);

  print_constraints(ph, "*** ph ***");

  Grid known_gr(3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");
  print_generators(gr, "*** gr(ph) ***");

  return ok;
}

// Grid(ph) - universe polyhedron
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
universe_polyhedron_has_universe_grid_hull() {

  NNC_Polyhedron ph(5);
  Grid gr(ph);

  Grid known_gr(5);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}

/* Grid(ph) - non-empty and non-universe grid built from
   C_polyhedron constructed from generators; The complexity
   limit allows the detection of implicit equalities from
   any generator system*/
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
integral_points_and_line_determine_shifted_affine_plane() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System cs;
  cs.insert(point(A + B));
  cs.insert(line(A - C));
  cs.insert(point(3 * C));

  C_Polyhedron ph(cs);

  Grid gr(ph, POLYNOMIAL_COMPLEXITY);

  print_constraints(ph, "*** ph ***");

  Grid known_gr(3);
  known_gr.add_constraint(A + 2*B + C == 3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");
  print_generators(gr, "*** gr(ph) ***");

  print_congruences(known_gr, "*** known_gr(ph) ***");
  print_generators(known_gr, "*** known_gr(ph) ***");

  return ok;
}

/* Grid(ph) - non-empty and non-universe grid built from
   C_polyhedron constructed from constraints; The complexity
   is unlimited so it is able to detect the implicit equality */
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
opposite_polyhedral_bounds_produce_grid_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(B >= 0);
  cs.insert(B <= 0);
  cs.insert(A >= 0);

  C_Polyhedron ph(cs);
  Grid gr(ph, ANY_COMPLEXITY);

  Grid known_gr(2);
  known_gr.add_constraint(B == 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}

/* Grid(ph) - non-empty and non-universe grid built from
   C_polyhedron constructed from constraints; The complexity
   is limited to be polynomial so it is unable to detect the
   implicit equality */
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
polynomial_conversion_of_polyhedral_opposite_bounds() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(B >= 0);
  cs.insert(B <= 0);
  cs.insert(A >= 0);

  C_Polyhedron ph(cs);
  Grid gr(ph, POLYNOMIAL_COMPLEXITY);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}

/* Grid(ph) - non-empty and non-universe grid built from
   C_polyhedron constructed from constraints; The complexity
   is limited to that of simplex so it is unable to detect the
   implicit equality */
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
simplex_conversion_of_polyhedral_opposite_bounds() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(B >= 0);
  cs.insert(B <= 0);
  cs.insert(A >= 0);

  C_Polyhedron ph(cs);
  Grid gr(ph, SIMPLEX_COMPLEXITY);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ph) ***");

  return ok;
}


// ANY_COMPLEXITY promises the affine hull.  Restricted complexities must
// still contain it; these checks do not prescribe their precision.
/*!
  @verifies PPL-SPEC-001315
*/
bool
check_rational_affine_hull(const NNC_Polyhedron& ph, const Grid& expected) {
  bool ok = true;
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY,
                                      SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    const Grid actual(ph, complexity);
    const bool case_ok = actual.space_dimension() == ph.space_dimension()
      && actual.contains(expected) && actual.OK()
      && (complexity != ANY_COMPLEXITY || actual == expected);
    nout << "rational affine hull, complexity "
         << static_cast<int>(complexity) << ": " << case_ok << "\n";
    if (!case_ok) {
      print_congruences(actual, "*** actual rational affine hull ***");
      print_congruences(expected, "*** expected rational affine hull ***");
    }
    ok &= case_ok;
  }
  return ok;
}

// A rational anchor, a ray and a line span the plane 2A-3B+C=1.
// The closure point lies in that plane and cannot create discreteness.
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
rational_anchor_ray_and_closure_point_span_affine_plane() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(closure_point(C));
  gs.insert(point(A, 2));
  gs.insert(ray(3*A + 2*B));
  gs.insert(line(A - 2*C));
  const NNC_Polyhedron ph(gs);
  Grid expected(3);
  expected.add_constraint(2*A - 3*B + C == 1);
  return check_rational_affine_hull(ph, expected);
}

// Removing the segment endpoints does not change its affine hull.
// The unused C coordinate and rational fixed D coordinate are retained.
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
open_segment_grid_hull_retains_unused_and_fixed_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
  gs.insert(closure_point(5*A + 5*B + 21*D, 15));
  gs.insert(closure_point(10*A + 10*B + 21*D, 15));
  gs.insert(point(15*A + 15*B + 42*D, 30));
  const NNC_Polyhedron ph(gs);
  Grid expected(4);
  expected.add_constraint(A == B);
  expected.add_constraint(C == 0);
  expected.add_constraint(5*D == 7);
  return check_rational_affine_hull(ph, expected);
}

// A rational singleton has a zero-dimensional affine hull even though
// its ambient vector space has four dimensions.
/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
rational_singleton_grid_hull_has_zero_affine_dimension() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
  gs.insert(point(5*A - 7*B + 11*D, 30));
  const NNC_Polyhedron ph(gs);
  Grid expected(4);
  expected.add_constraint(6*A == 1);
  expected.add_constraint(30*B == -7);
  expected.add_constraint(C == 0);
  expected.add_constraint(30*D == 11);
  return check_rational_affine_hull(ph, expected);
}


/*!
  @verifies PPL-SPEC-001315
*/
template <typename Poly>
bool
grid_conversion_degenerate_polyhedron_histories() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      for (Complexity_Class complexity :
           {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
        const Poly source(dim, kind);
        const Grid grid(source, complexity);
        if (!grid.OK() || !source.OK() || grid != Grid(dim, kind))
          return false;
      }
    }
  }
  return true;
}

/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
grid_conversion_preserves_known_empty_and_zero_dimensional_polyhedra() {
  return grid_conversion_degenerate_polyhedron_histories<C_Polyhedron>()
    && grid_conversion_degenerate_polyhedron_histories<NNC_Polyhedron>();
}

/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
grid_of_a_relative_open_segment_is_its_full_affine_line() {
  const Variable A(0), B(1), C(2);
  for (Complexity_Class complexity :
       {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    NNC_Polyhedron source(3);
    source.add_constraint(A+B == 1); source.add_constraint(C == 2);
    source.add_constraint(B > 0); source.add_constraint(B < 2);
    const NNC_Polyhedron saved(source);
    const Grid grid(source, complexity);
    Grid literal(3);
    literal.add_constraint(A+B == 1); literal.add_constraint(C == 2);
    if (!grid.OK() || grid != literal || source != saved)
      return false;
  }
  return true;
}

/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
grid_of_a_generator_segment_has_a_line_instead_of_a_discrete_period() {
  const Variable A(0), B(1), C(2);
  for (Complexity_Class complexity :
       {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    Generator_System rows;
    rows.insert(point(2*C));
    rows.insert(point(2*A-2*B+2*C));
    const C_Polyhedron source(rows);
    const Grid grid(source, complexity);
    Grid literal(3);
    literal.add_constraint(A+B == 0); literal.add_constraint(C == 2);
    if (!grid.OK() || grid != literal
        || !grid.relation_with(grid_point(A-B+8*C, 4))
              .implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return true;
}

/*! frompolyhedron1 behavior checks.
 * @verifies PPL-SPEC-001315
 */
bool
grid_conversion_detects_pending_polyhedron_inconsistency_when_unlimited() {
  const Variable A(0), B(1);
  for (bool with_generators : {false, true}) {
    C_Polyhedron source(2);
    if (with_generators) {
      Generator_System rows;
      rows.insert(point()); rows.insert(point(A));
      rows.insert(line(B));
      source = C_Polyhedron(rows);
      source.add_constraint(A >= 2);
    }
    else {
      source.add_constraint(A >= 0);
      source.add_constraint(A <= -1);
    }
    const Grid empty(source, ANY_COMPLEXITY);
    if (!empty.OK() || empty != Grid(2, EMPTY) || !source.is_empty())
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(polyhedron_grid_hull_retains_only_equalities);
  DO_TEST(empty_polyhedron_has_empty_grid_hull);
  DO_TEST(zero_dimensional_universe_polyhedron_has_universe_grid_hull);
  DO_TEST(zero_dimensional_empty_polyhedron_has_empty_grid_hull);
  DO_TEST(point_and_ray_polyhedron_grid_hull_is_affine_plane);
  DO_TEST(rational_points_and_line_determine_shifted_affine_plane);
  DO_TEST(affinely_independent_points_have_universe_grid_hull);
  DO_TEST(universe_polyhedron_has_universe_grid_hull);
  DO_TEST(integral_points_and_line_determine_shifted_affine_plane);
  DO_TEST(opposite_polyhedral_bounds_produce_grid_equality);
  DO_TEST(polynomial_conversion_of_polyhedral_opposite_bounds);
  DO_TEST(simplex_conversion_of_polyhedral_opposite_bounds);
  DO_TEST(rational_anchor_ray_and_closure_point_span_affine_plane);
  DO_TEST(open_segment_grid_hull_retains_unused_and_fixed_coordinates);
  DO_TEST(rational_singleton_grid_hull_has_zero_affine_dimension);
  DO_TEST(grid_conversion_preserves_known_empty_and_zero_dimensional_polyhedra);
  DO_TEST(grid_of_a_relative_open_segment_is_its_full_affine_line);
  DO_TEST(grid_of_a_generator_segment_has_a_line_instead_of_a_discrete_period);
  DO_TEST(grid_conversion_detects_pending_polyhedron_inconsistency_when_unlimited);
END_MAIN
