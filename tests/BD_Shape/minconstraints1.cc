/* Test BD_Shape<T> constraint and congruence minimization.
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

bool
test01() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);
  bds.add_constraint(B >= 0);
  bds.add_constraint(A - B >= -2);
  bds.add_constraint(A >= -3);
  bds.add_constraint(A <= 1);

  print_constraints(bds, "*** bds ***");

  const Constraint_System cs = bds.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** bds.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  C_Polyhedron ph_bds(cs);
  C_Polyhedron known_result(2);
  known_result.add_constraint(A == 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 3);

  bool ok = (num_constraints == 3 && ph_bds == known_result);

  return ok;
}

bool
test02() {
  TBD_Shape bds(0, UNIVERSE);

  print_constraints(bds, "*** bds ***");

  const Constraint_System cs = bds.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** bds.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  return num_constraints == 0;
}

bool
check_chain_exports(const Constraint_System& input) {
  TBD_Shape bds(3);
  bds.add_constraints(input);
  C_Polyhedron known_result(3);
  known_result.add_constraints(input);

  const Constraint_System original = bds.constraints();
  const Congruence_System equalities = bds.minimized_congruences();
  const Constraint_System minimized = bds.minimized_constraints();
  const Constraint_System cached = bds.constraints();

  const bool ok = C_Polyhedron(original) == known_result
    && C_Polyhedron(equalities) == known_result
    && C_Polyhedron(minimized) == known_result
    && C_Polyhedron(cached) == known_result;

  using namespace IO_Operators;
  nout << "*** Input equalities ***" << endl << input << endl
       << "*** Minimized congruences ***" << endl << equalities << endl
       << "*** Minimized constraints ***" << endl << minimized << endl;
  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Coefficient k = 4;
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_exact) {
    k = 1;
    k <<= std::numeric_limits<TBD_Shape::coefficient_type>::digits;
  }

  // Each equality offset is representable. With floating-point bounds,
  // their sum requires an extra significand bit: exporting an equality
  // directly between A and C must not use the rounded sum.
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    Constraint_System input;
    input.insert(A - B == sign*k);
    input.insert(B - C == sign);
    ok = check_chain_exports(input) && ok;
  }
  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  Coefficient k = 4;
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_exact) {
    k = 1;
    k <<= std::numeric_limits<TBD_Shape::coefficient_type>::digits;
  }

  // The predecessor of B is A, whose predecessor is the constant node.
  // Replacing B's binary equality by its rounded unary bound is unsound.
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    Constraint_System input;
    input.insert(A == sign*k);
    input.insert(B - A == sign);
    ok = check_chain_exports(input) && ok;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
END_MAIN
