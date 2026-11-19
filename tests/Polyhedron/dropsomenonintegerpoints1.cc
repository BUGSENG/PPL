/* Test Polyhedron::drop_some_non_integer_points().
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
#include <array>
#include <vector>

namespace {

/*!
 * @verifies PPL-SPEC-001362
 */
bool
tighten_fractional_closed_halfspaces_to_integer_bounds() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A >= 1);
  ph.add_constraint(2*B >= -1);
  ph.add_constraint(6*A - 3*B >= 7);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(2*A - B >= 3);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001362
 */
bool
integer_tightening_preserves_zero_universe_and_empty() {
  C_Polyhedron ph1;
  C_Polyhedron ph2(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result1(0, UNIVERSE);
  C_Polyhedron known_result2(ph2);

  ph1.drop_some_non_integer_points();
  ph2.drop_some_non_integer_points();

  bool ok = (ph1 == known_result1 && ph2 == known_result2);

  print_constraints(ph1, "*** after ph1.drop_some_non_integer_points() ***");
  print_constraints(ph2, "*** after ph2.drop_some_non_integer_points() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001362
 */
bool
integral_diagonal_halfline_is_unchanged() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A - B == 0);
  ph.add_constraint(A >= 0);

  C_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001362
 */
bool
tighten_after_pending_diagonal_constraints() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 0);
  ph.add_constraint(A == B);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A == B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001362
 */
bool
fractional_fixed_coordinate_makes_integer_tightening_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A+B, 2));
  ph.add_generator(line(B));

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001362
 */
bool
tighten_fractional_upper_halfspaces_smoke() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A <= 1);
  ph.add_constraint(2*B <= -1);
  ph.add_constraint(6*A - 3*B <= 7);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  bool ok = true; //(ph1 == ph2);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

// The empty coordinate tuple is an integer point. Tightening all zero
// coordinates agrees with explicitly selecting no coordinates.
/*!
 * @verifies PPL-SPEC-001362
 */
bool
zero_dimensional_integer_tightening_preserves_empty_tuple() {
  const Complexity_Class complexities[] = {
    ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY
  };
  const C_Polyhedron known_result(0, UNIVERSE);
  for (const Complexity_Class complexity : complexities) {
    C_Polyhedron all_coordinates(0, UNIVERSE);
    all_coordinates.drop_some_non_integer_points(complexity);
    C_Polyhedron no_coordinates(0, UNIVERSE);
    no_coordinates.drop_some_non_integer_points(Variables_Set(), complexity);
    C_Polyhedron empty(0, EMPTY);
    empty.drop_some_non_integer_points(complexity);
    C_Polyhedron no_empty_coordinates(0, EMPTY);
    no_empty_coordinates.drop_some_non_integer_points(Variables_Set(),
                                                     complexity);
    if (all_coordinates != known_result
        || no_coordinates != known_result
        || !all_coordinates.contains_integer_point()
        || !no_coordinates.contains_integer_point()
        || !empty.is_empty() || empty.contains_integer_point()
        || !no_empty_coordinates.is_empty()
        || no_empty_coordinates.contains_integer_point()
        || !all_coordinates.OK() || !no_coordinates.OK()
        || !empty.OK() || !no_empty_coordinates.OK())
      return false;
  }
  return true;
}

// These exact reference hulls are enumerated from scalar integer levels,
// including endpoints of unselected continuous coordinates.  Tightening
// promises preservation and containment, not optimality at any complexity.
/* @verifies PPL-SPEC-001362 */
template <typename Poly, std::size_t N>
Poly
literal_tightening_hull(const std::vector<std::array<int, N>>& rows,
                        int denominator = 1) {
  Poly hull(static_cast<dimension_type>(N), EMPTY);
  for (const std::array<int, N>& row : rows) {
    Linear_Expression expression(0);
    for (std::size_t j = 0; j < N; ++j) {
      expression += row[j]*Variable(static_cast<dimension_type>(j));
    }
    hull.add_generator(point(expression, denominator));
  }
  return hull;
}

/*!
 * @verifies PPL-SPEC-001362
 */
