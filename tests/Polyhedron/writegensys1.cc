/* Test operator<<(std::ostream&, const Generator_System&).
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
  \brief Check print point ray and line generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000193
*/
bool
print_point_ray_and_line_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(A - B));
  gs.insert(point(A + C));
  gs.insert(ray(B + C));
  gs.insert(line(C));

  std::stringstream s;
  s << gs;

  nout << "*** s << gs ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "p(0), p(A - B), p(A + C), r(B + C), l(C)";
}

/*!
  \brief Check print empty generator system as false.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000193
*/
bool
print_empty_generator_system_as_false() {
  C_Polyhedron ph(3, EMPTY);

  Generator_System gs = ph.generators();

  std::stringstream s;
  s << gs;

  nout << "*** s << gs ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "false";
}

/*!
  \brief Check print generator expression and rational divisor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000193
*/
bool
print_generator_expression_and_rational_divisor() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1 = 2*A + 4;
  e1 += B;
  Generator_System gs;
  gs.insert(ray(e1));
  gs.insert(point(3*A + B, 2));

  std::stringstream s;
  s << gs;

  nout << "*** s << gs ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "r(2*A + B), p((3*A + B)/2)";
}

} // namespace

BEGIN_MAIN
  DO_TEST(print_point_ray_and_line_generators);
  DO_TEST(print_empty_generator_system_as_false);
  DO_TEST(print_generator_expression_and_rational_divisor);
END_MAIN
