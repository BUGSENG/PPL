/* Test octagonal checked dimension contracts.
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

#include <stdexcept>

namespace {

/* @verifies PPL-SPEC-001146 */
const Variable A(0);
/* @verifies PPL-SPEC-001146 */
const Variable B(1);
/* @verifies PPL-SPEC-001146 */
const Variable outside(2);

// Both the finite frame and a marked-empty receiver must reject the invalid
// argument before an empty-state shortcut or any partial refinement.
// Compare through an exact polyhedron rather than rounded shape containment.
/* @verifies PPL-SPEC-001146 */
template <typename Shape, typename Exception = std::invalid_argument,
          typename Action>
bool
rejects_without_changing_receiver(Action action) {
  Constraint_System frame;
  frame.insert(A >= -2);
  frame.insert(A <= 3);
  frame.insert(B >= 1);
  frame.insert(B <= 4);
  bool ok = true;
  for (bool empty : {false, true}) {
    Shape receiver = empty ? Shape(2, EMPTY) : Shape(frame);
    const C_Polyhedron expected =
      empty ? C_Polyhedron(2, EMPTY) : C_Polyhedron(frame);
    bool rejected = false;
    try {
      action(receiver);
    } catch (const Exception&) {
      rejected = true;
    } catch (const std::exception& e) {
      nout << "unexpected exception: " << e.what() << '\n';
    } catch (...) {
      nout << "unexpected non-standard exception\n";
    }
    const bool unchanged = receiver.space_dimension() == 2 && receiver.OK() &&
                           C_Polyhedron(receiver) == expected;
    if (!rejected || !unchanged) {
      nout << "empty=" << empty << ", rejected=" << rejected
           << ", unchanged=" << unchanged << '\n';
    }
    ok = rejected && unchanged && ok;
  }
  return ok;
}

/*!
  \brief Check refinement rejects outside constraint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001169
*/
bool
refinement_rejects_outside_constraint() {
  const Constraint constraint(outside >= 0);
  const Constraint original(constraint);
  const bool rejected = rejects_without_changing_receiver<TOctagonal_Shape>(
    [&](TOctagonal_Shape& receiver) {
      receiver.refine_with_constraint(constraint);
    });
  return rejected && constraint.is_equal_to(original);
}

/*!
  \brief Check refinement rejects outside constraint system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001169
*/
bool
refinement_rejects_outside_constraint_system() {
  Constraint_System constraints;
  constraints.insert(A >= 1);
  constraints.insert(outside >= 0);
  const Constraint_System original(constraints);
  const bool rejected = rejects_without_changing_receiver<TOctagonal_Shape>(
    [&](TOctagonal_Shape& receiver) {
      receiver.refine_with_constraints(constraints);
    });
  return rejected && constraints == original;
}

/*!
  \brief Check refinement rejects outside congruence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001170
*/
bool
refinement_rejects_outside_congruence() {
  const Congruence congruence((outside %= 1) / 2);
  const Congruence original(congruence);
  const bool rejected = rejects_without_changing_receiver<TOctagonal_Shape>(
    [&](TOctagonal_Shape& receiver) {
      receiver.refine_with_congruence(congruence);
    });
  return rejected && congruence == original;
}

/*!
  \brief Check refinement rejects outside congruence system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001170
*/
bool
refinement_rejects_outside_congruence_system() {
  Congruence_System congruences;
  congruences.insert((A %= 0) / 0);
  congruences.insert((outside %= 1) / 2);
  const Congruence_System original(congruences);
  const bool rejected = rejects_without_changing_receiver<TOctagonal_Shape>(
    [&](TOctagonal_Shape& receiver) {
      receiver.refine_with_congruences(congruences);
    });
  return rejected && congruences == original;
}

/*!
  \brief Check generalized image rejects outside target.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001208
*/
bool
generalized_image_rejects_outside_target() {
  const Linear_Expression expression(A + 1);
  const Linear_Expression original(expression);
  const bool rejected = rejects_without_changing_receiver<TOctagonal_Shape>(
    [&](TOctagonal_Shape& receiver) {
      receiver.generalized_affine_image(outside, LESS_OR_EQUAL, expression,
                                        1);
    });
  return rejected && expression.is_equal_to(original);
}

