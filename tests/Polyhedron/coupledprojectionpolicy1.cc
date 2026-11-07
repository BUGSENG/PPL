/* Removing space dimensions from a polyhedron.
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


#include "coupledprojection_test.hh"
using namespace coupled_test;
namespace {
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001684
*/
bool triangular_plans_and_pivot_selection() {
  for (dimension_type count : {2U, 3U, 4U}) {
    for (int coefficient : {-2, -1, 1, 2}) {
      expected_policy<NNC_Polyhedron>(triangular_rows(count, coefficient),
                                      first_coordinates(count));
    }
  }
  // The leaf can be first or last in the selected-coordinate numbering.
  Constraint_System cs;
  cs.set_space_dimension(6);
  cs.insert(2*Variable(0) == Variable(4));
  cs.insert(Variable(0) == Variable(5));
  cs.insert(Variable(1) - Variable(0) == 0);
  cs.insert(Variable(0) + Variable(1) >= 0);
  expected_policy<C_Polyhedron>(cs, first_coordinates(2));
  cs.insert(Variable(0) == 1);
  expected_policy<C_Polyhedron>(cs, first_coordinates(2));
  // A single selected variable satisfies the helper's stated preconditions.
  Constraint_System single;
  single.set_space_dimension(6);
  single.insert(2*Variable(0) == Variable(1));
  single.insert(Variable(0) >= 0);
  NNC_Polyhedron p(single), reference(single);
  reference.remove_space_dimensions(first_coordinates(1));
#if PPL_COEFFICIENT_BITS == 0
  require(coupled_attempt(p, first_coordinates(1)) && p == reference,
          "single-coordinate helper plan");
#else
  require(!coupled_attempt(p, first_coordinates(1)), "bounded helper rejection");
#endif
  return true;
}
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001684
*/
bool triangular_rejections_and_storage_bounds() {
  const Variable x(0), y(1);
  Constraint_System cycle;
  cycle.set_space_dimension(6);
  cycle.insert(x - y == Variable(4));
  cycle.insert(x + y == Variable(5));
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(cycle), first_coordinates(2));
#else
  rejected_unchanged(C_Polyhedron(cycle), first_coordinates(2));
#endif
  auto large = triangular_rows(4);
  rejected_unchanged(NNC_Polyhedron(large), first_coordinates(5));
  auto at_limit = triangular_rows();
  for (int i = 0; i != 57; ++i) { at_limit.insert(Variable(4) >= -i); }
  expected_policy<NNC_Polyhedron>(at_limit, first_coordinates(2));
  at_limit.insert(Variable(4) >= -57);
  rejected_unchanged(NNC_Polyhedron(at_limit), first_coordinates(2));
  auto no_leaf = cycle;
  no_leaf.insert(Variable(2) == Variable(4));
  rejected_unchanged(C_Polyhedron(no_leaf), first_coordinates(3));
  // Multiple opposite-sign residual bounds also retain the generator fallback.
  Constraint_System opposite;
  opposite.set_space_dimension(6);
  opposite.insert(x == Variable(4));
  opposite.insert(x + y >= 0);
  opposite.insert(x - y >= 0);
  rejected_unchanged(C_Polyhedron(opposite), first_coordinates(2));
  return true;
}

/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001684
*/
bool residual_plans_and_rejections() {
  for (bool negative : {false, true}) {
    expected_policy<NNC_Polyhedron>(residual_rows(negative), first_coordinates(3));
    expected_policy<NNC_Polyhedron>(residual_rows(negative), first_coordinates(4));
  }
  // The helper also accepts a zero-pivot plan under its stated preconditions.
  Constraint_System none;
  none.set_space_dimension(6);
  none.insert(Variable(0) + Variable(1) > 0);
  NNC_Polyhedron p(none), reference(4);
#if PPL_COEFFICIENT_BITS == 0
  require(coupled_attempt(p, first_coordinates(2)) && p == reference,
          "zero-pivot one-sided plan");
#else
  require(!coupled_attempt(p, first_coordinates(2)), "bounded helper rejection");
#endif
  none.insert(-Variable(0) >= 0);
  NNC_Polyhedron opposite(none);
  const auto before = dump(opposite);
#if PPL_COEFFICIENT_BITS == 0
  require(coupled_attempt(opposite, first_coordinates(2)) && opposite.is_universe(),
          "coupled pair projection");
#else
  require(!coupled_attempt(opposite, first_coordinates(2)) && dump(opposite) == before,
          "opposite-sign residual rejects unchanged");
#endif
  (void)before;
  return true;
}
}
BEGIN_MAIN
DO_TEST(triangular_plans_and_pivot_selection);
DO_TEST(triangular_rejections_and_storage_bounds);
DO_TEST(residual_plans_and_rejections);
END_MAIN
