/* Test affine preimages after public pending-generator updates.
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
#include <sstream>

namespace {

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
has_public_pending_generators(const Domain& value) {
  std::ostringstream dump;
  value.ascii_dump(dump);
  // Read only the public status token needed to establish this history.
  return dump.str().find("+GP") != std::string::npos && value.OK();
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
literal_bound(const Domain& value, const Linear_Expression& expression,
              bool upper, int numerator, int denominator, bool attained) {
  Coefficient n;
  Coefficient d;
  bool included = !attained;
  const bool bounded = upper ? value.maximize(expression, n, d, included)
                             : value.minimize(expression, n, d, included);
  return bounded && d > 0 && n * denominator == numerator * d &&
         included == attained;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
free_coordinate(const Domain& value, Variable variable) {
  Coefficient n;
  Coefficient d;
  bool included = false;
  return !value.minimize(variable, n, d, included) &&
         !value.maximize(variable, n, d, included);
}

// The base is A=0, B free. The pending point makes the closed strip 0<=A<=1.
/* @verifies PPL-SPEC-001347 */
template <typename Domain>
Domain
closed_pending_strip(Representation representation) {
  const Variable A(0), B(1);
  Generator_System generators(representation);
  generators.insert(point());
  generators.insert(line(Linear_Expression(B, representation)));
  Domain value(generators);
  (void)value.minimized_constraints();
  value.add_generator(point(Linear_Expression(A, representation)));
  return value;
}

