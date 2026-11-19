/* Test operator<<(std::ostream&, const Constraint_System&).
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
  \brief Check print mixed constraint system with contradiction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000112
*/
bool
print_mixed_constraint_system_with_contradiction() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A - 2*B > 2);
  cs.insert(Linear_Expression(0) <= -7);
  cs.insert(A == 2);

  std::stringstream s;
  using namespace IO_Operators;
  s << cs;
  nout << "*** s << cs ***" << endl << s.str() << endl;
  return s.str() == "A - 2*B > 2, 0 >= 1, A = 2";
}

/*!
  \brief Check print empty constraint system as true.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000112
*/
bool
print_empty_constraint_system_as_true() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;

  std::stringstream s;
  using namespace IO_Operators;
  s << cs;
  nout << "*** s << cs ***" << endl << s.str() << endl;
  return s.str() == "true";
}

/*!
  \brief Check omit tautological constraint from output.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000112
*/
bool
omit_tautological_constraint_from_output() {
  Variable A(0);

  Constraint_System cs;
  cs.insert(A > 2);
  cs.insert(Linear_Expression(0) >= -1);
  cs.insert(A == 2);

  std::stringstream s;
  using namespace IO_Operators;
  s << cs;
  nout << "*** s << cs ***" << endl << s.str() << endl;
  return s.str() == "A > 2, A = 2";
}

} // namespace

BEGIN_MAIN
  DO_TEST(print_mixed_constraint_system_with_contradiction);
  DO_TEST(print_empty_constraint_system_as_true);
  DO_TEST(omit_tautological_constraint_from_output);
END_MAIN
