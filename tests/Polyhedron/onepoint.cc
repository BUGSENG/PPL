/* Creation of a one-point polyhedron.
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

/*!
  \brief Check rational singleton generator matches coordinate equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001320
*/
bool
rational_singleton_generator_matches_coordinate_equalities() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  // Keep both fractional coordinates in the signed eight-bit range.
  const int twice_x = PPL_COEFFICIENT_BITS == 8 ? -5 : -125;
  C_Polyhedron ph(3, EMPTY);
  ph.add_generator(point(8*twice_x*x - 9*y, 16));

  print_generators(ph, "*** generators ***");
  print_constraints(ph, "*** constraints ***");

  C_Polyhedron known_result(3);
  known_result.add_constraint(2*x == twice_x);
  known_result.add_constraint(16*y == -9);
  known_result.add_constraint(z == 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(rational_singleton_generator_matches_coordinate_equalities);
END_MAIN
