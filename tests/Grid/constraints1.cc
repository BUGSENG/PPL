/* Test Grid::congruences().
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

// Empty grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_constraints_from_empty_grid() {
  Grid gr1(7, EMPTY);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.constraints();

  Grid gr2(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Universe grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_constraints_from_universe_grid() {
  Grid gr1(7);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.constraints();

  Grid gr2(7);
  gr2.add_constraints(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Zero dimension empty grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_constraints_from_empty_zero_dimensional_grid() {
  Grid gr1(0, EMPTY);

  Constraint_System cs = gr1.constraints();

  Grid known_gr(Constraint_System::zero_dim_empty());

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1 ***");

  return ok;
}

// Zero dimension universe grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_constraints_from_zero_dimensional_universe() {
  Grid gr1(0);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.constraints();

  Grid gr2(0);
  gr2.add_constraints(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Skew grid in 3D.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extracted_equalities_recombine_with_skew_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A + B %= 3) / 7);
  gr1.add_congruence((A %= 0) / 5);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.constraints();

  Grid gr2(3);
  gr2.add_constraints(cs);
  gr2.add_congruence((A + B %= 3) / 7);
  gr2.add_congruence((A %= 0) / 5);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Single point in 2D
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extracted_equalities_preserve_fixed_coordinate_slice() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A + B %= 3) / 0);
  gr1.add_congruence((A %= 0) / 0);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.constraints();

  Grid gr2(3);
  gr2.add_constraints(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Linear points in 2D
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extracted_equalities_recombine_with_periodic_line() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A + B %= 3) / 2);
  gr1.add_congruence((A %= 0) / 0);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.constraints();

  Grid gr2(3);
  gr2.add_constraints(cs);
  gr2.add_congruence((A + B %= 3) / 2);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Empty grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_minimized_constraints_from_empty_grid() {
  Grid gr1(7, EMPTY);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.minimized_constraints();

  Grid gr2(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Universe grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_minimized_constraints_from_universe_grid() {
  Grid gr1(7);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.minimized_constraints();

  Grid gr2(7);
  gr2.add_constraints(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Zero dimension empty grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_minimized_constraints_from_empty_zero_dimensional_grid() {
  Grid gr1(0, EMPTY);

  Constraint_System cs = gr1.minimized_constraints();

  Grid known_gr(Constraint_System::zero_dim_empty());

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1 ***");

  return ok;
}

// Zero dimension universe grid.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
extract_minimized_constraints_from_zero_dimensional_universe() {
  Grid gr1(0);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.minimized_constraints();

  Grid gr2(0);
  gr2.add_constraints(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Skew grid in 3D.
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
minimized_equalities_recombine_with_skew_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A + B %= 3) / 7);
  gr1.add_congruence((A %= 0) / 5);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.minimized_constraints();

  Grid gr2(3);
  gr2.add_constraints(cs);
  gr2.add_congruence((A + B %= 3) / 7);
  gr2.add_congruence((A %= 0) / 5);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Single point in 2D
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
minimized_equalities_preserve_fixed_coordinate_slice() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A + B %= 3) / 0);
  gr1.add_congruence((A %= 0) / 0);
  gr1.add_congruence((B %= 3) / 0);
  gr1.add_congruence((A - B %= -3) / 0);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.minimized_constraints();

  Grid gr2(3);
  gr2.add_constraints(cs);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Linear points in 2D
/*! constraints1 behavior checks.
 * @verifies PPL-SPEC-001280
 */
bool
minimized_equalities_recombine_with_periodic_line() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A + B %= 3) / 2);
  gr1.add_congruence((A %= 0) / 0);
  gr1.add_congruence((3*A %= 0) / 0);

  Grid known_gr = gr1;

  Constraint_System cs = gr1.minimized_constraints();

  Grid gr2(3);
  gr2.add_constraints(cs);
  gr2.add_congruence((A + B %= 3) / 2);

  bool ok = (gr2 == known_gr);

  print_constraints(cs, "*** cs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(extract_constraints_from_empty_grid);
  DO_TEST(extract_constraints_from_universe_grid);
  DO_TEST(extract_constraints_from_empty_zero_dimensional_grid);
  DO_TEST(extract_constraints_from_zero_dimensional_universe);
  DO_TEST(extracted_equalities_recombine_with_skew_congruences);
  DO_TEST(extracted_equalities_preserve_fixed_coordinate_slice);
  DO_TEST(extracted_equalities_recombine_with_periodic_line);
  DO_TEST(extract_minimized_constraints_from_empty_grid);
  DO_TEST(extract_minimized_constraints_from_universe_grid);
  DO_TEST(extract_minimized_constraints_from_empty_zero_dimensional_grid);
  DO_TEST(extract_minimized_constraints_from_zero_dimensional_universe);
  DO_TEST(minimized_equalities_recombine_with_skew_congruences);
  DO_TEST(minimized_equalities_preserve_fixed_coordinate_slice);
  DO_TEST(minimized_equalities_recombine_with_periodic_line);
END_MAIN
