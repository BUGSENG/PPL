/* Test Octagonal_Shape copy construct, construction from other
   Octagonal shapes and assignment.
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

/*!
    @verifies PPL-SPEC-001148
*/
bool
direct_copy_construction_preserves_octagonal_constraints() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 5);
  cs.insert(A + B >= -10);
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TOctagonal_Shape bds1(cs);

  TOctagonal_Shape bds(bds1);

  Octagonal_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001148
*/
bool
copy_initialization_preserves_octagonal_constraints() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 5);
  cs.insert(A + B >= -10);
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TOctagonal_Shape os1(cs);

  TOctagonal_Shape os = os1;

  Octagonal_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(os, known_result));

  print_constraints(os, "*** os ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001148
*/
bool
assignment_replaces_the_previous_space_dimension() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 5);
  cs.insert(A + B >= -10);
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TOctagonal_Shape os1(cs);

  TOctagonal_Shape os(1);
  os = os1;

  Octagonal_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(os, known_result));

  print_constraints(os, "*** os ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001149
*/
bool
rational_conversion_preserves_octagonal_constraints() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 5);
  cs.insert(A + B >= -10);
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TOctagonal_Shape os1(cs);

  Octagonal_Shape<mpq_class> os(os1);

  Octagonal_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(os, known_result));

  print_constraints(os, "*** bds ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(direct_copy_construction_preserves_octagonal_constraints);
  DO_TEST(copy_initialization_preserves_octagonal_constraints);
  DO_TEST(assignment_replaces_the_previous_space_dimension);
  DO_TEST(rational_conversion_preserves_octagonal_constraints);
END_MAIN
