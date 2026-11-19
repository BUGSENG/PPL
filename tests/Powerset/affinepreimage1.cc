/* Test Pointset_Powerset<PH>::affine_preimage(),
        Pointset_Powerset<PH>::generalized_affine_preimage(),
        Pointset_Powerset<PH>::bounded_affine_preimage().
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

// Powerset of C polyhedra: affine_preimage().
/*!
 * @verifies PPL-SPEC-001414
 */
bool
affine_preimage_distributes_over_disjuncts() {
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

  c_ps.affine_preimage(x, x + y);

  ph.affine_preimage(x, x + y);
  ph1.affine_preimage(x, x + y);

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

// Powerset of polyhedra: generalized_affine_preimage(
//                          const Linear_Expression&,
//                          Relation_Symbol relsym,
//                          const Linear_Expression&).
/*!
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001419
 */
bool
expression_generalized_preimage_distributes_over_disjuncts() {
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

  c_ps.generalized_affine_preimage(2*y, LESS_OR_EQUAL, 4*y);

  ph.generalized_affine_preimage(2*y, LESS_OR_EQUAL, 4*y);
  ph1.generalized_affine_preimage(2*y, LESS_OR_EQUAL, 4*y);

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

// Powerset of polyhedra: bounded_affine_preimage(
//                          Variable,
//                          Relation_Symbol relsym,
//                          const Linear_Expression&,
//                          Coefficient_traits::const_reference).
/*!
 * @verifies PPL-SPEC-001418
 */
bool
bounded_affine_preimage_distributes_over_disjuncts() {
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

  c_ps.bounded_affine_preimage(y, x, 2*y, 5);

  ph.bounded_affine_preimage(y, x, 2*y, 5);
  ph1.bounded_affine_preimage(y, x, 2*y, 5);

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


/* @verifies PPL-SPEC-001414 */
template <typename PH>
Pointset_Powerset<PH> powerset_preimage_literal_post() {
  const Variable A(0), B(1), C(2);
  PH first(3), second(3);
  first.add_constraint(A >= 0); first.add_constraint(A <= 2);
  first.add_constraint(B >= 1); first.add_constraint(B <= 3);
  first.add_constraint(C == 4);
  second.add_constraint(A >= -4); second.add_constraint(A <= -2);
  second.add_constraint(B >= -3); second.add_constraint(B <= -1);
  second.add_constraint(C == -5);
  Pointset_Powerset<PH> post(3, EMPTY);
  post.add_disjunct(first); post.add_disjunct(second);
  return post;
}

/* @verifies PPL-SPEC-001414 */
template <typename PH>
Pointset_Powerset<PH>
powerset_preimage_literal_result(Relation_Symbol relation, bool negative) {
  const Variable A(0), B(1), C(2);
  PH first(3), second(3);
  first.add_constraint(B >= 1); first.add_constraint(B <= 3);
  first.add_constraint(C == 4);
  second.add_constraint(B >= -3); second.add_constraint(B <= -1);
  second.add_constraint(C == -5);
  // RHS is (A-2B-3)/2 for -2, or (2B-A+3)/2 for +2.
  // An existential post-A witness is determined by the lower/upper post bound.
  if (negative) {
    if (relation == LESS_OR_EQUAL || relation == EQUAL) {
      first.add_constraint(A >= 2*B+3); second.add_constraint(A >= 2*B-5);
    }
    if (relation == GREATER_OR_EQUAL || relation == EQUAL) {
      first.add_constraint(A <= 2*B+7); second.add_constraint(A <= 2*B-1);
    }
  }
  else {
    if (relation == LESS_OR_EQUAL || relation == EQUAL) {
      first.add_constraint(A <= 2*B+3); second.add_constraint(A <= 2*B+11);
    }
    if (relation == GREATER_OR_EQUAL || relation == EQUAL) {
      first.add_constraint(A >= 2*B-1); second.add_constraint(A >= 2*B+7);
    }
  }
  Pointset_Powerset<PH> expected(3, EMPTY);
  expected.add_disjunct(first); expected.add_disjunct(second);
  return expected;
}

/* @verifies PPL-SPEC-001414 */
template <typename PH>
bool powerset_preimage_relations(bool negative, bool equality_only) {
  const Variable A(0), B(1);
  const auto post = powerset_preimage_literal_post<PH>();
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL}) {
    if ((relation == EQUAL) != equality_only) continue;
    auto actual(post);
    actual.generalized_affine_preimage(A, relation, 2*B-A+3, negative ? -2 : 2);
    if (actual != powerset_preimage_literal_result<PH>(relation, negative)
        || !actual.OK() || post != powerset_preimage_literal_post<PH>()) return false;
  }
  return true;
}
/*!
  \brief Check powerset negative denominator preimages use existential post
  endpoints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001414
*/
bool powerset_negative_denominator_preimages_use_existential_post_endpoints() {
  return powerset_preimage_relations<C_Polyhedron>(true, false)
    && powerset_preimage_relations<NNC_Polyhedron>(true, false);
}
/*!
  \brief Check powerset positive denominator preimages reverse literal
  halfspaces.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001414
*/
bool powerset_positive_denominator_preimages_reverse_literal_halfspaces() {
  return powerset_preimage_relations<C_Polyhedron>(false, false)
    && powerset_preimage_relations<NNC_Polyhedron>(false, false);
}
/*!
  \brief Check powerset equality preimages keep disjunctive literal bands.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001414
*/
bool powerset_equality_preimages_keep_disjunctive_literal_bands() {
  return powerset_preimage_relations<C_Polyhedron>(true, true)
    && powerset_preimage_relations<NNC_Polyhedron>(true, true)
    && powerset_preimage_relations<C_Polyhedron>(false, true)
    && powerset_preimage_relations<NNC_Polyhedron>(false, true);
}
/*!
  \brief Check powerset strict preimages distinguish relation and post
  endpoint openness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001414
*/
bool powerset_strict_preimages_distinguish_relation_and_post_endpoint_openness() {
  const Variable A(0), B(1), C(2);
  for (bool open_endpoint : {false, true}) {
    NNC_Polyhedron piece(3);
    piece.add_constraint(open_endpoint ? A > 0 : A >= 0);
    piece.add_constraint(A <= 2); piece.add_constraint(B >= 1);
    piece.add_constraint(B <= 3); piece.add_constraint(C == 4);
    Pointset_Powerset<NNC_Polyhedron> post(3, EMPTY); post.add_disjunct(piece);
    for (Relation_Symbol relation : {LESS_OR_EQUAL, LESS_THAN}) {
      auto actual(post);
      actual.generalized_affine_preimage(A, relation, 2*B-A+3, -2);
      NNC_Polyhedron expected_piece(3);
      expected_piece.add_constraint(B >= 1); expected_piece.add_constraint(B <= 3);
      expected_piece.add_constraint(C == 4);
      expected_piece.add_constraint(open_endpoint || relation == LESS_THAN
                                    ? A > 2*B+3 : A >= 2*B+3);
      Pointset_Powerset<NNC_Polyhedron> expected(3, EMPTY);
      expected.add_disjunct(expected_piece);
      if (actual != expected || !actual.OK()) return false;
    }
    if (post.begin()->pointset() != piece) return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(affine_preimage_distributes_over_disjuncts);
  DO_TEST(expression_generalized_preimage_distributes_over_disjuncts);
  DO_TEST(bounded_affine_preimage_distributes_over_disjuncts);
  DO_TEST(powerset_negative_denominator_preimages_use_existential_post_endpoints);
  DO_TEST(powerset_positive_denominator_preimages_reverse_literal_halfspaces);
  DO_TEST(powerset_equality_preimages_keep_disjunctive_literal_bands);
  DO_TEST(powerset_strict_preimages_distinguish_relation_and_post_endpoint_openness);
END_MAIN