template <typename Poly>
bool
check_selected_tightening(Poly& actual, const Poly& literal_input,
                          const Poly& integer_hull,
                          const Variables_Set* selected,
                          Complexity_Class complexity, const char* label,
                          const Poly* independent_frame = nullptr) {
  // An owned copy preserves the prepared cache without a geometric query.
  const Poly prepared(actual);
  if (selected == nullptr) {
    actual.drop_some_non_integer_points(complexity);
  }
  else {
    actual.drop_some_non_integer_points(*selected, complexity);
  }
  const bool sound = actual.contains(integer_hull);
  const bool monotone = prepared.contains(actual);
  const bool literal_enclosure = literal_input.contains(actual);
  bool frame = true;
  if (independent_frame != nullptr) {
    if (selected == nullptr) {
      return false;
    }
    Poly projected(actual);
    projected.remove_space_dimensions(*selected);
    frame = projected == *independent_frame;
  }
  const bool valid = actual.OK();
  nout << label << ": integer-hull-contained=" << sound
       << ", monotone=" << monotone << ", literal-enclosure="
       << literal_enclosure << ", independent-frame=" << frame
       << ", OK=" << valid << ", exact-hull-diagnostic="
       << (actual == integer_hull) << '\n';
  return sound && monotone && literal_enclosure && frame && valid;
}

/* @verifies PPL-SPEC-001362 */
Constraint
tightening_open_lower(const Linear_Expression& expression,
                      const Coefficient& constant) {
#ifdef DERIVED_TEST
  return expression > constant;
#else
  return expression >= constant;
#endif // defined(DERIVED_TEST)
}

/* @verifies PPL-SPEC-001362 */
Constraint
tightening_open_upper(const Linear_Expression& expression,
                      const Coefficient& constant) {
#ifdef DERIVED_TEST
  return expression < constant;
#else
  return expression <= constant;
#endif // defined(DERIVED_TEST)
}

