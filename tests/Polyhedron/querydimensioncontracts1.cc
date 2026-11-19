/* Test polyhedron query dimension contracts.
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
  @verifies PPL-SPEC-001336
  @verifies PPL-SPEC-001337
*/
template <typename Shape>
Shape
bounded_or_empty(bool empty) {
  const Variable A(0), B(1);
  Shape ph(2, empty ? EMPTY : UNIVERSE);
  if (!empty) {
    ph.add_constraint(A >= -2);
    ph.add_constraint(A <= 4);
    ph.add_constraint(B >= -3);
    ph.add_constraint(B <= 5);
  }
  return ph;
}

/*!
  @verifies PPL-SPEC-001336
  @verifies PPL-SPEC-001337
*/
template <typename Shape, typename Query>
bool
reject_outside_expression(Query query) {
  const Variable C(2);
  const Linear_Expression outside = C + 1;
  for (bool empty : {false, true}) {
    const Shape receiver = bounded_or_empty<Shape>(empty);
    const Shape saved(receiver);
    bool caught = false;
    try {
      query(receiver, outside);
    } catch (const std::invalid_argument&) {
      caught = true;
    } catch (...) {
      return false;
    }
    // A coordinate with index 2 needs ambient dimension at least 3.
    // Emptiness does not make that expression valid in dimension 2.
    if (!caught || receiver != saved || !receiver.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001336
  @verifies PPL-SPEC-001337
*/
template <typename Query>
bool
both_topologies_reject(Query query) {
  return reject_outside_expression<C_Polyhedron>(query) &&
         reject_outside_expression<NNC_Polyhedron>(query);
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
maximize_rejects_outside_expression() {
  return both_topologies_reject(
    [](const auto& receiver, const Linear_Expression& outside) {
      Coefficient numerator = 13, denominator = 17;
      bool attained = false;
      receiver.maximize(outside, numerator, denominator, attained);
    });
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
minimize_rejects_outside_expression() {
  return both_topologies_reject(
    [](const auto& receiver, const Linear_Expression& outside) {
      Coefficient numerator = 13, denominator = 17;
      bool attained = false;
      receiver.minimize(outside, numerator, denominator, attained);
    });
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
maximize_with_generator_rejects_outside_expression() {
  return both_topologies_reject(
    [](const auto& receiver, const Linear_Expression& outside) {
      Coefficient numerator = 13, denominator = 17;
      bool attained = false;
      Generator witness = point();
      receiver.maximize(outside, numerator, denominator, attained, witness);
    });
}

/*!
 * @verifies PPL-SPEC-001336
 */
bool
minimize_with_generator_rejects_outside_expression() {
  return both_topologies_reject(
    [](const auto& receiver, const Linear_Expression& outside) {
      Coefficient numerator = 13, denominator = 17;
      bool attained = false;
      Generator witness = point();
      receiver.minimize(outside, numerator, denominator, attained, witness);
    });
}

/*!
 * @verifies PPL-SPEC-001337
 */
bool
frequency_rejects_outside_expression() {
  return both_topologies_reject(
    [](const auto& receiver, const Linear_Expression& outside) {
      Coefficient freq_n = 13, freq_d = 17, val_n = 19, val_d = 23;
      receiver.frequency(outside, freq_n, freq_d, val_n, val_d);
    });
}

/* @verifies PPL-SPEC-001331
   @verifies PPL-SPEC-001342 */
template <typename Shape>
bool
reject_typed_hull_dimension_mismatch() {
  for (bool empty_left : {false, true}) {
    for (bool empty_right : {false, true}) {
      Shape receiver = bounded_or_empty<Shape>(empty_left);
      const Shape saved(receiver);
      const Shape donor(3, empty_right ? EMPTY : UNIVERSE);
      const Shape saved_donor(donor);
      bool caught = false;
      try {
        (void)receiver.poly_hull_assign_if_exact(donor);
      } catch (const std::invalid_argument&) {
        caught = true;
      } catch (...) {
        return false;
      }
      if (!caught || receiver != saved || donor != saved_donor ||
          !receiver.OK() || !donor.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check typed exact hull rejects ambient dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001331
  @verifies PPL-SPEC-001342
*/
bool
typed_exact_hull_rejects_ambient_dimension_mismatch() {
  return reject_typed_hull_dimension_mismatch<C_Polyhedron>() &&
         reject_typed_hull_dimension_mismatch<NNC_Polyhedron>();
}

/* @verifies PPL-SPEC-001331
   @verifies PPL-SPEC-001342 */
template <typename Shape>
bool
ambient_dimension_distinguishes_polyhedra() {
  for (bool empty : {false, true}) {
    const Shape left(1, empty ? EMPTY : UNIVERSE);
    const Shape right(2, empty ? EMPTY : UNIVERSE);
    // Elements of these two domains are vectors of different lengths.
    if (left == right || right == left || !left.OK() || !right.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check equality distinguishes ambient dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001331
  @verifies PPL-SPEC-001342
*/
bool
equality_distinguishes_ambient_dimensions() {
  return ambient_dimension_distinguishes_polyhedra<C_Polyhedron>() &&
         ambient_dimension_distinguishes_polyhedra<NNC_Polyhedron>();
}

} // namespace

namespace {

/*!
  \brief Check polyhedron equality distinguishes topology even for the same
  closed geometry.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001331
  @verifies PPL-SPEC-001342
*/
bool
polyhedron_equality_distinguishes_topology_even_for_the_same_closed_geometry() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (unsigned kind = 0; kind != 3; ++kind) {
      C_Polyhedron closed(dim, kind == 0 ? EMPTY : UNIVERSE);
      if (kind == 2 && dim != 0) {
        for (dimension_type i = 0; i != dim; ++i) {
          closed.add_constraint(2 * Variable(i) == int(i) + 1);
        }
      }
      const NNC_Polyhedron nnc(closed);
      const C_Polyhedron saved_closed(closed);
      const NNC_Polyhedron saved_nnc(nnc);
      const Polyhedron& closed_base = closed;
      const Polyhedron& nnc_base = nnc;
      // This operator compares elements of the same polyhedral domain.
      // Its documented cross-topology result is false, even when conversion
      // between the two domains preserves every represented point.
      if (closed_base == nnc_base || nnc_base == closed_base ||
          !(closed_base != nnc_base) || !(nnc_base != closed_base) ||
          C_Polyhedron(nnc) != saved_closed ||
          NNC_Polyhedron(closed) != saved_nnc || closed != saved_closed ||
          nnc != saved_nnc || !closed.OK() || !nnc.OK()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(maximize_rejects_outside_expression);
DO_TEST(minimize_rejects_outside_expression);
DO_TEST(maximize_with_generator_rejects_outside_expression);
DO_TEST(minimize_with_generator_rejects_outside_expression);
DO_TEST(frequency_rejects_outside_expression);
DO_TEST(typed_exact_hull_rejects_ambient_dimension_mismatch);
DO_TEST(equality_distinguishes_ambient_dimensions);
DO_TEST(
  polyhedron_equality_distinguishes_topology_even_for_the_same_closed_geometry);
END_MAIN
