/* Test Grid::minimized_congruences().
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// Empty grid.
/*!
  \brief Check roundtrip empty grid through minimized congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_empty_grid_through_minimized_congruences() {
  Grid gr1(4, EMPTY);
  print_congruences(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.minimized_congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Universe grid.
/*!
  \brief Check roundtrip universe through minimized congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_universe_through_minimized_congruences() {
  Grid gr1(6);

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.minimized_congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Zero dimension empty grid.
/*!
  \brief Check roundtrip zero dimensional empty through minimized
  congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_zero_dimensional_empty_through_minimized_congruences() {
  Grid gr1(0, EMPTY);
  print_congruences(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.minimized_congruences();

  gr1.OK();

  print_congruences(gr1, "*** gr1(cgs) ***");

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Zero dimension universe grid.
/*!
  \brief Check roundtrip zero dimensional universe through minimized
  congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_zero_dimensional_universe_through_minimized_congruences() {
  Grid gr1(0);
  print_congruences(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.minimized_congruences();

  gr1.OK();

  print_congruences(gr1, "*** gr1(cgs) ***");

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Skew grid in 3D.
/*!
  \brief Check roundtrip skew grid through minimized congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_skew_grid_through_minimized_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A - B %= 3) / 7);
  gr1.add_congruence((A - B %= 3) / 14);
  gr1.add_congruence((A %= 0) / 5);
  gr1.add_congruence((A %= 0) / 10);

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.minimized_congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Get a reference to the minimized_congruences, empty the grid, use the
// reference to create a new grid.
/*!
  \brief Check borrowed minimized congruences track grid emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
borrowed_minimized_congruences_track_grid_emptiness() {
  Grid gr1(3);
  gr1.add_congruence(Congruence::zero_dim_integrality());
  print_congruences(gr1, "*** gr1 ***");

  const Congruence_System& cgs = gr1.minimized_congruences();

  // Empty the grid.  The idea is to check that `cgs' still refers to
  // a congruence system that matches the grid.
  gr1.add_congruence(Congruence::zero_dim_false());

  Grid known_gr = gr1;

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// In zero dimensions get a reference to the universe minimized_congruences,
// empty the grid, use the reference to create a new grid.
/*!
  \brief Check borrowed zero dimensional minimized congruences track
  emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
borrowed_zero_dimensional_minimized_congruences_track_emptiness() {
  Grid gr1(0);
  gr1.add_congruence(Congruence::zero_dim_integrality());
  print_congruences(gr1, "*** gr1 ***");

  const Congruence_System& cgs = gr1.minimized_congruences();

  // Empty the grid.  The idea is to check that `cgs' still refers to
  // a congruence system that matches the grid.
  gr1.add_congruence(Congruence::zero_dim_false());

  Grid known_gr = gr1;

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Empty grid, where minimizing the congruences finds the grid empty.
/*!
  \brief Check congruence minimization discovers inconsistent equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
congruence_minimization_discovers_inconsistent_equalities() {
  Variable A(0);

  Grid gr1(4);
  gr1.add_constraint(A == 1);
  gr1.add_constraint(A == 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid known_gr(4, EMPTY);

  Congruence_System cgs = gr1.minimized_congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_empty_grid_through_minimized_congruences);
  DO_TEST(roundtrip_universe_through_minimized_congruences);
  DO_TEST(roundtrip_zero_dimensional_empty_through_minimized_congruences);
  DO_TEST(roundtrip_zero_dimensional_universe_through_minimized_congruences);
  DO_TEST(roundtrip_skew_grid_through_minimized_congruences);
  DO_TEST(borrowed_minimized_congruences_track_grid_emptiness);
  DO_TEST(borrowed_zero_dimensional_minimized_congruences_track_emptiness);
  DO_TEST(congruence_minimization_discovers_inconsistent_equalities);
END_MAIN
