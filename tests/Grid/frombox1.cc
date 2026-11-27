/* Test Grid::Grid(const Box&).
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
#include <cfenv>

namespace {

/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
box_conversion_retains_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A == 5);
  cs.insert(B <= 7);
  TBox box(cs);

  Grid gr(box);

  Grid known_result(2);

  known_result.refine_with_constraints(cs);

  bool ok = gr == known_result;

  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
box_conversion_recognizes_coincident_bounds_as_equality() {
  Variable A(0);

  Constraint_System cs;
  cs.insert(A >= 5);
  cs.insert(A <= 5);
  TBox box(cs);

  Grid gr(box);

  Grid known_result(1);
  known_result.refine_with_constraint(A == 5);

  bool ok = gr == known_result;

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Three rational singleton coordinates share the denominator 30;
// the remaining coordinate spans a real line.
/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
rational_singleton_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Box<rt_r_oc> box(4);
  box.add_constraint(2*A == 1);
  box.add_constraint(3*B == -2);
  box.add_constraint(5*C == 7);
  Grid gr(box);

  Grid_Generator_System gs;
  gs.insert(grid_point(15*A - 20*B + 42*C, 30));
  gs.insert(grid_line(D));
  Grid known_result(gs);

  const bool ok = gr == known_result && gr.space_dimension() == 4
    && gr.OK();
  print_generators(gr, "*** rational singleton coordinates ***");
  return ok;
}

// Every coordinate has an interval with positive width.  Its affine
// hull is a real line, whether the bounds are strict or one-sided.
/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
interval_affine_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Box<rt_r_oc> box(3);
  box.add_constraint(A > -2);
  box.add_constraint(A < 3);
  box.add_constraint(B >= 7);
  box.add_constraint(C <= -5);
  Grid gr(box);

  Grid known_result(3);
  const bool ok = gr == known_result && gr.space_dimension() == 3
    && gr.OK();
  print_generators(gr, "*** interval affine hull ***");
  return ok;
}

// R^0 consists of the empty tuple.  An empty box has no affine hull
// points, including when emptiness follows from incompatible bounds.
/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
empty_and_zero_dimensional_boxes() {
  Variable A(0);

  Box<rt_r_oc> zero_universe(0);
  Box<rt_r_oc> zero_empty(0, EMPTY);
  Box<rt_r_oc> empty(3);
  empty.add_constraint(A >= 2);
  empty.add_constraint(A <= 1);

  Grid gr_zero_universe(zero_universe);
  Grid gr_zero_empty(zero_empty);
  Grid gr_empty(empty);
  Grid known_zero_universe(0);
  Grid known_zero_empty(0, EMPTY);
  Grid known_empty(3, EMPTY);

  return gr_zero_universe == known_zero_universe
    && gr_zero_empty == known_zero_empty
    && gr_empty == known_empty
    && gr_zero_universe.space_dimension() == 0
    && gr_zero_empty.space_dimension() == 0
    && gr_empty.space_dimension() == 3
    && gr_zero_universe.OK() && gr_zero_empty.OK() && gr_empty.OK();
}

// Additional closed rational-box conversion histories.
// Universe box.
/*! @verifies PPL-SPEC-001312 */
bool
universe_box_has_universe_grid_hull() {
  Rational_Box box(2);

  Grid gr(box);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// A 2D box which is a line parallel to the x axis.
/*! @verifies PPL-SPEC-001312 */
bool
box_with_fixed_coordinate_has_line_grid_hull() {
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(3*B == 2);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_constraint(3*B == 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// A 2D box that is a point, with divisors.
/*! @verifies PPL-SPEC-001312 */
bool
rational_box_singleton_has_point_grid_hull() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(3*A == -2);
  box.add_constraint(B == -10);

  Grid gr(box);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-2*A - 30*B, 3));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// A 3D box which is a 2D plane.
/*! @verifies PPL-SPEC-001312 */
bool
box_with_fixed_height_has_plane_grid_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Rational_Box box(3);
  box.add_constraint(5*C == 15);

  Grid gr(box);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*C));
  known_gr.add_grid_generator(grid_line(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box ***");

  return ok;
}

// Zero-dimensional box.
/*! @verifies PPL-SPEC-001312 */
bool
zero_dimensional_box_has_zero_dimensional_grid_hull() {
  Rational_Box box(0);

  Grid gr(box);

  Grid known_gr;

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Empty box in 2D.
/*! @verifies PPL-SPEC-001312 */
bool
empty_box_has_empty_grid_hull() {
  Rational_Box box(2);
  box.set_empty();

  Grid gr(box);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// A 4D box containing a single 3D space.
/*! @verifies PPL-SPEC-001312 */
bool
box_with_fixed_fourth_coordinate_has_hyperplane_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Rational_Box box(4);
  box.add_constraint(D == 4);

  Grid gr(box);

  Grid known_gr(4);
  known_gr.add_constraint(D == 4);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Unit square.
/*! @verifies PPL-SPEC-001312 */
bool
unit_square_has_universe_grid_hull() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 1);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 1);

  Grid gr(box);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Simple box with divisor and an interval bounded only from below.
/*! @verifies PPL-SPEC-001312 */
bool
lower_bounded_box_retains_only_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(2*B == 1);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_constraint(2*B == 1);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Box with a dimension bounded only from above.
/*! @verifies PPL-SPEC-001312 */
bool
upper_bounded_box_retains_only_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A <= 3);
  box.add_constraint(2*B == 1);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_constraint(2*B == 1);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// A box having a dimension with an open bound, where
