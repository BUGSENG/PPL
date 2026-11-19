/* Test Pointset_Powerset<PH>::is_discrete().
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

// Powerset of C polyhedra: is_discrete().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
zero_dimensional_powersets_are_discrete() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);
  bool b = ps.is_discrete();

  ps.add_disjunct(C_Polyhedron(0));
  // A zero-dimension universe is discrete.
  bool b1 = ps.is_discrete();
  return b && b1;
}

// Powerset of NNC polyhedra: is_discrete().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
interval_disjunct_destroys_singleton_discreteness() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(x == 2);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool b = ps.is_discrete();

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x <= 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool b1 = !ps.is_discrete();
  return b && b1;
}

// Powerset of C polyhedra: is_discrete().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
universal_positive_dimensional_disjunct_is_nondiscrete() {
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  bool b = ps.is_discrete();

  ps.add_disjunct(C_Polyhedron(1));

  bool b1 = !ps.is_discrete();
  return b && b1;
}


/* @verifies PPL-SPEC-001425 */
template <typename PH>
Pointset_Powerset<PH> powerset_integer_literal_rectangles() {
  const Variable A(0), B(1);
  PH first(2), second(2);
  first.add_constraint(2*A >= -3); first.add_constraint(2*A <= 3);
  first.add_constraint(2*B >= 1); first.add_constraint(2*B <= 5);
  second.add_constraint(2*A >= 7); second.add_constraint(2*A <= 11);
  second.add_constraint(2*B >= -5); second.add_constraint(2*B <= -1);
  Pointset_Powerset<PH> input(2, EMPTY);
  input.add_disjunct(first); input.add_disjunct(second);
  return input;
}
/* @verifies PPL-SPEC-001425 */
template <typename PH>
bool powerset_literal_subset(const Pointset_Powerset<PH>& subset,
                             const Pointset_Powerset<PH>& superset) {
  for (auto& element : subset)
    if (!check_containment(element.pointset(), superset)) return false;
  return true;
}
/* @verifies PPL-SPEC-001425 */
template <typename PH>
bool powerset_integer_lattice_soundness() {
  const Variable A(0), B(1);
  const auto input = powerset_integer_literal_rectangles<PH>();
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                      ANY_COMPLEXITY}) {
    auto actual(input);
    actual.drop_some_non_integer_points(complexity);
    if (!powerset_literal_subset(actual, input) || !actual.OK()) return false;
    // These are all integer points of the two literal rectangles. No best
    // convex approximation is required by drop_some_non_integer_points().
    for (int a = -1; a <= 5; ++a) {
      if (a == 2 || a == 3) continue;
      for (int b : {1, 2}) {
        PH point(2); point.add_constraint(A == a);
        point.add_constraint(B == (a <= 1 ? b : -b));
        if (!check_containment(point, actual)) return false;
      }
    }
  }
  return input == powerset_integer_literal_rectangles<PH>();
}
/*!
  \brief Check powerset integer tightening retains every literal integer
  witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool powerset_integer_tightening_retains_every_literal_integer_witness() {
  return powerset_integer_lattice_soundness<C_Polyhedron>()
    && powerset_integer_lattice_soundness<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001425 */
template <typename PH>
bool powerset_selected_integer_fibers() {
  const Variable A(0), B(1);
  const auto input = powerset_integer_literal_rectangles<PH>();
  const Variables_Set selected(A);
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                      ANY_COMPLEXITY}) {
    auto actual(input);
    actual.drop_some_non_integer_points(selected, complexity);
    if (!powerset_literal_subset(actual, input)) return false;
    for (int a = -1; a <= 5; ++a) {
      if (a == 2 || a == 3) continue;
      PH fiber(2); fiber.add_constraint(A == a);
      fiber.add_constraint(2*B >= (a <= 1 ? 1 : -5));
      fiber.add_constraint(2*B <= (a <= 1 ? 5 : -1));
      // B is unrestricted by the integrality selection: retain its whole
      // real segment, including fractional endpoints and all interior points.
      if (!check_containment(fiber, actual)) return false;
    }
    if (!actual.OK()) return false;
  }
  return input == powerset_integer_literal_rectangles<PH>();
}
/*!
  \brief Check powerset selected integer axes preserve complete real fibers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool powerset_selected_integer_axes_preserve_complete_real_fibers() {
  return powerset_selected_integer_fibers<C_Polyhedron>()
    && powerset_selected_integer_fibers<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001425 */
template <typename PH>
bool powerset_no_integral_axes_histories() {
  const auto input = powerset_integer_literal_rectangles<PH>();
  auto actual(input);
  actual.drop_some_non_integer_points(Variables_Set(), ANY_COMPLEXITY);
  if (!powerset_literal_subset(input, actual) || !powerset_literal_subset(actual, input)) return false;
  actual.drop_some_non_integer_points(Variables_Set(), POLYNOMIAL_COMPLEXITY);
  return actual == input && input == powerset_integer_literal_rectangles<PH>()
    && actual.OK();
}
/*!
  \brief Check powerset empty integrality selection preserves fractional
  regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool powerset_empty_integrality_selection_preserves_fractional_regions() {
  return powerset_no_integral_axes_histories<C_Polyhedron>()
    && powerset_no_integral_axes_histories<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001425 */
template <typename PH>
bool powerset_integer_degenerate_histories() {
  const Variable A(0);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    Pointset_Powerset<PH> zero(0, kind), space(2, kind);
    zero.drop_some_non_integer_points();
    zero.drop_some_non_integer_points(Variables_Set());
    space.drop_some_non_integer_points(Variables_Set(A));
    space.drop_some_non_integer_points();
    if (zero != Pointset_Powerset<PH>(0, kind)
        || space != Pointset_Powerset<PH>(2, kind) || !zero.OK() || !space.OK()) return false;
  }
  return true;
}
/*!
  \brief Check powerset integer tightening handles empty universe and zero
  dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool powerset_integer_tightening_handles_empty_universe_and_zero_dimensions() {
  return powerset_integer_degenerate_histories<C_Polyhedron>()
    && powerset_integer_degenerate_histories<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_powersets_are_discrete);
  DO_TEST(interval_disjunct_destroys_singleton_discreteness);
  DO_TEST(universal_positive_dimensional_disjunct_is_nondiscrete);
  DO_TEST(powerset_integer_tightening_retains_every_literal_integer_witness);
  DO_TEST(powerset_selected_integer_axes_preserve_complete_real_fibers);
  DO_TEST(powerset_empty_integrality_selection_preserves_fractional_regions);
  DO_TEST(powerset_integer_tightening_handles_empty_universe_and_zero_dimensions);
END_MAIN