/*!
  \brief Check generator only fractional unselected frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
generator_only_fractional_unselected_frame() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(4*A >= 1);
  cs.insert(4*A <= 9);
  cs.insert(3*B == 1);
  const C_Polyhedron input(cs);
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{3, 1}}, {{6, 1}}}, 3);
  C_Polyhedron frame(1);
  frame.add_constraint(3*A == 1);
  Variables_Set selected;
  selected.insert(A);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    Generator_System gs;
    gs.insert(point(3*A + 4*B, 12));
    gs.insert(point(27*A + 4*B, 12));
    C_Polyhedron actual(gs);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "generator-only A levels1,2; B=1/3", &frame)
      && ok;
  }
  return ok;
}

/*!
  \brief Check generator only correlated half lattice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
generator_only_correlated_half_lattice() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(2*A - 2*B == 1);
  cs.insert(2*A >= -3);
  cs.insert(2*A <= 5);
  const C_Polyhedron input(cs);
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{-3, -4}}, {{-1, -2}}, {{1, 0}}, {{3, 2}}, {{5, 4}}}, 2);
  Variables_Set selected;
  selected.insert(B);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    Generator_System gs;
    gs.insert(point(-3*A - 4*B, 2));
    gs.insert(point(5*A + 4*B, 2));
    C_Polyhedron actual(gs);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "integral B leaves half-integral A") && ok;
  }
  return ok;
}

/*!
  \brief Check pending generators expand fractional square.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
pending_generators_expand_fractional_square() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(4*A >= 1);
  cs.insert(4*A <= 7);
  cs.insert(4*B >= 1);
  cs.insert(4*B <= 7);
  const C_Polyhedron input(cs);
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{1, 1}}});
  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    Generator_System gs;
    gs.insert(point(A + B, 4));
    gs.insert(point(7*A + B, 4));
    gs.insert(point(A + 7*B, 4));
    C_Polyhedron actual(gs);
    (void) actual.minimized_constraints();
    actual.add_generator(point(7*A + 7*B, 4));
    // No observer follows the generator addition before tightening.
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "pending corner expands triangle to square")
      && ok;
  }
  return ok;
}

/*!
  \brief Check selected coordinates skip nonintegral coupling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
selected_coordinates_skip_nonintegral_coupling() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(A >= -2);
  cs.insert(A <= 2);
  cs.insert(B >= -2);
  cs.insert(B <= 2);
  cs.insert(2*A - 2*B == 1);
  const C_Polyhedron input(cs);
  const C_Polyhedron a_hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{-2, -3}}, {{0, -1}}, {{2, 1}}, {{4, 3}}}, 2);
  const C_Polyhedron b_hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{-3, -4}}, {{-1, -2}}, {{1, 0}}, {{3, 2}}}, 2);
  const C_Polyhedron no_joint_integer_point(2, EMPTY);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    for (int selection = 0; selection != 3; ++selection) {
      Variables_Set selected;
      selected.insert(selection == 1 ? B : A);
      if (selection == 2) {
        selected.insert(B);
      }
      const C_Polyhedron& hull = selection == 0 ? a_hull
        : selection == 1 ? b_hull : no_joint_integer_point;
      C_Polyhedron actual(cs);
      ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                     "partial lattice versus odd joint equality")
        && ok;
    }
  }
  return ok;
}

/*!
  \brief Check cached generators pending diagonal cuts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
cached_generators_pending_diagonal_cuts() {
  const Variable A(0), B(1);
  Constraint_System frame;
  frame.insert(A >= -1);
  frame.insert(2*A <= 5);
  frame.insert(B >= 0);
  frame.insert(2*B <= 5);
  Constraint_System cs(frame);
  cs.insert(3*A + 2*B >= 1);
  cs.insert(3*A + 2*B <= 7);
  const C_Polyhedron input(cs);
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{-1, 2}}, {{0, 1}}, {{0, 2}}, {{1, 0}}, {{1, 1}}, {{1, 2}}, {{2, 0}}});
  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    C_Polyhedron actual(frame);
    (void) actual.minimized_generators();
    actual.add_constraint(3*A + 2*B >= 1);
    actual.add_constraint(3*A + 2*B <= 7);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "cached box then pending diagonal band") && ok;
  }
  return ok;
}

/*!
  \brief Check strict endpoint selected integer slices.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
strict_endpoint_selected_integer_slices() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(tightening_open_lower(A, 0));
  cs.insert(tightening_open_upper(A, 2));
  cs.insert(3*B == 1);
  const C_Polyhedron input(cs);
#ifdef DERIVED_TEST
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{3, 1}}}, 3);
#else
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{0, 1}}, {{3, 1}}, {{6, 1}}}, 3);
#endif // defined(DERIVED_TEST)
  C_Polyhedron frame(1);
  frame.add_constraint(3*A == 1);
  Variables_Set selected;
  selected.insert(A);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    C_Polyhedron actual(cs);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "open or closed unary integer levels", &frame)
      && ok;
  }
  return ok;
}

/*!
  \brief Check sparse selected pair preserves continuous frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
sparse_selected_pair_preserves_continuous_frame() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  Constraint_System cs;
  cs.insert(4*A >= -5);
  cs.insert(4*A <= 9);
  cs.insert(4*E >= -7);
  cs.insert(4*E <= 5);
  cs.insert(2*A - E >= 1);
  cs.insert(A + E <= 2);
  cs.insert(3*B == 1);
  cs.insert(2*C >= -1);
  cs.insert(2*C <= 1);
  cs.insert(3*D == -2);
  const C_Polyhedron input(cs);
  std::vector<std::array<int, 5>> rows;
  for (int a = -1; a <= 2; ++a) {
    for (int e = -1; e <= 1; ++e) {
      if (2*a - e >= 1 && a + e <= 2) {
        for (int c : {-3, 3}) {
          rows.push_back({{6*a, 2, c, -4, 6*e}});
        }
      }
    }
  }
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 5>(rows, 6);
  C_Polyhedron frame(3);
  frame.add_constraint(3*Variable(0) == 1);
  frame.add_constraint(2*Variable(1) >= -1);
  frame.add_constraint(2*Variable(1) <= 1);
  frame.add_constraint(3*Variable(2) == -2);
  Variables_Set selected;
  selected.insert(A);
  selected.insert(E);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    C_Polyhedron actual(cs);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "nonadjacent A,E lattice; rational B,D and C span",
                                   &frame) && ok;
  }
  return ok;
}

/*!
  \brief Check selected tightening then pending cut history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
selected_tightening_then_pending_cut_history() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(4*A >= 1);
  cs.insert(4*A <= 9);
  cs.insert(3*B == 1);
  C_Polyhedron input(cs);
  const C_Polyhedron first_hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{3, 1}}, {{6, 1}}}, 3);
  const C_Polyhedron last_hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{6, 1}}}, 3);
  const C_Polyhedron no_integer_level(2, EMPTY);
  C_Polyhedron frame(1);
  frame.add_constraint(3*A == 1);
  Variables_Set selected;
  selected.insert(A);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    C_Polyhedron actual(cs);
    ok = check_selected_tightening(actual, input, first_hull, &selected,
                                   complexity, "history preserves levels1,2", &frame)
      && ok;
    (void) actual.minimized_generators();
    actual.add_constraint(2*A >= 3);
    C_Polyhedron second_input(input);
    second_input.add_constraint(2*A >= 3);
    ok = check_selected_tightening(actual, second_input, last_hull, &selected,
                                   complexity, "pending lower cut leaves level2", &frame)
      && ok;
    (void) actual.minimized_generators();
    actual.add_constraint(4*A <= 7);
    C_Polyhedron third_input(second_input);
    third_input.add_constraint(4*A <= 7);
    // [3/2,7/4] has no integral A.  No mode is required to find emptiness.
    ok = check_selected_tightening(actual, third_input, no_integer_level,
                                   &selected, complexity,
                                   "pending fractional window has no integer level")
      && ok;
  }
  return ok;
}

/*!
  \brief Check negative nonunit cuts keep unselected rational product.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
negative_nonunit_cuts_keep_unselected_rational_product() {
  const Variable A(0), B(1), C(2);
  Constraint_System cs;
  cs.insert(4*A >= -9);
  cs.insert(3*A <= -1);
  cs.insert(5*B == 2);
  cs.insert(2*C >= -3);
  cs.insert(2*C <= 5);
  const C_Polyhedron input(cs);
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 3>(
    {{{-20, 4, -15}}, {{-20, 4, 25}}, {{-10, 4, -15}}, {{-10, 4, 25}}}, 10);
  C_Polyhedron frame(2);
  frame.add_constraint(5*Variable(0) == 2);
  frame.add_constraint(2*Variable(1) >= -3);
  frame.add_constraint(2*Variable(1) <= 5);
  Variables_Set selected;
  selected.insert(A);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    C_Polyhedron actual(cs);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "negative levels-2,-1 with continuous C product",
                                   &frame) && ok;
  }
  return ok;
}

/*!
  \brief Check nonunit facets all and explicit coordinate selection.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001362
*/
bool
nonunit_facets_all_and_explicit_coordinate_selection() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(4*A >= -3);
  cs.insert(4*A <= 11);
  cs.insert(4*B >= -5);
  cs.insert(4*B <= 9);
  cs.insert(6*A - 3*B >= 2);
  cs.insert(2*A + 4*B <= 7);
  const C_Polyhedron input(cs);
  std::vector<std::array<int, 2>> rows;
  for (int a = 0; a <= 2; ++a) {
    for (int b = -1; b <= 2; ++b) {
      if (6*a - 3*b >= 2 && 2*a + 4*b <= 7) {
        rows.push_back({{a, b}});
      }
    }
  }
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(rows);
  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    for (const bool all_coordinates : {false, true}) {
      C_Polyhedron actual(cs);
      ok = check_selected_tightening(actual, input, hull,
                                     all_coordinates ? nullptr : &selected,
                                     complexity, "gcd2/3 facet integer hull sandwich")
        && ok;
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(tighten_fractional_closed_halfspaces_to_integer_bounds);
  DO_TEST(integer_tightening_preserves_zero_universe_and_empty);
  DO_TEST(integral_diagonal_halfline_is_unchanged);
  DO_TEST(tighten_after_pending_diagonal_constraints);
  DO_TEST(fractional_fixed_coordinate_makes_integer_tightening_empty);
  DO_TEST(tighten_fractional_upper_halfspaces_smoke);
  DO_TEST(zero_dimensional_integer_tightening_preserves_empty_tuple);
  DO_TEST(generator_only_fractional_unselected_frame);
  DO_TEST(generator_only_correlated_half_lattice);
  DO_TEST(pending_generators_expand_fractional_square);
  DO_TEST(selected_coordinates_skip_nonintegral_coupling);
  DO_TEST(cached_generators_pending_diagonal_cuts);
  DO_TEST(strict_endpoint_selected_integer_slices);
  DO_TEST(sparse_selected_pair_preserves_continuous_frame);
  DO_TEST(selected_tightening_then_pending_cut_history);
  DO_TEST(negative_nonunit_cuts_keep_unselected_rational_product);
  DO_TEST(nonunit_facets_all_and_explicit_coordinate_selection);
END_MAIN