// the open bound makes the box empty.
/*! @verifies PPL-SPEC-001312 */
bool
inconsistent_open_box_has_empty_grid_hull() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A == 3);
  box.add_constraint(2*B > 1);
  box.add_constraint(2*B <= 0);

  Grid gr(box);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// Zero-dimensional empty box.
/*! @verifies PPL-SPEC-001312 */
bool
empty_zero_dimensional_box_has_empty_grid_hull() {
  Rational_Box box(0);
  box.set_empty();

  Grid gr(box);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

// A box from a higher dimension.
/*! @verifies PPL-SPEC-001312 */
bool
rational_six_dimensional_box_retains_its_free_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);

  Rational_Box box(6);
  Grid known_gr(6, EMPTY);
  if constexpr (PPL_COEFFICIENT_BITS == 8) {
    // The original common-denominator point exceeds signed 8-bit range.
    // Keep distinct denominators, both signs and the free coordinate.
    box.add_constraint(3*A == -2);
    box.add_constraint(4*B == -3);
    box.add_constraint(D == 2);
    box.add_constraint(6*E == 5);
    box.add_constraint(6*F == -5);
    known_gr.add_grid_generator(
      grid_point(-8*A - 9*B + 24*D + 10*E - 10*F, 12));
  }
  else {
    box.add_constraint(3*A == -2);
    box.add_constraint(4*B == -11);
    box.add_constraint(3*D == 18);
    box.add_constraint(7*E == 15);
    box.add_constraint(7*F == -15);
    known_gr.add_grid_generator(
      grid_point(-56*A - 231*B + 504*D + 180*E - 180*F, 84));
  }

  Grid gr(box);
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(box) ***");

  return ok;
}

