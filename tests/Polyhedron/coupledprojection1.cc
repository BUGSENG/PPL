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
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001684
*/
bool triangular_projection_and_literals() {
  const Variable x(0), y(1), z(2), a(4), b(5);
  for (int pivot : {-6, -2, -1, 1, 2, 6}) {
    for (unsigned relation = 0; relation != 3; ++relation) {
      Constraint_System cs;
      cs.set_space_dimension(6);
      cs.insert(pivot*x == y + a);
      cs.insert(y == z);
      Linear_Expression e = x + y - b;
      cs.insert(relation == 0 ? Constraint(e == 0)
                             : relation == 1 ? Constraint(e >= 0) : Constraint(e > 0));
      // Multiplication by |pivot| preserves strictness, including negative pivots.
      const int sign = pivot > 0 ? 1 : -1;
      Linear_Expression projected = sign*(Variable(0) + Variable(2))
                                 + (pivot > 0 ? pivot : -pivot)*(Variable(0) - Variable(3));
      NNC_Polyhedron expected(4);
      expected.add_constraint(relation == 0 ? Constraint(projected == 0)
                              : relation == 1 ? Constraint(projected >= 0) : Constraint(projected > 0));
      check_rows<NNC_Polyhedron>(cs, Variables_Set(x, y), &expected);
      if (relation != 2) { check_rows<C_Polyhedron>(cs, Variables_Set(x, y)); }
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001684
*/
bool triangular_noncontiguous_and_redundant_rows() {
  Variables_Set vars;
  for (dimension_type j : {1U, 3U, 6U, 8U}) { vars.insert(j); }
  Constraint_System cs;
  cs.set_space_dimension(10);
  cs.insert(Variable(1) - Variable(3) == Variable(0));
  cs.insert(Variable(3) - Variable(6) == Variable(2));
  cs.insert(Variable(6) - Variable(8) == Variable(4));
  cs.insert(Variable(8) == Variable(5));
  cs.insert(Variable(1) + Variable(3) - Variable(6) < Variable(7) + 1);
  check_rows<NNC_Polyhedron>(cs, vars);
  cs.insert(Variable(8) == Variable(5));
  cs.insert(Variable(8) >= Variable(5));
  check_rows<NNC_Polyhedron>(cs, vars);
  cs.insert(Variable(8) > Variable(5));
  check_rows<NNC_Polyhedron>(cs, vars);
  return true;
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001684
*/
bool triangular_cache_histories_and_random_systems() {
  const auto cs = triangular_rows();
  const auto vars = first_coordinates(2);
  NNC_Polyhedron p(cs);
  check_seed(p, vars);
  (void)p.minimized_generators();
  check_seed(p, vars);
  p.add_constraint(Variable(4) <= 1);
  check_seed(p, vars);
  p.add_generator(point());
  check_seed(p, vars);
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  random_complete(600);
#endif
  return true;
}

/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001684
*/
bool residual_one_sided_projection() {
  for (bool negative : {false, true}) {
    auto cs = residual_rows(negative);
    NNC_Polyhedron expected(3);
    check_rows<NNC_Polyhedron>(cs, first_coordinates(3), &expected);
    // Absent selected columns must be compacted too.
    check_rows<NNC_Polyhedron>(cs, first_coordinates(4));
    cs.insert(Variable(4) > 0);
    check_rows<NNC_Polyhedron>(cs, first_coordinates(3));
  }
  Variables_Set vars;
  for (dimension_type j : {1U, 3U, 6U, 8U}) { vars.insert(j); }
  Constraint_System cs;
  cs.set_space_dimension(10);
  cs.insert(2*Variable(1) == Variable(0));
  for (int row = 0; row != 3; ++row) {
    cs.insert((row + 1)*Variable(3) - (row + 1)*Variable(6)
              + (row + 1)*Variable(8) + Variable(1) > Variable(2));
  }
  check_rows<NNC_Polyhedron>(cs, vars);
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  random_residual(300);
#endif
  return true;
}
}
BEGIN_MAIN
DO_TEST(triangular_projection_and_literals);
DO_TEST(triangular_noncontiguous_and_redundant_rows);
DO_TEST(triangular_cache_histories_and_random_systems);
DO_TEST(residual_one_sided_projection);
END_MAIN
