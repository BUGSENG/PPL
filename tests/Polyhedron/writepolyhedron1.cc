/* Test operator<<(std::ostream&, const Polyhedron&).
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
using namespace IO_Operators;


namespace {

/*!
  \brief Check print inconsistent polyhedron as false.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001373
*/
bool
print_inconsistent_polyhedron_as_false() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(  A - B       >= 3);
  ph.add_constraint(    - B +   C >= 3);
  ph.add_constraint(  A - B       <= 1);
  ph.add_constraint(  A - B + 3*C >= 3);
  ph.add_constraint(3*A     + 2*C >= 3);

  std::stringstream s;
  s << ph;

  nout << "*** s << ph ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "false";
}

/*!
  \brief Check print zero dimensional universe as true.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001373
*/
bool
print_zero_dimensional_universe_as_true() {
  NNC_Polyhedron ph1;

  C_Polyhedron ph(ph1.constraints());

  std::stringstream s;
  s << ph;

  nout << "*** s << ph ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "true";
}

} // namespace

BEGIN_MAIN
  DO_TEST(print_inconsistent_polyhedron_as_false);
  DO_TEST(print_zero_dimensional_universe_as_true);
END_MAIN