// A box having a dimension with an open bound, where
// the open bound does not make the box empty.
/*! @verifies PPL-SPEC-001312 */
bool
nonempty_open_box_retains_only_coordinate_equality() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A == 3);
  box.add_constraint(2*B > 1);
  box.add_constraint(B >= 1);

  Grid gr(box);

  Grid known_gr(2);
  known_gr.add_constraint(7*A == 3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(box) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001312
*/
template <typename Interval>
bool
check_box_minimal_forms_match_fixed_axis_hulls() {
  for (dimension_type dimension : {0U, 1U, 63U, 64U, 65U, 128U}) {
    for (unsigned pattern = 0; pattern < 6; ++pattern) {
      Box<Interval> box(dimension, pattern == 4 ? EMPTY : UNIVERSE);
      Grid expected(dimension, pattern == 4 ? EMPTY : UNIVERSE);
      Grid prefix(dimension / 2, pattern == 4 ? EMPTY : UNIVERSE);
      for (dimension_type i = 0; i < dimension && pattern != 4; ++i) {
        const Variable v(i);
        if ((pattern == 1 && i % 2 == 0) || pattern == 2
            || (pattern == 5 && i + 1 < dimension)) {
          const Constraint fixed = (i % 2 ? 3 : 2)*v
            == static_cast<int>(i % 3);
          box.add_constraint(fixed);
          expected.add_constraint(fixed);
          if (i < dimension / 2) {
            prefix.add_constraint(fixed);
          }
        }
        else if (pattern == 3) {
          box.add_constraint(v > -1);
          box.add_constraint(v < 2);
        }
      }
      const Box<Interval> saved(box);
      for (Complexity_Class complexity : {ANY_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY,
                                         SIMPLEX_COMPLEXITY}) {
        Grid actual(box, complexity);
        std::ostringstream state;
        actual.ascii_dump(state);
        if (dimension >= 64 && pattern != 4
            && (state.str().find("+CM") == std::string::npos
                || state.str().find("+GM") == std::string::npos)) {
          return false;
        }
        if (!actual.OK(pattern != 4)
            || Grid(actual.minimized_congruences()) != expected
            || Grid(actual.minimized_grid_generators()) != expected
            || box != saved) {
          return false;
        }
        actual.remove_higher_space_dimensions(dimension / 2);
        if (!actual.OK(pattern != 4)
            || Grid(actual.minimized_congruences()) != prefix
            || Grid(actual.minimized_grid_generators()) != prefix) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Box hulls retain exactly their fixed axes across representation queries.
 * @verifies PPL-SPEC-001312
 */
bool
box_minimal_forms_match_fixed_axis_hulls() {
  return check_box_minimal_forms_match_fixed_axis_hulls<Rational_Box::interval_type>()
    && check_box_minimal_forms_match_fixed_axis_hulls<rt_r_oc>();
}

/*! Dyadic floating boxes have exact hulls without changing the FPU state.
 * @verifies PPL-SPEC-001312
 */
bool
box_minimal_forms_preserve_floating_environment() {
  for (dimension_type dimension : {0U, 1U, 63U, 64U, 65U}) {
    for (unsigned pattern = 0; pattern < 6; ++pattern) {
      Box<db_r_oc> box(dimension, pattern == 5 ? EMPTY : UNIVERSE);
      Grid expected(dimension, pattern == 5 ? EMPTY : UNIVERSE);
      for (dimension_type i = 0; i < dimension && pattern != 5; ++i) {
        const Variable v(i);
        if (pattern == 2 || (pattern == 1 && i % 2 == 0)) {
          const Constraint fixed = 2*v == static_cast<int>(i % 3);
          box.add_constraint(fixed);
          expected.add_constraint(fixed);
        }
        else if (pattern == 3) {
          box.add_constraint(v > -1);
          box.add_constraint(v < 2);
        }
        else if (pattern == 4) {
          box.add_constraint(v >= -1);
        }
      }
      const int mode = std::fegetround();
      const int flags = std::fetestexcept(FE_ALL_EXCEPT);
      Grid actual(box);
      if (std::fegetround() != mode || std::fetestexcept(FE_ALL_EXCEPT) != flags
          || !actual.OK(pattern != 5)
          || Grid(actual.minimized_congruences()) != expected
          || Grid(actual.minimized_grid_generators()) != expected) {
        return false;
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001030
  @verifies PPL-SPEC-001312
*/
template <typename Interval>
bool
check_canonical_box_endpoints() {
  for (dimension_type dimension : {1U, 2U, 63U, 64U, 65U}) {
    for (unsigned pattern = 0; pattern < 4; ++pattern) {
      Box<Interval> box(dimension);
      Grid expected(dimension);
      for (dimension_type i = 0; i < dimension; i += 2) {
        const Variable v(i);
        if (pattern == 0) {
          box.add_constraint(2*v == 1);
          expected.add_constraint(2*v == 1);
        }
        else if (pattern == 3) {
          box.add_constraint(v == 0);
          expected.add_constraint(v == 0);
        }
        else {
          box.add_constraint(4*v >= 1);
          box.add_constraint(pattern == 1 ? 4*v <= 3 : 2*v <= 1);
        }
        Coefficient ln, ld, un, ud;
        bool lc = false;
        bool uc = false;
        if (!box.has_lower_bound(v, ln, ld, lc)
            || !box.has_upper_bound(v, un, ud, uc) || !lc || !uc
            || ln != (pattern == 3 ? 0 : 1)
            || ld != (pattern == 0 ? 2 : pattern == 3 ? 1 : 4)
            || un != (pattern == 1 ? 3 : pattern == 3 ? 0 : 1)
            || ud != (pattern == 1 ? 4 : pattern == 3 ? 1 : 2)) {
          return false;
        }
      }
      const Box<Interval> saved(box);
      Grid actual(box);
      if (!actual.OK(true) || actual != expected || box != saved
          || Grid(actual.minimized_congruences()) != expected
          || Grid(actual.minimized_grid_generators()) != expected) {
        return false;
      }
    }
  }
  return true;
}

/*! Canonical endpoints distinguish fixed axes from positive-width intervals.
 * @verifies PPL-SPEC-001312
 * @verifies PPL-SPEC-001030
 */
bool
canonical_box_endpoints_distinguish_singletons() {
  return check_canonical_box_endpoints<Rational_Box::interval_type>()
    && check_canonical_box_endpoints<rt_r_oc>()
    && check_canonical_box_endpoints<db_r_oc>();
}


/*!
  @verifies PPL-SPEC-001030
  @verifies PPL-SPEC-001312
*/
template <typename Interval>
bool
check_negative_box_singletons() {
  for (dimension_type dimension : {1U, 4U, 63U, 64U, 65U}) {
    Box<Interval> box(dimension);
    Grid expected(dimension);
    for (dimension_type i = 0; i < dimension; ++i) {
      const Variable v(i);
      const int numerator = i % 3 == 1 ? -1 : -3;
      const int denominator = i % 3 == 0 ? 1 : i % 3 == 1 ? 2 : 4;
      const Constraint fixed = denominator*v == numerator;
      box.add_constraint(fixed);
      expected.add_constraint(fixed);
      Coefficient ln, ld, un, ud;
      bool lc = false;
      bool uc = false;
      if (!box.has_lower_bound(v, ln, ld, lc)
          || !box.has_upper_bound(v, un, ud, uc) || !lc || !uc
          || ln != numerator || un != numerator
          || ld != denominator || ud != denominator) {
        return false;
      }
    }
    const Box<Interval> saved(box);
    const int mode = std::fegetround();
    const int flags = std::fetestexcept(FE_ALL_EXCEPT);
    Grid actual(box);
    if (std::fegetround() != mode || std::fetestexcept(FE_ALL_EXCEPT) != flags
        || !actual.OK(true) || actual != expected || box != saved
        || Grid(actual.minimized_congruences()) != expected
        || Grid(actual.minimized_grid_generators()) != expected) {
      return false;
    }
  }
  return true;
}

/*! Negative singleton coordinates retain positive canonical divisors.
 * @verifies PPL-SPEC-001312
 * @verifies PPL-SPEC-001030
 */
bool
negative_box_singletons_keep_positive_divisors() {
  return check_negative_box_singletons<Rational_Box::interval_type>()
    && check_negative_box_singletons<rt_r_oc>()
    && check_negative_box_singletons<db_r_oc>();
}


/*!
  @verifies PPL-SPEC-001312
*/
template <typename Interval>
bool
check_box_lcm_anchors() {
  for (dimension_type dimension : {63U, 64U, 65U, 128U}) {
    for (unsigned pattern = 0; pattern < 4; ++pattern) {
      Box<Interval> box(dimension);
      Linear_Expression anchor(0);
      anchor.set_space_dimension(dimension);
      Grid_Generator_System expected_generators;
      const int divisor = pattern == 0 ? 1 : pattern == 3 ? 4 : 6;
      dimension_type expected_lines = 0;
      for (dimension_type i = 0; i < dimension; ++i) {
        const Variable v(i);
        if (pattern == 0 || (pattern == 1 && i % 4 == 3)) {
          expected_generators.insert(grid_line(v));
          ++expected_lines;
          continue;
        }
        const unsigned position = i % 4;
        if (pattern == 3) {
          const int numerators[] = {1, -1, 3, 0};
          const int denominators[] = {2, 4, 4, 1};
          const int coordinates[] = {2, -1, 3, 0};
          box.add_constraint(denominators[position]*v == numerators[position]);
          anchor += coordinates[position]*v;
        }
        else {
          const int numerators[] = {1, -2, 3, 0};
          const int denominators[] = {2, 3, 2, 1};
          const int coordinates[] = {3, -4, 9, 0};
          box.add_constraint(denominators[position]*v == numerators[position]);
          anchor += coordinates[position]*v;
        }
      }
      expected_generators.insert(grid_point(anchor, divisor));
      const Grid expected(expected_generators);
      const Box<Interval> saved(box);
      Grid actual(box);
      std::ostringstream before;
      actual.ascii_dump(before);
      dimension_type points = 0;
      dimension_type lines = 0;
      for (const Grid_Generator& generator : actual.grid_generators()) {
        if (generator.is_point()) {
          ++points;
          if (generator.divisor() != divisor) {
            return false;
          }
          for (dimension_type i = 0; i < dimension; ++i) {
            if (generator.coefficient(Variable(i)) != anchor.coefficient(Variable(i))) {
              return false;
            }
          }
        }
        else if (generator.is_line()) {
          ++lines;
        }
        else {
          return false;
        }
      }
      std::ostringstream after;
      actual.ascii_dump(after);
      if (before.str() != after.str() || points != 1 || lines != expected_lines
          || !actual.OK(true) || actual != expected || box != saved
          || Grid(actual.minimized_congruences()) != expected
          || Grid(actual.minimized_grid_generators()) != expected) {
        return false;
      }
    }
  }
  return true;
}

/*! LCM-scaled anchors have their primitive literal coordinates before queries.
 * @verifies PPL-SPEC-001312
 */
bool
box_lcm_anchors_are_primitive_before_queries() {
  return check_box_lcm_anchors<Rational_Box::interval_type>()
    && check_box_lcm_anchors<rt_r_oc>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(box_lcm_anchors_are_primitive_before_queries);
  DO_TEST(negative_box_singletons_keep_positive_divisors);
  DO_TEST(canonical_box_endpoints_distinguish_singletons);
  DO_TEST(box_minimal_forms_match_fixed_axis_hulls);
  DO_TEST(box_minimal_forms_preserve_floating_environment);
  DO_TEST(box_conversion_retains_fixed_coordinate);
  DO_TEST(box_conversion_recognizes_coincident_bounds_as_equality);
  DO_TEST(rational_singleton_coordinates);
  DO_TEST(interval_affine_hull);
  DO_TEST(empty_and_zero_dimensional_boxes);
  DO_TEST(universe_box_has_universe_grid_hull);
  DO_TEST(box_with_fixed_coordinate_has_line_grid_hull);
  DO_TEST(rational_box_singleton_has_point_grid_hull);
  DO_TEST(box_with_fixed_height_has_plane_grid_hull);
  DO_TEST(zero_dimensional_box_has_zero_dimensional_grid_hull);
  DO_TEST(empty_box_has_empty_grid_hull);
  DO_TEST(box_with_fixed_fourth_coordinate_has_hyperplane_hull);
  DO_TEST(unit_square_has_universe_grid_hull);
  DO_TEST(lower_bounded_box_retains_only_fixed_coordinate);
  DO_TEST(upper_bounded_box_retains_only_fixed_coordinate);
  DO_TEST(inconsistent_open_box_has_empty_grid_hull);
  DO_TEST(empty_zero_dimensional_box_has_empty_grid_hull);
  DO_TEST(rational_six_dimensional_box_retains_its_free_axis);
  DO_TEST(nonempty_open_box_retains_only_coordinate_equality);
END_MAIN
