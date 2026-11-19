/* Test Pointset_Powerset<Grid>.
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


/*!
  \brief Check subtract residue rectangle from integer grid powerset.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
subtract_residue_rectangle_from_integer_grid_powerset() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(x %= 0);
  p.add_congruence(y %= 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Grid q(2);
  q.add_congruence((x %= 1) / 3);
  q.add_congruence((y %= 1) / 2);

  Pointset_Powerset<Grid> qs(2, EMPTY);
  qs.add_disjunct(q);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);

  Grid known_gr1(2);
  known_gr1.add_congruence((x %= 0) / 1);
  known_gr1.add_congruence((y %= 0) / 2);

  Grid known_gr2(2);
  known_gr2.add_congruence((x %= 2) / 3);
  known_gr2.add_congruence((y %= 1) / 2);

  Grid known_gr3(2);
  known_gr3.add_congruence((x %= 0) / 3);
  known_gr3.add_congruence((y %= 1) / 2);

  Pointset_Powerset<Grid> known_qs(2, EMPTY);
  known_qs.add_disjunct(known_gr1);
  known_qs.add_disjunct(known_gr2);
  known_qs.add_disjunct(known_gr3);

  bool ok = (ps == known_qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  return ok;
}

/*!
  \brief Check removing single coordinate equality keeps grid hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
removing_single_coordinate_equality_keeps_grid_hull() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(x %= 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Grid q(2);
  q.add_constraint(x == 1);

  Pointset_Powerset<Grid> qs(2, EMPTY);
  qs.add_disjunct(q);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  Grid known_gr(2);
  known_gr.add_congruence((x %= 0) / 1);

  Pointset_Powerset<Grid>::iterator i = ps.begin();
  return i->pointset() == known_gr;
}

/*!
  \brief Check subtract integrality covering fixed coordinate grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
subtract_integrality_covering_fixed_coordinate_grid() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_constraint(x == 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Grid q(2);
  q.add_congruence(x %= 1);

  Pointset_Powerset<Grid> qs(2, EMPTY);
  qs.add_disjunct(q);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  return ps.begin() == ps.end();
}

/*!
  \brief Check subtract transverse integrality grid keeps grid hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
subtract_transverse_integrality_grid_keeps_grid_hull() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(x %= 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Grid q(2);
  q.add_congruence(y %= 0);

  Pointset_Powerset<Grid> qs(2, EMPTY);
  qs.add_disjunct(q);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  Grid known_gr(2);
  known_gr.add_congruence((x %= 0) / 1);

  Pointset_Powerset<Grid>::iterator i = ps.begin();
  return i->pointset() == known_gr;
}

/*!
  \brief Check subtracting from empty grid powerset stays empty.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
subtracting_from_empty_grid_powerset_stays_empty() {
  Variable x(0);
  Variable y(1);

  Pointset_Powerset<Grid> ps(2, EMPTY);

  Grid q(2);
  q.add_congruence(y %= 0);

  Pointset_Powerset<Grid> qs(2, EMPTY);
  qs.add_disjunct(q);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  return ps.begin() == ps.end();
}

/*!
  \brief Check subtracting empty powerset preserves disjunct.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
subtracting_empty_powerset_preserves_disjunct() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(y %= 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Pointset_Powerset<Grid> qs(2, EMPTY);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  Grid known_gr(p);

  Pointset_Powerset<Grid>::iterator i = ps.begin();
  return i->pointset() == known_gr;
}

/*!
  \brief Check empty grid powerset is difference identity.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
empty_grid_powerset_is_difference_identity() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(y %= 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Pointset_Powerset<Grid> qs(2, EMPTY);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  Grid known_gr(p);

  Pointset_Powerset<Grid>::iterator i = ps.begin();
  return i->pointset() == known_gr;
}

/*!
  \brief Check residue rectangle subtraction has three disjunct remainder.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
residue_rectangle_subtraction_has_three_disjunct_remainder() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(x %= 0);
  p.add_congruence(y %= 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Grid q(2);
  q.add_congruence((x %= 1) / 3);
  q.add_congruence((y %= 1) / 2);

  Pointset_Powerset<Grid> qs(2, EMPTY);
  qs.add_disjunct(q);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);

  Grid known_gr1(2);
  known_gr1.add_congruence((x %= 0) / 1);
  known_gr1.add_congruence((y %= 0) / 2);

  Grid known_gr2(2);
  known_gr2.add_congruence((x %= 2) / 3);
  known_gr2.add_congruence((y %= 1) / 2);

  Grid known_gr3(2);
  known_gr3.add_congruence((x %= 0) / 3);
  known_gr3.add_congruence((y %= 1) / 2);

  Pointset_Powerset<Grid> known_qs(2, EMPTY);
  known_qs.add_disjunct(known_gr1);
  known_qs.add_disjunct(known_gr2);
  known_qs.add_disjunct(known_gr3);

  bool ok = (ps == known_qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  return ok;
}

/*!
  \brief Check equivalent zero modulus equality removes entire disjunct.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001411
*/
static bool
equivalent_zero_modulus_equality_removes_entire_disjunct() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_constraint(x == 0);

  Pointset_Powerset<Grid> ps(2, EMPTY);
  ps.add_disjunct(p);

  Grid q(2);
  q.add_congruence((x %= 0) / 0);

  Pointset_Powerset<Grid> qs(2, EMPTY);
  qs.add_disjunct(q);

  print_congruences(ps, "*** ps ***");
  print_congruences(qs, "*** qs ***");

  ps.difference_assign(qs);
  print_congruences(ps, "*** ps.difference(qs) ***");

  return ps.is_empty();
}

BEGIN_MAIN
  DO_TEST(subtract_residue_rectangle_from_integer_grid_powerset);
  DO_TEST(removing_single_coordinate_equality_keeps_grid_hull);
  DO_TEST(subtract_integrality_covering_fixed_coordinate_grid);
  DO_TEST(subtract_transverse_integrality_grid_keeps_grid_hull);
  DO_TEST(subtracting_from_empty_grid_powerset_stays_empty);
  DO_TEST(subtracting_empty_powerset_preserves_disjunct);
  DO_TEST(empty_grid_powerset_is_difference_identity);
  DO_TEST(residue_rectangle_subtraction_has_three_disjunct_remainder);
  DO_TEST(equivalent_zero_modulus_equality_removes_entire_disjunct);
END_MAIN
