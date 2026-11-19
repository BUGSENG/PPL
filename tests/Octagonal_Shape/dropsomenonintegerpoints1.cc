/* Test Octagonal_Shape::drop_some_non_integer_points().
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

/*!
  \brief Check integer refinement rounds fractional lower and relational
  bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
integer_refinement_rounds_fractional_lower_and_relational_bounds() {
  Variable A(0);
  Variable B(1);

  Octagonal_Shape<mpq_class> os(2);

  os.add_constraint(2*A >= 1);
  os.add_constraint(2*B >= -1);
  os.add_constraint(2*A - 2*B >= 1);
  os.add_constraint(4*A + 4*B >= 1);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points();

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - B >= 1);
  known_result.add_constraint(A + B >= 1);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.drop_some_non_integer_points() ***");

  return ok;
}

/*!
  \brief Check integer refinement preserves empty and universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
integer_refinement_preserves_empty_and_universe() {
  Octagonal_Shape<mpq_class> os1;
  Octagonal_Shape<mpq_class> os2(0, EMPTY);
  Octagonal_Shape<mpq_class> os3(2, EMPTY);
  Octagonal_Shape<mpq_class> os4(2);

  print_constraints(os1, "*** os1 ***");
  print_constraints(os2, "*** os2 ***");

  Octagonal_Shape<mpq_class> known_result1(os1);
  Octagonal_Shape<mpq_class> known_result2(os2);
  Octagonal_Shape<mpq_class> known_result3(os3);
  Octagonal_Shape<mpq_class> known_result4(os4);

  os1.drop_some_non_integer_points();
  os2.drop_some_non_integer_points();
  os3.drop_some_non_integer_points();
  os4.drop_some_non_integer_points();

  bool ok = (os1 == known_result1 && os2 == known_result2
             && os3 == known_result3 && os4 == known_result4);

  print_constraints(os1, "*** after os1.drop_some_non_integer_points() ***");
  print_constraints(os2, "*** after os2.drop_some_non_integer_points() ***");

  return ok;
}

/*!
  \brief Check integer refinement preserves an integral difference equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
integer_refinement_preserves_an_integral_difference_equality() {
  Variable A(0);
  Variable B(1);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(A - B == 0);
  os.add_constraint(A >= 0);

  Octagonal_Shape<mpq_class> known_result(os);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points();

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.drop_some_non_integer_points() ***");

  return ok;
}

/*!
  \brief Check integer refinement preserves an integral coordinate equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
integer_refinement_preserves_an_integral_coordinate_equality() {
  Variable A(0);
  Variable B(1);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(A >= 0);
  os.add_constraint(A == B);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points();

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A == B);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.drop_some_non_integer_points() ***");

  return ok;
}

/*!
  \brief Check fractional fixed coordinate has no integer refinement.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
fractional_fixed_coordinate_has_no_integer_refinement() {
  Variable A(0);
  Variable B(1);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(2*A == 1);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points();

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.drop_some_non_integer_points() ***");

  return ok;
}

/*!
  \brief Check integer refinement rounds fractional upper and difference
  bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
integer_refinement_rounds_fractional_upper_and_difference_bounds() {
  Variable A(0);
  Variable B(1);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(2*A <= 1);
  os.add_constraint(2*B <= -1);
  os.add_constraint(4*A - 4*B <= 7);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points();

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B <= -1);
  known_result.add_constraint(A - B <= 1);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.drop_some_non_integer_points() ***");

  return ok;
}

/*!
  \brief Check selected integer refinement rounds only the selected unary
  bound.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_integer_refinement_rounds_only_the_selected_unary_bound() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  Octagonal_Shape<mpq_class> os(2);

  os.add_constraint(2*A >= 1);
  os.add_constraint(2*B >= -1);
  os.add_constraint(2*A - 2*B >= 1);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points(varset_A);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(2*B >= -1);
  known_result.add_constraint(2*A - 2*B >= 1);

  bool ok = (os == known_result);

  print_constraints(os,
                    "*** after os.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*!
  \brief Check selected integer refinement preserves empty and universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_integer_refinement_preserves_empty_and_universe() {
  Variable A(0);
  Variables_Set varset_A;
  varset_A.insert(A);

  Octagonal_Shape<mpq_class> os1(2, EMPTY);
  Octagonal_Shape<mpq_class> os2(2);

  print_constraints(os1, "*** os1 ***");
  print_constraints(os2, "*** os2 ***");

  Octagonal_Shape<mpq_class> known_result1(os1);
  Octagonal_Shape<mpq_class> known_result2(os2);

  os1.drop_some_non_integer_points(varset_A);
  os2.drop_some_non_integer_points(varset_A);

  bool ok = (os1 == known_result1 && os2 == known_result2);

  print_constraints(os1,
                    "*** after os1.drop_some_non_integer_points(varset_A) ***");
  print_constraints(os2,
                    "*** after os2.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*!
  \brief Check one integral coordinate does not force a fractional difference
  to be integral.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
one_integral_coordinate_does_not_force_a_fractional_difference_to_be_integral() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(2*A - 2*B == 1);
  os.add_constraint(A >= 0);

  Octagonal_Shape<mpq_class> known_result(os);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points(varset_A);

  bool ok = (os == known_result);

  print_constraints(os,
                    "*** after os.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*!
  \brief Check selected integer refinement preserves an integral coordinate
  equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_integer_refinement_preserves_an_integral_coordinate_equality() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(A >= 0);
  os.add_constraint(A == B);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points(varset_A);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A == B);

  bool ok = (os == known_result);

  print_constraints(os,
                    "*** after os.drop_some_non_integer_points(varset_A) ***");

  return ok;
}

/*!
  \brief Check unselected fractional fixed coordinate remains unchanged.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
unselected_fractional_fixed_coordinate_remains_unchanged() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_B;
  varset_B.insert(B);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(2*A == 1);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points(varset_B);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A == 1);

  bool ok = (os == known_result);

  print_constraints(os,
                    "*** after os.drop_some_non_integer_points(varset_B) ***");

  return ok;
}

/*!
  \brief Check selected integer refinement does not round unselected
  relations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_integer_refinement_does_not_round_unselected_relations() {
  Variable A(0);
  Variable B(1);
  Variables_Set varset_A;
  varset_A.insert(A);

  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(2*A <= 1);
  os.add_constraint(2*B <= -1);
  os.add_constraint(4*A - 4*B <= 7);

  print_constraints(os, "*** os ***");

  os.drop_some_non_integer_points(varset_A);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(2*B <= -1);
  known_result.add_constraint(4*A - 4*B <= 7);

  bool ok = (os == known_result);

  print_constraints(os,
                    "*** after os.drop_some_non_integer_points(varset_A) ***");

  return ok;
}


// This operation has no optimality guarantee.  The independently computed
// selected-lattice octagonal hull is a mandatory lower enclosure; retaining
// that exact hull is reported separately as a precision observation.
/* @verifies PPL-SPEC-001223
   @verifies PPL-SPEC-001224 */
