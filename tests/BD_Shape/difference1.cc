/* Test BD_Shape::difference_assign().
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
#include <cstdint>

namespace {

/*! @verifies PPL-SPEC-001100 */
bool
empty_left_difference_stays_empty() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(A <= -2);
  bds1.add_constraint(B == 0);

  TBD_Shape bds2(2);
  bds2.add_constraint(A >= 0);
  bds2.add_constraint(A <= 2);
  bds2.add_constraint(B >= 0);
  bds2.add_constraint(B <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** ph2 ***");

  bds1.difference_assign(bds2);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.difference_assign(ph2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001100 */
bool
zero_dimensional_universe_minus_itself_is_empty() {
  TBD_Shape bds1;
  TBD_Shape bds2;

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.difference_assign(bds2);

  Constraint_System cs;
  cs.insert(Linear_Expression(-4) >= 0);
  BD_Shape<mpq_class> known_result(cs);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.difference_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001100 */
bool
rectangle_difference_retains_diagonal_separation() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x <= 2);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(y <= 5);
  bds1.add_constraint(y >= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(x >= 1);
  bds2.add_constraint(y <= 4);
  bds2.add_constraint(y >= 1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.difference_assign(bds2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y <= 5);
  known_result.add_constraint(y >= 2);
  known_result.add_constraint(y - x >= 1);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.difference_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001100 */
bool
subtracting_empty_shape_preserves_shape() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x <= 8);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(y <= 7);
  bds1.add_constraint(y >= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(x >= 1);
  bds2.add_constraint(y <= 0);
  bds2.add_constraint(y >= 1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.difference_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.difference_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001100 */
bool
subtracting_covering_rectangle_is_empty() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x <= 8);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(y <= 7);
  bds1.add_constraint(y >= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(x <= 9);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(y <= 8);
  bds2.add_constraint(y >= 1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.difference_assign(bds2);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.difference_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001100 */
bool
subtracting_partial_boundary_preserves_closed_shape() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(x <= 8);
  bds1.add_constraint(y <= 7);
  bds1.add_constraint(y >= 1);
  bds1.add_constraint(z <= 2);

  TBD_Shape bds2(3);
  bds2.add_constraint(x == 8);
  bds2.add_constraint(y <= 2);
  bds2.add_constraint(y >= 1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.difference_assign(bds2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 8);
  known_result.add_constraint(y <= 7);
  known_result.add_constraint(y >= 1);
  known_result.add_constraint(z <= 2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.difference_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001100 */
bool
subtracting_full_side_tightens_closed_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(B <= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(A >= 2);
  bds2.add_constraint(A <= 4);
  bds2.add_constraint(B >= 0);
  bds2.add_constraint(B <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 2);

  bds1.difference_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.difference_assign(bds2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*! @verifies PPL-SPEC-001100 */
bool
reject_difference_between_different_dimensions() {
  TBD_Shape bds1(3);
  TBD_Shape bds2(5);

  try {
    // This is an incorrect use of method
    // BD_Shape::difference_assign(bds2): it is impossible to apply
    // this method to two polyhedra of different dimensions.
    bds1.difference_assign(bds2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


// These literal bounds are exactly representable in every fixture instance.
// Do not use the integral check_result overload, which permits precision loss.
/*!
  @verifies PPL-SPEC-001100
*/
bool
check_exact_result(const TBD_Shape& computed, const BD_Shape<mpq_class>& expected) {
  return computed.space_dimension() == expected.space_dimension()
    && computed.OK() && BD_Shape<mpq_class>(computed) == expected;
}

// Write e for A - B.  The third coordinate remains independent of e.
/*! @verifies PPL-SPEC-001100 */
bool
equality_complement_positive_side() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape x(3);
  x.add_constraint(A - B >= 1);
  x.add_constraint(A - B <= 2);
  x.add_constraint(C >= -1);
  x.add_constraint(C <= 1);
  TBD_Shape y(3);
  y.add_constraint(A - B == 0);
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(A - B >= 1);
  expected.add_constraint(A - B <= 2);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 1);

  // Every receiver point has e > 0 and is outside the removed hyperplane.
  x.difference_assign(y);
  print_constraints(x, "*** positive-side difference ***");
  return check_exact_result(x, expected) && x.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
equality_complement_negative_side() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape x(3);
  x.add_constraint(A - B >= -2);
  x.add_constraint(A - B <= -1);
  x.add_constraint(C >= -1);
  x.add_constraint(C <= 1);
  TBD_Shape y(3);
  y.add_constraint(A - B == 0);
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(A - B >= -2);
  expected.add_constraint(A - B <= -1);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 1);

  // This reverses which closed halfspace complement is disjoint from x.
  x.difference_assign(y);
  print_constraints(x, "*** negative-side difference ***");
  return check_exact_result(x, expected) && x.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
equality_boundary_requires_closed_hull() {
  Variable A(0);
  Variable B(1);
  TBD_Shape x(2);
  x.add_constraint(A - B >= 0);
  x.add_constraint(A - B <= 2);

  TBD_Shape y(2);
  y.add_constraint(A - B == 0);
  BD_Shape<mpq_class> expected(2);
  expected.add_constraint(A - B >= 0);
  expected.add_constraint(A - B <= 2);


  // The concrete remainder has 0 < e <= 2; its closed hull restores e=0.
  x.difference_assign(y);
  print_constraints(x, "*** removed boundary and closed hull ***");
  return check_exact_result(x, expected) && x.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
overlapping_relational_strips() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape x(3);
  x.add_constraint(A - B >= 0);
  x.add_constraint(A - B <= 4);
  x.add_constraint(C == 1);
  TBD_Shape y(3);
  y.add_constraint(A - B >= 2);
  y.add_constraint(A - B <= 6);
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(A - B >= 0);
  expected.add_constraint(A - B <= 2);
  expected.add_constraint(C == 1);

  // [0,4] \ [2,6] = [0,2) in e, independently of the free coordinate.
  x.difference_assign(y);
  print_constraints(x, "*** overlapping-strip difference ***");
  return check_exact_result(x, expected) && x.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
receiver_in_removed_hyperplane() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape x(3);
  x.add_constraint(A - B == 1);
  x.add_constraint(C >= 0);
  x.add_constraint(C <= 2);
  TBD_Shape y(3);
  y.add_constraint(A - B == 1);
  BD_Shape<mpq_class> expected(3, EMPTY);

  // Every receiver point is removed, despite the free coordinate.
  x.difference_assign(y);
  print_constraints(x, "*** contained affine frame removed ***");
  return check_exact_result(x, expected) && x.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
disjoint_parallel_affine_frames() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape x(3);
  x.add_constraint(A - B == 1);
  x.add_constraint(C >= 0);
  x.add_constraint(C <= 2);
  TBD_Shape y(3);
  y.add_constraint(A - B == -1);
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(A - B == 1);
  expected.add_constraint(C >= 0);
  expected.add_constraint(C <= 2);

  // The equalities e=1 and e=-1 cannot hold at the same point.
  x.difference_assign(y);
  print_constraints(x, "*** disjoint parallel affine frames ***");
  return check_exact_result(x, expected) && x.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
removed_middle_strip_requires_convex_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape x(3);
  x.add_constraint(A - B >= 0);
  x.add_constraint(A - B <= 4);
  x.add_constraint(C >= -1);
  x.add_constraint(C <= 1);
  TBD_Shape y(3);
  y.add_constraint(A - B >= 1);
  y.add_constraint(A - B <= 3);
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(A - B >= 0);
  expected.add_constraint(A - B <= 4);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 1);

  // Both e=0 and e=4 survive for every value of the other coordinates.
  // Their convex hull is the whole receiver, including the removed strip.
  x.difference_assign(y);
  print_constraints(x, "*** convex hull after removing a middle strip ***");
  return check_exact_result(x, expected) && x.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
contradictory_subtrahend_cache_histories() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape original(3);
  original.add_constraint(A - B >= 0);
  original.add_constraint(A - B <= 2);
  original.add_constraint(C >= -2);
  original.add_constraint(C <= 2);
  TBD_Shape pending(3);
  pending.add_constraint(A - B <= -1);
  pending.add_constraint(B - C <= -1);
  pending.add_constraint(C - A <= 1);
  TBD_Shape observed(pending);
  BD_Shape<mpq_class> expected(3);
  expected.add_constraint(A - B >= 0);
  expected.add_constraint(A - B <= 2);
  expected.add_constraint(C >= -2);
  expected.add_constraint(C <= 2);

  // Adding the three inequalities gives 0 <= -1, so both y's are empty.
  if (!observed.is_empty()) {
    return false;
  }
  TBD_Shape x_pending(original);
  TBD_Shape x_observed(original);
  x_pending.difference_assign(pending);
  x_observed.difference_assign(observed);
  print_constraints(x_pending, "*** pending empty subtrahend ***");
  print_constraints(x_observed, "*** observed empty subtrahend ***");
  return check_exact_result(x_pending, expected)
    && check_exact_result(x_observed, expected)
    && pending.is_empty() && observed.is_empty()
    && x_pending.OK() && x_observed.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
zero_dimensional_difference_table() {
  // R^0 consists of one point.  There are exactly two represented sets.
  TBD_Shape universe(0);
  TBD_Shape empty(0, EMPTY);
  TBD_Shape uu(universe);
  TBD_Shape ue(universe);
  TBD_Shape eu(empty);
  TBD_Shape ee(empty);
  uu.difference_assign(universe);
  ue.difference_assign(empty);
  eu.difference_assign(universe);
  ee.difference_assign(empty);
  BD_Shape<mpq_class> known_universe(0);
  BD_Shape<mpq_class> known_empty(0, EMPTY);
  return check_exact_result(uu, known_empty)
    && check_exact_result(ue, known_universe)
    && check_exact_result(eu, known_empty)
    && check_exact_result(ee, known_empty)
    && uu.OK() && ue.OK() && eu.OK() && ee.OK();
}

/*! @verifies PPL-SPEC-001100 */
bool
dimension_rejection_preserves_operands() {
  // Incompatible dimensions must be rejected before empty-set shortcuts.
  const auto rejected = [](dimension_type xd, dimension_type yd,
                           Degenerate_Element xkind,
                           Degenerate_Element ykind) {
    TBD_Shape x(xd, xkind);
    TBD_Shape y(yd, ykind);
    const BD_Shape<mpq_class> known_x(xd, xkind);
    const BD_Shape<mpq_class> known_y(yd, ykind);
    try {
      x.difference_assign(y);
    }
    catch (const std::invalid_argument&) {
      return x.space_dimension() == xd && y.space_dimension() == yd
        && check_exact_result(x, known_x) && check_exact_result(y, known_y)
        && x.OK() && y.OK();
    }
    return false;
  };
  return rejected(0, 1, EMPTY, UNIVERSE)
    && rejected(1, 0, UNIVERSE, EMPTY)
    && rejected(2, 3, EMPTY, EMPTY)
    && rejected(3, 2, UNIVERSE, UNIVERSE);
}


/*!
  @verifies PPL-SPEC-001100
*/
template <typename T>
bool defining_basis_and_difference_fixed_points() {
  using Shape = BD_Shape<T>;
  const Variable A(0), B(1), C(2);
  const auto cube = [](int lower, int upper) {
    Shape result(3);
    for (unsigned i = 0; i < 3; ++i) {
      result.add_constraint(Variable(i) >= lower);
      result.add_constraint(Variable(i) <= upper);
    }
    return result;
  };
  const Shape original = cube(0, 4);
  for (unsigned kind = 0; kind < 6; ++kind) {
    Shape context(3), expected(original);
    switch (kind) {
    case 0: context = cube(5, 6); break;
    case 1: context = cube(1, 3); break;
    case 2: context.add_constraint(A == B); context.add_constraint(B == C); break;
    case 3:
      context = cube(-1, 5); context.add_constraint(A >= 2);
      expected.add_constraint(A <= 2); break;
    case 4: context.add_constraint(A >= 4); break;
    default: context = cube(-1, 5); expected = Shape(3, EMPTY); break;
    }
    // Disjoint removal, an interior hole and lower-dimensional removal all
    // have the original cube as their least closed enclosure. A removed
    // boundary face also leaves that enclosure unchanged; a proper facet
    // cut is a control requiring a strict change, and a covering set empties it.
    for (unsigned history = 0; history < 3; ++history) {
      Shape value(original), donor(context), saved(context);
      if (history != 0) { (void)value.is_empty(); (void)donor.is_empty(); }
      if (history == 2) { (void)donor.minimized_constraints(); }
      value.difference_assign(donor);
      if (value != expected || donor != saved || !value.OK() || !donor.OK()) {
        nout << "difference basis/fixed point kind=" << kind
             << ", history=" << history << ", type=" << typeid(T).name() << '\n';
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001100 Checks least literal hulls with dense, closed
 * and reduced subtrahends, disjointness, boundary-only removal, complementary
 * equality branches, unchanged donors and a proper facet-cut control. */
bool dense_and_reduced_difference_histories() {
  bool ok = defining_basis_and_difference_fixed_points<mpq_class>()
    && defining_basis_and_difference_fixed_points<mpz_class>()
    && defining_basis_and_difference_fixed_points<std::int8_t>()
    && defining_basis_and_difference_fixed_points<std::int32_t>();
#if PPL_SUPPORTED_DOUBLE
  struct Rounding {
    fpu_rounding_control_word_type saved
      = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
    ~Rounding() { fpu_restore_rounding_direction(saved); }
  } rounding;
  ok = defining_basis_and_difference_fixed_points<double>() && ok;
#endif
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_left_difference_stays_empty);
  DO_TEST(zero_dimensional_universe_minus_itself_is_empty);
  DO_TEST(rectangle_difference_retains_diagonal_separation);
  DO_TEST(subtracting_empty_shape_preserves_shape);
  DO_TEST(subtracting_covering_rectangle_is_empty);
  DO_TEST(subtracting_partial_boundary_preserves_closed_shape);
  DO_TEST(subtracting_full_side_tightens_closed_bound);
  DO_TEST(reject_difference_between_different_dimensions);
  DO_TEST(equality_complement_positive_side);
  DO_TEST(equality_complement_negative_side);
  DO_TEST(equality_boundary_requires_closed_hull);
  DO_TEST(overlapping_relational_strips);
  DO_TEST(receiver_in_removed_hyperplane);
  DO_TEST(disjoint_parallel_affine_frames);
  DO_TEST(removed_middle_strip_requires_convex_hull);
  DO_TEST(contradictory_subtrahend_cache_histories);
  DO_TEST(zero_dimensional_difference_table);
  DO_TEST(dimension_rejection_preserves_operands);
  DO_TEST(dense_and_reduced_difference_histories);
END_MAIN
