/* Test Pointset_Powerset<PH>::affine_image(),
        Pointset_Powerset<PH>::generalized_affine_image(),
        Pointset_Powerset<PH>::bounded_affine_image().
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

// Powerset of polyhedra: affine_image().
/*!
 * @verifies PPL-SPEC-001413
 */
bool
affine_image_distributes_over_closed_disjuncts() {
  Variable x(0);
  Variable y(1);
  Pointset_Powerset<C_Polyhedron> c_ps(2, EMPTY);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 2);
  C_Polyhedron ph(2);
  ph.add_constraints(cs);
  c_ps.add_disjunct(ph);

  Constraint_System cs1;
  cs1.insert(y >= 3);
  cs1.insert(y <= 5);
  C_Polyhedron ph1(2);
  ph1.add_constraints(cs1);
  c_ps.add_disjunct(ph1);

  c_ps.affine_image(x, x + y);

  ph.affine_image(x, x + y);
  ph1.affine_image(x, x + y);

  Pointset_Powerset<C_Polyhedron>::const_iterator i = c_ps.begin();
  C_Polyhedron phi = i->pointset();
  i++;
  C_Polyhedron phi1 = i->pointset();

  bool ok = phi.OK() && phi == ph;

  print_constraints(ph, "*** ph ***");
  print_constraints(phi, "*** phi ***");

  bool ok1 = phi1.OK() && phi1 == ph1;

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(phi1, "*** phi1 ***");

  return ok && ok1;
}

// Powerset of boxes: affine_image() and intersection_assign().
/*!
 * @verifies PPL-SPEC-001413
 */
bool
affine_image_then_box_intersection_matches_literal_interval() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<TBox> ps1(1, EMPTY);

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x <= 1);
  ps1.add_disjunct(TBox(cs));

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x < 1);
  ps1.add_disjunct(TBox(cs));

  Pointset_Powerset<TBox> ps2(ps1);
  ps2.affine_image(x, 2*x+1, 2);

  print_constraints(ps1, "*** ps1 ***");
  print_constraints(ps2, "*** ps2 ***");

  ps1.intersection_assign(ps2);

  Pointset_Powerset<TBox> known_result(1, EMPTY);
  TBox box(1);
  box.add_constraint(2*x >= 1);
  box.add_constraint(2*x <= 2);
  known_result.add_disjunct(box);

  bool ok = (ps1 == known_result);

  print_constraints(ps1, "*** ps1.intersect_assign(ps2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

// Powerset of Boxes: affine_image().
/*!
 * @verifies PPL-SPEC-001413
 */
bool
correlated_box_affine_image_remains_consistent() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Pointset_Powerset<TBox> ps(3, EMPTY);
  for (int i = -10; i <= 9; ++i) {
    TBox pps_box(3, UNIVERSE);
    pps_box.add_constraint(i <= x);
    pps_box.add_constraint(x <= i+1);
    const TBox::interval_type& ix = pps_box.get_interval(x);
    TBox::interval_type iy = ix*ix;
    pps_box.set_interval(y, iy);
    ps.add_disjunct(pps_box);
  }

  print_constraints(ps, "*** ps ***");

  ps.affine_image(z, y+2*x+1, 2);

  print_constraints(ps, "*** ps ***");

  return ps.OK();
}

// Powerset of polyhedra: generalized_affine_image(
//                          const Linear_Expression&,
//                          Relation_Symbol relsym,
//                          const Linear_Expression&).
/*!
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001419
 */
bool
expression_generalized_image_distributes_over_disjuncts() {
  Variable x(0);
  Variable y(1);
  Pointset_Powerset<C_Polyhedron> c_ps(2, EMPTY);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 2);
  C_Polyhedron ph(2);
  ph.add_constraints(cs);
  c_ps.add_disjunct(ph);

  Constraint_System cs1;
  cs1.insert(y >= 3);
  cs1.insert(y <= 5);
  C_Polyhedron ph1(2);
  ph1.add_constraints(cs1);
  c_ps.add_disjunct(ph1);

  c_ps.generalized_affine_image(x - y, GREATER_OR_EQUAL, Linear_Expression(3));

  ph.generalized_affine_image(x - y, GREATER_OR_EQUAL, Linear_Expression(3));
  ph1.generalized_affine_image(x - y, GREATER_OR_EQUAL, Linear_Expression(3));

  Pointset_Powerset<C_Polyhedron>::const_iterator i = c_ps.begin();
  C_Polyhedron phi = i->pointset();
  i++;
  C_Polyhedron phi1 = i->pointset();

  bool ok = phi.OK() && phi == ph;

  print_constraints(ph, "*** ph ***");
  print_constraints(phi, "*** phi ***");

  bool ok1 = phi1.OK() && phi1 == ph1;

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(phi1, "*** phi1 ***");

  return ok && ok1;
}

