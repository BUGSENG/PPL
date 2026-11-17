/* Test BD_Shape::drop_some_non_integer_points().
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

/*! @verifies PPL-SPEC-001129 Checks integral refinement rounds fractional lower and difference bounds. */
bool
integral_refinement_rounds_fractional_lower_and_difference_bounds() {
  Variable A(0);
  Variable B(1);

  BD_Shape<mpq_class> bds(2);

  bds.add_constraint(2*A >= 1);
  bds.add_constraint(2*B >= -1);
  bds.add_constraint(2*A - 2*B >= 1);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points();

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - B >= 1);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.drop_some_non_integer_points() ***");

  return ok;
}

/*! @verifies PPL-SPEC-001129 Checks integral refinement preserves degenerate shapes. */
bool
integral_refinement_preserves_degenerate_shapes() {
  BD_Shape<mpq_class> bds1;
  BD_Shape<mpq_class> bds2(0, EMPTY);
  BD_Shape<mpq_class> bds3(2, EMPTY);
  BD_Shape<mpq_class> bds4(2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result1(bds1);
  BD_Shape<mpq_class> known_result2(bds2);
  BD_Shape<mpq_class> known_result3(bds3);
  BD_Shape<mpq_class> known_result4(bds4);

  bds1.drop_some_non_integer_points();
  bds2.drop_some_non_integer_points();
  bds3.drop_some_non_integer_points();
  bds4.drop_some_non_integer_points();

  bool ok = (bds1 == known_result1 && bds2 == known_result2
             && bds3 == known_result3 && bds4 == known_result4);

  print_constraints(bds1, "*** after bds1.drop_some_non_integer_points() ***");
  print_constraints(bds2, "*** after bds2.drop_some_non_integer_points() ***");

  return ok;
}

/*! @verifies PPL-SPEC-001129 Checks integral refinement preserves nonnegative equality ray. */
bool
integral_refinement_preserves_nonnegative_equality_ray() {
  Variable A(0);
  Variable B(1);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(A >= 0);

  BD_Shape<mpq_class> known_result(bds);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points();

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.drop_some_non_integer_points() ***");

  return ok;
}

/*! @verifies PPL-SPEC-001129 Checks integral refinement keeps existing integer equalities. */
bool
integral_refinement_keeps_existing_integer_equalities() {
  Variable A(0);
  Variable B(1);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A == B);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points();

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A == B);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.drop_some_non_integer_points() ***");

  return ok;
}

/*! @verifies PPL-SPEC-001129 Checks fractional fixed coordinate has no integer points. */
bool
fractional_fixed_coordinate_has_no_integer_points() {
  Variable A(0);
  Variable B(1);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(2*A == 1);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points();

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.drop_some_non_integer_points() ***");

  return ok;
}

/*! @verifies PPL-SPEC-001129 Checks integral refinement rounds fractional upper bounds. */
bool
integral_refinement_rounds_fractional_upper_bounds() {
  Variable A(0);
  Variable B(1);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(2*A <= 1);
  bds.add_constraint(2*B <= -1);
  bds.add_constraint(4*A - 4*B <= 7);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points();

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B <= -1);
  known_result.add_constraint(A - B <= 1);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.drop_some_non_integer_points() ***");

  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected axis refinement leaves other fractional bounds. */
