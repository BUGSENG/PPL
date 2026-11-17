/* Test bounded Grid conversion with exact inverse-column working values.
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
#include <sstream>

namespace {

// x=1/60+z/3, y=1/2+2w/5, c=-1/3, for independent integers z,w.
// Equivalently 60x=1 (mod 20), 50y=5 (mod 20), 3c=-1.
// The generator-to-congruence inverse temporarily creates a coefficient
// of 300 before a later exact division; every final coefficient fits int8.
/*!
  @verifies PPL-SPEC-001241
  @verifies PPL-SPEC-001250
*/
Grid_Generator_System
literal_generators(Representation storage, bool reverse) {
  const Variable x(0), y(1), c(2);
  Grid_Generator_System input(storage);
  input.insert(grid_point(x+30*y-20*c, 60));
  if (reverse) {
    input.insert(parameter(2*y, 5));
    input.insert(parameter(x, 3));
  }
  else {
    input.insert(parameter(x, 3));
    input.insert(parameter(2*y, 5));
  }
  return input;
}

/*!
  @verifies PPL-SPEC-001241
  @verifies PPL-SPEC-001250
*/
Congruence_System
literal_congruences(Representation storage, bool reverse) {
  const Variable x(0), y(1), c(2);
  Congruence_System input(storage);
  if (reverse) {
    input.insert(3*c == -1);
    input.insert((50*y %= 5) / 20);
    input.insert((60*x %= 1) / 20);
  }
  else {
    input.insert((60*x %= 1) / 20);
    input.insert((50*y %= 5) / 20);
    input.insert(3*c == -1);
  }
  return input;
}

/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001250 */
bool
future_column_divisions_cancel_oversized_generator_inverse_values() {
  for (const auto storage : {DENSE, SPARSE}) {
    for (const bool reverse : {false, true}) {
      const auto input = literal_generators(storage, reverse);
      std::ostringstream before;
      input.ascii_dump(before);
      Grid actual(input);
      const auto& result = actual.minimized_congruences();
      if (result.space_dimension() != 3 || !actual.OK()) return false;
      // All three restrictions follow directly from the displayed lattice.
      for (const Congruence& row : literal_congruences(storage, false))
        if (!actual.relation_with(row)
               .implies(Poly_Con_Relation::is_included())) return false;
      if (actual != Grid(literal_congruences(storage, false))) return false;
      std::ostringstream after;
      input.ascii_dump(after);
      if (before.str() != after.str()) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001250 */
bool
congruence_inverse_preserves_literal_fractional_offset_and_periods() {
  const Variable x(0), y(1), c(2);
  for (const auto storage : {DENSE, SPARSE}) {
    for (const bool reverse : {false, true}) {
      const auto input = literal_congruences(storage, reverse);
      std::ostringstream before;
      input.ascii_dump(before);
      Grid actual(input);
      const auto& result = actual.minimized_grid_generators();
      if (result.space_dimension() != 3 || !actual.OK()
          || actual != Grid(literal_generators(storage, false))) return false;
      // A different literal supporting point and signed periods belong too.
      if (!actual.relation_with(grid_point(21*x-18*y-20*c, 60))
             .implies(Poly_Gen_Relation::subsumes())
          || !actual.relation_with(parameter(-x, 3))
                .implies(Poly_Gen_Relation::subsumes())
          || !actual.relation_with(parameter(-2*y, 5))
                .implies(Poly_Gen_Relation::subsumes())
          || actual.relation_with(grid_point(21*x-18*y, 60))
               .implies(Poly_Gen_Relation::subsumes())) return false;
      std::ostringstream after;
      input.ascii_dump(after);
      if (before.str() != after.str()) return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(future_column_divisions_cancel_oversized_generator_inverse_values);
DO_TEST(congruence_inverse_preserves_literal_fractional_offset_and_periods);
END_MAIN
