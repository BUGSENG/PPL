/* Test Polyhedron::generalized_affine_preimage().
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
#include <initializer_list>

namespace {

/*!
 * @verifies PPL-SPEC-001349
 */
bool
strict_self_referential_preimage_matches_projection() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A + B));
  ph.add_generator(closure_point(2*A));
  ph.add_generator(closure_point(2*A + 2*B));
  ph.add_generator(closure_point(3*A + B));

  print_constraints(ph, "*** ph ***");

  // A longer way of computing the generalized affine preimage below.
  NNC_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  Variable C(2);
  known_result.add_constraint(B < C+2);
  Variables_Set vset;
  vset.insert(B);
  known_result.remove_space_dimensions(vset);

  ph.generalized_affine_preimage(B, LESS_THAN, B+2);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage(B, LESS_THAN, B+2) ***");

  return ok;
}

// Build the relation in separate old/new coordinates. No affine image or
// preimage operation is used by the oracle.
/*!
  @verifies PPL-SPEC-001351
*/
template <typename Expression>
Linear_Expression
shift_expression(const Expression& expression, dimension_type offset) {
  Linear_Expression shifted(expression.inhomogeneous_term());
  for (dimension_type i = 0; i < expression.space_dimension(); ++i)
    shifted += expression.coefficient(Variable(i))*Variable(offset + i);
  return shifted;
}

/*!
  @verifies PPL-SPEC-001351
*/
void
add_relation(NNC_Polyhedron& relation, const Linear_Expression& lhs,
             Relation_Symbol symbol, const Linear_Expression& rhs) {
  switch (symbol) {
  case LESS_THAN: relation.add_constraint(lhs < rhs); break;
  case LESS_OR_EQUAL: relation.add_constraint(lhs <= rhs); break;
  case EQUAL: relation.add_constraint(lhs == rhs); break;
  case GREATER_OR_EQUAL: relation.add_constraint(lhs >= rhs); break;
  case GREATER_THAN: relation.add_constraint(lhs > rhs); break;
  case NOT_EQUAL: throw std::invalid_argument("nonconvex oracle relation");
  }
}

/*!
 * @verifies PPL-SPEC-001351
 */