bool
selected_axis_refinement_leaves_other_fractional_bounds() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  BD_Shape<mpq_class> bds(2);

  bds.add_constraint(2*A >= 1);
  bds.add_constraint(2*B >= -1);
  bds.add_constraint(2*A - 2*B >= 1);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points(varset_A);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(2*B >= -1);
  known_result.add_constraint(2*A - 2*B >= 1);

  bool ok = (bds == known_result);

  print_constraints(bds,
                    "*** after bds.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected axis refinement preserves empty and universe. */
bool
selected_axis_refinement_preserves_empty_and_universe() {
  Variable A(0);
  Variables_Set varset_A;
  varset_A.insert(A);

  BD_Shape<mpq_class> bds1(2, EMPTY);
  BD_Shape<mpq_class> bds2(2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result1(bds1);
  BD_Shape<mpq_class> known_result2(bds2);

  bds1.drop_some_non_integer_points(varset_A);
  bds2.drop_some_non_integer_points(varset_A);

  bool ok = (bds1 == known_result1 && bds2 == known_result2);

  print_constraints(bds1,
                    "*** after bds1.drop_some_non_integer_points(varset_A) ***");
  print_constraints(bds2,
                    "*** after bds2.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks single integral axis preserves fractional difference equality. */
bool
single_integral_axis_preserves_fractional_difference_equality() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(2*A - 2*B == 1);
  bds.add_constraint(A >= 0);

  BD_Shape<mpq_class> known_result(bds);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points(varset_A);

  bool ok = (bds == known_result);

  print_constraints(bds,
                    "*** after bds.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected integral axis preserves existing equality. */
bool
selected_integral_axis_preserves_existing_equality() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A == B);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points(varset_A);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A == B);

  bool ok = (bds == known_result);

  print_constraints(bds,
                    "*** after bds.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks integral refinement of other axis preserves fractional singleton. */
bool
integral_refinement_of_other_axis_preserves_fractional_singleton() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_B;
  varset_B.insert(B);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(2*A == 1);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points(varset_B);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A == 1);

  bool ok = (bds == known_result);

  print_constraints(bds,
                    "*** after bds.drop_some_non_integer_points(varset_B) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected axis refinement rounds only its upper bound. */
bool
selected_axis_refinement_rounds_only_its_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(2*A <= 1);
  bds.add_constraint(2*B <= -1);
  bds.add_constraint(4*A - 4*B <= 7);

  print_constraints(bds, "*** bds ***");

  bds.drop_some_non_integer_points(varset_A);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(2*B <= -1);
  known_result.add_constraint(4*A - 4*B <= 7);

  bool ok = (bds == known_result);

  print_constraints(bds,
                    "*** after bds.drop_some_non_integer_points(varset_A) ***");

  return ok;
}


// The contract allows a non-optimal refinement. Independently calculated
// reference hulls are mandatory lower enclosures; refinement must also remain
// within its input. Equality with a reference is a precision diagnostic.
/*!
  @verifies PPL-SPEC-001130
*/
bool
check_selected_lattice_enclosure(const BD_Shape<mpq_class>& original,
                                 const BD_Shape<mpq_class>& actual,
                                 const BD_Shape<mpq_class>& literal_hull,
                                 const char* label) {
  const bool sound = actual.contains(literal_hull);
  const bool within_input = original.contains(actual);
  const bool valid_oracle = original.contains(literal_hull);
  nout << label << ": sound=" << sound << ", within_input=" << within_input
       << ", literal_precision=" << (actual == literal_hull) << endl;
  return sound && within_input && valid_oracle && actual.OK()
    && !literal_hull.is_empty();
}

/*!
  @verifies PPL-SPEC-001130
*/
Variables_Set
selected_pair(const Variable first, const Variable second) {
  Variables_Set selected;
  selected.insert(first);
  selected.insert(second);
  return selected;
}

/*!
  @verifies PPL-SPEC-001130
*/
BD_Shape<mpq_class>
fractional_pair_frame() {
  const Variable A(0), B(1), C(2);
  BD_Shape<mpq_class> frame(3);
  frame.add_constraint(2*A >= -3);
  frame.add_constraint(2*A <= 5);
  frame.add_constraint(4*B >= 1);
  frame.add_constraint(4*B <= 3);
  frame.add_constraint(2*C >= -1);
  frame.add_constraint(2*C <= 7);
  frame.add_constraint(2*C - 2*A >= 1);
  frame.add_constraint(2*C - 2*A <= 3);
  return frame;
}

/*!
  @verifies PPL-SPEC-001130
*/
BD_Shape<mpq_class>
literal_pair_hull(const int lower, const int upper, const int offset) {
  const Variable A(0), B(1), C(2);
  BD_Shape<mpq_class> hull(3);
  hull.add_constraint(A >= lower);
  hull.add_constraint(A <= upper);
  hull.add_constraint(C - A == offset);
  hull.add_constraint(4*B >= 1);
  hull.add_constraint(4*B <= 3);
  return hull;
}

/*! @verifies PPL-SPEC-001130 Checks selected nonadjacent pair with fractional middle. */
bool
selected_nonadjacent_pair_with_fractional_middle() {
  const Variable A(0), C(2);
  const BD_Shape<mpq_class> original = fractional_pair_frame();
  BD_Shape<mpq_class> actual(original);
  actual.drop_some_non_integer_points(selected_pair(A, C));
  // Integral C-A lies in [1/2,3/2], hence equals 1. B remains fractional.
  const BD_Shape<mpq_class> hull = literal_pair_hull(-1, 2, 1);
  return check_selected_lattice_enclosure(original, actual, hull,
                                          "nonadjacent integral pair");
}

/*! @verifies PPL-SPEC-001130 Checks selected negative difference strip and phase. */
bool
selected_negative_difference_strip_and_phase() {
  const Variable A(0), B(1), C(2);
  BD_Shape<mpq_class> original(3);
  original.add_constraint(4*C - 4*A >= -7);
  original.add_constraint(4*C - 4*A <= -1);
  original.add_constraint(2*B == 1);
  BD_Shape<mpq_class> actual(original);
  actual.drop_some_non_integer_points(selected_pair(A, C));
  // The only integer difference in [-7/4,-1/4] is -1; A is unbounded.
  BD_Shape<mpq_class> hull(3);
  hull.add_constraint(C - A == -1);
  hull.add_constraint(2*B == 1);
  bool ok = check_selected_lattice_enclosure(original, actual, hull,
                                             "unbounded negative difference");

  BD_Shape<mpq_class> finite(3);
  finite.add_constraint(4*A >= -11);
  finite.add_constraint(4*A <= -1);
  finite.add_constraint(4*C >= -7);
  finite.add_constraint(4*C <= 3);
  finite.add_constraint(4*C - 4*A >= 1);
  finite.add_constraint(4*C - 4*A <= 7);
  finite.add_constraint(4*B == -3);
  actual = finite;
  actual.drop_some_non_integer_points(selected_pair(A, C));
  // The two selected pairs are (-2,-1) and (-1,0).
  BD_Shape<mpq_class> finite_hull(3);
  finite_hull.add_constraint(A >= -2);
  finite_hull.add_constraint(A <= -1);
  finite_hull.add_constraint(C - A == 1);
  finite_hull.add_constraint(4*B == -3);
  ok &= check_selected_lattice_enclosure(finite, actual, finite_hull,
                                         "negative finite phase");
  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected single coordinate versus joint pair. */
bool
selected_single_coordinate_versus_joint_pair() {
  const Variable A(0), B(1);
  BD_Shape<mpq_class> original(2);
  original.add_constraint(4*A >= 1);
  original.add_constraint(4*A <= 9);
  original.add_constraint(4*B >= -1);
  original.add_constraint(4*B <= 7);
  original.add_constraint(4*B - 4*A >= -3);
  original.add_constraint(4*B - 4*A <= 1);
  Variables_Set only_A;
  only_A.insert(A);
  BD_Shape<mpq_class> single(original);
  single.drop_some_non_integer_points(only_A);
  // A=1 permits B in [1/4,5/4]; A=2 permits B in [5/4,7/4].
  BD_Shape<mpq_class> single_hull(2);
  single_hull.add_constraint(A >= 1);
  single_hull.add_constraint(A <= 2);
  single_hull.add_constraint(4*B >= 1);
  single_hull.add_constraint(4*B <= 7);
  single_hull.add_constraint(4*B - 4*A >= -3);
  single_hull.add_constraint(4*B - 4*A <= 1);
  bool ok = check_selected_lattice_enclosure(original, single, single_hull,
                                             "A integral, B fractional");
  BD_Shape<mpq_class> joint(original);
  joint.drop_some_non_integer_points(selected_pair(A, B));
  // Both integral requires B=A, and the two unary ranges leave (1,1).
  BD_Shape<mpq_class> joint_hull(2);
  joint_hull.add_constraint(A == 1);
  joint_hull.add_constraint(B == 1);
  ok &= check_selected_lattice_enclosure(original, joint, joint_hull,
                                         "both coordinates integral");
  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected disjoint steps then joint history. */
bool
selected_disjoint_steps_then_joint_history() {
  const Variable A(0), C(2);
  const BD_Shape<mpq_class> original = fractional_pair_frame();
  Variables_Set only_A;
  only_A.insert(A);
  Variables_Set only_C;
  only_C.insert(C);
  BD_Shape<mpq_class> actual(original);
  actual.drop_some_non_integer_points(only_A);
  BD_Shape<mpq_class> first_hull(original);
  first_hull.add_constraint(A >= -1);
  first_hull.add_constraint(A <= 2);
  bool ok = check_selected_lattice_enclosure(original, actual, first_hull,
                                             "first selected coordinate");
  const BD_Shape<mpq_class> before_second(actual);
  actual.drop_some_non_integer_points(only_C);
  BD_Shape<mpq_class> second_hull(first_hull);
  second_hull.add_constraint(C >= 0);
  second_hull.add_constraint(C <= 3);
  ok &= check_selected_lattice_enclosure(before_second, actual, second_hull,
                                         "second selected coordinate");
  // A convex BD hull does not retain a hidden integral-coordinate tag.
  const BD_Shape<mpq_class> before_joint(actual);
  actual.drop_some_non_integer_points(selected_pair(A, C));
  const BD_Shape<mpq_class> joint_hull = literal_pair_hull(-1, 2, 1);
  ok &= check_selected_lattice_enclosure(before_joint, actual, joint_hull,
                                         "joint selection after both steps");
  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected pair after cached closure and new cut. */
bool
selected_pair_after_cached_closure_and_new_cut() {
  const Variable A(0), C(2);
  BD_Shape<mpq_class> original = fractional_pair_frame();
  (void) original.minimized_constraints();
  original.add_constraint(4*C <= 9);
  BD_Shape<mpq_class> actual(original);
  actual.drop_some_non_integer_points(selected_pair(A, C));
  // C is 0,1,2, with A=C-1; this also fixes the lower endpoint A=-1.
  const BD_Shape<mpq_class> hull = literal_pair_hull(-1, 1, 1);
  return check_selected_lattice_enclosure(original, actual, hull,
                                          "closed cache followed by dyadic cut");
}

/*! @verifies PPL-SPEC-001130 Checks selected pair after fractional translations. */
bool
selected_pair_after_fractional_translations() {
  const Variable A(0), B(1), C(2);
  BD_Shape<mpq_class> original = fractional_pair_frame();
  original.affine_image(A, 2*A - 1, 2);
  original.affine_image(C, 2*C + 1, 2);
  // A' is in [-2,2], C' in [0,4], and C'-A' in [3/2,5/2].
  BD_Shape<mpq_class> exact_translated(3);
  exact_translated.add_constraint(A >= -2);
  exact_translated.add_constraint(A <= 2);
  exact_translated.add_constraint(C >= 0);
  exact_translated.add_constraint(C <= 4);
  exact_translated.add_constraint(2*C - 2*A >= 3);
  exact_translated.add_constraint(2*C - 2*A <= 5);
  exact_translated.add_constraint(4*B >= 1);
  exact_translated.add_constraint(4*B <= 3);
  const bool translated_sound = original.contains(exact_translated);
  BD_Shape<mpq_class> actual(original);
  actual.drop_some_non_integer_points(selected_pair(A, C));
  const BD_Shape<mpq_class> hull = literal_pair_hull(-2, 2, 2);
  return translated_sound
    && check_selected_lattice_enclosure(original, actual, hull,
                                        "dyadic translation integral phase");
}

/*! @verifies PPL-SPEC-001130 Checks selected pair then middle projection. */
bool
selected_pair_then_middle_projection() {
  const Variable A(0), B(1), C(2);
  const BD_Shape<mpq_class> original = fractional_pair_frame();
  BD_Shape<mpq_class> actual(original);
  actual.drop_some_non_integer_points(selected_pair(A, C));
  const BD_Shape<mpq_class> hull = literal_pair_hull(-1, 2, 1);
  bool ok = check_selected_lattice_enclosure(original, actual, hull,
                                             "before middle projection");
  Variables_Set middle;
  middle.insert(B);
  actual.remove_space_dimensions(middle);
  // The old C becomes B. These two literals are direct existential projections.
  BD_Shape<mpq_class> projected_input(2);
  projected_input.add_constraint(2*A >= -3);
  projected_input.add_constraint(2*A <= 5);
  projected_input.add_constraint(2*B >= -1);
  projected_input.add_constraint(2*B <= 7);
  projected_input.add_constraint(2*B - 2*A >= 1);
  projected_input.add_constraint(2*B - 2*A <= 3);
  BD_Shape<mpq_class> projected_hull(2);
  projected_hull.add_constraint(A >= -1);
  projected_hull.add_constraint(A <= 2);
  projected_hull.add_constraint(B - A == 1);
  ok &= check_selected_lattice_enclosure(projected_input, actual, projected_hull,
                                         "literal projection after selection");
  const BD_Shape<mpq_class> before_second_selection(actual);
  actual.drop_some_non_integer_points(selected_pair(A, B));
  ok &= check_selected_lattice_enclosure(before_second_selection, actual,
                                         projected_hull,
                                         "renumbered selected pair");
  return ok;
}

/*! @verifies PPL-SPEC-001130 Checks selected pair via fractional intermediate path. */
bool
selected_pair_via_fractional_intermediate_path() {
  const Variable A(0), B(1), C(2);
  BD_Shape<mpq_class> original(3);
  original.add_constraint(2*A >= -1);
  original.add_constraint(2*A <= 3);
  original.add_constraint(4*B >= 1);
  original.add_constraint(4*B <= 7);
  original.add_constraint(2*C >= 1);
  original.add_constraint(2*C <= 5);
  original.add_constraint(4*B - 4*A >= 1);
  original.add_constraint(4*B - 4*A <= 3);
  original.add_constraint(4*C - 4*B >= 1);
  original.add_constraint(4*C - 4*B <= 3);
  BD_Shape<mpq_class> actual(original);
  actual.drop_some_non_integer_points(selected_pair(A, C));
  // Summing the two edge intervals gives C-A in [1/2,3/2], hence 1.
  // Its two lattice slices retain B in [1/4,3/4] and [5/4,7/4].
  BD_Shape<mpq_class> hull(3);
  hull.add_constraint(A >= 0);
  hull.add_constraint(A <= 1);
  hull.add_constraint(C - A == 1);
  hull.add_constraint(4*B - 4*A >= 1);
  hull.add_constraint(4*B - 4*A <= 3);
  return check_selected_lattice_enclosure(original, actual, hull,
                                          "selected difference via unselected B");
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
*/
typedef TBD_Shape Configured_Integer_Drop_Shape;
/*!
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
*/
typedef BD_Shape<mpq_class> Exact_Integer_Drop_Shape;
/*! @verifies PPL-SPEC-001130 Checks selected unary integer hull retains the fractional unselected frame. */
bool
selected_unary_integer_hull_retains_the_fractional_unselected_frame() {
  const Variable A(0),B(1),C(2);
  Configured_Integer_Drop_Shape input(3);
  input.add_constraint(2*A>=1);input.add_constraint(2*A<=5);
  input.add_constraint(2*B==1);
  Variables_Set selected(A);
  input.drop_some_non_integer_points(selected);
  Exact_Integer_Drop_Shape integer_hull(3);
  integer_hull.add_constraint(A>=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true ? 0 : 1));
  integer_hull.add_constraint(A<=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true ? 3 : 2));
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true) { integer_hull.add_constraint(B>=0);integer_hull.add_constraint(B<=1); }
  else integer_hull.add_constraint(2*B==1);
  const Exact_Integer_Drop_Shape actual(input);
  if (!actual.contains(integer_hull) || !input.OK())return false;
  Exact_Integer_Drop_Shape envelope(3);
  envelope.add_constraint(2*A>=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true ? 0 : 1));
  envelope.add_constraint(2*A<=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true ? 6 : 5));
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true) { envelope.add_constraint(B>=0);envelope.add_constraint(B<=1); }
  else envelope.add_constraint(2*B==1);
  return envelope.contains(actual) && (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer || actual==integer_hull);
}
/*! @verifies PPL-SPEC-001130 Checks joint integer difference rounding keeps the unselected fractional axis. */
bool
joint_integer_difference_rounding_keeps_the_unselected_fractional_axis() {
  const Variable A(0),B(1),C(2);
  Configured_Integer_Drop_Shape input(3);
  input.add_constraint(A>=0);input.add_constraint(A<=3);
  input.add_constraint(C>=0);input.add_constraint(C<=3);
  input.add_constraint(2*A-2*C>=1);input.add_constraint(2*A-2*C<=3);
  input.add_constraint(2*B==1);
  Variables_Set selected(A);selected.insert(C);
  input.drop_some_non_integer_points(selected);
  Exact_Integer_Drop_Shape expected(3);
  expected.add_constraint(A>=0);expected.add_constraint(A<=3);
  expected.add_constraint(C>=0);expected.add_constraint(C<=3);
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer) {
    // Outward integer DBM coefficients admit exactly the integral strip
    // 0<=A-C<=2. Its integer vertices span that whole difference polytope.
    expected.add_constraint(A-C>=0);expected.add_constraint(A-C<=2);
  }
  else expected.add_constraint(A-C==1);
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true) { expected.add_constraint(B>=0);expected.add_constraint(B<=1); }
  else expected.add_constraint(2*B==1);
  return Exact_Integer_Drop_Shape(input)==expected && input.OK();
}
/*! @verifies PPL-SPEC-001130 Checks unbounded selected integer axes cannot tighten their convex hull. */
bool
unbounded_selected_integer_axes_cannot_tighten_their_convex_hull() {
  const Variable A(0),B(1),C(2);
  for (bool all : {false,true}) {
    Configured_Integer_Drop_Shape input(4);
    input.add_constraint(2*B==1);
    const Configured_Integer_Drop_Shape before(input);
    Variables_Set selected(A);selected.insert(C);
    if (all)input.drop_some_non_integer_points(Variables_Set());
    else input.drop_some_non_integer_points(selected);
    // Convex hull of Z x frame x Z x R is the original product.
    if (input!=before || !input.OK())return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001129 Checks fractional selected singletons and all axis rounding keep the lattice contract.
    @verifies PPL-SPEC-001130 Checks fractional selected singletons and all axis rounding keep the lattice contract. */
bool
fractional_selected_singletons_and_all_axis_rounding_keep_the_lattice_contract() {
  const Variable A(0),B(1);
  Configured_Integer_Drop_Shape singleton(2);
  singleton.add_constraint(2*A==1);singleton.add_constraint(B>=0);
  const Configured_Integer_Drop_Shape before(singleton);
  singleton.drop_some_non_integer_points(Variables_Set(A));
  if (!before.contains(singleton) || !singleton.OK())return false;
  if constexpr (!std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer) { if (!singleton.is_empty())return false; }
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true) { if (singleton!=before)return false; }
  Configured_Integer_Drop_Shape bounded(2);
  bounded.add_constraint(2*A>=1);bounded.add_constraint(2*A<=5);
  bounded.add_constraint(B>=0);bounded.add_constraint(B<=2);
  bounded.drop_some_non_integer_points();
  Exact_Integer_Drop_Shape integer_hull(2);
  integer_hull.add_constraint(A>=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true ? 0 : 1));integer_hull.add_constraint(A<=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && true ? 3 : 2));
  integer_hull.add_constraint(B>=0);integer_hull.add_constraint(B<=2);
  const Exact_Integer_Drop_Shape actual(bounded);
  if (!actual.contains(integer_hull) || !bounded.OK())return false;
  return std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer || actual==integer_hull;
}
/*! @verifies PPL-SPEC-001129 Checks integer drop dimension rejections precede policy and empty shortcuts.
    @verifies PPL-SPEC-001130 Checks integer drop dimension rejections precede policy and empty shortcuts. */
