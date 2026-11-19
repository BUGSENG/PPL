/* Test BD_Shape copy construct, construction from other
   BD shapes and assignment.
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
  \brief Check copy construct constraint shape.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
*/
bool
copy_construct_constraint_shape() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TBD_Shape bds1(cs);

  TBD_Shape bds(bds1);

  BD_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*!
  \brief Check copy initialize constraint shape.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
*/
bool
copy_initialize_constraint_shape() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TBD_Shape bds1(cs);

  TBD_Shape bds = bds1;

  BD_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*!
  \brief Check assignment resizes constraint shape.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
*/
bool
assignment_resizes_constraint_shape() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TBD_Shape bds1(cs);

  TBD_Shape bds(1);
  bds = bds1;

  BD_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*!
  \brief Check convert coefficient type preserves constraints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
*/
bool
convert_coefficient_type_preserves_constraints() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TBD_Shape bds1(cs);

  BD_Shape<mpq_class> bds(bds1);

  BD_Shape<mpq_class> known_result(cs);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*!
  \brief Check rational to integer conversion preserves emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
*/
bool
rational_to_integer_conversion_preserves_emptiness() {
  Variable A(0);

  BD_Shape<mpq_class> bds_q(1, UNIVERSE);
  bds_q.refine_with_constraint(3*A <= 1);
  bds_q.refine_with_constraint(3*A >= 2);

  print_constraints(bds_q, "*** bds_q ***");

  BD_Shape<mpz_class> bds_z(bds_q);

  BD_Shape<mpz_class> known_result(bds_q.space_dimension(), EMPTY);

  bool ok = (check_result(bds_z, known_result));

  print_constraints(bds_z, "*** bds_z ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_construct_constraint_shape);
  DO_TEST(copy_initialize_constraint_shape);
  DO_TEST(assignment_resizes_constraint_shape);
  DO_TEST(convert_coefficient_type_preserves_constraints);
  DO_TEST(rational_to_integer_conversion_preserves_emptiness);
END_MAIN
