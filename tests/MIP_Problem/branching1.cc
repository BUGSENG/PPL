/* Test exact MIP integrality and branching contracts.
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

#include "branching_test.hh"

namespace {

using namespace Parma_Polyhedra_Library::Implementation::MIP_Branching_Tests;

/*! @verifies PPL-SPEC-001652
    @verifies PPL-SPEC-001475 */
bool
empty_and_singleton_candidates_preserve_selection() {
  for (Representation representation : {DENSE, SPARSE}) {
    for (unsigned pattern = 0; pattern != 4; ++pattern) {
      MIP_Problem problem(4);
      Linear_Expression e;
      e.set_space_dimension(4);
      e.set_coefficient(Variable(3), Coefficient(1));
      if (pattern != 0) {
        e.set_coefficient(Variable(0), Coefficient(1));
      }
      problem.*member(Cached_Point{}) = point(e, pattern == 0 ? 1 : 2,
                                              representation);
      Variables_Set integers;
      if (pattern != 1) {
        integers.insert(0);
      }
      if (pattern == 2) {
        integers.insert(1); // Integral zero does not add a candidate.
      }
      if (pattern == 3) {
        integers.clear();
        integers.insert(3);
      }
      anchor_row(problem, Variable(0) + Variable(3), representation, true, true);
      anchor_row(problem, Variable(1), representation, false, false);
      if (!branch_matches_counts(problem, integers)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001651
    @verifies PPL-SPEC-001466 */
bool
integrality_invariant_rejects_a_fractional_cached_integer() {
  const Variable x(0), y(1);
  MIP_Problem problem(2);
  problem.add_constraint(x >= 0);
  problem.add_constraint(x <= 2);
  problem.add_constraint(2*y == 1);
  problem.add_to_integer_space_dimensions(Variables_Set(x));
  if (!problem.is_satisfiable() || !problem.OK()) {
    return false;
  }
  const Generator saved(problem.*member(Cached_Point{}));
  problem.*member(Cached_Point{}) = point(x + y, 2);
  const bool rejects = !problem.OK();
  problem.*member(Cached_Point{}) = saved;
  return rejects && problem.OK();
}


/*! @verifies PPL-SPEC-001651 */
bool
integrality_invariant_rejects_a_late_sparse_fraction() {
  const Variable continuous(0), selected(64);
  MIP_Problem problem(129);
  problem.add_constraint(2*continuous == 1);
  Variables_Set integers;
  for (dimension_type i = 1; i != 129; ++i) integers.insert(i);
  problem.add_to_integer_space_dimensions(integers);
  if (!problem.is_satisfiable() || !problem.OK()) return false;
  const Generator saved(problem.*member(Cached_Point{}));
  Linear_Expression expression(continuous + selected);
  expression.set_space_dimension(129);
  problem.*member(Cached_Point{}) = point(expression, 2, SPARSE);
  const bool rejects = !problem.OK();
  problem.*member(Cached_Point{}) = saved;
  return rejects && problem.OK();
}

} // namespace
BEGIN_MAIN
  DO_TEST(integrality_invariant_rejects_a_late_sparse_fraction);
  DO_TEST(empty_and_singleton_candidates_preserve_selection);
  DO_TEST(integrality_invariant_rejects_a_fractional_cached_integer);
END_MAIN
