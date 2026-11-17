/* Test Box::Box(const NNC_Polyhedron&, Complexity_Class).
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

// An unbounded NNC polyhedron in 4D but bounded in 2D
// with strict inequality and closure points at the lower bound.
/*! @verifies PPL-SPEC-001049 */
bool
strict_relational_halfspace_opens_derived_bounds() {
  Variable x(1);
  Variable y(2);
  Variable z(3);

  NNC_Polyhedron ph(4);
  ph.add_constraint(3 * x + y > 2);
  ph.add_constraint(x <= 4);
  ph.add_constraint(y <= 4);
  ph.add_constraint(z >= 5);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  // Same precision for both complexities.
  TBox known_box(4);
  known_box.add_constraint(3*x > -2);
  known_box.add_constraint(x <= 4);
  known_box.add_constraint(y > -10);
  known_box.add_constraint(y <= 4);
  known_box.add_constraint(z >= 5);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A bounded NNC polyhedron with strict inequalities
// causing upper and lower bounds of the box to be open.
/*! @verifies PPL-SPEC-001049 */
bool
strict_upper_bound_opens_derived_opposite_endpoint() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph(2);
  ph.add_constraint(3 * x + y >= 2);
  ph.add_constraint(x < 4);
  ph.add_constraint(y <= 4);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  // Same precision for both complexities.
  TBox known_box(2);
  known_box.add_constraint(3*x >= -2);
  known_box.add_constraint(x < 4);
  known_box.add_constraint(y > -10);
  known_box.add_constraint(y <= 4);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// An empty polyhedron in 2D defined using strict constraints.
/*! @verifies PPL-SPEC-001049 */
bool
contradictory_strict_polyhedron_converts_to_empty_box() {
  Variable x(0);
  Variable y(1);
  NNC_Polyhedron ph(2);
  ph.add_constraint(x > 0);
  ph.add_constraint(x < 0);
  ph.add_constraint(y > 0);
  ph.add_constraint(y < 0);

  Rational_Box pbox(ph, POLYNOMIAL_COMPLEXITY);

  Rational_Box nbox(ph);

  NNC_Polyhedron known_ph(2, EMPTY);
  NNC_Polyhedron known_pph(pbox);
  NNC_Polyhedron known_nph(nbox);

  bool ok = (ph == known_ph && ph == known_nph && ph == known_ph);

  print_generators(ph, "*** ph ***");
  print_generators(known_pph, "*** known_pph ***");
  print_generators(known_nph, "*** known_nph ***");

  return ok;
}

// SIMPLEX_COMPLEXITY promises an enclosure, not the smallest box.  Check
// soundness against the actual NNC set and its independently given closure;
// report equality with the literal coordinate hull only as a precision detail.
// Construct first, before any query can materialize the input's generators.
/*!
  @verifies PPL-SPEC-001049
*/
template <typename Box_Type>
bool
check_strict_simplex_enclosure(const NNC_Polyhedron& source,
                              const C_Polyhedron& literal_closure,
                              const Rational_Box& coordinate_hull) {
  const NNC_Polyhedron before(source);
  const Box_Type actual(source, SIMPLEX_COMPLEXITY);
  const NNC_Polyhedron represented(actual);
  NNC_Polyhedron closed_source(source);
  closed_source.topological_closure_assign();
  const NNC_Polyhedron expected_closure(literal_closure);
  const NNC_Polyhedron literal_box(coordinate_hull);
  print_constraints(actual, "*** simplex enclosure ***");
  print_generators(literal_closure, "*** independent closure vertices/rays ***");
  nout << "literal closed coordinate hull retained: "
       << (Rational_Box(actual) == coordinate_hull) << endl;
  return actual.OK() && source == before
    && closed_source == expected_closure
    && literal_box.contains(expected_closure)
    && represented.contains(source);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_open_affine_segment() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A > 0);
  source.add_constraint(A < 1);
  source.add_constraint(B == A + 1);
  C_Polyhedron closure(2, EMPTY);
  closure.add_generator(point(B));
  closure.add_generator(point(A + 2*B));
  Rational_Box hull(2);
  hull.add_constraint(A >= 0);
  hull.add_constraint(A <= 1);
  hull.add_constraint(B >= 1);
  hull.add_constraint(B <= 2);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_strict_triangle() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A > 0);
  source.add_constraint(B > 0);
  source.add_constraint(A + B < 2);
  C_Polyhedron closure(2, EMPTY);
  closure.add_generator(point());
  closure.add_generator(point(2*A));
  closure.add_generator(point(2*B));
  Rational_Box hull(2);
  hull.add_constraint(A >= 0);
  hull.add_constraint(A <= 2);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 2);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_mixed_open_parallelogram() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A - B > 0);
  source.add_constraint(A - B < 1);
  source.add_constraint(B >= 1);
  source.add_constraint(B <= 2);
  C_Polyhedron closure(2, EMPTY);
  closure.add_generator(point(A + B));
  closure.add_generator(point(2*A + B));
  closure.add_generator(point(2*A + 2*B));
  closure.add_generator(point(3*A + 2*B));
  Rational_Box hull(2);
  hull.add_constraint(A >= 1);
  hull.add_constraint(A <= 3);
  hull.add_constraint(B >= 1);
  hull.add_constraint(B <= 2);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_dyadic_reflected_equality() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A > -1);
  source.add_constraint(A <= 1);
  source.add_constraint(A + 2*B == 3);
  C_Polyhedron closure(2, EMPTY);
  closure.add_generator(point(-A + 2*B));
  closure.add_generator(point(A + B));
  Rational_Box hull(2);
  hull.add_constraint(A >= -1);
  hull.add_constraint(A <= 1);
  hull.add_constraint(B >= 1);
  hull.add_constraint(B <= 2);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_lineality_and_unused_frame() {
  const Variable A(0), B(1), C(2), D(3);
  NNC_Polyhedron source(4);
  source.add_constraint(A > -1);
  source.add_constraint(A < 1);
  source.add_constraint(2*B - A == 1);
  source.add_constraint(D == -2);
  C_Polyhedron closure(4, EMPTY);
  closure.add_generator(point(-A - 2*D));
  closure.add_generator(point(A + B - 2*D));
  closure.add_generator(line(C));
  Rational_Box hull(4);
  hull.add_constraint(A >= -1);
  hull.add_constraint(A <= 1);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 1);
  hull.add_constraint(D == -2);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_strict_cut_with_opposing_ray() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron source(3);
  source.add_constraint(2*A > 1);
  source.add_constraint(A + B == 1);
  source.add_constraint(C >= 2);
  source.add_constraint(C <= 3);
  C_Polyhedron closure(3, EMPTY);
  closure.add_generator(point(A + B + 4*C, 2));
  closure.add_generator(point(A + B + 6*C, 2));
  closure.add_generator(ray(A - B));
  Rational_Box hull(3);
  hull.add_constraint(2*A >= 1);
  hull.add_constraint(2*B <= 1);
  hull.add_constraint(C >= 2);
  hull.add_constraint(C <= 3);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_strict_facet_with_attained_coordinate_extrema() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A >= 0);
  source.add_constraint(B >= 0);
  source.add_constraint(A + B > 1);
  source.add_constraint(A + B <= 3);
  C_Polyhedron closure(2, EMPTY);
  closure.add_generator(point(A));
  closure.add_generator(point(3*A));
  closure.add_generator(point(3*B));
  closure.add_generator(point(B));
  Rational_Box hull(2);
  hull.add_constraint(A >= 0);
  hull.add_constraint(A <= 3);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 3);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_pending_closed_contradiction_with_strict_frame() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A >= 2);
  source.add_constraint(A <= 1);
  source.add_constraint(B > 0);
  source.add_constraint(B < 1);
  // The contradiction survives closing the strict rows.  Do not query
  // emptiness before conversion: the constructor must see pending input.
  const C_Polyhedron closure(2, EMPTY);
  const Rational_Box hull(2, EMPTY);
  return check_strict_simplex_enclosure<TBox>(source, closure, hull);
}

} // namespace

BEGIN_MAIN
  DO_TEST(strict_relational_halfspace_opens_derived_bounds);
  DO_TEST(strict_upper_bound_opens_derived_opposite_endpoint);
  DO_TEST(contradictory_strict_polyhedron_converts_to_empty_box);
  DO_TEST(simplex_open_affine_segment);
  DO_TEST(simplex_strict_triangle);
  DO_TEST(simplex_mixed_open_parallelogram);
  DO_TEST(simplex_dyadic_reflected_equality);
  DO_TEST(simplex_lineality_and_unused_frame);
  DO_TEST(simplex_strict_cut_with_opposing_ray);
  DO_TEST(simplex_strict_facet_with_attained_coordinate_extrema);
  DO_TEST(simplex_pending_closed_contradiction_with_strict_frame);
END_MAIN
