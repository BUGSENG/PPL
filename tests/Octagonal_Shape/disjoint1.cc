/* Test Polyhedron::is_disjoint_from(const Octagonal_Shape& y).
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

/*!
    @verifies PPL-SPEC-001156
*/
bool
positive_segments_on_distinct_axes_are_disjoint() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(B == 0);
  oct1.add_constraint(A >= 1);
  oct1.add_constraint(A <= 2);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A == 0);
  oct2.add_constraint(B >= 1);
  oct2.add_constraint(B <= 2);

  bool disjoint = oct1.is_disjoint_from(oct2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return disjoint;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
incompatible_sum_and_unary_bounds_are_disjoint() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A + B == 1);
  oct1.add_constraint(A <= 1);
  oct1.add_constraint(B <= 1);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A + B <= 2);
  oct2.add_constraint(A >= 0);
  oct2.add_constraint(B >= 3);

  bool disjoint = oct1.is_disjoint_from(oct2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return disjoint;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
empty_left_operand_is_disjoint() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2, EMPTY);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A - B <= 5);

  bool disjoint = oct1.is_disjoint_from(oct2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return disjoint;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
opposite_rays_with_a_shared_endpoint_are_not_disjoint() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point(A + B));
  gs1.insert(ray(B));

  TOctagonal_Shape oct1(gs1);

  Generator_System gs2;
  gs2.insert(point(A + B));
  gs2.insert(ray(-B));

  TOctagonal_Shape oct2(gs2);

  bool disjoint = oct1.is_disjoint_from(oct2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return !disjoint;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
empty_right_operand_is_disjoint() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A >= 0);
  oct1.add_constraint(B >= -4);

  TOctagonal_Shape oct2(2, EMPTY);

  bool disjoint = oct1.is_disjoint_from(oct2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return disjoint;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
disjointness_rejects_incompatible_dimensions() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x >= y);

  TOctagonal_Shape oc2(3);

  try {
    // This is an invalid use of method
    // Octagonal_Shape::is_disjoint_from(oc2): it is illegal
    // to apply this method to two polyhedra of different dimensions.
    oc1.is_disjoint_from(oc2);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
distinct_parallel_hyperplanes_are_disjoint() {
  Variable A(0);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A == 0);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A == 1);

  bool ok = oct1.is_disjoint_from(oct2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(positive_segments_on_distinct_axes_are_disjoint);
  DO_TEST(incompatible_sum_and_unary_bounds_are_disjoint);
  DO_TEST(empty_left_operand_is_disjoint);
  DO_TEST(opposite_rays_with_a_shared_endpoint_are_not_disjoint);
  DO_TEST(empty_right_operand_is_disjoint);
  DO_TEST(disjointness_rejects_incompatible_dimensions);
  DO_TEST(distinct_parallel_hyperplanes_are_disjoint);
END_MAIN
