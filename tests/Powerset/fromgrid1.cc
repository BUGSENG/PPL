/* Test Pointset_Powerset<PH>::Pointset_Powerset(Grid),
        Pointset_Powerset<PH>::Pointset_Powerset(Pointset_Powerset(Grid)).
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

// Constructs the powerset of polyhedra from a grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_affine_hull_converts_to_polyhedral_powerset() {
  Variable x(0);
  Variable y(1);

  Grid grid(2);
  grid.add_congruence((2*x %= 1) / 0);
  grid.add_congruence(y %= 0);

  Pointset_Powerset<C_Polyhedron> pps(grid);

  Pointset_Powerset<C_Polyhedron> known_pps(2);

  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<C_Polyhedron>::const_iterator i = pps.begin();
  C_Polyhedron phi = i->pointset();
  print_constraints(phi, "*** phi ***");

  return ok;
}

// Constructs the powerset of polyhedra from an empty grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
empty_grid_converts_to_empty_polyhedral_powerset() {
  Variable x(0);
  Variable y(1);

  Grid grid(2, EMPTY);

  Pointset_Powerset<C_Polyhedron> pps(grid);

  Pointset_Powerset<C_Polyhedron> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of polyhedra from a powerset of grids.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_powerset_convex_conversion_forgets_periodicity() {
  Variable x(0);
  Variable y(1);

  Grid grid(2);
  grid.add_congruence((2*x %= 1) / 0);
  grid.add_congruence(y %= 0);

  Pointset_Powerset<Grid> pps_gr(grid);

  Pointset_Powerset<C_Polyhedron> pps(pps_gr);

  Pointset_Powerset<C_Polyhedron> known_pps(2);

  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<C_Polyhedron>::const_iterator i = pps.begin();
  C_Polyhedron phi = i->pointset();
  print_constraints(phi, "*** phi ***");

  return ok;
}

// Constructs the powerset of bd shapes from a grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_affine_hull_converts_to_bd_powerset() {
  Variable x(0);
  Variable y(1);

  Grid gr(2);
  gr.add_congruence((2*x %= 1) / 0);
  gr.add_congruence(y %= 0);

  Pointset_Powerset<TBD_Shape> pps(gr);

  Pointset_Powerset<TBD_Shape> known_pps(2);
  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TBD_Shape>::const_iterator i = pps.begin();
  TBD_Shape bdsi = i->pointset();
  print_constraints(bdsi, "*** bdsi ***");

  return ok;
}

// Constructs the powerset of bd shapes from an empty grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
empty_grid_converts_to_empty_bd_powerset() {
  Variable x(0);
  Variable y(1);

  Grid gr(2, EMPTY);

  Pointset_Powerset<TBD_Shape> pps(gr);

  Pointset_Powerset<TBD_Shape> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of bd shapes from a powerset of grids.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_powerset_converts_to_bd_equalities() {
  Variable x(0);
  Variable y(1);

  Grid gr(2);
  gr.add_congruence((2*x %= 1) / 0);
  gr.add_congruence(y %= 0);

  Pointset_Powerset<Grid> pps_gr(gr);

  Pointset_Powerset<TBD_Shape> pps(pps_gr);

  Pointset_Powerset<TBD_Shape> known_pps(2);

  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TBD_Shape>::const_iterator i = pps.begin();
  TBD_Shape bdsi = i->pointset();
  print_constraints(bdsi, "*** bdsi ***");

  return ok;
}

// Constructs the powerset of octagonal_shapes from a grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_affine_hull_converts_to_octagonal_powerset() {
  Variable x(0);
  Variable y(1);

  Grid gr(2);
  gr.add_congruence((2*x %= 1) / 0);
  gr.add_congruence(y %= 0);

  Pointset_Powerset<TOctagonal_Shape> pps(gr);

  Pointset_Powerset<TOctagonal_Shape> known_pps(2);
  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TOctagonal_Shape>::const_iterator i = pps.begin();
  TOctagonal_Shape osi = i->pointset();
  print_constraints(osi, "*** osi ***");

  return ok;
}

// Constructs the powerset of octagonal_shapes from an empty grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
empty_grid_converts_to_empty_octagonal_powerset() {
  Variable x(0);
  Variable y(1);

  Grid gr(2, EMPTY);

  Pointset_Powerset<TOctagonal_Shape> pps(gr);

  Pointset_Powerset<TOctagonal_Shape> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of octagonal_shapes from a powerset of grids.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_powerset_converts_to_octagonal_equalities() {
  Variable x(0);
  Variable y(1);

  Grid gr(2);
  gr.add_congruence((2*x %= 1) / 0);
  gr.add_congruence(y %= 0);

  Pointset_Powerset<Grid> pps_gr(gr);

  Pointset_Powerset<TOctagonal_Shape> pps(pps_gr);

  Pointset_Powerset<TOctagonal_Shape> known_pps(2);

  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TOctagonal_Shape>::const_iterator i = pps.begin();
  TOctagonal_Shape osi = i->pointset();
  print_constraints(osi, "*** osi ***");

  return ok;
}

// Constructs the powerset of boxes from a grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_affine_hull_converts_to_box_powerset() {
  Variable x(0);
  Variable y(1);

  Grid gr(2);
  gr.add_congruence((2*x %= 1) / 0);
  gr.add_congruence(y %= 0);

  Pointset_Powerset<TBox> pps(gr);

  Pointset_Powerset<TBox> known_pps(2);
  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TBox>::const_iterator i = pps.begin();
  TBox phi = i->pointset();
  print_constraints(phi, "*** phi ***");

  return ok;
}

// Constructs the powerset of boxes from an empty grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
empty_grid_converts_to_empty_box_powerset() {
  Variable x(0);
  Variable y(1);

  Grid gr(2, EMPTY);

  Pointset_Powerset<TBox> pps(gr);

  Pointset_Powerset<TBox> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of boxes from a powerset of grids.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
grid_powerset_converts_to_box_equalities() {
  Variable x(0);
  Variable y(1);

  Grid gr(2);
  gr.add_congruence((2*x %= 1) / 0);
  gr.add_congruence(y %= 0);

  Pointset_Powerset<Grid> pps_gr(gr);

  Pointset_Powerset<TBox> pps(pps_gr);

  Pointset_Powerset<TBox> known_pps(2);

  known_pps.add_constraint(2*x == 1);

  bool ok = (pps == known_pps);

  Pointset_Powerset<TBox>::const_iterator i = pps.begin();
  TBox boxi = i->pointset();
  print_constraints(boxi, "*** boxi ***");

  return ok;
}

// Constructs the powerset of grids from a grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
wrap_periodic_grid_as_single_disjunct() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(4);
  gr.add_congruence(x %= 2);
  gr.add_constraint(z == 1);

  Pointset_Powerset<Grid> pps1(gr);
  Pointset_Powerset<Grid> pps2(4, EMPTY);
  pps2.add_disjunct(gr);

  bool ok = (pps1 == pps2);

  print_congruences(gr, "*** gr ***");
  Pointset_Powerset<Grid>::const_iterator i = pps1.begin();
  Grid gri = i->pointset();
  print_congruences(gri, "*** gri ***");
  Pointset_Powerset<Grid>::const_iterator i2 = pps2.begin();
  Grid gri2 = i2->pointset();
  print_congruences(gri2, "*** gri2 ***");

  return ok && pps1.OK();
}

// Constructs the powerset of boxes from an empty grid.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
empty_grid_box_conversion_preserves_ambient_dimension() {
  Variable x(0);
  Variable y(1);

  Grid gr(2, EMPTY);

  Pointset_Powerset<TBox> pps(gr);

  Pointset_Powerset<TBox> known_pps(2, EMPTY);

  bool ok = (pps == known_pps);

  return ok;
}

// Constructs the powerset of grids from a powerset of grids.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
copy_grid_powerset_preserves_congruences() {
  Variable x(0);
  Variable y(1);

  Grid grid(2);
  grid.add_congruence((2*x %= 1) / 0);
  grid.add_congruence(y %= 0);

  Pointset_Powerset<Grid> pps_gr(grid);

  Pointset_Powerset<Grid> pps(pps_gr);

  Pointset_Powerset<Grid> known_pps(2);

  known_pps.add_constraint(2*x == 1);
  known_pps.add_congruence(y %= 0);

  bool ok = (pps == known_pps);

  Pointset_Powerset<Grid>::const_iterator i = pps.begin();
  Grid gri = i->pointset();
  print_congruences(gri, "*** gri ***");

  return ok;
}

// Constructs the powerset of NNC polyhedra from a powerset of grids
// where set of grids is omega reduced but the constructed set
// of NNC polyhedra is not omega reduced.
/*!
 * @verifies PPL-SPEC-001395
 */