template <typename PH>
bool
check_expression_preimage(const PH& post, const Linear_Expression& lhs,
                          Relation_Symbol symbol,
                          const Linear_Expression& rhs,
                          const NNC_Polyhedron* expected = nullptr) {
  const dimension_type dim = post.space_dimension();
  // Copy before querying constraints, so pending input constraints remain
  // pending in the implementation under test.
  PH actual(post);
  NNC_Polyhedron relation(2*dim);
  const Constraint_System cs = post.constraints();
  for (const auto& constraint : cs) {
    const Linear_Expression shifted
      = shift_expression(constraint, dim);
    if (constraint.is_equality())
      relation.add_constraint(shifted == 0);
    else if (constraint.is_strict_inequality())
      relation.add_constraint(shifted > 0);
    else
      relation.add_constraint(shifted >= 0);
  }
  for (dimension_type i = 0; i < dim; ++i) {
    if (lhs.coefficient(Variable(i)) == 0)
      relation.add_constraint(Variable(i) == Variable(dim + i));
  }
  add_relation(relation, shift_expression(lhs, dim), symbol, rhs);
  relation.remove_higher_space_dimensions(dim);

  actual.generalized_affine_preimage(lhs, symbol, rhs);
  const bool oracle_ok = expected == nullptr || relation == *expected;
  const bool ok = oracle_ok && actual.space_dimension() == dim
    && NNC_Polyhedron(actual) == relation && actual.OK();
  nout << "expression preimage: relation " << static_cast<int>(symbol)
       << ", dimension " << dim << ": " << ok << "\n";
  if (!ok) {
    print_constraints(post, "*** postcondition ***");
    print_constraints(actual, "*** actual preimage ***");
    print_constraints(relation, "*** relation/projection preimage ***");
    if (expected != nullptr)
      print_constraints(*expected, "*** handwritten expected preimage ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001351
*/
template <typename PH>
bool
multi_variable_preimages(bool nnc) {
  const Variable A(0), B(1), C(2), D(3);
  PH post(4);
  post.add_constraint(A >= 0);
  post.add_constraint(A <= 2);
  post.add_constraint(C >= 0);
  post.add_constraint(C <= 1);
  post.add_constraint(B >= 1);
  post.add_constraint(B <= 4);
  post.add_constraint(D == A + C);
  if (nnc)
    post.add_constraint(A + C < 2);
  // The missing B coefficient and unused final coordinate are deliberate.
  Linear_Expression lhs(2*A - 3*C + 1);
  lhs.set_space_dimension(4);
  for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                GREATER_OR_EQUAL, GREATER_THAN}) {
    if (!nnc && (symbol == LESS_THAN || symbol == GREATER_THAN))
      continue;
    for (bool overlap : {false, true}) {
      const Linear_Expression rhs
        = overlap ? -A + 2*B + 3*C - 2 : -2*B + 3;
      // For fixed D=A'+C', A' ranges from max(0,D-1) to min(2,D).
      // Thus 2A'-3C'+1 ranges from max(1-3D,2D-4) to
      // min(1+2D,11-3D), with both endpoints attained.
      NNC_Polyhedron expected(4);
      expected.add_constraint(B >= 1);
      expected.add_constraint(B <= 4);
      expected.add_constraint(D >= 0);
      expected.add_constraint(D <= 3);
      if (nnc) expected.add_constraint(D < 2);
      if (symbol == EQUAL || symbol == LESS_THAN || symbol == LESS_OR_EQUAL) {
        const Relation_Symbol lower
          = symbol == LESS_THAN ? GREATER_THAN : GREATER_OR_EQUAL;
        add_relation(expected, rhs, lower, 1 - 3*D);
        add_relation(expected, rhs, lower, 2*D - 4);
      }
      if (symbol == EQUAL || symbol == GREATER_THAN
          || symbol == GREATER_OR_EQUAL) {
        const Relation_Symbol upper
          = symbol == GREATER_THAN ? LESS_THAN : LESS_OR_EQUAL;
        add_relation(expected, rhs, upper, 1 + 2*D);
        add_relation(expected, rhs, upper, 11 - 3*D);
      }
      PH actual(post);
      actual.generalized_affine_preimage(lhs, symbol, rhs);
      if (!actual.OK() || actual.space_dimension() != 4
          || NNC_Polyhedron(actual) != expected) {
        print_constraints(actual, "*** multi-variable preimage ***");
        print_constraints(expected, "*** literal endpoint oracle ***");
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001351
*/
bool
multi_variable_preimages_across_topologies() {
  return multi_variable_preimages<C_Polyhedron>(false)
    && multi_variable_preimages<NNC_Polyhedron>(true);
}

/*!
  @verifies PPL-SPEC-001351
*/
template <typename PH>
bool
negative_nonunit_preimages(bool nnc) {
  const Variable A(0), B(1);
  PH post(2);
  if (nnc) {
    post.add_constraint(A > 0);
    post.add_constraint(A < 3);
  }
  else {
    post.add_constraint(A >= 0);
    post.add_constraint(A <= 3);
  }
  post.add_constraint(B == 2);
  // -2*A' + 1 ranges over (-5, 1), or [-5, 1] when closed.
  for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                GREATER_OR_EQUAL, GREATER_THAN}) {
    if (!nnc && (symbol == LESS_THAN || symbol == GREATER_THAN))
      continue;
    NNC_Polyhedron expected(2);
    expected.add_constraint(B == 2);
    if (symbol == EQUAL || symbol == LESS_THAN || symbol == LESS_OR_EQUAL)
      expected.add_constraint(nnc ? A > -1 : A >= -1);
    if (symbol == EQUAL || symbol == GREATER_THAN || symbol == GREATER_OR_EQUAL)
      expected.add_constraint(nnc ? A < 1 : A <= 1);
    if (!check_expression_preimage(post, -2*A + 1, symbol, 3*A - 2,
                                   &expected))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001351
*/
bool
negative_nonunit_expression_preimages() {
  return negative_nonunit_preimages<C_Polyhedron>(false)
    && negative_nonunit_preimages<NNC_Polyhedron>(true);
}

/*!
  @verifies PPL-SPEC-001351
*/
bool
constant_guard_preimages_include_zero_dimensions() {
  const Variable A(0), B(1);
  NNC_Polyhedron post(2);
  post.add_constraint(A > 0);
  post.add_constraint(A < 4);
  post.add_constraint(B == 1);
  Linear_Expression constant(1);
  constant.set_space_dimension(2);
  NNC_Polyhedron expected(post);
  expected.add_constraint(A >= 2);
  if (!check_expression_preimage(post, constant, LESS_OR_EQUAL, A - B,
                                 &expected))
    return false;
  // Zero-dimensional guards can keep the single point or eliminate it.
  for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                GREATER_OR_EQUAL, GREATER_THAN}) {
    NNC_Polyhedron zero(0);
    NNC_Polyhedron expected_zero(0,
      (symbol == LESS_OR_EQUAL || symbol == EQUAL || symbol == GREATER_OR_EQUAL)
        ? UNIVERSE : EMPTY);
    if (!check_expression_preimage(zero, Linear_Expression(2), symbol,
                                   Linear_Expression(2), &expected_zero))
      return false;
  }
  C_Polyhedron zero(0);
  NNC_Polyhedron empty_zero(0, EMPTY);
  return check_expression_preimage(zero, Linear_Expression(2), EQUAL,
                                   Linear_Expression(3), &empty_zero);
}

/*!
  @verifies PPL-SPEC-001351
*/
bool
empty_and_contradictory_expression_preimages() {
  const Variable A(0), B(1), C(2);
  for (bool overlap : {false, true}) {
    const Linear_Expression lhs(A + B);
    const Linear_Expression rhs = overlap ? A + C : Linear_Expression(C);
    NNC_Polyhedron empty(3, EMPTY);
    if (!check_expression_preimage(empty, lhs, EQUAL, rhs))
      return false;
    NNC_Polyhedron latent_empty(3);
    latent_empty.add_constraint(A + B >= 2);
    latent_empty.add_constraint(A + B <= 1);
    if (!check_expression_preimage(latent_empty, lhs, EQUAL, rhs))
      return false;
  }
  // Disjoint variables: the relation itself contradicts a nonempty target.
  C_Polyhedron post(3);
  post.add_constraint(A + B >= 2);
  post.add_constraint(C <= 1);
  NNC_Polyhedron expected(3, EMPTY);
  return check_expression_preimage(post, A + B, LESS_OR_EQUAL,
                                   Linear_Expression(C), &expected);
}

/*!
 * @verifies PPL-SPEC-001351
 */
template <typename PH>
bool
reject_expression_preimage(const PH& post, const Linear_Expression& lhs,
                           Relation_Symbol symbol,
                           const Linear_Expression& rhs) {
  PH actual(post);
  try {
    actual.generalized_affine_preimage(lhs, symbol, rhs);
  }
  catch (const std::invalid_argument&) {
    nout << "rejected expression preimage\n";
    return actual == post && actual.space_dimension() == post.space_dimension()
      && actual.OK();
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001351
*/
bool
reject_expression_preimage_dimension_and_relation_mismatches() {
  const Variable A(0), B(1);
  C_Polyhedron closed(1);
  closed.add_constraint(A >= 0);
  NNC_Polyhedron nnc(closed);
  for (Relation_Symbol symbol : {LESS_THAN, GREATER_THAN}) {
    if (!reject_expression_preimage(closed, Linear_Expression(A), symbol,
                                   A + 1))
      return false;
  }
  for (bool left : {false, true}) {
    const Linear_Expression lhs(left ? B : A);
    const Linear_Expression rhs(left ? A : B);
    if (!reject_expression_preimage(closed, lhs, EQUAL, rhs)
        || !reject_expression_preimage(nnc, lhs, EQUAL, rhs))
      return false;
  }
  return reject_expression_preimage(closed, Linear_Expression(A), NOT_EQUAL,
                                    A + 1)
    && reject_expression_preimage(nnc, Linear_Expression(A), NOT_EQUAL, A + 1);
}


// Existentially choose a post-state lhs value from its literal interval.
// The pre-state rhs must exceed the lower endpoint for <=, or lie below
// the upper endpoint for >=. Equality uses both endpoint conditions.
/*!
  @verifies PPL-SPEC-001351
*/
void
matrix_preimage_range(NNC_Polyhedron& expected,
                      const Linear_Expression& rhs, Relation_Symbol relation,
                      int lower, int upper, bool lower_open, bool upper_open) {
  if (relation == EQUAL || relation == LESS_OR_EQUAL || relation == LESS_THAN) {
    if (lower_open || relation == LESS_THAN)
      expected.add_constraint(rhs > lower);
    else expected.add_constraint(rhs >= lower);
  }
  if (relation == EQUAL || relation == GREATER_OR_EQUAL
      || relation == GREATER_THAN) {
    if (upper_open || relation == GREATER_THAN)
      expected.add_constraint(rhs < upper);
    else expected.add_constraint(rhs <= upper);
  }
}

/*!
  @verifies PPL-SPEC-001351
*/
template <typename PH>
void
matrix_preimage_cache(PH& input, int cache) {
  if (cache == 1) {
    PH generated(input.minimized_generators());
    input = generated;
  }
  else if (cache == 2) {
    input.minimized_constraints();
    input.minimized_generators();
  }
}

/*!
 * @verifies PPL-SPEC-001351
 */
template <typename PH>
bool
matrix_rectangle_preimage(int p, int q, int k, unsigned ends,
                          Relation_Symbol relation) {
  const Variable A(0), B(1), C(2);
  PH actual(3);
  actual.add_constraint(A >= -1);
  if (ends & 1) actual.add_constraint(A < 2);
  else actual.add_constraint(A <= 2);
  if (ends & 2) actual.add_constraint(B > 0);
  else actual.add_constraint(B >= 0);
  actual.add_constraint(B <= 3);
  actual.add_constraint(C >= 1);
  actual.add_constraint(C <= 2);
  const int lower = (p > 0 ? -p : 2*p) + (q > 0 ? 0 : 3*q);
  const int upper = (p > 0 ? 2*p : -p) + (q > 0 ? 3*q : 0);
  const bool lower_open = (p < 0 && (ends & 1)) || (q > 0 && (ends & 2));
  const bool upper_open = (p > 0 && (ends & 1)) || (q < 0 && (ends & 2));
  NNC_Polyhedron expected(3);
  expected.add_constraint(C >= 1);
  expected.add_constraint(C <= 2);
  matrix_preimage_range(expected, 2*A - B + C + k, relation,
                       lower, upper, lower_open, upper_open);
  actual.generalized_affine_preimage(p*A + q*B, relation, 2*A - B + C + k);
  const bool ok = actual.OK() && actual.space_dimension() == 3
    && NNC_Polyhedron(actual) == expected;
  if (!ok) {
    nout << "rectangle preimage " << p << ',' << q << ',' << k << ','
         << ends << ',' << static_cast<int>(relation) << '\n';
    print_constraints(actual, "*** actual ***");
    print_constraints(expected, "*** literal existential cutoff ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001351
*/
bool
overlapping_signed_preimage_matrix() {
  bool ok = true;
  for (int p : {-2, 3})
    for (int q : {-1, 2})
      for (int k : {-1, 2})
        for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                        GREATER_OR_EQUAL, GREATER_THAN}) {
          for (unsigned ends = 0; ends != 4; ++ends)
            ok = matrix_rectangle_preimage<NNC_Polyhedron>
              (p, q, k, ends, relation) && ok;
          if (relation != LESS_THAN && relation != GREATER_THAN)
            ok = matrix_rectangle_preimage<C_Polyhedron>
              (p, q, k, 0, relation) && ok;
        }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001351
 */
template <typename PH>
bool
matrix_triangle_preimage(unsigned ends, Relation_Symbol relation, int cache) {
  const Variable A(0), B(1), C(2);
  PH actual(3);
  if (ends & 1) actual.add_constraint(A > 0);
  else actual.add_constraint(A >= 0);
  if (ends & 2) actual.add_constraint(B > 0);
  else actual.add_constraint(B >= 0);
  if (ends & 4) actual.add_constraint(2*A + B < 6);
  else actual.add_constraint(2*A + B <= 6);
  actual.add_constraint(C >= 1);
  actual.add_constraint(C <= 2);
  matrix_preimage_cache(actual, cache);
  NNC_Polyhedron expected(3);
  expected.add_constraint(C >= 1);
  expected.add_constraint(C <= 2);
  // 2*A'-B' has infimum -6 at (0,6), supremum 6 at (3,0).
  matrix_preimage_range(expected, -A + 2*B + C - 1, relation, -6, 6,
                       (ends & 1) || (ends & 4),
                       (ends & 2) || (ends & 4));
  actual.generalized_affine_preimage(2*A - B, relation, -A + 2*B + C - 1);
  return actual.OK() && actual.space_dimension() == 3
    && NNC_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001351
*/
bool
triangular_generator_preimage_attainment() {
  bool ok = true;
  for (int cache : {1, 2})
    for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                    GREATER_OR_EQUAL, GREATER_THAN}) {
      for (unsigned ends = 0; ends != 8; ++ends)
        ok = matrix_triangle_preimage<NNC_Polyhedron>(ends, relation, cache)
          && ok;
      if (relation != LESS_THAN && relation != GREATER_THAN)
        ok = matrix_triangle_preimage<C_Polyhedron>(0, relation, cache) && ok;
    }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001351
 */
bool
disjoint_rhs_preimage_cutoff_matrix() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int k : {-8, -1, 5, 9})
    for (bool upper_open : {false, true})
      for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                      GREATER_OR_EQUAL, GREATER_THAN}) {
        NNC_Polyhedron actual(3);
        actual.add_constraint(A >= -1);
        if (upper_open) actual.add_constraint(A < 2);
        else actual.add_constraint(A <= 2);
        actual.add_constraint(B >= 0);
        actual.add_constraint(B <= 3);
        actual.add_constraint(C >= 1);
        actual.add_constraint(C <= 2);
        NNC_Polyhedron expected(3);
        expected.add_constraint(C >= 1);
        expected.add_constraint(C <= 2);
        matrix_preimage_range(expected, -2*C + k, relation,
                             -5, 4, false, upper_open);
        actual.generalized_affine_preimage(2*A - B, relation, -2*C + k);
        ok = actual.OK() && actual.space_dimension() == 3
          && NNC_Polyhedron(actual) == expected && ok;
      }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001351
 */
bool
constant_preimage_guard_matrix() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int k : {-2, 0, 3})
    for (int cache : {0, 1, 2})
      for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                      GREATER_OR_EQUAL, GREATER_THAN}) {
        NNC_Polyhedron actual(3);
        actual.add_constraint(A >= -1);
        actual.add_constraint(A <= 2);
        actual.add_constraint(B >= 0);
        actual.add_constraint(B <= 3);
        actual.add_constraint(C == A + B);
        matrix_preimage_cache(actual, cache);
        NNC_Polyhedron expected(3);
        expected.add_constraint(A >= -1);
        expected.add_constraint(A <= 2);
        expected.add_constraint(B >= 0);
        expected.add_constraint(B <= 3);
        expected.add_constraint(C == A + B);
        // With no overwritten coordinates the guard is k relation 2*A-B.
        add_relation(expected, Linear_Expression(k), relation, 2*A - B);
        Linear_Expression lhs(k);
        lhs.set_space_dimension(3);
        actual.generalized_affine_preimage(lhs, relation, 2*A - B);
        ok = actual.OK() && actual.space_dimension() == 3
          && NNC_Polyhedron(actual) == expected && ok;
      }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001351
 */
bool
pending_empty_preimage_dispatch_matrix() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int route : {0, 1, 2})
    for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                    GREATER_OR_EQUAL, GREATER_THAN}) {
      NNC_Polyhedron actual(3);
      actual.add_constraint(A + B > 1);
      actual.add_constraint(A + B <= 1);
      Linear_Expression lhs(route == 2 ? Linear_Expression(1) : A + B);
      lhs.set_space_dimension(3);
      const Linear_Expression rhs(route == 0 ? A + C : Linear_Expression(C));
      // Keep the incompatible endpoint pair pending until this operation.
      actual.generalized_affine_preimage(lhs, relation, rhs);
      ok = actual.is_empty() && actual.OK()
        && actual.space_dimension() == 3 && ok;
    }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001351
 */
