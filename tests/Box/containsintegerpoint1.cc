/* Test Box::contains_integer_point().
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
fractional_coordinate_interval_excludes_integers() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  TBox box(3);
  box.add_constraints(cs);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
open_unit_coordinate_excludes_integers_in_higher_dimension() {
  Variable x(0);

  Constraint_System cs;
  cs.insert(x > 0);
  cs.insert(x < 1);

  TBox box(3);
  box.add_constraints(cs);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
separate_fractional_halfspaces_include_integer_points() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(8*z >= 7);

  TBox box(3);
  box.add_constraints(cs);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
open_unit_interval_excludes_integers() {
  Variable x(0);

  Constraint_System cs;
  cs.insert(x > 0);
  cs.insert(x < 1);

  TBox box(1);
  box.add_constraints(cs);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;
  return !contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
closed_zero_endpoint_provides_integer_point() {
  Variable x(0);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(2*x < 1);

  TBox box(1);
  box.add_constraints(cs);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
empty_interval_has_no_integer_point() {
  Variable x(0);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= -7);

  TBox box(1);
  box.add_constraints(cs);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
universe_contains_integer_points() {
  TBox box(1);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
closed_integer_halfline_contains_integer_points() {
  Variable x(0);

  TBox box(1);
  box.add_constraint(x >= 6);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
strict_integer_halfline_contains_larger_integer_points() {
  Variable x(0);

  TBox box(1);
  box.add_constraint(x > 6);

  print_constraints(box, "*** box ***");

  bool contains = box.contains_integer_point();

  nout << "box.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}


// Endpoints are exact dyadics n/2 in every stock interval policy.  The
// independent integer oracle uses only ordinary small-integer division.
/*!
  @verifies PPL-SPEC-000959
*/
struct Integer_Fiber_Axis {
  int lower_twice;
  int upper_twice;
  unsigned flags;
};
/*!
  @verifies PPL-SPEC-000959
*/
enum Integer_Fiber_Flags {
  FIBER_LOWER_OPEN = 1,
  FIBER_UPPER_OPEN = 2,
  FIBER_LOWER_UNBOUNDED = 4,
  FIBER_UPPER_UNBOUNDED = 8
};
/*!
  @verifies PPL-SPEC-000959
*/
using Integer_Fiber_Model = std::array<Integer_Fiber_Axis, 3>;

/*!
  @verifies PPL-SPEC-000959
*/
int integer_fiber_floor_half(int value) {
  return value / 2 - (value % 2 < 0 ? 1 : 0);
}
/*!
  @verifies PPL-SPEC-000959
*/
int integer_fiber_ceil_half(int value) {
  return -integer_fiber_floor_half(-value);
}
/*!
  @verifies PPL-SPEC-000959
*/
Variables_Set integer_fiber_variables(unsigned mask) {
  Variables_Set selected;
  for (dimension_type axis = 0; axis != 3; ++axis)
    if ((mask & (1U << axis)) != 0)
      selected.insert(Variable(axis));
  return selected;
}