/*!
  \brief Check integer exact join rejects mismatched dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001174
*/
bool
integer_exact_join_rejects_mismatched_dimensions() {
  // The integer-only operation is instantiated for an integral bound type,
  // including in the surrounding harness's floating-point configurations.
  typedef Octagonal_Shape<mpz_class> Integer_Shape;
  Integer_Shape donor(3);
  donor.add_constraint(A >= -1);
  donor.add_constraint(B <= 2);
  donor.add_constraint(outside == 5);
  const C_Polyhedron original(donor);
  const bool rejected = rejects_without_changing_receiver<Integer_Shape>(
    [&](Integer_Shape& receiver) {
      (void)receiver.integer_upper_bound_assign_if_exact(donor);
    });
  return rejected && donor.space_dimension() == 3 && donor.OK() &&
         C_Polyhedron(donor) == original;
}

/*!
  \brief Check oversized expansion throws length error.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001203
*/
bool
oversized_expansion_throws_length_error() {
  // The existing variable is valid.  With n=2 and m=M=max_space_dimension(),
  // m>M-n holds before any new dimensions can be allocated.
  return rejects_without_changing_receiver<TOctagonal_Shape,
                                           std::length_error>(
    [](TOctagonal_Shape& receiver) {
      receiver.expand_space_dimension(
        A, TOctagonal_Shape::max_space_dimension());
    });
}

/*!
  \brief Check zero expansion preserves bounded and empty receivers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001203
*/
bool
zero_expansion_preserves_bounded_and_empty_receivers() {
  Constraint_System frame;
  frame.insert(A >= -2);
  frame.insert(A <= 3);
  frame.insert(B >= 1);
  frame.insert(B <= 4);
  for (bool empty : {false, true}) {
    TOctagonal_Shape receiver =
      empty ? TOctagonal_Shape(2, EMPTY) : TOctagonal_Shape(frame);
    const C_Polyhedron expected =
      empty ? C_Polyhedron(2, EMPTY) : C_Polyhedron(frame);
    receiver.expand_space_dimension(B, 0);
    if (receiver.space_dimension() != 2 || !receiver.OK() ||
        C_Polyhedron(receiver) != expected) {
      return false;
    }
  }
  return true;
}

// All dimensions and denominators are valid. These actions reach the
// separate documented disequality check rather than an earlier guard.
/*!
  \brief Check generalized variable image rejects disequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001208
*/
bool
generalized_variable_image_rejects_disequality() {
  const Linear_Expression expression(A - B + 1);
  const Linear_Expression original(expression);
  bool ok = true;
  for (Variable target : {A, B}) {
    for (int denominator : {-3, -1, 1, 3}) {
      ok = rejects_without_changing_receiver<TOctagonal_Shape>(
             [&](TOctagonal_Shape& receiver) {
               receiver.generalized_affine_image(target, NOT_EQUAL,
                                                 expression, denominator);
             }) &&
           ok;
    }
  }
  return expression.is_equal_to(original) && ok;
}

/*!
  \brief Check generalized expression image rejects disequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001210
*/
bool
generalized_expression_image_rejects_disequality() {
  const Linear_Expression lhs(A + B), rhs(A - B + 1);
  const Linear_Expression original_lhs(lhs), original_rhs(rhs);
  const bool ok = rejects_without_changing_receiver<TOctagonal_Shape>(
    [&](TOctagonal_Shape& receiver) {
      receiver.generalized_affine_image(lhs, NOT_EQUAL, rhs);
    });
  return lhs.is_equal_to(original_lhs) && rhs.is_equal_to(original_rhs) && ok;
}

/*!
  \brief Check generalized expression preimage rejects disequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001211
*/
bool
generalized_expression_preimage_rejects_disequality() {
  const Linear_Expression lhs(A + B), rhs(A - B + 1);
  const Linear_Expression original_lhs(lhs), original_rhs(rhs);
  const bool ok = rejects_without_changing_receiver<TOctagonal_Shape>(
    [&](TOctagonal_Shape& receiver) {
      receiver.generalized_affine_preimage(lhs, NOT_EQUAL, rhs);
    });
  return lhs.is_equal_to(original_lhs) && rhs.is_equal_to(original_rhs) && ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(refinement_rejects_outside_constraint);
DO_TEST(refinement_rejects_outside_constraint_system);
DO_TEST(refinement_rejects_outside_congruence);
DO_TEST(refinement_rejects_outside_congruence_system);
DO_TEST(generalized_image_rejects_outside_target);
DO_TEST(integer_exact_join_rejects_mismatched_dimensions);
DO_TEST(oversized_expansion_throws_length_error);
DO_TEST(zero_expansion_preserves_bounded_and_empty_receivers);
DO_TEST(generalized_variable_image_rejects_disequality);
DO_TEST(generalized_expression_image_rejects_disequality);
DO_TEST(generalized_expression_preimage_rejects_disequality);
END_MAIN
