/* Test Pointset_Powerset<PH>::Pointset_Powerset(Constraint_System).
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

// Construct powerset of polyhedra from a 0 dimension empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
inconsistent_zero_dimensional_constraints_construct_empty_polyhedral_union() {
  Constraint_System cs = Constraint_System::zero_dim_empty();
  Pointset_Powerset<C_Polyhedron> ps(cs);
  return ps.OK() && ps.is_empty() && ps.space_dimension() == 0;
}

// Construct powerset of polyhedra from a non-empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
strict_constraint_system_constructs_nnc_disjunct() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Constraint_System cs;

  cs.insert(x + y > 0);
  cs.insert(x - 2*y <= 2);
  cs.insert(z == 2);
  Pointset_Powerset<NNC_Polyhedron> ps(cs);

  return ps.OK() && ps.space_dimension() == 3;
}

// Construct powerset of bd shapes from a 0 dimension empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
inconsistent_zero_dimensional_constraints_construct_empty_bd_union() {
  Constraint_System cs = Constraint_System::zero_dim_empty();
  Pointset_Powerset<TBD_Shape> ps(cs);
  return ps.OK() && ps.is_empty() && ps.space_dimension() == 0;
}

// Construct powerset of bd shapes from non-empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
difference_constraint_system_constructs_bd_disjunct() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Constraint_System cs;

  cs.insert(x - y <= 2);
  cs.insert(z == 2);
  Pointset_Powerset<TBD_Shape> ps(cs);

  return ps.OK() && ps.space_dimension() == 3;
}

// Construct powerset of octagonal shapes from a 0 dimension empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
inconsistent_zero_dimensional_constraints_construct_empty_octagonal_union() {
  Constraint_System cs = Constraint_System::zero_dim_empty();
  Pointset_Powerset<TOctagonal_Shape> ps(cs);
  return ps.OK() && ps.is_empty() && ps.space_dimension() == 0;
}

// Construct powerset of octagonal shapes from non-empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
octagonal_constraint_system_constructs_octagonal_disjunct() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Constraint_System cs;

  cs.insert(x + y >= -2);
  cs.insert(x - y <= 2);
  cs.insert(z == 2);
  Pointset_Powerset<TOctagonal_Shape> ps(cs);

  return ps.OK() && ps.space_dimension() == 3;
}

// Construct powerset of boxes from a 0 dimension empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
inconsistent_zero_dimensional_constraints_construct_empty_box_union() {
  Constraint_System cs = Constraint_System::zero_dim_empty();
  Pointset_Powerset<TBox> ps(cs);

  print_constraints(ps, "*** ps ***");

  return ps.OK() && ps.is_empty() && ps.space_dimension() == 0;
}

// Construct powerset of boxes from a non-empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
interval_constraints_construct_box_disjunct() {
  Variable x(0);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  Pointset_Powerset<TBox> ps(cs);

  return ps.OK() && ps.space_dimension() == 1;
}

// Construct powerset of grids from a 0 dimension empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
inconsistent_zero_dimensional_constraints_construct_empty_grid_union() {
  Constraint_System cs = Constraint_System::zero_dim_empty();
  Pointset_Powerset<Grid> ps(cs);

  print_constraints(ps, "*** ps ***");

  return ps.OK() && ps.is_empty() && ps.space_dimension() == 0;
}

// Construct powerset of grids from non-empty constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
equality_constraints_construct_grid_disjunct() {
  Variable x(0);
  Constraint_System cs;

  cs.insert(x == 0);
  Pointset_Powerset<Grid> ps(cs);

  return ps.OK() && ps.space_dimension() == 1;
}

// Construct powerset of products from a 0-dim inconsistent constraint system.
  /*!
    @verifies PPL-SPEC-001394
  */
  typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product CProduct;
/*!
 * @verifies PPL-SPEC-001394
 */
bool
inconsistent_zero_dimensional_constraints_construct_product_powerset() {
  Constraint_System cs = Constraint_System::zero_dim_empty();
  Pointset_Powerset<CProduct> pscp(cs);
  return pscp.OK();
}

// Construct powerset of products from a 1-dim constraint system.
/*!
 * @verifies PPL-SPEC-001394
 */
bool
product_singleton_can_be_added_as_disjunct() {
  Variable A(0);

  CProduct cp(1);
  cp.add_constraint(A == 0);
  Pointset_Powerset<CProduct> pscp(1);
  pscp.add_disjunct(cp);
  return pscp.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(inconsistent_zero_dimensional_constraints_construct_empty_polyhedral_union);
  DO_TEST(strict_constraint_system_constructs_nnc_disjunct);
  DO_TEST(inconsistent_zero_dimensional_constraints_construct_empty_bd_union);
  DO_TEST(difference_constraint_system_constructs_bd_disjunct);
  DO_TEST(inconsistent_zero_dimensional_constraints_construct_empty_octagonal_union);
  DO_TEST(octagonal_constraint_system_constructs_octagonal_disjunct);
  DO_TEST(inconsistent_zero_dimensional_constraints_construct_empty_box_union);
  DO_TEST(interval_constraints_construct_box_disjunct);
  DO_TEST(inconsistent_zero_dimensional_constraints_construct_empty_grid_union);
  DO_TEST(equality_constraints_construct_grid_disjunct);
  DO_TEST(inconsistent_zero_dimensional_constraints_construct_product_powerset);
  DO_TEST(product_singleton_can_be_added_as_disjunct);
END_MAIN