/*!
  @verifies PPL-SPEC-000959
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
  @verifies PPL-SPEC-000959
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
  \brief Check selected box integer refinements against exact fiber sets.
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
  @verifies PPL-SPEC-000959
*/
bool integer_corner_witnesses_survive_product_integer_refinement() {
  const Integer_Fiber_Model model{{{-5, 9, FIBER_UPPER_OPEN}, {1, 7, FIBER_LOWER_OPEN}, {-7, -1, 0}}};
  const Variable A(0), B(1), C(2);
  TBox actual = literal_integer_fiber_box(model, 0);
  actual.drop_some_non_integer_points();
  return integer_fiber_sandwich(model, actual, 7) && actual.contains_integer_point()
    && actual.relation_with(point(-2*A + B - 3*C)).implies(Poly_Gen_Relation::subsumes())
    && actual.relation_with(point(4*A + 3*B - C)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-000959
*/
bool selected_axes_preserve_fractional_singleton_real_fibers() {
  const Integer_Fiber_Model model{{{-5, 7, 0}, {1, 1, 0}, {-3, 5, 0}}};
  TBox actual = literal_integer_fiber_box(model, 0);
  actual.drop_some_non_integer_points(integer_fiber_variables(5));
  // B remains1/2, so no fully integral point can appear, while every A,C
  // integer fiber with B=1/2 must survive. Their hull has real variation.
  return integer_fiber_sandwich(model, actual, 5)
    && !actual.contains_integer_point() && !actual.is_discrete();
}

/*!
  @verifies PPL-SPEC-000959
*/
bool selected_axes_preserve_open_unselected_intervals_without_integer_points() {
  const Integer_Fiber_Model model{{{0, 2, FIBER_LOWER_OPEN | FIBER_UPPER_OPEN}, {-5, 9, 0}, {1, 7, 0}}};
  TBox actual = literal_integer_fiber_box(model, 0);
  actual.drop_some_non_integer_points(integer_fiber_variables(6));
  return integer_fiber_sandwich(model, actual, 6)
    && !actual.contains_integer_point() && !actual.is_discrete();
}

/*!
  \brief Check selected box integer refinements against exact fiber sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool integer_refinement_preserves_all_integer_half_line_fibers() {
  const Integer_Fiber_Model model{{{1, 0, FIBER_UPPER_UNBOUNDED}, {0, 2, FIBER_LOWER_OPEN | FIBER_UPPER_OPEN}, {0, 0, FIBER_LOWER_UNBOUNDED | FIBER_UPPER_UNBOUNDED}}};
  return check_integer_fiber_drop(model, 1, false, ANY_COMPLEXITY)
    && check_integer_fiber_drop(model, 5, false, POLYNOMIAL_COMPLEXITY);
}

/*!
  \brief Check selected box integer refinements against exact fiber sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool integer_refinement_preserves_all_integer_negative_ray_fibers() {
  const Integer_Fiber_Model model{{{0, -1, FIBER_LOWER_UNBOUNDED | FIBER_UPPER_OPEN}, {-7, 3, FIBER_LOWER_OPEN}, {0, 0, FIBER_LOWER_UNBOUNDED | FIBER_UPPER_UNBOUNDED}}};
  return check_integer_fiber_drop(model, 1, false, SIMPLEX_COMPLEXITY)
    && check_integer_fiber_drop(model, 3, false, ANY_COMPLEXITY);
}

/*!
  @verifies PPL-SPEC-000959
*/
bool integer_refinement_rejects_wrong_dimensions_before_valid_followup() {
  const Integer_Fiber_Model model{{{-3, 7, 0}, {-5, 9, 0}, {1, 7, 0}}};
  const TBox original = literal_integer_fiber_box(model, 0);
  TBox actual(original);
  bool rejected = false;
  try {
    actual.drop_some_non_integer_points(Variables_Set(Variable(3)));
  }
  catch (const std::invalid_argument&) {
    rejected = true;
  }
  if (!rejected || actual != original || !actual.OK())
    return false;
  actual.drop_some_non_integer_points(integer_fiber_variables(5));
  return integer_fiber_sandwich(model, actual, 5) && actual.contains_integer_point();
}

/*!
  @verifies PPL-SPEC-000959
*/
bool refined_integer_fibers_outlive_replaced_donors_and_siblings() {
  const Integer_Fiber_Model model{{{-5, 7, FIBER_LOWER_OPEN}, {-3, 5, 0}, {1, 9, FIBER_UPPER_OPEN}}};
  TBox owned(3, EMPTY);
  {
    TBox donor = literal_integer_fiber_box(model, 0);
    const TBox sibling(donor);
    owned = donor;
    owned.drop_some_non_integer_points(integer_fiber_variables(5));
    donor = TBox(1, EMPTY);
    if (!integer_fiber_sandwich(model, owned, 5)
        || sibling != literal_integer_fiber_box(model, 0))
      return false;
  }
  return integer_fiber_sandwich(model, owned, 5) && owned.contains_integer_point();
}

/*!
  \brief Check selected box integer refinements against exact fiber sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool refined_integer_fibers_transfer_by_swap_without_owner_aliases() {
  const Integer_Fiber_Model model{{{-5, 7, 0}, {-3, 5, FIBER_UPPER_OPEN}, {1, 9, 0}}};
  const Variable A(0), B(1);
  TBox actual = literal_integer_fiber_box(model, 0);
  actual.drop_some_non_integer_points();
  TBox other(2);
  other.add_constraint(A == 7);
  actual.m_swap(other);
  if (!integer_fiber_sandwich(model, other, 7) || actual.space_dimension() != 2
      || !actual.relation_with(point(7*A + 13*B)).implies(Poly_Gen_Relation::subsumes()))
    return false;
  TBox saved(other);
  other = TBox(0, EMPTY);
  return integer_fiber_sandwich(model, saved, 7)
    && actual.relation_with(point(7*A - 2*B)).implies(Poly_Gen_Relation::subsumes())
    && !actual.relation_with(point(6*A)).implies(Poly_Gen_Relation::subsumes());
}

} // namespace

BEGIN_MAIN
  DO_TEST(fractional_coordinate_interval_excludes_integers);
  DO_TEST(open_unit_coordinate_excludes_integers_in_higher_dimension);
  DO_TEST(separate_fractional_halfspaces_include_integer_points);
  DO_TEST(open_unit_interval_excludes_integers);
  DO_TEST(closed_zero_endpoint_provides_integer_point);
  DO_TEST(empty_interval_has_no_integer_point);
  DO_TEST(universe_contains_integer_points);
  DO_TEST(closed_integer_halfline_contains_integer_points);
  DO_TEST(strict_integer_halfline_contains_larger_integer_points);
  DO_TEST(integer_corner_witnesses_survive_product_integer_refinement);
  DO_TEST(selected_axes_preserve_fractional_singleton_real_fibers);
  DO_TEST(selected_axes_preserve_open_unselected_intervals_without_integer_points);
  DO_TEST(integer_refinement_preserves_all_integer_half_line_fibers);
  DO_TEST(integer_refinement_preserves_all_integer_negative_ray_fibers);
  DO_TEST(integer_refinement_rejects_wrong_dimensions_before_valid_followup);
  DO_TEST(refined_integer_fibers_outlive_replaced_donors_and_siblings);
  DO_TEST(refined_integer_fibers_transfer_by_swap_without_owner_aliases);
END_MAIN
