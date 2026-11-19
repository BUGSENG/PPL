/* Test wrapped octagonal hulls and independent ownership histories.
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
#include <utility>
#include <initializer_list>

namespace {

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
const Variable A(0);
/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
const Variable B(1);
/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
const Variable C(2);

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
using Shape = Octagonal_Shape<Number>;
/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
using Wrapped = Determinate<Shape<Number>>;

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
bool
same_shape(const Shape<Number>& actual, const NNC_Polyhedron& expected) {
  return actual.OK() &&
         actual.space_dimension() == expected.space_dimension() &&
         NNC_Polyhedron(actual.constraints()) == expected;
}

/* @verifies PPL-SPEC-001388 */
template <typename Number>
bool
same_value(const Wrapped<Number>& actual, const NNC_Polyhedron& expected) {
  return actual.OK() && same_shape(actual.pointset(), expected);
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
Shape<Number>
point_2d(int a, int b) {
  Shape<Number> value(2);
  value.add_constraint(A == a);
  value.add_constraint(B == b);
  return value;
}

/* @verifies PPL-SPEC-001388 */
template <typename Number>
bool
assignment_history() {
  Shape<Number> old(2);
  old.add_constraint(A >= -3);
  old.add_constraint(A <= 2);
  old.add_constraint(B >= 0);
  old.add_constraint(B <= 1);
  Wrapped<Number> target(old);
  const Wrapped<Number> old_owner(target);
  Shape<Number> singleton(3);
  singleton.add_constraint(A == 1);
  singleton.add_constraint(B == -2);
  singleton.add_constraint(C == 3);
  const Wrapped<Number> source(singleton);
  if (target.is_bottom() || source.is_bottom() || source.is_top()) {
    return false;
  }
  target = source;
  const Wrapped<Number> assigned_owner(target);
  target.pointset().unconstrain(C);
  // Deliberately exercise assignment through an alias of the same object.
  const Wrapped<Number>& self_alias = target;
  target = self_alias;
  NNC_Polyhedron cylinder(3);
  cylinder.add_constraint(A == 1);
  cylinder.add_constraint(B == -2);
  NNC_Polyhedron point(cylinder);
  point.add_constraint(C == 3);
  NNC_Polyhedron previous(2);
  previous.add_constraint(A >= -3);
  previous.add_constraint(A <= 2);
  previous.add_constraint(B >= 0);
  previous.add_constraint(B <= 1);
  return same_value(target, cylinder) && same_value(source, point) &&
         same_value(assigned_owner, point) &&
         same_value(old_owner, previous) &&
         !target.pointset().bounds_from_above(C) &&
         !target.pointset().bounds_from_below(C);
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
bool
collapsed_point_segment() {
  using Cover = Pointset_Powerset<Shape<Number>>;
  Cover actual(point_2d<Number>(-2, 1));
  actual.add_disjunct(point_2d<Number>(4, 1));
  const Cover original(actual);
  if (actual.size() != 2) {
    return false;
  }
  actual.collapse();
  NNC_Polyhedron segment(2);
  segment.add_constraint(A >= -2);
  segment.add_constraint(A <= 4);
  segment.add_constraint(B == 1);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  if (!actual.OK() || actual.size() != 1 || actual.space_dimension() != 2 ||
      !same_shape(actual.begin()->pointset(), segment) ||
      !actual.begin()->pointset().relation_with(point(B)).implies(included) ||
      actual.begin()
        ->pointset()
        .relation_with(point(5 * A + B))
        .implies(included)) {
    return false;
  }
  // Collapse returns the domain hull, which includes the middle point even
  // though the original disjunction consists of only its two endpoints.
  for (const auto& element : std::as_const(original)) {
    if (element.pointset().relation_with(point(B)).implies(included)) {
      return false;
    }
  }
  return original.OK() && original.size() == 2;
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
bool
parallel_segments_rectangle() {
  Shape<Number> left(2), right(2);
  left.add_constraint(A == 0);
  right.add_constraint(A == 2);
  for (Shape<Number>* value : {&left, &right}) {
    value->add_constraint(B >= -1);
    value->add_constraint(B <= 3);
  }
  Wrapped<Number> actual(left);
  const Wrapped<Number> saved_left(actual), source(right);
  actual.upper_bound_assign(source);
  NNC_Polyhedron rectangle(2);
  rectangle.add_constraint(A >= 0);
  rectangle.add_constraint(A <= 2);
  rectangle.add_constraint(B >= -1);
  rectangle.add_constraint(B <= 3);
  if (!same_value(actual, rectangle)) {
    return false;
  }
  const Wrapped<Number> joined_owner(actual);
  actual.pointset().unconstrain(B);
  NNC_Polyhedron strip(2);
  strip.add_constraint(A >= 0);
  strip.add_constraint(A <= 2);
  NNC_Polyhedron old_left(rectangle), old_right(rectangle);
  old_left.add_constraint(A == 0);
  old_right.add_constraint(A == 2);
  return same_value(actual, strip) && same_value(joined_owner, rectangle) &&
         same_value(saved_left, old_left) && same_value(source, old_right);
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
bool
affine_diagonal_cylinder() {
  Shape<Number> left(3), right(3);
  left.add_constraint(A == -2);
  left.add_constraint(B == -1);
  right.add_constraint(A == 4);
  right.add_constraint(B == 5);
  Wrapped<Number> actual(left);
  const Wrapped<Number> saved(actual), source(right);
  actual.upper_bound_assign(source);
  NNC_Polyhedron cylinder(3);
  cylinder.add_constraint(A >= -2);
  cylinder.add_constraint(A <= 4);
  cylinder.add_constraint(B - A == 1);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  NNC_Polyhedron old_left(3), old_right(3);
  old_left.add_constraint(A == -2);
  old_left.add_constraint(B == -1);
  old_right.add_constraint(A == 4);
  old_right.add_constraint(B == 5);
  return same_value(actual, cylinder) && same_value(saved, old_left) &&
         same_value(source, old_right) &&
         actual.pointset()
           .relation_with(point(A + 2 * B + 7 * C))
           .implies(included) &&
         !actual.pointset()
            .relation_with(point(A + 3 * B))
            .implies(included) &&
         !actual.pointset().bounds_from_above(C) &&
         !actual.pointset().bounds_from_below(C);
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
bool
triangle_rank_growth() {
  Shape<Number> diagonal(2);
  diagonal.add_constraint(A >= 0);
  diagonal.add_constraint(B >= 0);
  diagonal.add_constraint(A + B == 2);
  Wrapped<Number> actual(diagonal);
  const Wrapped<Number> saved(actual), origin(point_2d<Number>(0, 0));
  if (actual.pointset().affine_dimension() != 1) {
    return false;
  }
  actual.upper_bound_assign(origin);
  NNC_Polyhedron triangle(2);
  triangle.add_constraint(A >= 0);
  triangle.add_constraint(B >= 0);
  triangle.add_constraint(A + B <= 2);
  NNC_Polyhedron old_segment(triangle);
  old_segment.add_constraint(A + B == 2);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  NNC_Polyhedron origin_expected(2);
  origin_expected.add_constraint(A == 0);
  origin_expected.add_constraint(B == 0);
  return same_value(actual, triangle) && same_value(saved, old_segment) &&
         same_value(origin, origin_expected) &&
         actual.pointset().affine_dimension() == 2 &&
         actual.pointset().relation_with(point(A + B)).implies(included) &&
         actual.pointset()
           .relation_with(point(0 * A + 0 * B))
           .implies(included) &&
         !actual.pointset()
            .relation_with(point(2 * A + 2 * B))
            .implies(included) &&
         !actual.pointset().relation_with(point(-A + B)).implies(included);
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
bool
top_bottom_and_scalar_identities() {
  Shape<Number> box(2);
  box.add_constraint(A >= -1);
  box.add_constraint(A <= 1);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 2);
  Wrapped<Number> bottom{Shape<Number>(2, EMPTY)}, finite(box);
  const Wrapped<Number> saved_bottom(bottom), saved_finite(finite);
  bottom.upper_bound_assign(finite);
  finite.upper_bound_assign(saved_bottom);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A >= -1);
  expected.add_constraint(A <= 1);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 2);
  if (!same_value(bottom, expected) || !same_value(finite, expected) ||
      !saved_bottom.is_bottom()) {
    return false;
  }
  const Wrapped<Number> top{Shape<Number>(2, UNIVERSE)};
  finite.upper_bound_assign(top);
  Wrapped<Number> scalar_bottom{Shape<Number>(0, EMPTY)};
  const Wrapped<Number> scalar_top{Shape<Number>(0, UNIVERSE)};
  scalar_bottom.upper_bound_assign(scalar_top);
  return same_value(finite, NNC_Polyhedron(2)) &&
         same_value(saved_finite, expected) && top.is_top() &&
         same_value(scalar_bottom, NNC_Polyhedron(0)) &&
         scalar_bottom.is_top() && scalar_top.is_top() && saved_bottom.OK() &&
         scalar_top.OK();
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
template <typename Number>
bool
run_case(unsigned scenario) {
  switch (scenario) {
  case 0:
    return assignment_history<Number>();
  case 1:
    return collapsed_point_segment<Number>();
  case 2:
    return parallel_segments_rectangle<Number>();
  case 3:
    return affine_diagonal_cylinder<Number>();
  case 4:
    return triangle_rank_growth<Number>();
  default:
    return top_bottom_and_scalar_identities<Number>();
  }
}

/* @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001388
   @verifies PPL-SPEC-001390 */
bool
all_supported_coefficients(unsigned scenario) {
  // These six genuine integer/rational coefficient types keep every group
  // substantive when the configuration has no supported native FP format.
  bool ok = run_case<mpq_class>(scenario);
  ok = run_case<mpz_class>(scenario) && ok;
  ok = run_case<signed char>(scenario) && ok;
  ok = run_case<short>(scenario) && ok;
  ok = run_case<int>(scenario) && ok;
  ok = run_case<long long>(scenario) && ok;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  ok = run_case<float>(scenario) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  ok = run_case<double>(scenario) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  ok = run_case<long double>(scenario) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check wrapped octagonal assignment preserves owners across
  dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001388
*/
bool
wrapped_octagonal_assignment_preserves_owners_across_dimensions() {
  return all_supported_coefficients(0);
}

/*!
  \brief Check collapsed octagonal endpoints keep the literal segment hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001390
*/
bool
collapsed_octagonal_endpoints_keep_the_literal_segment_hull() {
  return all_supported_coefficients(1);
}

/*!
  \brief Check wrapped parallel segments join then detach into a free strip.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001390
*/
bool
wrapped_parallel_segments_join_then_detach_into_a_free_strip() {
  return all_supported_coefficients(2);
}

/*!
  \brief Check wrapped diagonal hulls preserve free axes and saved endpoints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001390
*/
bool
wrapped_diagonal_hulls_preserve_free_axes_and_saved_endpoints() {
  return all_supported_coefficients(3);
}

/*!
  \brief Check wrapped octagonal triangle join preserves its relational face.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001390
*/
bool
wrapped_octagonal_triangle_join_preserves_its_relational_face() {
  return all_supported_coefficients(4);
}

/*!
  \brief Check wrapped octagonal hulls keep bottom top and scalar identities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001390
*/
bool
wrapped_octagonal_hulls_keep_bottom_top_and_scalar_identities() {
  return all_supported_coefficients(5);
}

} // namespace

BEGIN_MAIN
DO_TEST(wrapped_octagonal_assignment_preserves_owners_across_dimensions);
DO_TEST(collapsed_octagonal_endpoints_keep_the_literal_segment_hull);
DO_TEST(wrapped_parallel_segments_join_then_detach_into_a_free_strip);
DO_TEST(wrapped_diagonal_hulls_preserve_free_axes_and_saved_endpoints);
DO_TEST(wrapped_octagonal_triangle_join_preserves_its_relational_face);
DO_TEST(wrapped_octagonal_hulls_keep_bottom_top_and_scalar_identities);
END_MAIN