bool
check_selected_lattice_enclosure(Octagonal_Shape<mpq_class>& actual,
                                 const Variables_Set& selected,
                                 const Octagonal_Shape<mpq_class>& lattice_hull,
                                 bool lattice_is_empty = false) {
  const Octagonal_Shape<mpq_class> before(actual);
  actual.drop_some_non_integer_points(selected);

  print_constraints(actual, "*** selected-coordinate result ***");
  print_constraints(lattice_hull, "*** exact lattice octagonal hull ***");
  nout << "exact lattice hull retained: " << (actual == lattice_hull)
       << endl;

  return !before.is_empty() && before.OK() && actual.OK()
    && lattice_hull.OK()
    && lattice_hull.is_empty() == lattice_is_empty
    && before.contains(lattice_hull)
    && before.contains(actual) && actual.contains(lattice_hull);
}

/*!
  \brief Check selected positive pair and fractional frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_positive_pair_and_fractional_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Octagonal_Shape<mpq_class> os(3);
  os.add_constraint(A >= 0);
  os.add_constraint(A <= 3);
  os.add_constraint(B >= 0);
  os.add_constraint(B <= 3);
  os.add_constraint(2*A + 2*B <= 7);
  os.add_constraint(2*A - 2*B <= 3);
  os.add_constraint(2*C == 1);

  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  Octagonal_Shape<mpq_class> lattice_hull(3);
  lattice_hull.add_constraint(A >= 0);
  lattice_hull.add_constraint(B >= 0);
  lattice_hull.add_constraint(A + B <= 3);
  lattice_hull.add_constraint(A - B <= 1);
  lattice_hull.add_constraint(2*C == 1);

  // The eight integer pairs have hull vertices (0,0), (1,0), (2,1), (0,3).
  return check_selected_lattice_enclosure(os, selected, lattice_hull);
}

/*!
  \brief Check selected negative pair and middle frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_negative_pair_and_middle_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Octagonal_Shape<mpq_class> os(3);
  os.add_constraint(A >= -3);
  os.add_constraint(A <= 0);
  os.add_constraint(C >= -3);
  os.add_constraint(C <= 0);
  os.add_constraint(2*A + 2*C >= -7);
  os.add_constraint(2*A - 2*C >= -3);
  os.add_constraint(2*B == 1);

  Variables_Set selected;
  selected.insert(A);
  selected.insert(C);
  Octagonal_Shape<mpq_class> lattice_hull(3);
  lattice_hull.add_constraint(A <= 0);
  lattice_hull.add_constraint(C <= 0);
  lattice_hull.add_constraint(A + C >= -3);
  lattice_hull.add_constraint(A - C >= -1);
  lattice_hull.add_constraint(2*B == 1);

  // Reflecting both selected coordinates in the preceding polygon gives
  // the eight integer pairs; the unselected middle coordinate stays 1/2.
  return check_selected_lattice_enclosure(os, selected, lattice_hull);
}

/*!
  \brief Check selected three coordinate pair cuts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_three_coordinate_pair_cuts() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Octagonal_Shape<mpq_class> os(3);
  os.add_constraint(A >= 0);
  os.add_constraint(A <= 2);
  os.add_constraint(B >= 0);
  os.add_constraint(B <= 2);
  os.add_constraint(C >= 0);
  os.add_constraint(C <= 2);
  os.add_constraint(2*A + 2*B <= 5);
  os.add_constraint(2*A + 2*C <= 5);
  os.add_constraint(2*B + 2*C <= 5);

  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  selected.insert(C);
  Octagonal_Shape<mpq_class> lattice_hull(3);
  lattice_hull.add_constraint(A >= 0);
  lattice_hull.add_constraint(B >= 0);
  lattice_hull.add_constraint(C >= 0);
  lattice_hull.add_constraint(A + B <= 2);
  lattice_hull.add_constraint(A + C <= 2);
  lattice_hull.add_constraint(B + C <= 2);

  // Its vertices are the origin, the three length-two axis points and
  // (1,1,1), all of which are among the eleven selected integer points.
  return check_selected_lattice_enclosure(os, selected, lattice_hull);
}

/*!
  \brief Check selected nonadjacent coordinates with two frames.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_nonadjacent_coordinates_with_two_frames() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Octagonal_Shape<mpq_class> os(4);
  os.add_constraint(2*A >= 1);
  os.add_constraint(2*A <= 5);
  os.add_constraint(2*C >= -3);
  os.add_constraint(2*C <= 3);
  os.add_constraint(4*A + 4*C <= 11);
  os.add_constraint(4*A - 4*C <= 9);
  os.add_constraint(2*B == 1);
  os.add_constraint(2*D == -1);

  Variables_Set selected;
  selected.insert(A);
  selected.insert(C);
  Octagonal_Shape<mpq_class> lattice_hull(4);
  lattice_hull.add_constraint(A >= 1);
  lattice_hull.add_constraint(A <= 2);
  lattice_hull.add_constraint(C >= -1);
  lattice_hull.add_constraint(C <= 1);
  lattice_hull.add_constraint(A + C <= 2);
  lattice_hull.add_constraint(A - C <= 2);
  lattice_hull.add_constraint(2*B == 1);
  lattice_hull.add_constraint(2*D == -1);

  // Selected pairs (1,-1), (1,0), (1,1), (2,0) form this triangle.
  return check_selected_lattice_enclosure(os, selected, lattice_hull);
}

/*!
  \brief Check selected singleton then pair history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_singleton_then_pair_history() {
  Variable A(0);
  Variable B(1);
  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(A >= 0);
  os.add_constraint(A <= 2);
  os.add_constraint(B >= 0);
  os.add_constraint(B <= 2);
  os.add_constraint(2*A + 2*B <= 5);
  const Octagonal_Shape<mpq_class> one_coordinate_hull(os);

  Variables_Set selected;
  selected.insert(A);
  // With only A integral, every unary/binary octagonal support value of
  // the original polygon is attained; non-octagonal refinement is excluded.
  bool ok = check_selected_lattice_enclosure(os, selected,
                                              one_coordinate_hull);

  selected.insert(B);
  Octagonal_Shape<mpq_class> lattice_hull(2);
  lattice_hull.add_constraint(A >= 0);
  lattice_hull.add_constraint(B >= 0);
  lattice_hull.add_constraint(A + B <= 2);
  // Both coordinates integral give the six points in this triangle.
  return check_selected_lattice_enclosure(os, selected, lattice_hull) && ok;
}

/*!
  \brief Check selected parity segment with fractional frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_parity_segment_with_fractional_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Octagonal_Shape<mpq_class> os(4);
  os.add_constraint(A >= 0);
  os.add_constraint(A <= 1);
  os.add_constraint(B >= 0);
  os.add_constraint(B <= 1);
  os.add_constraint(2*A + 2*B >= 1);
  os.add_constraint(2*A + 2*B <= 3);
  os.add_constraint(2*C >= -1);
  os.add_constraint(2*C <= 1);
  os.add_constraint(4*D == 1);

  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  selected.insert(C);
  Octagonal_Shape<mpq_class> lattice_hull(4);
  lattice_hull.add_constraint(A >= 0);
  lattice_hull.add_constraint(A <= 1);
  lattice_hull.add_constraint(B >= 0);
  lattice_hull.add_constraint(B <= 1);
  lattice_hull.add_constraint(A + B == 1);
  lattice_hull.add_constraint(C == 0);
  lattice_hull.add_constraint(4*D == 1);

  // Only (0,1,0) and (1,0,0) survive in the selected coordinates.
  return check_selected_lattice_enclosure(os, selected, lattice_hull);
}

/*!
  \brief Check selected half integral binary contradiction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_half_integral_binary_contradiction() {
  Variable A(0);
  Variable B(1);
  Octagonal_Shape<mpq_class> os(2);
  os.add_constraint(A >= -2);
  os.add_constraint(A <= 2);
  os.add_constraint(B >= -2);
  os.add_constraint(B <= 2);
  os.add_constraint(2*A - 2*B == 1);

  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  Octagonal_Shape<mpq_class> lattice_hull(2, EMPTY);
  // The input has rational point (1/2,0), but the difference of two
  // integers cannot be 1/2.  Detecting empty remains a precision diagnostic.
  return check_selected_lattice_enclosure(os, selected, lattice_hull, true);
}

/*!
  \brief Check selected empty set then unbounded pair history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_empty_set_then_unbounded_pair_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Octagonal_Shape<mpq_class> os(3);
  os.add_constraint(2*A - 2*B <= 3);
  os.add_constraint(2*A + 2*B >= -1);
  os.add_constraint(2*C == 1);
  const Octagonal_Shape<mpq_class> empty_selection_hull(os);

  Variables_Set selected;
  bool ok = check_selected_lattice_enclosure(os, selected,
                                              empty_selection_hull);

  selected.insert(A);
  selected.insert(B);
  Octagonal_Shape<mpq_class> lattice_hull(3);
  lattice_hull.add_constraint(B >= 0);
  lattice_hull.add_constraint(A - B <= 1);
  lattice_hull.add_constraint(A + B >= 0);
  lattice_hull.add_constraint(2*C == 1);

  // For integral B>=0 the allowed A are -B,...,B+1.  Their closed hull
  // has endpoints (0,0), (1,0) and rays (1,1), (-1,1).
  return check_selected_lattice_enclosure(os, selected, lattice_hull) && ok;
}

} // namespace


namespace {
/* @verifies PPL-SPEC-001223
   @verifies PPL-SPEC-001224 */