// Powerset of polyhedra: bounded_affine_image(
//                          Variable,
//                          Relation_Symbol relsym,
//                          const Linear_Expression&,
//                          Coefficient_traits::const_reference)..
/*!
 * @verifies PPL-SPEC-001417
 */
bool
bounded_affine_image_distributes_over_disjuncts() {
  Variable x(0);
  Variable y(1);
  Pointset_Powerset<C_Polyhedron> c_ps(2, EMPTY);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 2);
  C_Polyhedron ph(2);
  ph.add_constraints(cs);
  c_ps.add_disjunct(ph);

  Constraint_System cs1;
  cs1.insert(y >= 3);
  cs1.insert(y <= 5);
  C_Polyhedron ph1(2);
  ph1.add_constraints(cs1);
  c_ps.add_disjunct(ph1);

  c_ps.bounded_affine_image(y, Linear_Expression(0), 2*y, 5);

  ph.bounded_affine_image(y, Linear_Expression(0), 2*y, 5);
  ph1.bounded_affine_image(y, Linear_Expression(0), 2*y, 5);

  Pointset_Powerset<C_Polyhedron>::const_iterator i = c_ps.begin();
  C_Polyhedron phi = i->pointset();
  i++;
  C_Polyhedron phi1 = i->pointset();

  bool ok = phi.OK() && phi == ph;

  print_constraints(ph, "*** ph ***");
  print_constraints(phi, "*** phi ***");

  bool ok1 = phi1.OK() && phi1 == ph1;

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(phi1, "*** phi1 ***");

  return ok && ok1;
}


// Each disjunct has its own old-A affine graph and its own fixed C fiber.
/* @verifies PPL-SPEC-001413 */
template <typename PH>
Pointset_Powerset<PH> powerset_image_literal_input() {
  const Variable A(0), B(1), C(2);
  PH first(3), second(3);
  first.add_constraint(A == B + 1);
  first.add_constraint(B >= 0); first.add_constraint(B <= 2);
  first.add_constraint(C == 4);
  second.add_constraint(A == B - 2);
  second.add_constraint(B >= -3); second.add_constraint(B <= -1);
  second.add_constraint(C == -5);
  Pointset_Powerset<PH> result(3, EMPTY);
  result.add_disjunct(first); result.add_disjunct(second);
  return result;
}

/* @verifies PPL-SPEC-001413 */
template <typename PH>
Pointset_Powerset<PH>
powerset_image_literal_result(Relation_Symbol relation, bool negative) {
  const Variable A(0), B(1), C(2);
  PH first(3), second(3);
  first.add_constraint(B >= 0); first.add_constraint(B <= 2);
  first.add_constraint(C == 4);
  second.add_constraint(B >= -3); second.add_constraint(B <= -1);
  second.add_constraint(C == -5);
  // With denominator -2 the RHS becomes -B/2-1 or -B/2-5/2.
  // With denominator +2 it becomes B/2+1 or B/2+5/2.
  const Linear_Expression lhs = negative ? 2*A+B : 2*A-B;
  const int first_rhs = negative ? -2 : 2;
  const int second_rhs = negative ? -5 : 5;
  switch (relation) {
  case LESS_OR_EQUAL:
    first.add_constraint(lhs <= first_rhs); second.add_constraint(lhs <= second_rhs); break;
  case GREATER_OR_EQUAL:
    first.add_constraint(lhs >= first_rhs); second.add_constraint(lhs >= second_rhs); break;
  case LESS_THAN:
    first.add_constraint(lhs < first_rhs); second.add_constraint(lhs < second_rhs); break;
  case GREATER_THAN:
    first.add_constraint(lhs > first_rhs); second.add_constraint(lhs > second_rhs); break;
  case EQUAL:
    first.add_constraint(lhs == first_rhs); second.add_constraint(lhs == second_rhs); break;
  default: return Pointset_Powerset<PH>(3, EMPTY);
  }
  Pointset_Powerset<PH> expected(3, EMPTY);
  expected.add_disjunct(first); expected.add_disjunct(second);
  return expected;
}