bool
integer_drop_dimension_rejections_precede_policy_and_empty_shortcuts() {
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    Configured_Integer_Drop_Shape input(dim,kind);
    const Configured_Integer_Drop_Shape before(input);
    Variables_Set wrong{Variable(dim)};bool caught=false;
    try { input.drop_some_non_integer_points(wrong); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || input!=before || !input.OK())return false;
    input.drop_some_non_integer_points(Variables_Set());
    if (input!=before)return false;
    input.drop_some_non_integer_points();
    if (input!=before)return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(integral_refinement_rounds_fractional_lower_and_difference_bounds);
  DO_TEST(integral_refinement_preserves_degenerate_shapes);
  DO_TEST(integral_refinement_preserves_nonnegative_equality_ray);
  DO_TEST(integral_refinement_keeps_existing_integer_equalities);
  DO_TEST(fractional_fixed_coordinate_has_no_integer_points);
  DO_TEST(integral_refinement_rounds_fractional_upper_bounds);
  DO_TEST(selected_axis_refinement_leaves_other_fractional_bounds);
  DO_TEST(selected_axis_refinement_preserves_empty_and_universe);
  DO_TEST(single_integral_axis_preserves_fractional_difference_equality);
  DO_TEST(selected_integral_axis_preserves_existing_equality);
  DO_TEST(integral_refinement_of_other_axis_preserves_fractional_singleton);
  DO_TEST(selected_axis_refinement_rounds_only_its_upper_bound);
  DO_TEST(selected_nonadjacent_pair_with_fractional_middle);
  DO_TEST(selected_negative_difference_strip_and_phase);
  DO_TEST(selected_single_coordinate_versus_joint_pair);
  DO_TEST(selected_disjoint_steps_then_joint_history);
  DO_TEST(selected_pair_after_cached_closure_and_new_cut);
  DO_TEST(selected_pair_after_fractional_translations);
  DO_TEST(selected_pair_then_middle_projection);
  DO_TEST(selected_pair_via_fractional_intermediate_path);
  DO_TEST(selected_unary_integer_hull_retains_the_fractional_unselected_frame);
  DO_TEST(joint_integer_difference_rounding_keeps_the_unselected_fractional_axis);
  DO_TEST(unbounded_selected_integer_axes_cannot_tighten_their_convex_hull);
  DO_TEST(fractional_selected_singletons_and_all_axis_rounding_keep_the_lattice_contract);
  DO_TEST(integer_drop_dimension_rejections_precede_policy_and_empty_shortcuts);
END_MAIN
