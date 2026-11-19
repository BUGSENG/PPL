/* Test Box::constraints().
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

/*! @verifies PPL-SPEC-001031 */
bool
roundtrip_zero_dimensional_empty_constraints() {
  TBox box1(0, EMPTY);

  Rational_Box known_result(box1);

  Constraint_System cs = box1.constraints();
  TBox box2(cs);

  bool ok = check_result(box2, known_result);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001031 */
bool
roundtrip_zero_dimensional_universe_constraints() {
  TBox box1(0, UNIVERSE);

  Rational_Box known_result(box1);

  Constraint_System cs = box1.constraints();
  TBox box2(cs);

  bool ok = check_result(box2, known_result);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001031 */
bool
roundtrip_coordinate_bounds_after_containment_query() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box1(3);
  box1.add_constraint(A >= 0);
  box1.add_constraint(B >= 0);

  Rational_Box known_result(box1);

  box1.contains(box1);

  Constraint_System cs = box1.constraints();
  TBox box2(cs);

  bool ok = check_result(box2, known_result);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001031 */
bool
roundtrip_coordinate_bounds_without_prior_query() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box1(3);
  box1.add_constraint(A >= 0);
  box1.add_constraint(B >= 0);

  Constraint_System cs = box1.constraints();
  TBox box2(cs);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");
  print_constraints(cs, "*** cs ***");

  Rational_Box known_result(box1);

  bool ok = check_result(box2, known_result);

  return ok;
}

/*!
  \brief Check constraint-built boxes preserve dimensions for constant
    contradictions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
*/
bool
inconsistent_constant_equality_constructs_empty_box() {
  Variable A(0);

  Constraint_System cs(Linear_Expression(0) == -1);

  print_constraints(cs, "*** cs ***");

  TBox box(cs);

  Rational_Box known_result(0, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief Check constraint-built boxes preserve dimensions for constant
    contradictions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
*/
bool
constant_contradiction_preserves_system_dimension() {
  Variable A(0);

  Constraint_System cs(Linear_Expression(0) == -1);
  cs.insert(A >= 0);

  print_constraints(cs, "*** cs ***");

  TBox box(cs);

  Rational_Box known_result(1, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_zero_dimensional_empty_constraints);
  DO_TEST(roundtrip_zero_dimensional_universe_constraints);
  DO_TEST(roundtrip_coordinate_bounds_after_containment_query);
  DO_TEST(roundtrip_coordinate_bounds_without_prior_query);
  DO_TEST(inconsistent_constant_equality_constructs_empty_box);
  DO_TEST(constant_contradiction_preserves_system_dimension);
END_MAIN
