/* Test Pointset_Powerset<PH>::Pointset_Powerset(BD_Shape<T>),
   Pointset_Powerset<PH>::Pointset_Powerset(Pointset_Powerset(BD_Shape<T>)).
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

// Constructs the powerset of polyhedra from a bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_halfstrip_to_polyhedral_powerset() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x >= 0);
  bds.add_constraint(x - y <= 1);
  bds.add_constraint(y >= 0);

  Pointset_Powerset<C_Polyhedron> pps(bds);

  Pointset_Powerset<C_Polyhedron> known_pps(2);
  known_pps.add_constraint(x >= 0);
  known_pps.add_constraint(x - y <= 1);
  known_pps.add_constraint(y >= 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<C_Polyhedron>::const_iterator i = pps.begin();
  C_Polyhedron phi = i->pointset();
  print_constraints(phi, "*** phi ***");

  return ok;
}

// Constructs the powerset of polyhedra from an empty bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_empty_bd_shape_to_polyhedral_powerset() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2, EMPTY);

  Pointset_Powerset<C_Polyhedron> pps(bds);

  Pointset_Powerset<C_Polyhedron> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of polyhedra from a powerset of bd shapes.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_powerset_to_polyhedral_equalities() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(x <= 1);
  cs.insert(y <= 0);
  TBD_Shape bds(cs);

  // The complexity should be ignored.
  Pointset_Powerset<TBD_Shape> pps_bds(bds, POLYNOMIAL_COMPLEXITY);

  // The complexity should be ignored.
  Pointset_Powerset<C_Polyhedron> pps(pps_bds, POLYNOMIAL_COMPLEXITY);

  Pointset_Powerset<C_Polyhedron> known_pps(2);
  known_pps.add_constraint(x == 1);
  known_pps.add_constraint(y <= 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<C_Polyhedron>::const_iterator j = pps.begin();
  C_Polyhedron phj = j->pointset();
  print_constraints(phj, "*** pps disjunct ***");

  return ok;
}

// Constructs the powerset of bd shapes from a bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
wrap_bd_shape_as_single_disjunct() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  TBD_Shape bds(4);
  bds.add_constraint(x >= 2);
  bds.add_constraint(x - y <= 4);
  bds.add_constraint(z == 1);

  Pointset_Powerset<TBD_Shape> pps1(bds);
  Pointset_Powerset<TBD_Shape> pps2(4, EMPTY);
  pps2.add_disjunct(bds);

  bool ok = (pps1 == pps2);

  Pointset_Powerset<TBD_Shape>::const_iterator i = pps1.begin();
  TBD_Shape bdsi = i->pointset();
  print_constraints(bdsi, "*** bdsi ***");
  Pointset_Powerset<TBD_Shape>::const_iterator i2 = pps2.begin();
  TBD_Shape bdsi2 = i2->pointset();
  print_constraints(bdsi2, "*** bdsi2 ***");

  return ok && pps1.OK();
}

// Constructs the powerset of bd shapes from an empty bd shape.
/*!
  \brief Check convert empty bd shape to bd powerset.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001395
*/
bool
  convert_empty_bd_shape_to_bd_powerset() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2, EMPTY);

  Pointset_Powerset<TBD_Shape> pps(bds);

  Pointset_Powerset<TBD_Shape> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of bd shapes from a powerset of bd shapes.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
copy_bd_powerset_with_polynomial_complexity() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(x <= 1);
  cs.insert(y <= 0);
  TBD_Shape bds(cs);

  // The complexity should be ignored.
  Pointset_Powerset<TBD_Shape> pps_bds(bds, POLYNOMIAL_COMPLEXITY);

  // The complexity should be ignored.
  Pointset_Powerset<TBD_Shape> pps(pps_bds, POLYNOMIAL_COMPLEXITY);

  Pointset_Powerset<TBD_Shape> known_pps(2);
  known_pps.add_constraint(x == 1);
  known_pps.add_constraint(y <= 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TBD_Shape>::const_iterator j = pps.begin();
  TBD_Shape bdsj = j->pointset();
  print_constraints(bdsj, "*** pps disjunct ***");

  return ok;
}

// Constructs the powerset of octagonal_shapes from a bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_halfstrip_to_octagonal_powerset() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 0);
  bds.add_constraint(x - y <= 1);
  bds.add_constraint(y >= 0);

  Pointset_Powerset<TOctagonal_Shape> pps(bds);

  Pointset_Powerset<TOctagonal_Shape> known_pps(2);
  known_pps.add_constraint(x == 0);
  known_pps.add_constraint(x - y <= 1);
  known_pps.add_constraint(y >= 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TOctagonal_Shape>::const_iterator i = pps.begin();
  TOctagonal_Shape osi = i->pointset();
  print_constraints(osi, "*** osi ***");

  return ok;
}

