/* Test BD_Shape::BD_Shape(const C_Polyhedron&).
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
  \brief Check convert octagonal constraints to polyhedron.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001324
*/
bool
convert_octagonal_constraints_to_polyhedron() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 3);
  cs.insert(A + B >= -4);
  cs.insert(A >= 0);
  cs.insert(B <= 4);
  cs.insert(A - B <= 5);
  TOctagonal_Shape os(cs);

  C_Polyhedron ph(os);

  C_Polyhedron known_result(cs);

  Generator_System vertices;
  vertices.insert(point(-4*B));
  vertices.insert(point(A - 9*B, 2));
  vertices.insert(point(4*A - B));
  vertices.insert(point(3*B));
  const C_Polyhedron literal(vertices);
  bool ok = ph == known_result && ph == literal && ph.OK();

  print_constraints(ph, "*** ph ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(convert_octagonal_constraints_to_polyhedron);
END_MAIN
