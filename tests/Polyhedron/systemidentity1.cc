/* Test public system identity across dimensions and row multiplicities.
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

/*!
 * @verifies PPL-SPEC-001375
 */
bool
constraint_system_identity_preserves_ambient_dimension() {
  const Variable a(0);
  Constraint_System original;
  original.insert(a >= 0);
  for (dimension_type dimension : {1U, 2U, 4U, 7U}) {
    Constraint_System left(original);
    left.set_space_dimension(dimension);
    const Constraint_System same(left);
    Constraint_System larger(left);
    larger.set_space_dimension(dimension + 1);
    if (!left.OK() || !larger.OK() || !(left == same) || left != same ||
        left == larger || larger == left || !(left != larger)) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001375
 */
bool
constraint_system_identity_distinguishes_row_counts() {
  const Variable a(0), b(1);
  Constraint_System previous;
  previous.set_space_dimension(2);
  for (int bound = 0; bound != 4; ++bound) {
    Constraint_System next(previous);
    next.insert(a >= bound);
    const Constraint_System same(next);
    if (!next.OK() || !(next == same) || previous == next ||
        next == previous) {
      return false;
    }
    previous = next;
  }
  // Inserting a different kind of row also preserves the identity
  // distinction.
  Constraint_System extra(previous);
  extra.insert(a + b == 7);
  return extra.OK() && extra != previous && previous != extra;
}

/*!
 * @verifies PPL-SPEC-001375
 */
bool
generator_system_identity_preserves_ambient_dimension() {
  const Variable a(0);
  Generator_System original;
  original.insert(point(a));
  for (dimension_type dimension : {1U, 2U, 4U, 7U}) {
    Generator_System left(original);
    left.set_space_dimension(dimension);
    const Generator_System same(left);
    Generator_System larger(left);
    larger.set_space_dimension(dimension + 1);
    if (!left.OK() || !larger.OK() || !(left == same) || left != same ||
        left == larger || larger == left || !(left != larger)) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001375
 */
bool
generator_system_identity_distinguishes_row_counts() {
  const Variable a(0), b(1);
  Generator_System previous;
  previous.set_space_dimension(2);
  for (int coordinate = 0; coordinate != 4; ++coordinate) {
    Generator_System next(previous);
    next.insert(point(coordinate * a + b));
    const Generator_System same(next);
    if (!next.OK() || !(next == same) || previous == next ||
        next == previous) {
      return false;
    }
    previous = next;
  }
  Generator_System extra(previous);
  extra.insert(ray(a));
  return extra.OK() && extra != previous && previous != extra;
}
} // namespace

BEGIN_MAIN
DO_TEST(constraint_system_identity_preserves_ambient_dimension);
DO_TEST(constraint_system_identity_distinguishes_row_counts);
DO_TEST(generator_system_identity_preserves_ambient_dimension);
DO_TEST(generator_system_identity_distinguishes_row_counts);
END_MAIN