bool
convex_grid_powerset_conversion_requires_reduction() {
  Variable x(0);
  Variable y(1);

  Grid grid1(2);
  grid1.add_congruence((x %= 0) / 2);
  grid1.add_congruence((y %= 0) / 2);
  Grid grid2(2);
  grid2.add_congruence((x %= 1) / 2);
  grid2.add_congruence((y %= 1) / 0);

  Pointset_Powerset<Grid> pps_gr(grid1);
  pps_gr.add_disjunct(grid2);

  // At this stage, pps_gr is omega reduced but pps_gr.reduced flag will
  // be set to false.
  // So we add this test to set the omega reduction pps_gr.reduced
  // flag to true.
  pps_gr.is_topologically_closed();

  Pointset_Powerset<NNC_Polyhedron> pps(pps_gr);

  // pps is not omega reduced.
  bool ok = (pps.size() == 2);

  Pointset_Powerset<NNC_Polyhedron> known_pps(2);

  ok = ok && (pps == known_pps) && pps.OK();

  Pointset_Powerset<NNC_Polyhedron>::const_iterator i = pps.begin();
  NNC_Polyhedron phi = i->pointset();
  print_constraints(phi, "*** phi ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(grid_affine_hull_converts_to_polyhedral_powerset);
  DO_TEST(empty_grid_converts_to_empty_polyhedral_powerset);
  DO_TEST(grid_powerset_convex_conversion_forgets_periodicity);
  DO_TEST(grid_affine_hull_converts_to_bd_powerset);
  DO_TEST(empty_grid_converts_to_empty_bd_powerset);
  DO_TEST(grid_powerset_converts_to_bd_equalities);
  DO_TEST(grid_affine_hull_converts_to_octagonal_powerset);
  DO_TEST(empty_grid_converts_to_empty_octagonal_powerset);
  DO_TEST(grid_powerset_converts_to_octagonal_equalities);
  DO_TEST(grid_affine_hull_converts_to_box_powerset);
  DO_TEST(empty_grid_converts_to_empty_box_powerset);
  DO_TEST(grid_powerset_converts_to_box_equalities);
  DO_TEST(wrap_periodic_grid_as_single_disjunct);
  DO_TEST(empty_grid_box_conversion_preserves_ambient_dimension);
  DO_TEST(copy_grid_powerset_preserves_congruences);
  DO_TEST(convex_grid_powerset_conversion_requires_reduction);
END_MAIN