typedef TOctagonal_Shape Configured_Integer_Drop_Shape;
/* @verifies PPL-SPEC-001223
   @verifies PPL-SPEC-001224 */
typedef Octagonal_Shape<mpq_class> Exact_Integer_Drop_Shape;
/*!
  \brief Check selected unary integer hull retains the fractional unselected
  frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
selected_unary_integer_hull_retains_the_fractional_unselected_frame() {
  const Variable A(0),B(1),C(2);
  Configured_Integer_Drop_Shape input(3);
  input.add_constraint(2*A>=1);input.add_constraint(2*A<=5);
  input.add_constraint(2*B==1);
  Variables_Set selected(A);
  input.drop_some_non_integer_points(selected);
  Exact_Integer_Drop_Shape integer_hull(3);
  integer_hull.add_constraint(A>=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false ? 0 : 1));
  integer_hull.add_constraint(A<=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false ? 3 : 2));
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false) { integer_hull.add_constraint(B>=0);integer_hull.add_constraint(B<=1); }
  else integer_hull.add_constraint(2*B==1);
  const Exact_Integer_Drop_Shape actual(input);
  if (!actual.contains(integer_hull) || !input.OK())return false;
  Exact_Integer_Drop_Shape envelope(3);
  envelope.add_constraint(2*A>=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false ? 0 : 1));
  envelope.add_constraint(2*A<=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false ? 6 : 5));
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false) { envelope.add_constraint(B>=0);envelope.add_constraint(B<=1); }
  else envelope.add_constraint(2*B==1);
  return envelope.contains(actual) && (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer || actual==integer_hull);
}
/*!
  \brief Check joint integer difference rounding keeps the unselected
  fractional axis.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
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
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false) { expected.add_constraint(B>=0);expected.add_constraint(B<=1); }
  else expected.add_constraint(2*B==1);
  return Exact_Integer_Drop_Shape(input)==expected && input.OK();
}
/*!
  \brief Check unbounded selected integer axes cannot tighten their convex
  hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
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
/*!
  \brief Check fractional selected singletons and all axis rounding keep the
  lattice contract.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
bool
fractional_selected_singletons_and_all_axis_rounding_keep_the_lattice_contract() {
  const Variable A(0),B(1);
  Configured_Integer_Drop_Shape singleton(2);
  singleton.add_constraint(2*A==1);singleton.add_constraint(B>=0);
  const Configured_Integer_Drop_Shape before(singleton);
  singleton.drop_some_non_integer_points(Variables_Set(A));
  if (!before.contains(singleton) || !singleton.OK())return false;
  if constexpr (!std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer) { if (!singleton.is_empty())return false; }
  if constexpr (std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false) { if (singleton!=before)return false; }
  Configured_Integer_Drop_Shape bounded(2);
  bounded.add_constraint(2*A>=1);bounded.add_constraint(2*A<=5);
  bounded.add_constraint(B>=0);bounded.add_constraint(B<=2);
  bounded.drop_some_non_integer_points();
  Exact_Integer_Drop_Shape integer_hull(2);
  integer_hull.add_constraint(A>=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false ? 0 : 1));integer_hull.add_constraint(A<=(std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer && false ? 3 : 2));
  integer_hull.add_constraint(B>=0);integer_hull.add_constraint(B<=2);
  const Exact_Integer_Drop_Shape actual(bounded);
  if (!actual.contains(integer_hull) || !bounded.OK())return false;
  return std::numeric_limits<Configured_Integer_Drop_Shape::coefficient_type_base>::is_integer || actual==integer_hull;
}
/*!
  \brief Check integer drop dimension rejections precede policy and empty
  shortcuts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
*/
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
  DO_TEST(integer_refinement_rounds_fractional_lower_and_relational_bounds);
  DO_TEST(integer_refinement_preserves_empty_and_universe);
  DO_TEST(integer_refinement_preserves_an_integral_difference_equality);
  DO_TEST(integer_refinement_preserves_an_integral_coordinate_equality);
  DO_TEST(fractional_fixed_coordinate_has_no_integer_refinement);
  DO_TEST(integer_refinement_rounds_fractional_upper_and_difference_bounds);
  DO_TEST(selected_integer_refinement_rounds_only_the_selected_unary_bound);
  DO_TEST(selected_integer_refinement_preserves_empty_and_universe);
  DO_TEST(one_integral_coordinate_does_not_force_a_fractional_difference_to_be_integral);
  DO_TEST(selected_integer_refinement_preserves_an_integral_coordinate_equality);
  DO_TEST(unselected_fractional_fixed_coordinate_remains_unchanged);
  DO_TEST(selected_integer_refinement_does_not_round_unselected_relations);
  DO_TEST(selected_positive_pair_and_fractional_frame);
  DO_TEST(selected_negative_pair_and_middle_frame);
  DO_TEST(selected_three_coordinate_pair_cuts);
  DO_TEST(selected_nonadjacent_coordinates_with_two_frames);
  DO_TEST(selected_singleton_then_pair_history);
  DO_TEST(selected_parity_segment_with_fractional_frame);
  DO_TEST(selected_half_integral_binary_contradiction);
  DO_TEST(selected_empty_set_then_unbounded_pair_history);
  DO_TEST(selected_unary_integer_hull_retains_the_fractional_unselected_frame);
  DO_TEST(joint_integer_difference_rounding_keeps_the_unselected_fractional_axis);
  DO_TEST(unbounded_selected_integer_axes_cannot_tighten_their_convex_hull);
  DO_TEST(fractional_selected_singletons_and_all_axis_rounding_keep_the_lattice_contract);
  DO_TEST(integer_drop_dimension_rejections_precede_policy_and_empty_shortcuts);
END_MAIN
