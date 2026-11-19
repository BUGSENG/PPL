/* Test BD checked dimension and folding contracts.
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

/*!
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
const Variable A(0);
/*!
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
const Variable B(1);
/*!
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
const Variable outside(2);

// Both the finite frame and a marked-empty receiver must reject the invalid
// argument before an empty-state shortcut or any partial refinement.
// Compare through an exact polyhedron rather than rounded shape containment.
/*!
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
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

/*! @verifies PPL-SPEC-001092 */
bool
refinement_rejects_outside_constraint() {
  const Constraint constraint(outside >= 0);
  const Constraint original(constraint);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.refine_with_constraint(constraint);
    });
  return rejected && constraint.is_equal_to(original);
}

/*! @verifies PPL-SPEC-001092 */
bool
refinement_rejects_outside_constraint_system() {
  Constraint_System constraints;
  constraints.insert(A >= 1);
  constraints.insert(outside >= 0);
  const Constraint_System original(constraints);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.refine_with_constraints(constraints);
    });
  return rejected && constraints == original;
}

/*! @verifies PPL-SPEC-001093 */
bool
refinement_rejects_outside_congruence() {
  const Congruence congruence((outside %= 1) / 2);
  const Congruence original(congruence);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.refine_with_congruence(congruence);
    });
  return rejected && congruence == original;
}

/*! @verifies PPL-SPEC-001093 */
bool
refinement_rejects_outside_congruence_system() {
  Congruence_System congruences;
  congruences.insert((A %= 0) / 0);
  congruences.insert((outside %= 1) / 2);
  const Congruence_System original(congruences);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.refine_with_congruences(congruences);
    });
  return rejected && congruences == original;
}

/*!
  \brief Check generalized image rejects outside target.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001113
*/
bool
generalized_image_rejects_outside_target() {
  const Linear_Expression expression(A + 1);
  const Linear_Expression original(expression);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.generalized_affine_image(outside, LESS_OR_EQUAL, expression,
                                        1);
    });
  return rejected && expression.is_equal_to(original);
}

/*!
  \brief Check affine preimage rejects outside target.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001112
*/
bool
affine_preimage_rejects_outside_target() {
  const Linear_Expression expression(A + 1);
  const Linear_Expression original(expression);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.affine_preimage(outside, expression, 1);
    });
  return rejected && expression.is_equal_to(original);
}

/*! @verifies PPL-SPEC-001107 */
bool
expand_rejects_outside_variable() {
  return rejects_without_changing_receiver<TBD_Shape>(
    [](TBD_Shape& receiver) {
      receiver.expand_space_dimension(outside, 1);
    });
}

/*! @verifies PPL-SPEC-001108 */
bool
fold_rejects_outside_destination() {
  Variables_Set sources;
  sources.insert(A);
  const Variables_Set original(sources);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.fold_space_dimensions(sources, outside);
    });
  return rejected && sources == original;
}

/*! @verifies PPL-SPEC-001108 */
bool
fold_rejects_outside_source() {
  Variables_Set sources;
  sources.insert(outside);
  const Variables_Set original(sources);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.fold_space_dimensions(sources, A);
    });
  return rejected && sources == original;
}

/*! @verifies PPL-SPEC-001108 */
bool
fold_rejects_destination_in_sources() {
  Variables_Set sources;
  sources.insert(A);
  const Variables_Set original(sources);
  const bool rejected =
    rejects_without_changing_receiver<TBD_Shape>([&](TBD_Shape& receiver) {
      receiver.fold_space_dimensions(sources, A);
    });
  return rejected && sources == original;
}

/*! @verifies PPL-SPEC-001099 */
bool
integer_exact_join_rejects_mismatched_dimensions() {
  // The integer-only operation is instantiated for an integral bound type,
  // including in the surrounding harness's floating-point configurations.
  typedef BD_Shape<mpz_class> Integer_Shape;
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

/*! @verifies PPL-SPEC-001107 */
bool
oversized_expansion_throws_length_error() {
  // The existing variable is valid.  With n=2 and m=M=max_space_dimension(),
  // m>M-n holds before any new dimensions can be allocated.
  return rejects_without_changing_receiver<TBD_Shape, std::length_error>(
    [](TBD_Shape& receiver) {
      receiver.expand_space_dimension(A, TBD_Shape::max_space_dimension());
    });
}

/*! @verifies PPL-SPEC-001107 */
bool
zero_expansion_preserves_bounded_and_empty_receivers() {
  Constraint_System frame;
  frame.insert(A >= -2);
  frame.insert(A <= 3);
  frame.insert(B >= 1);
  frame.insert(B <= 4);
  for (bool empty : {false, true}) {
    TBD_Shape receiver = empty ? TBD_Shape(2, EMPTY) : TBD_Shape(frame);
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

} // namespace

BEGIN_MAIN
DO_TEST(refinement_rejects_outside_constraint);
DO_TEST(refinement_rejects_outside_constraint_system);
DO_TEST(refinement_rejects_outside_congruence);
DO_TEST(refinement_rejects_outside_congruence_system);
DO_TEST(generalized_image_rejects_outside_target);
DO_TEST(affine_preimage_rejects_outside_target);
DO_TEST(expand_rejects_outside_variable);
DO_TEST(fold_rejects_outside_destination);
DO_TEST(fold_rejects_outside_source);
DO_TEST(fold_rejects_destination_in_sources);
DO_TEST(integer_exact_join_rejects_mismatched_dimensions);
DO_TEST(oversized_expansion_throws_length_error);
DO_TEST(zero_expansion_preserves_bounded_and_empty_receivers);
END_MAIN
