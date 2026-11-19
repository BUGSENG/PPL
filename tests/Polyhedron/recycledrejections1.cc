/* Test documented recycling-constructor rejections and donor recovery.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <utility>
#include <stdexcept>

namespace {

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
bool
rejects_closed_constraints(Constraint_System& input) {
  try {
    const C_Polyhedron unexpected(std::move(input));
    PPL_USED(unexpected);
  } catch (const std::invalid_argument&) {
    return input.OK();
  }
  return false;
}

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
template <typename Domain>
bool
rejects_recycled_generators(Generator_System& input) {
  try {
    const Domain unexpected(std::move(input));
    PPL_USED(unexpected);
  } catch (const std::invalid_argument&) {
    return input.OK();
  }
  return false;
}

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
bool
rejects_closed_generators(Generator_System& input) {
  return rejects_recycled_generators<C_Polyhedron>(input);
}

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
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

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
bool
recovers_closed_unit_segment(Generator_System& input) {
  const Variable A(0);
  input.clear();
  input.insert(point());
  input.insert(point(A));
  const C_Polyhedron actual(std::move(input));
  C_Polyhedron expected(1);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 1);
  return actual.OK() && actual == expected &&
         literal_bound(actual, A, false, 0, 1, true) &&
         literal_bound(actual, A, true, 1, 1, true);
}

// A strict facet is not representable by a necessarily closed polyhedron.
// The same rows define the nonempty NNC segment B=2*A+1, 0<A<=1.
/*!
  \brief Check strict half open constraints reject closed recycling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
strict_half_open_constraints_reject_closed_recycling() {
  const Variable A(0), B(1);
  for (const Representation representation : {DENSE, SPARSE}) {
    Constraint_System input(representation);
    input.insert(A > 0);
    input.insert(A <= 1);
    input.insert(B == 2 * A + 1);
    if (!rejects_closed_constraints(input)) {
      return false;
    }
    // No unchanged-input promise is assumed after rejected recycling.
    input.clear();
    input.insert(A == 3);
    input.insert(B == 7);
    const C_Polyhedron recovered(std::move(input));
    C_Polyhedron expected_point(2);
    expected_point.add_constraint(A == 3);
    expected_point.add_constraint(B == 7);
    if (!recovered.OK() || recovered != expected_point) {
      return false;
    }
    Constraint_System open_input(representation);
    open_input.insert(A > 0);
    open_input.insert(A <= 1);
    open_input.insert(B == 2 * A + 1);
    const NNC_Polyhedron actual(std::move(open_input));
    NNC_Polyhedron expected(2);
    expected.add_constraint(A > 0);
    expected.add_constraint(A <= 1);
    expected.add_constraint(B == 2 * A + 1);
    if (!actual.OK() || actual != expected ||
        !literal_bound(actual, A, false, 0, 1, false) ||
        !literal_bound(actual, A, true, 1, 1, true) ||
        !literal_bound(actual, B, false, 1, 1, false) ||
        !literal_bound(actual, B, true, 3, 1, true)) {
      return false;
    }
  }
  return true;
}

// With B=1, 0<2*A-B<2 means 1/2<A<3/2, even at sparse indices.
/*!
  \brief Check strict sparse rational band has nnc positive control.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
strict_sparse_rational_band_has_nnc_positive_control() {
  const Variable A(5), B(1);
  for (const Representation representation : {DENSE, SPARSE}) {
    Constraint_System input(representation);
    input.insert(2 * A - B > 0);
    input.insert(2 * A - B < 2);
    input.insert(B == 1);
    if (!rejects_closed_constraints(input)) {
      return false;
    }
    input.clear();
    input.insert(A == -1);
    input.insert(B == 2);
    const C_Polyhedron recovered(std::move(input));
    C_Polyhedron expected_fixed(6);
    expected_fixed.add_constraint(A == -1);
    expected_fixed.add_constraint(B == 2);
    if (!recovered.OK() || recovered != expected_fixed) {
      return false;
    }
    Constraint_System open_input(representation);
    open_input.insert(2 * A - B > 0);
    open_input.insert(2 * A - B < 2);
    open_input.insert(B == 1);
    const NNC_Polyhedron actual(std::move(open_input));
    NNC_Polyhedron expected(6);
    expected.add_constraint(2 * A > 1);
    expected.add_constraint(2 * A < 3);
    expected.add_constraint(B == 1);
    if (!actual.OK() || actual != expected ||
        !literal_bound(actual, A, false, 1, 2, false) ||
        !literal_bound(actual, A, true, 3, 2, false)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
template <typename Domain>
bool
point_free_cone_case(Representation representation) {
  const Variable A(0), B(1);
  Generator_System input(representation);
  input.insert(ray(A));
  input.insert(ray(2 * A + B));
  if (!rejects_recycled_generators<Domain>(input)) {
    return false;
  }
  input.clear();
  input.insert(point());
  input.insert(ray(A));
  input.insert(ray(2 * A + B));
  const Domain actual(std::move(input));
  Domain expected(2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(A >= 2 * B);
  return actual.OK() && actual == expected &&
         literal_bound(actual, A, false, 0, 1, true) &&
         literal_bound(actual, B, false, 0, 1, true);
}

// Rays specify recession directions, but a nonempty generator system must
// also contain a point. After anchoring, the cone is B>=0, A>=2*B.
/*!
  \brief Check point free rays require a supporting point.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
point_free_rays_require_a_supporting_point() {
  for (const Representation representation : {DENSE, SPARSE}) {
    if (!point_free_cone_case<C_Polyhedron>(representation) ||
        !point_free_cone_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
template <typename Domain>
bool
point_free_plane_case(Representation representation) {
  const Variable A(0), B(1), C(2);
  Generator_System input(representation);
  input.insert(line(A - 2 * B));
  input.insert(line(C));
  if (!rejects_recycled_generators<Domain>(input)) {
    return false;
  }
  input.clear();
  input.insert(point());
  input.insert(line(A - 2 * B));
  input.insert(line(C));
  const Domain actual(std::move(input));
  Domain expected(3);
  expected.add_constraint(2 * A + B == 0);
  return actual.OK() && actual == expected &&
         literal_bound(actual, 2 * A + B, false, 0, 1, true) &&
         literal_bound(actual, 2 * A + B, true, 0, 1, true) &&
         !actual.bounds_from_above(A) && !actual.bounds_from_below(C);
}

// Lines have no implicit supporting point either. Adding the origin makes
// the span of (1,-2,0),(0,0,1), namely the plane 2*A+B=0.
/*!
  \brief Check point free lines require a supporting point.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
point_free_lines_require_a_supporting_point() {
  for (const Representation representation : {DENSE, SPARSE}) {
    if (!point_free_plane_case<C_Polyhedron>(representation) ||
        !point_free_plane_case<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
template <typename Domain>
bool
point_free_closure_case(Representation representation) {
  const Variable A(0);
  Generator_System input(representation);
  input.insert(closure_point(A));
  input.insert(closure_point(2 * A));
  if (!rejects_recycled_generators<Domain>(input)) {
    return false;
  }
  return recovers_closed_unit_segment(input);
}

// Closure points cannot replace the required point, even in NNC topology.
// An interior point makes the same two closure endpoints define 1<A<2.
/*!
  \brief Check closure endpoints still require an included point.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
closure_endpoints_still_require_an_included_point() {
  const Variable A(0);
  for (const Representation representation : {DENSE, SPARSE}) {
    if (!point_free_closure_case<C_Polyhedron>(representation) ||
        !point_free_closure_case<NNC_Polyhedron>(representation)) {
      return false;
    }
    Generator_System input(representation);
    input.insert(closure_point(A));
    input.insert(point(3 * A, 2));
    input.insert(closure_point(2 * A));
    const NNC_Polyhedron actual(std::move(input));
    NNC_Polyhedron expected(1);
    expected.add_constraint(A > 1);
    expected.add_constraint(A < 2);
    if (!actual.OK() || actual != expected ||
        !literal_bound(actual, A, false, 1, 1, false) ||
        !literal_bound(actual, A, true, 2, 1, false)) {
      return false;
    }
  }
  return true;
}

// A point at 1 plus a closure point at 0 gives 0<A<=1, which is not closed.
/*!
  \brief Check half open generator segment rejects closed recycling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
half_open_generator_segment_rejects_closed_recycling() {
  const Variable A(0);
  for (const Representation representation : {DENSE, SPARSE}) {
    Generator_System input(representation);
    input.insert(point(A));
    input.insert(closure_point(Linear_Expression(0)));
    if (!rejects_closed_generators(input) ||
        !recovers_closed_unit_segment(input)) {
      return false;
    }
    Generator_System open_input(representation);
    open_input.insert(point(A));
    open_input.insert(closure_point(Linear_Expression(0)));
    const NNC_Polyhedron actual(std::move(open_input));
    NNC_Polyhedron expected(1);
    expected.add_constraint(A > 0);
    expected.add_constraint(A <= 1);
    if (!actual.OK() || actual != expected ||
        !literal_bound(actual, A, false, 0, 1, false) ||
        !literal_bound(actual, A, true, 1, 1, true)) {
      return false;
    }
  }
  return true;
}

// The ray and point at 1 include every positive real; the closure point at 0
// makes the infimum 0 explicit without adding it to the represented set.
/*!
  \brief Check open generator ray rejects closed recycling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
open_generator_ray_rejects_closed_recycling() {
  const Variable A(0);
  for (const Representation representation : {DENSE, SPARSE}) {
    Generator_System input(representation);
    input.insert(closure_point(Linear_Expression(0)));
    input.insert(point(A));
    input.insert(ray(A));
    if (!rejects_closed_generators(input)) {
      return false;
    }
    input.clear();
    input.insert(point());
    input.insert(ray(A));
    const C_Polyhedron recovered(std::move(input));
    C_Polyhedron closed_expected(1);
    closed_expected.add_constraint(A >= 0);
    if (!recovered.OK() || recovered != closed_expected) {
      return false;
    }
    Generator_System open_input(representation);
    open_input.insert(closure_point(Linear_Expression(0)));
    open_input.insert(point(A));
    open_input.insert(ray(A));
    const NNC_Polyhedron actual(std::move(open_input));
    NNC_Polyhedron expected(1);
    expected.add_constraint(A > 0);
    if (!actual.OK() || actual != expected ||
        !literal_bound(actual, A, false, 0, 1, false) ||
        actual.bounds_from_above(A)) {
      return false;
    }
  }
  return true;
}

// The endpoints (1/3,2/3) and (4/3,-1/3), with the first excluded,
// and the free C line give A+B=1, 1/3<A<=4/3 in three dimensions.
/*!
  \brief Check rational open generator cylinder rejects closed recycling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
rational_open_generator_cylinder_rejects_closed_recycling() {
  const Variable A(0), B(1), C(2);
  for (const Representation representation : {DENSE, SPARSE}) {
    Generator_System input(representation);
    input.insert(closure_point(A + 2 * B, 3));
    input.insert(point(4 * A - B, 3));
    input.insert(line(C));
    if (!rejects_closed_generators(input)) {
      return false;
    }
    input.clear();
    input.insert(point(A + 2 * B, 3));
    input.insert(point(4 * A - B, 3));
    input.insert(line(C));
    const C_Polyhedron recovered(std::move(input));
    C_Polyhedron closed_expected(3);
    closed_expected.add_constraint(A + B == 1);
    closed_expected.add_constraint(3 * A >= 1);
    closed_expected.add_constraint(3 * A <= 4);
    if (!recovered.OK() || recovered != closed_expected) {
      return false;
    }
    Generator_System open_input(representation);
    open_input.insert(closure_point(A + 2 * B, 3));
    open_input.insert(point(4 * A - B, 3));
    open_input.insert(line(C));
    const NNC_Polyhedron actual(std::move(open_input));
    NNC_Polyhedron expected(3);
    expected.add_constraint(A + B == 1);
    expected.add_constraint(3 * A > 1);
    expected.add_constraint(3 * A <= 4);
    if (!actual.OK() || actual != expected ||
        !literal_bound(actual, A, false, 1, 3, false) ||
        !literal_bound(actual, A, true, 4, 3, true) ||
        !literal_bound(actual, A + B, false, 1, 1, true) ||
        actual.bounds_from_below(C) || actual.bounds_from_above(C)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(strict_half_open_constraints_reject_closed_recycling);
DO_TEST(strict_sparse_rational_band_has_nnc_positive_control);
DO_TEST(point_free_rays_require_a_supporting_point);
DO_TEST(point_free_lines_require_a_supporting_point);
DO_TEST(closure_endpoints_still_require_an_included_point);
DO_TEST(half_open_generator_segment_rejects_closed_recycling);
DO_TEST(open_generator_ray_rejects_closed_recycling);
DO_TEST(rational_open_generator_cylinder_rejects_closed_recycling);
END_MAIN