/* @verifies PPL-SPEC-001413 */
template <typename PH>
bool powerset_image_relations(bool negative) {
  const Variable A(0), B(1);
  const Pointset_Powerset<PH> input = powerset_image_literal_input<PH>();
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL}) {
    Pointset_Powerset<PH> actual(input);
    actual.generalized_affine_image(A, relation, 2*B-A+3, negative ? -2 : 2);
    if (actual != powerset_image_literal_result<PH>(relation, negative)
        || !actual.OK() || input != powerset_image_literal_input<PH>()) return false;
  }
  return true;
}

/*!
  \brief Check powerset negative denominator images preserve separated
  literal fibers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001413
*/
bool powerset_negative_denominator_images_preserve_separated_literal_fibers() {
  return powerset_image_relations<C_Polyhedron>(true)
    && powerset_image_relations<NNC_Polyhedron>(true);
}
/*!
  \brief Check powerset positive denominator images transfer old graph
  relations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001413
*/
bool powerset_positive_denominator_images_transfer_old_graph_relations() {
  return powerset_image_relations<C_Polyhedron>(false)
    && powerset_image_relations<NNC_Polyhedron>(false);
}
/*!
  \brief Check powerset strict images preserve open boundary and denominator
  sign.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001413
*/
bool powerset_strict_images_preserve_open_boundary_and_denominator_sign() {
  const Variable A(0), B(1);
  const auto input = powerset_image_literal_input<NNC_Polyhedron>();
  for (bool negative : {false, true})
    for (Relation_Symbol relation : {LESS_THAN, GREATER_THAN}) {
      auto actual(input);
      actual.generalized_affine_image(A, relation, 2*B-A+3, negative ? -2 : 2);
      if (actual != powerset_image_literal_result<NNC_Polyhedron>(relation, negative)
          || !actual.OK()) return false;
    }
  return input == powerset_image_literal_input<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001413 */
template <typename PH>
bool powerset_image_degenerate_histories() {
  const Variable A(0), B(1);
  Pointset_Powerset<PH> empty(3, EMPTY), universe(3, UNIVERSE);
  empty.generalized_affine_image(A, LESS_OR_EQUAL, 2*B-A+3, -2);
  // The old assigned coordinate is free, so every new A has an old witness.
  universe.generalized_affine_image(A, EQUAL, 2*B-A+3, -2);
  if (empty != Pointset_Powerset<PH>(3, EMPTY)
      || universe != Pointset_Powerset<PH>(3, UNIVERSE)) return false;
  auto actual = powerset_image_literal_input<PH>();
  actual.generalized_affine_image(A, EQUAL, 2*B-A+3, -2);
  const auto snapshot(actual);
  actual.generalized_affine_image(A, EQUAL, -A);
  actual.generalized_affine_image(A, EQUAL, -A);
  return actual == snapshot && snapshot == powerset_image_literal_result<PH>(EQUAL, true)
    && empty.OK() && universe.OK() && actual.OK();
}
/*!
  \brief Check powerset image empty universe and owned reflection histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001413
*/
bool powerset_image_empty_universe_and_owned_reflection_histories() {
  return powerset_image_degenerate_histories<C_Polyhedron>()
    && powerset_image_degenerate_histories<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(affine_image_distributes_over_closed_disjuncts);
  DO_TEST(affine_image_then_box_intersection_matches_literal_interval);
  DO_TEST(correlated_box_affine_image_remains_consistent);
  DO_TEST(expression_generalized_image_distributes_over_disjuncts);
  DO_TEST(bounded_affine_image_distributes_over_disjuncts);
  DO_TEST(powerset_negative_denominator_images_preserve_separated_literal_fibers);
  DO_TEST(powerset_positive_denominator_images_transfer_old_graph_relations);
  DO_TEST(powerset_strict_images_preserve_open_boundary_and_denominator_sign);
  DO_TEST(powerset_image_empty_universe_and_owned_reflection_histories);
END_MAIN
