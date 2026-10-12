/* Test Polyhedron::constraints().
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
#include <vector>

namespace {

bool
test01() {
  Variable A(0);

  C_Polyhedron ph1(2);
  ph1.add_constraint(0*A == 1);

  print_constraints(ph1, "*** ph1 constraints ***");

  C_Polyhedron known_result = ph1;

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

bool
test02() {
  C_Polyhedron ph1(3, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron known_result = ph1;

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

bool
test03() {
  C_Polyhedron ph1(0);
  ph1.add_constraint(Linear_Expression::zero() == 1);
  C_Polyhedron known_result(ph1);

  const Constraint_System cs = ph1.constraints();

  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.generators();
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);

  C_Polyhedron known_result(ph1);

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(ray(A));
  ph1.add_generator(ray(B));

  C_Polyhedron known_result(ph1);

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  print_constraints(ph, "*** ph ***");

  Constraint_System cs = ph.constraints();
  cs.insert(A >= B);

  print_constraints(cs, "*** cs ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A >= B);

  return C_Polyhedron(cs) == known_result;
}

// Evaluate public mathematical coefficients directly at a rational witness.
bool constraint_accepts(const Constraint& c,
                        const std::vector<mpq_class>& coordinates) {
  if (c.space_dimension() != coordinates.size()) return false;
  mpq_class value(c.inhomogeneous_term());
  for (dimension_type i = 0; i != c.space_dimension(); ++i)
    value += mpq_class(c.coefficient(Variable(i))) * coordinates[i];
  return c.is_equality() ? value == 0
    : c.is_strict_inequality() ? value > 0 : value >= 0;
}

bool constant_universe_equivalence() {
  const Linear_Expression zero;
  Constraint truth[] = {zero == 0, zero >= 0, zero > -1};
  const Constraint proper = Variable(0) >= 0;
  for (Constraint& c : truth) {
    c.set_space_dimension(1);
    if (!c.is_tautological() || c.is_inconsistent()
        || !constraint_accepts(c, {mpq_class(-1)})
        || c.is_equivalent_to(proper)) return false;
  }
  for (const Constraint& x : truth)
    for (const Constraint& y : truth)
      if (!x.is_equivalent_to(y)) return false;
  return !proper.is_tautological() && !proper.is_inconsistent()
    && !constraint_accepts(proper, {mpq_class(-1)});
}

bool constant_empty_equivalence_independence() {
  const Linear_Expression zero;
  Constraint empty_equality = zero == 1;
  Constraint empty_strict = zero > 0;
  empty_equality.set_space_dimension(1);
  empty_strict.set_space_dimension(1);
  const Constraint proper_equality = Variable(0) == 0;
  const Constraint proper_strict = Variable(0) > 0;
  // The cross-type conjunction has true/true, true/false and false/true
  // witnesses; none of the left constraints is a tautology.
  return empty_equality.is_inconsistent() && empty_strict.is_inconsistent()
    && !proper_equality.is_inconsistent() && !proper_strict.is_inconsistent()
    && empty_equality.is_equivalent_to(empty_strict)
    && !empty_equality.is_equivalent_to(proper_strict)
    && !proper_equality.is_equivalent_to(empty_strict)
    && !constraint_accepts(empty_equality, {mpq_class(0)})
    && !constraint_accepts(empty_strict, {mpq_class(1)})
    && constraint_accepts(proper_equality, {mpq_class(0)})
    && constraint_accepts(proper_strict, {mpq_class(1)});
}

bool scaled_strict_halfspaces() {
  Variable A(0);
  const Constraint cases[] = {A > 0, 2*A > 0, 3*A > 0};
  const Constraint shifted = A > 1;
  for (const Constraint& x : cases) {
    if (!constraint_accepts(x, {mpq_class(1, 2)})
        || constraint_accepts(x, {mpq_class(0)})
        || x.is_equivalent_to(shifted)) return false;
    for (const Constraint& y : cases)
      if (!x.is_equivalent_to(y)) return false;
    const Constraint copy(x);
    if (!copy.is_equal_to(x)) return false;
  }
  return !constraint_accepts(shifted, {mpq_class(1, 2)});
}

bool equality_sign_and_offset() {
  Variable A(0), B(1);
  const Constraint positive = A + 2*B == 3;
  const Constraint reflected = -A - 2*B == -3;
  const Constraint offset = A + 2*B == 4;
  const Constraint copy(reflected);
  return positive.is_equivalent_to(reflected)
    && reflected.is_equivalent_to(positive)
    && copy.is_equal_to(reflected)
    && !positive.is_equivalent_to(offset)
    && constraint_accepts(positive, {mpq_class(3), mpq_class(0)})
    && constraint_accepts(reflected, {mpq_class(3), mpq_class(0)})
    && !constraint_accepts(offset, {mpq_class(3), mpq_class(0)});
}

bool same_physical_row_different_topology() {
  Variable A(0), B(1);
  const Constraint closed = A - B >= 0;
  const Constraint strict = A > 0;
  const Constraint closed_copy(closed), strict_copy(strict);
  // These public factories yield equal stored coefficient vectors and kind,
  // but the last closed coordinate is a user variable, not NNC epsilon.
  return closed.space_dimension() == 2 && strict.space_dimension() == 1
    && !closed.is_equal_to(strict) && !strict.is_equal_to(closed)
    && !closed.is_equivalent_to(strict)
    && closed_copy.is_equal_to(closed) && strict_copy.is_equal_to(strict)
    && constraint_accepts(closed, {mpq_class(0), mpq_class(0)})
    && !constraint_accepts(strict, {mpq_class(0)});
}

bool matched_and_distinct_dimension_truths() {
  const Linear_Expression zero;
  Constraint truth[] = {zero == 0, zero == 0, zero == 0};
  const dimension_type dimensions[] = {0, 1, 3};
  for (unsigned i = 0; i != 3; ++i)
    truth[i].set_space_dimension(dimensions[i]);
  for (unsigned i = 0; i != 3; ++i) {
    if (truth[i].space_dimension() != dimensions[i]
        || !truth[i].is_tautological()) return false;
    const Constraint copy(truth[i]);
    if (!copy.is_equal_to(truth[i])
        || !copy.is_equivalent_to(truth[i])) return false;
    for (unsigned j = 0; j != 3; ++j)
      if (truth[i].is_equivalent_to(truth[j]) != (i == j)) return false;
  }
  return constraint_accepts(truth[0], {})
    && constraint_accepts(truth[1], {mpq_class(-7)})
    && constraint_accepts(truth[2], {mpq_class(1), mpq_class(-2), mpq_class(3)});
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(constant_universe_equivalence);
  DO_TEST(constant_empty_equivalence_independence);
  DO_TEST(scaled_strict_halfspaces);
  DO_TEST(equality_sign_and_offset);
  DO_TEST(same_physical_row_different_topology);
  DO_TEST(matched_and_distinct_dimension_truths);
END_MAIN