// Constructs the powerset of octagonal_shapes from an empty bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_empty_bd_shape_to_octagonal_powerset() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2, EMPTY);

  Pointset_Powerset<TOctagonal_Shape> pps(bds);

  Pointset_Powerset<TOctagonal_Shape> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of octagonal_shapes from a powerset of bd shapes.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_singleton_powerset_to_octagonal_powerset() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(x - y <= 1);
  cs.insert(y <= 0);
  TBD_Shape bd(cs);

  // The complexity should be ignored.
  Pointset_Powerset<TBD_Shape> pps_bd(bd, POLYNOMIAL_COMPLEXITY);

  // The complexity should be ignored.
  Pointset_Powerset<TOctagonal_Shape> pps(pps_bd, POLYNOMIAL_COMPLEXITY);

  Pointset_Powerset<TOctagonal_Shape> known_pps(2);
  known_pps.add_constraint(x == 1);
  known_pps.add_constraint(y == 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TOctagonal_Shape>::const_iterator i_os = pps.begin();
  TOctagonal_Shape osi = i_os->pointset();
  print_constraints(osi, "*** osi ***");

  return ok;
}

// Constructs the powerset of boxes from a bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_halfstrip_to_box_hull() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 0);
  bds.add_constraint(x - y <= 1);
  bds.add_constraint(y >= 0);

  Pointset_Powerset<TBox> pps(bds);

  Pointset_Powerset<TBox> known_pps(2);
  known_pps.add_constraint(x == 0);
  known_pps.add_constraint(y >= 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TBox>::const_iterator i = pps.begin();
  TBox phi = i->pointset();
  print_constraints(phi, "*** phi ***");

  return ok;
}

// Constructs the powerset of boxes from an empty bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_empty_bd_shape_to_box_powerset() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2, EMPTY);

  Pointset_Powerset<TBox> pps(bds);

  Pointset_Powerset<TBox> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of boxes from a powerset of bd shapes.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_singleton_powerset_to_box_powerset() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(x - y <= 1);
  cs.insert(y <= 0);
  TBD_Shape bd(cs);

  // The complexity should be ignored.
  Pointset_Powerset<TBD_Shape> pps_bd(bd, POLYNOMIAL_COMPLEXITY);

  // The complexity should be ignored.
  Pointset_Powerset<TBox> pps(pps_bd, POLYNOMIAL_COMPLEXITY);

  Pointset_Powerset<TBox> known_pps(2);
  known_pps.add_constraint(x == 1);
  known_pps.add_constraint(y == 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TBox>::const_iterator i_box = pps.begin();
  TBox boxi = i_box->pointset();
  print_constraints(boxi, "*** boxi ***");

  return ok;
}

// Constructs the powerset of grids from a bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_halfstrip_to_grid_affine_hull() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 0);
  bds.add_constraint(x - y <= 1);
  bds.add_constraint(y >= 0);

  Pointset_Powerset<Grid> pps(bds);

  Pointset_Powerset<Grid> known_pps(2);
  known_pps.add_congruence((x %= 0) / 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<Grid>::const_iterator i = pps.begin();
  Grid phi = i->pointset();
  print_congruences(phi, "*** phi ***");

  return ok;
}

// Constructs the powerset of grids from an empty bd shape.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_empty_bd_shape_to_grid_powerset() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2, EMPTY);

  Pointset_Powerset<Grid> pps(bds);

  Pointset_Powerset<Grid> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of grids from a powerset of bd shapes.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convert_bd_singleton_powerset_to_grid_powerset() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(x - y <= 1);
  cs.insert(y <= 0);
  TBD_Shape bd(cs);

  // The complexity should be ignored.
  Pointset_Powerset<TBD_Shape> pps_bd(bd, POLYNOMIAL_COMPLEXITY);

  Pointset_Powerset<TBD_Shape>::const_iterator i_bd = pps_bd.begin();
  TBD_Shape bdi = i_bd->pointset();
  print_constraints(bdi, "*** bdi ***");

  // The complexity should be ignored.
  Pointset_Powerset<Grid> pps(pps_bd, POLYNOMIAL_COMPLEXITY);

  Pointset_Powerset<Grid> known_pps(2);
  known_pps.add_constraint(x == 1);
  known_pps.add_constraint(y == 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<Grid>::const_iterator i_gr = pps.begin();
  Grid gri = i_gr->pointset();
  print_congruences(gri, "*** gri ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(convert_bd_halfstrip_to_polyhedral_powerset);
  DO_TEST(convert_empty_bd_shape_to_polyhedral_powerset);
  DO_TEST(convert_bd_powerset_to_polyhedral_equalities);
  DO_TEST(wrap_bd_shape_as_single_disjunct);
  DO_TEST(convert_empty_bd_shape_to_bd_powerset);
  DO_TEST(copy_bd_powerset_with_polynomial_complexity);
  DO_TEST(convert_bd_halfstrip_to_octagonal_powerset);
  DO_TEST(convert_empty_bd_shape_to_octagonal_powerset);
  DO_TEST(convert_bd_singleton_powerset_to_octagonal_powerset);
  DO_TEST(convert_bd_halfstrip_to_box_hull);
  DO_TEST(convert_empty_bd_shape_to_box_powerset);
  DO_TEST(convert_bd_singleton_powerset_to_box_powerset);
  DO_TEST(convert_bd_halfstrip_to_grid_affine_hull);
  DO_TEST(convert_empty_bd_shape_to_grid_powerset);
  DO_TEST(convert_bd_singleton_powerset_to_grid_powerset);
END_MAIN
