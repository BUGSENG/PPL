/* Test Box::refine_with_constraints(const Constraint_System&) with
   instances that may require a watchdog timer.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

/*! @verifies PPL-SPEC-001018
 *  @verifies PPL-SPEC-001020
 */
bool
refinement_is_one_pass_and_propagation_can_resume() {
  const Variable A(0), B(1);
  Constraint_System rows;
  rows.insert(A == B);
  rows.insert(A == 2*B);
  const Constraint_System saved_rows(rows);
  TBox input(2);
  input.add_constraint(A >= -5);
  input.add_constraint(A <= 5);
  input.add_constraint(B >= -5);
  input.add_constraint(B <= 5);
  TBox zero(2);
  zero.add_constraint(A == 0);
  zero.add_constraint(B == 0);

  TBox refined(input), first(input), resumed(input), four(input);
  refined.refine_with_constraints(rows);
  first.propagate_constraints(rows, 1);
  // Both interfaces visit each constraint once. Neither promises the
  // singleton hull of this contracting equality cycle in a finite pass.
  if (refined != first || !input.contains(refined) || !refined.contains(zero))
    return false;
  resumed = first;
  resumed.propagate_constraints(rows, 3);
  four.propagate_constraints(rows, 4);
  return resumed == four && first.contains(resumed) && resumed.contains(zero)
    && rows == saved_rows && refined.OK() && resumed.OK() && four.OK();
}

// This replaces a historical serialized 79-dimensional timeout fixture.
// Each equation Xi = 2*X(i+1) in a cycle forces every coordinate to zero.
// A propagation pass can still retain positive upper bounds. In exact
// rational arithmetic every pass at least halves each upper bound.
/*! @verifies PPL-SPEC-001020 */
bool
finite_propagation_of_large_rational_cycle_preserves_its_literal_solution() {
  const dimension_type dimension = 79;
  Constraint_System rows;
  Rational_Box input(dimension), zero(dimension), one_pass_bound(dimension);
  Rational_Box four_pass_bound(dimension);
  for (dimension_type i = 0; i != dimension; ++i) {
    const Variable current(i), next((i + 1) % dimension);
    rows.insert(current == 2*next);
    input.add_constraint(current >= 0);
    input.add_constraint(current <= 1);
    zero.add_constraint(current == 0);
    one_pass_bound.add_constraint(current >= 0);
    one_pass_bound.add_constraint(2*current <= 1);
    four_pass_bound.add_constraint(current >= 0);
    four_pass_bound.add_constraint(16*current <= 1);
  }
  const Constraint_System saved_rows(rows);
  Rational_Box first(input), resumed(input), four(input);
  first.propagate_constraints(rows, 1);
  resumed = first;
  resumed.propagate_constraints(rows, 3);
  four.propagate_constraints(rows, 4);
  return input.contains(first) && one_pass_bound.contains(first)
    && first.contains(four) && four_pass_bound.contains(four)
    && four.contains(zero) && resumed == four
    && first.space_dimension() == dimension && four.space_dimension() == dimension
    && rows == saved_rows && first.OK() && resumed.OK() && four.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(refinement_is_one_pass_and_propagation_can_resume);
  DO_TEST(finite_propagation_of_large_rational_cycle_preserves_its_literal_solution);
END_MAIN