// The point at A=1 and closure point at A=0 make 0<A<=1, B free.
/* @verifies PPL-SPEC-001347 */
NNC_Polyhedron
half_open_pending_strip(Representation representation) {
  const Variable A(0), B(1);
  Generator_System generators(representation);
  generators.insert(point(Linear_Expression(A, representation)));
  generators.insert(line(Linear_Expression(B, representation)));
  NNC_Polyhedron value(generators);
  (void)value.minimized_constraints();
  value.add_generator(closure_point());
  return value;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
closed_rational_strip_case(Representation representation) {
  const Variable A(0), B(1);
  Domain value = closed_pending_strip<Domain>(representation);
  if (!has_public_pending_generators(value)) {
    return false;
  }
  value.affine_preimage(A, 2 * B + 1, 2);
  Domain expected(2);
  expected.add_constraint(2 * B >= -1);
  expected.add_constraint(2 * B <= 1);
  return value.OK() && value == expected &&
         literal_bound(value, B, false, -1, 2, true) &&
         literal_bound(value, B, true, 1, 2, true) &&
         free_coordinate(value, A);
}

/*!
  \brief Check pending closed strip has literal rational preimage.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
pending_closed_strip_has_literal_rational_preimage() {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!closed_rational_strip_case<C_Polyhedron>(representation) ||
        !closed_rational_strip_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check pending half open strip reverses negative denominator facets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
pending_half_open_strip_reverses_negative_denominator_facets() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    NNC_Polyhedron value = half_open_pending_strip(representation);
    if (!has_public_pending_generators(value)) {
      return false;
    }
    value.affine_preimage(A, 3 * B + 2, -2);
    NNC_Polyhedron expected(2);
    expected.add_constraint(3 * B >= -4);
    expected.add_constraint(3 * B < -2);
    if (!value.OK() || value != expected ||
        !literal_bound(value, B, false, -4, 3, true) ||
        !literal_bound(value, B, true, -2, 3, false) ||
        !free_coordinate(value, A)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
correlated_cylinder_case(Representation representation) {
  const Variable A(0), B(1), C(2);
  Generator_System generators(representation);
  generators.insert(point());
  generators.insert(line(Linear_Expression(B + C, representation)));
  Domain value(generators);
  (void)value.minimized_constraints();
  value.add_generator(
    point(Linear_Expression(2 * A + 6 * C, representation)));
  if (!has_public_pending_generators(value)) {
    return false;
  }
  // The postcondition is 0<=A<=2, C=3*A+B. Substitute A'=B-1.
  value.affine_preimage(A, B - 1);
  Domain expected(3);
  expected.add_constraint(B >= 1);
  expected.add_constraint(B <= 3);
  expected.add_constraint(C - 4 * B == -3);
  return value.OK() && value == expected &&
         literal_bound(value, C, false, 1, 1, true) &&
         literal_bound(value, C, true, 9, 1, true) &&
         free_coordinate(value, A);
}

/*!
  \brief Check pending correlated cylinder keeps its substituted affine
  equation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
pending_correlated_cylinder_keeps_its_substituted_affine_equation() {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!correlated_cylinder_case<C_Polyhedron>(representation) ||
        !correlated_cylinder_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
closed_constant_case(Representation representation) {
  const Variable A(0);
  Domain inside = closed_pending_strip<Domain>(representation);
  Domain outside = closed_pending_strip<Domain>(representation);
  if (!has_public_pending_generators(inside) ||
      !has_public_pending_generators(outside)) {
    return false;
  }
  inside.affine_preimage(A, Linear_Expression(1), 2);
  outside.affine_preimage(A, Linear_Expression(2));
  return inside.OK() && outside.OK() && inside.is_universe() &&
         outside.is_empty();
}

/*!
  \brief Check pending constant substitutions distinguish open and closed
  boundaries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
pending_constant_substitutions_distinguish_open_and_closed_boundaries() {
  const Variable A(0);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!closed_constant_case<C_Polyhedron>(representation) ||
        !closed_constant_case<NNC_Polyhedron>(representation)) {
      return false;
    }
    NNC_Polyhedron excluded = half_open_pending_strip(representation);
    NNC_Polyhedron included = half_open_pending_strip(representation);
    if (!has_public_pending_generators(excluded) ||
        !has_public_pending_generators(included)) {
      return false;
    }
    excluded.affine_preimage(A, Linear_Expression(0));
    included.affine_preimage(A, Linear_Expression(1));
    if (!excluded.OK() || !included.OK() || !excluded.is_empty() ||
        !included.is_universe()) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
sparse_coordinate_case(Representation representation) {
  const Variable B(1), C(3), F(5);
  Generator_System generators(representation);
  generators.insert(point());
  for (dimension_type i = 0; i != 5; ++i) {
    generators.insert(line(Linear_Expression(Variable(i), representation)));
  }
  generators.set_space_dimension(6);
  Domain value(generators);
  (void)value.minimized_constraints();
  value.add_generator(point(Linear_Expression(F, representation), 2));
  if (!has_public_pending_generators(value)) {
    return false;
  }
  // 0<=F<=1/2 with F'=(-3*B+1)/2 gives 0<=B<=1/3.
  value.affine_preimage(F, -3 * B + 1, 2);
  Domain expected(6);
  expected.add_constraint(B >= 0);
  expected.add_constraint(3 * B <= 1);
  return value.space_dimension() == 6 && value.OK() && value == expected &&
         literal_bound(value, B, false, 0, 1, true) &&
         literal_bound(value, B, true, 1, 3, true) &&
         free_coordinate(value, F) && free_coordinate(value, C);
}

/*!
  \brief Check pending high coordinate strip retains all free dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
pending_high_coordinate_strip_retains_all_free_dimensions() {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!sparse_coordinate_case<C_Polyhedron>(representation) ||
        !sparse_coordinate_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
successive_history_case(Representation representation) {
  const Variable A(0), B(1);
  Domain value = closed_pending_strip<Domain>(representation);
  if (!has_public_pending_generators(value)) {
    return false;
  }
  value.affine_preimage(A, B);
  Domain first(2);
  first.add_constraint(B >= 0);
  first.add_constraint(B <= 1);
  if (!value.OK() || value != first) {
    return false;
  }
  (void)value.minimized_constraints();
  value.add_generator(point(Linear_Expression(3 * B, representation)));
  if (!has_public_pending_generators(value)) {
    return false;
  }
  value.affine_preimage(B, A - 1);
  Domain expected(2);
  expected.add_constraint(A >= 1);
  expected.add_constraint(A <= 4);
  return value.OK() && value == expected &&
         literal_bound(value, A, false, 1, 1, true) &&
         literal_bound(value, A, true, 4, 1, true) &&
         free_coordinate(value, B);
}

/*!
  \brief Check successive pending updates recompute each preimage from the
  new strip.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
successive_pending_updates_recompute_each_preimage_from_the_new_strip() {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!successive_history_case<C_Polyhedron>(representation) ||
        !successive_history_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
opposite_ray_case(Representation representation) {
  const Variable A(0), B(1);
  Generator_System generators(representation);
  generators.insert(point());
  generators.insert(ray(Linear_Expression(A, representation)));
  generators.insert(line(Linear_Expression(B, representation)));
  Domain value(generators);
  (void)value.minimized_constraints();
  value.add_generator(ray(Linear_Expression(-A, representation)));
  if (!has_public_pending_generators(value)) {
    return false;
  }
  // Opposite A rays and the B line span the plane, so every prestate is
  // valid.
  value.affine_preimage(A, B + 3);
  return value.OK() && value.is_universe() && value.space_dimension() == 2;
}

/*!
  \brief Check pending opposite recession ray removes the old one sided
  bound.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
pending_opposite_recession_ray_removes_the_old_one_sided_bound() {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!opposite_ray_case<C_Polyhedron>(representation) ||
        !opposite_ray_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001347 */
template <typename Domain>
bool
independent_line_case(Representation representation) {
  const Variable A(0), B(1);
  Generator_System generators(representation);
  generators.insert(point(Linear_Expression(A, representation)));
  generators.insert(line(Linear_Expression(B, representation)));
  Domain value(generators);
  (void)value.minimized_constraints();
  value.add_generator(line(Linear_Expression(A + B, representation)));
  if (!has_public_pending_generators(value)) {
    return false;
  }
  // The B and A+B lines are independent; translating a plane leaves a plane.
  value.affine_preimage(A, 3 * B - 2, -5);
  return value.OK() && value.is_universe() && value.space_dimension() == 2;
}

/*!
  \brief Check pending independent line removes the old affine equation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001347
*/
bool
pending_independent_line_removes_the_old_affine_equation() {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!independent_line_case<C_Polyhedron>(representation) ||
        !independent_line_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(pending_closed_strip_has_literal_rational_preimage);
DO_TEST(pending_half_open_strip_reverses_negative_denominator_facets);
DO_TEST(pending_correlated_cylinder_keeps_its_substituted_affine_equation);
DO_TEST(
  pending_constant_substitutions_distinguish_open_and_closed_boundaries);
DO_TEST(pending_high_coordinate_strip_retains_all_free_dimensions);
DO_TEST(
  successive_pending_updates_recompute_each_preimage_from_the_new_strip);
DO_TEST(pending_opposite_recession_ray_removes_the_old_one_sided_bound);
DO_TEST(pending_independent_line_removes_the_old_affine_equation);
END_MAIN
