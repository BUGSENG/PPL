/* Test NNC_Polyhedron::NNC_Polyhedron(const Box<Interval>&).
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

// An unbounded box in 4D but bounded in 2D with strict inequalities.
/*!
  \brief Check convert partly bounded box preserves strict endpoints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001323
*/
bool
convert_partly_bounded_box_preserves_strict_endpoints() {
  Variable x(1);
  Variable y(2);
  Variable z(3);

  Rational_Box box(4);
  box.add_constraint(3*x > -2);
  box.add_constraint(x <= 4);
  box.add_constraint(y > -10);
  box.add_constraint(3*y <= 12);
  box.add_constraint(3*z >= 15);

  NNC_Polyhedron ph(box);

  NNC_Polyhedron known_ph(box.space_dimension());
  known_ph.add_constraint(3*x > -2);
  known_ph.add_constraint(x <= 4);
  known_ph.add_constraint(y <= 4);
  known_ph.add_constraint(y > -10);
  known_ph.add_constraint(z >= 5);

  bool ok = (ph == known_ph);

  print_generators(ph, "*** ph ***");
  print_generators(known_ph, "*** known_ph ***");

  return ok;
}

// A bounded NNC polyhedron with strict inequalities
// causing upper and lower bounds of the box to be open.
/*!
  \brief Check convert bounded box preserves open endpoints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001323
*/
bool
convert_bounded_box_preserves_open_endpoints() {
  Variable x(1);
  Variable y(2);

  Rational_Box box(4);
  box.add_constraint(3*x >= -2);
  box.add_constraint(x < 4);
  box.add_constraint(y > -10);
  box.add_constraint(3*y <= 12);

  NNC_Polyhedron ph(box);

  NNC_Polyhedron known_ph(box.space_dimension());
  known_ph.add_constraint(3*x >= -2);
  known_ph.add_constraint(x < 4);
  known_ph.add_constraint(y <= 4);
  known_ph.add_constraint(y > -10);

  bool ok = (ph == known_ph);

  print_generators(ph, "*** ph ***");
  print_generators(known_ph, "*** known_ph ***");

  return ok;
}

// An empty box in 2D.
/*!
  \brief Check convert empty box to nnc.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001323
*/
bool
convert_empty_box_to_nnc() {
  Rational_Box box(2);
  box.set_empty();

  NNC_Polyhedron ph(box);

  NNC_Polyhedron known_ph(2, EMPTY);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(convert_partly_bounded_box_preserves_strict_endpoints);
  DO_TEST(convert_bounded_box_preserves_open_endpoints);
  DO_TEST(convert_empty_box_to_nnc);
END_MAIN