bool
correlated_preimage_pending_cut_histories() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int cache : {0, 1, 2})
    for (bool cut : {false, true})
      for (int k : {-1, 2})
        for (unsigned ends = 0; ends != 4; ++ends)
          for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                          GREATER_OR_EQUAL, GREATER_THAN}) {
            NNC_Polyhedron actual(3);
            if (ends & 1) actual.add_constraint(A > 0);
            else actual.add_constraint(A >= 0);
            actual.add_constraint(A <= 2);
            if (ends & 2) actual.add_constraint(B > 0);
            else actual.add_constraint(B >= 0);
            actual.add_constraint(B <= 3);
            actual.add_constraint(A + B == C);
            actual.add_constraint(C >= 1);
            actual.add_constraint(C <= 2);
            matrix_preimage_cache(actual, cache);
            if (cut) actual.add_constraint(2*C == 3);
            NNC_Polyhedron expected(3);
            expected.add_constraint(C >= 1);
            expected.add_constraint(C <= 2);
            if (cut) expected.add_constraint(2*C == 3);
            // On each C-slice, 2*A'-B'=3*A'-C ranges from -C to 2*C.
            const Linear_Expression rhs(A + B + k);
            if (relation == EQUAL || relation == LESS_OR_EQUAL
                || relation == LESS_THAN) {
              if ((ends & 1) || relation == LESS_THAN)
                expected.add_constraint(rhs > -C);
              else expected.add_constraint(rhs >= -C);
            }
            if (relation == EQUAL || relation == GREATER_OR_EQUAL
                || relation == GREATER_THAN) {
              if ((ends & 2) || relation == GREATER_THAN)
                expected.add_constraint(rhs < 2*C);
              else expected.add_constraint(rhs <= 2*C);
            }
            actual.generalized_affine_preimage(2*A - B, relation, rhs);
            ok = actual.OK() && actual.space_dimension() == 3
              && NNC_Polyhedron(actual) == expected && ok;
          }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(strict_self_referential_preimage_matches_projection);
  DO_TEST(multi_variable_preimages_across_topologies);
  DO_TEST(negative_nonunit_expression_preimages);
  DO_TEST(constant_guard_preimages_include_zero_dimensions);
  DO_TEST(empty_and_contradictory_expression_preimages);
  DO_TEST(reject_expression_preimage_dimension_and_relation_mismatches);
  DO_TEST(overlapping_signed_preimage_matrix);
  DO_TEST(triangular_generator_preimage_attainment);
  DO_TEST(disjoint_rhs_preimage_cutoff_matrix);
  DO_TEST(constant_preimage_guard_matrix);
  DO_TEST(pending_empty_preimage_dispatch_matrix);
  DO_TEST(correlated_preimage_pending_cut_histories);
END_MAIN
