/* Test Box checked argument contracts.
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
  \brief Check box argument guards preserve receiver values on rejection.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-001020
*/
const Variable A(0);
/*!
  \brief Check box argument guards preserve receiver values on rejection.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-001020
*/
const Variable B(1);
/*!
  \brief Check box argument guards preserve receiver values on rejection.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-001020
*/
const Variable outside(2);

/*!
  \brief Both the finite frame and a marked-empty receiver must reject the
    invalid argument before an empty-state shortcut or any partial
    refinement. Compare through an exact polyhedron rather than rounded shape
    containment.
  \tparam Shape Interval or geometric-domain type selected for the reference
    comparison.
  \tparam Exception Expected exception type of the rejection control.
  \tparam Action Callable type applying the selected operation or independent
    check.
  \param action Callable whose result or exception is observed.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-001020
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

/*!
  \brief Check box argument guards preserve receiver values on rejection.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
*/
bool
get_interval_rejects_outside_variable() {
  return rejects_without_changing_receiver<TBox>([](TBox& receiver) {
    (void)receiver.get_interval(outside);
  });
}

/*!
  \brief Check box argument guards preserve receiver values on rejection.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000958
*/
bool
set_interval_rejects_outside_variable() {
  const TBox::interval_type interval(2);
  const TBox::interval_type original(interval);
  const bool rejected =
    rejects_without_changing_receiver<TBox>([&](TBox& receiver) {
      receiver.set_interval(outside, interval);
    });
  return rejected && interval == original;
}

/*!
  \brief Check box argument guards preserve receiver values on rejection.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000967
*/
bool
expand_rejects_outside_variable() {
  return rejects_without_changing_receiver<TBox>([](TBox& receiver) {
    receiver.expand_space_dimension(outside, 1);
  });
}

/*!
  \brief Check box argument guards preserve receiver values on rejection.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
propagation_rejects_outside_constraint() {
  const Constraint constraint(outside >= 0);
  const Constraint original(constraint);
  const bool rejected =
    rejects_without_changing_receiver<TBox>([&](TBox& receiver) {
      receiver.propagate_constraint(constraint);
    });
  return rejected && constraint.is_equal_to(original);
}

/*!
  \brief Check box argument guards preserve receiver values on rejection.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
propagation_rejects_outside_constraint_system() {
  Constraint_System constraints;
  constraints.insert(A >= 1);
  constraints.insert(outside >= 0);
  const Constraint_System original(constraints);
  const bool rejected =
    rejects_without_changing_receiver<TBox>([&](TBox& receiver) {
      receiver.propagate_constraints(constraints, 1);
    });
  return rejected && constraints == original;
}

/*!
  \brief Check box argument guards preserve receiver values on rejection.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000967
*/
bool
oversized_expansion_throws_length_error() {
  // The existing variable is valid.  With n=2 and m=M=max_space_dimension(),
  // m>M-n holds before any new dimensions can be allocated.
  return rejects_without_changing_receiver<TBox, std::length_error>(
    [](TBox& receiver) {
      receiver.expand_space_dimension(A, TBox::max_space_dimension());
    });
}

/*!
  \brief Check box argument guards preserve receiver values on rejection.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000967
*/
bool
zero_expansion_preserves_bounded_and_empty_receivers() {
  Constraint_System frame;
  frame.insert(A >= -2);
  frame.insert(A <= 3);
  frame.insert(B >= 1);
  frame.insert(B <= 4);
  for (bool empty : {false, true}) {
    TBox receiver = empty ? TBox(2, EMPTY) : TBox(frame);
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
DO_TEST(get_interval_rejects_outside_variable);
DO_TEST(set_interval_rejects_outside_variable);
DO_TEST(expand_rejects_outside_variable);
DO_TEST(propagation_rejects_outside_constraint);
DO_TEST(propagation_rejects_outside_constraint_system);
DO_TEST(oversized_expansion_throws_length_error);
DO_TEST(zero_expansion_preserves_bounded_and_empty_receivers);
END_MAIN
