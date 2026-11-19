/* Test Box::is_discrete().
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

namespace {

/*!
  @verifies PPL-SPEC-000959
*/
bool
upper_bounded_coordinates_are_not_discrete() {
  Variable x(0);
  Variable y(1);

  TBox box(3);

  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  bool ok = !box.is_discrete();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
one_unfixed_coordinate_prevents_discreteness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);

  box.add_constraint(A <= 5);
  box.add_constraint(A == 3);
  box.add_constraint(B == 0);
  box.add_constraint(C <= 2);
  box.add_constraint(D == -7);
  box.add_constraint(E == 1);

  print_constraints(box, "*** box ***");

  bool ok = !box.is_discrete();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
zero_dimensional_universe_is_discrete() {
  TBox box(0);

  print_constraints(box, "*** box ***");

  bool ok = box.is_discrete();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
opposing_coordinate_bounds_force_singleton() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 3);
  box.add_constraint(B <= -5);
  box.add_constraint(A >= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  bool ok = box.is_discrete();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
empty_box_is_discrete() {
  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  bool ok = box.is_discrete();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
positive_dimensional_universe_is_not_discrete() {
  TBox box(2);

  print_constraints(box, "*** box ***");

  bool ok = !box.is_discrete();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
free_axes_prevent_discreteness() {
  Variable A(0);
  Variable B(1);
  Variable D(3);

  TBox box(4);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 7);

  print_constraints(box, "*** box ***");

  bool ok = box.is_discrete();

  return !ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
partially_fixed_box_is_not_discrete() {
  Variable A(0);
  Variable B(1);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A == 1);
  box.add_constraint(E == 1);
  box.add_constraint(B <= 7);

  print_constraints(box, "*** box ***");

  bool ok = box.is_discrete();

  return !ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
fully_fixed_box_is_discrete() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 0);
  box.add_constraint(B == 2);

  print_constraints(box, "*** box ***");

  bool ok = box.is_discrete();

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
inconsistent_coordinate_is_discrete() {
  Variable A(0);
  Variable B(1);

  TBox box(7);
  box.add_constraint(A <= 1);
  box.add_constraint(B == 2);
  box.add_constraint(A >= 6);

  print_constraints(box, "*** box ***");

  bool ok = box.is_discrete();

  return ok;
}


/*!
  \brief Endpoints are exact dyadics n/2 in every stock interval policy.  The
    independent integer oracle uses only ordinary small-integer division.
  @verifies PPL-SPEC-001040
*/
struct Integer_Fiber_Axis {
  int lower_twice;
  int upper_twice;
  unsigned flags;
};
/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  @verifies PPL-SPEC-001040
*/
enum Integer_Fiber_Flags {
  FIBER_LOWER_OPEN = 1,
  FIBER_UPPER_OPEN = 2,
  FIBER_LOWER_UNBOUNDED = 4,
  FIBER_UPPER_UNBOUNDED = 8
};
/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  @verifies PPL-SPEC-001040
*/
using Integer_Fiber_Model = std::array<Integer_Fiber_Axis, 3>;

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \param value Input value inspected or supplied by this control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001040
*/
int integer_fiber_floor_half(int value) {
  return value / 2 - (value % 2 < 0 ? 1 : 0);
}
/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \param value Input value inspected or supplied by this control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001040
*/
int integer_fiber_ceil_half(int value) {
  return -integer_fiber_floor_half(-value);
}
/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \param mask Selected coordinate or bit-position mask.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001040
*/
Variables_Set integer_fiber_variables(unsigned mask) {
  Variables_Set selected;
  for (dimension_type axis = 0; axis != 3; ++axis)
    if ((mask & (1U << axis)) != 0)
      selected.insert(Variable(axis));
  return selected;
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \param model Independent literal value or geometric model.
  \param integer_axes Mask of coordinates restricted to integer reference
    values.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001040
*/
TBox literal_integer_fiber_box(const Integer_Fiber_Model& model,
                               unsigned integer_axes) {
  TBox result(3);
  for (dimension_type axis = 0; axis != 3; ++axis) {
    const Integer_Fiber_Axis& bounds = model.at(axis);
    const Variable variable(axis);
    if ((integer_axes & (1U << axis)) == 0) {
      if ((bounds.flags & FIBER_LOWER_UNBOUNDED) == 0)
        result.add_constraint((bounds.flags & FIBER_LOWER_OPEN) != 0
          ? 2*variable > bounds.lower_twice : 2*variable >= bounds.lower_twice);
      if ((bounds.flags & FIBER_UPPER_UNBOUNDED) == 0)
        result.add_constraint((bounds.flags & FIBER_UPPER_OPEN) != 0
          ? 2*variable < bounds.upper_twice : 2*variable <= bounds.upper_twice);
    }
    else {
      const int lower = (bounds.flags & FIBER_LOWER_OPEN) != 0
        ? integer_fiber_floor_half(bounds.lower_twice) + 1
        : integer_fiber_ceil_half(bounds.lower_twice);
      const int upper = (bounds.flags & FIBER_UPPER_OPEN) != 0
        ? integer_fiber_ceil_half(bounds.upper_twice) - 1
        : integer_fiber_floor_half(bounds.upper_twice);
      if ((bounds.flags & (FIBER_LOWER_UNBOUNDED | FIBER_UPPER_UNBOUNDED)) == 0
          && lower > upper)
        return TBox(3, EMPTY);
      if ((bounds.flags & FIBER_LOWER_UNBOUNDED) == 0)
        result.add_constraint(variable >= lower);
      if ((bounds.flags & FIBER_UPPER_UNBOUNDED) == 0)
        result.add_constraint(variable <= upper);
    }
  }
  return result;
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \param model Independent literal value or geometric model.
  \param actual Observed value to compare with the independent expectation.
  \param selected Selected coordinate, entry or scenario.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool integer_fiber_sandwich(const Integer_Fiber_Model& model,
                            const TBox& actual, unsigned selected) {
  const TBox original = literal_integer_fiber_box(model, 0);
  // This is the convex hull of ALL selected-axis integer fibers.  The
  // unselected coordinates retain their complete real intervals, including
  // their open endpoints and unbounded directions.  Containment of this
  // hull is necessary, but equality with it is not promised by the API.
  const TBox fiber_hull = literal_integer_fiber_box(model, selected);
  return actual.space_dimension() == 3 && actual.OK()
    && original.contains(actual) && actual.contains(fiber_hull);
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \param model Independent literal value or geometric model.
  \param selected Selected coordinate, entry or scenario.
  \param all Whether to select every coordinate in the reference model.
  \param complexity Complexity bound passed to the domain conversion.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool check_integer_fiber_drop(const Integer_Fiber_Model& model,
                              unsigned selected, bool all,
                              Complexity_Class complexity) {
  const TBox original = literal_integer_fiber_box(model, 0);
  TBox actual(original);
  if (all)
    actual.drop_some_non_integer_points(complexity);
  else
    actual.drop_some_non_integer_points(integer_fiber_variables(selected), complexity);
  return integer_fiber_sandwich(model, actual, all ? 7U : selected)
    && original == literal_integer_fiber_box(model, 0);
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool integer_drop_closed_dyadic_products_preserve_all_integer_fibers() {
  const Integer_Fiber_Model model{{{-5, 9, 0}, {-3, 5, 0}, {1, 7, 0}}};
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY})
    if (!check_integer_fiber_drop(model, 7, true, complexity))
      return false;
  return true;
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool integer_drop_open_dyadic_products_preserve_attained_integer_faces() {
  for (unsigned open = 0; open != 4; ++open) {
    const Integer_Fiber_Model model{{{-4, 6, open}, {-3, 5, open}, {1, 9, open}}};
    if (!check_integer_fiber_drop(model, 7, true, ANY_COMPLEXITY)
        || !check_integer_fiber_drop(model, 7, false, POLYNOMIAL_COMPLEXITY))
      return false;
  }
  return true;
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool integer_drop_closed_integer_products_are_forced_fixed_points() {
  const Integer_Fiber_Model model{{{-4, 6, 0}, {0, 8, 0}, {-8, -2, 0}}};
  const TBox original = literal_integer_fiber_box(model, 0);
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    TBox actual(original);
    actual.drop_some_non_integer_points(complexity);
    if (!integer_fiber_sandwich(model, actual, 7) || actual != original)
      return false;
    actual.drop_some_non_integer_points(integer_fiber_variables(5), complexity);
    if (actual != original)
      return false;
  }
  return true;
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool selected_integer_axes_preserve_complete_unselected_real_rectangles() {
  const Integer_Fiber_Model model{{{-5, 7, FIBER_LOWER_OPEN}, {1, 1, 0}, {-3, 5, FIBER_UPPER_OPEN}}};
  for (unsigned selected : {1U, 4U, 5U})
    if (!check_integer_fiber_drop(model, selected, false, ANY_COMPLEXITY))
      return false;
  return true;
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool selected_integer_axes_keep_unbounded_unselected_real_directions() {
  const Integer_Fiber_Model model{{{1, 7, 0}, {0, 0, FIBER_LOWER_UNBOUNDED | FIBER_UPPER_UNBOUNDED}, {-7, -1, FIBER_UPPER_OPEN}}};
  return check_integer_fiber_drop(model, 5, false, POLYNOMIAL_COMPLEXITY)
    && check_integer_fiber_drop(model, 1, false, SIMPLEX_COMPLEXITY);
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool selecting_no_integer_axes_is_a_forced_identity() {
  const Integer_Fiber_Model model{{{1, 1, 0}, {-3, 7, FIBER_LOWER_OPEN}, {0, 0, FIBER_LOWER_UNBOUNDED | FIBER_UPPER_UNBOUNDED}}};
  const TBox original = literal_integer_fiber_box(model, 0);
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    TBox actual(original);
    actual.drop_some_non_integer_points(Variables_Set(), complexity);
    if (actual != original || !actual.OK())
      return false;
  }
  return true;
}

/*!
  \brief Check box integer-axis filtering against an independent exact fiber
    model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool sequential_selected_axes_preserve_original_joint_integer_fibers() {
  const Integer_Fiber_Model model{{{-5, 7, FIBER_LOWER_OPEN}, {-1, 5, FIBER_UPPER_OPEN}, {1, 9, FIBER_LOWER_OPEN | FIBER_UPPER_OPEN}}};
  TBox actual = literal_integer_fiber_box(model, 0);
  unsigned selected = 0;
  for (unsigned next : {4U, 1U, 2U}) {
    const TBox before(actual);
    actual.drop_some_non_integer_points(integer_fiber_variables(next));
    selected |= next;
    if (!before.contains(actual) || !integer_fiber_sandwich(model, actual, selected))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool integer_drop_empty_zero_dimensional_and_universe_identities() {
  for (dimension_type dimension : {0U, 1U, 3U}) {
    TBox empty(dimension, EMPTY), universe(dimension);
    empty.drop_some_non_integer_points();
    universe.drop_some_non_integer_points();
    if (!empty.is_empty() || !empty.OK() || !universe.is_universe() || !universe.OK())
      return false;
    const Variables_Set selected = dimension == 0 ? Variables_Set() : Variables_Set(Variable(0));
    empty.drop_some_non_integer_points(selected);
    universe.drop_some_non_integer_points(selected);
    if (!empty.is_empty() || empty.space_dimension() != dimension
        || !universe.is_universe() || universe.space_dimension() != dimension)
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(upper_bounded_coordinates_are_not_discrete);
  DO_TEST(one_unfixed_coordinate_prevents_discreteness);
  DO_TEST(zero_dimensional_universe_is_discrete);
  DO_TEST(opposing_coordinate_bounds_force_singleton);
  DO_TEST(empty_box_is_discrete);
  DO_TEST(positive_dimensional_universe_is_not_discrete);
  DO_TEST(free_axes_prevent_discreteness);
  DO_TEST(partially_fixed_box_is_not_discrete);
  DO_TEST(fully_fixed_box_is_discrete);
  DO_TEST(inconsistent_coordinate_is_discrete);
  DO_TEST(integer_drop_closed_dyadic_products_preserve_all_integer_fibers);
  DO_TEST(integer_drop_open_dyadic_products_preserve_attained_integer_faces);
  DO_TEST(integer_drop_closed_integer_products_are_forced_fixed_points);
  DO_TEST(selected_integer_axes_preserve_complete_unselected_real_rectangles);
  DO_TEST(selected_integer_axes_keep_unbounded_unselected_real_directions);
  DO_TEST(selecting_no_integer_axes_is_a_forced_identity);
  DO_TEST(sequential_selected_axes_preserve_original_joint_integer_fibers);
  DO_TEST(integer_drop_empty_zero_dimensional_and_universe_identities);
END_MAIN


