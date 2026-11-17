/* Test Polyhedron::generalized_affine_image().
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
 * @verifies PPL-SPEC-001348
 */
bool
strict_upper_image_of_half_open_polygon() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A + B));
  ph.add_generator(closure_point(2*A));
  ph.add_generator(closure_point(2*A + 2*B));
  ph.add_generator(closure_point(3*A + B));

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(B, LESS_THAN, B+2);

  NNC_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(A));
  known_result.add_generator(closure_point(A + 3*B));
  known_result.add_generator(closure_point(2*A + 4*B));
  known_result.add_generator(closure_point(3*A + 3*B));
  known_result.add_generator(ray(-B));

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, LESS_THAN, B+2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 * @verifies PPL-SPEC-001350
 */
bool
scaled_expression_lower_image_matches_variable_image() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron ph2 = ph;

  ph.generalized_affine_image(B, GREATER_OR_EQUAL, A+2);
  ph2.generalized_affine_image(-2*B, LESS_OR_EQUAL, -2*(A+2));

  bool ok = (ph == ph2);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, GREATER_OR_EQUAL,"
                   " A+2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 * @verifies PPL-SPEC-001350
 */
bool
scaled_negative_denominator_image_matches_variable_image() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron ph2 = ph;

  ph.generalized_affine_image(B, GREATER_OR_EQUAL, A+2, -2);
  ph2.generalized_affine_image(-2*B, LESS_OR_EQUAL, A+2);

  bool ok = (ph == ph2);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, GREATER_OR_EQUAL,"
                   " A+2, -2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 * @verifies PPL-SPEC-001350
 */
bool
scaled_self_referential_upper_image_matches_variable_image() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A <= 3);
  ph.add_constraint(7*A >= 2);
  ph.add_constraint(3*B >= 1);
  ph.add_constraint(2*A >= B);

  print_generators(ph, "*** ph ***");

  C_Polyhedron ph2 = ph;

  ph.generalized_affine_image(B, LESS_OR_EQUAL, A-B+2, -3);
  ph2.generalized_affine_image(-3*B, GREATER_OR_EQUAL, A-B+2);

  bool ok = (ph == ph2);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, LESS_OR_EQUAL,"
                   " A-B+2, -3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 * @verifies PPL-SPEC-001350
 */
bool
scaled_strict_image_matches_variable_image() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A + B));
  ph.add_generator(closure_point(2*A));
  ph.add_generator(closure_point(2*A + 2*B));
  ph.add_generator(closure_point(3*A + B));

  print_constraints(ph, "*** ph ***");

  NNC_Polyhedron ph2 = ph;

  ph.generalized_affine_image(B, LESS_THAN, B+2);
  ph2.generalized_affine_image(-2*B, GREATER_THAN, -2*(B+2));

  bool ok = (ph == ph2);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, LESS_THAN, B+2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 * @verifies PPL-SPEC-001350
 */
bool
scaled_equality_image_matches_variable_image() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A - B >= 0);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron ph2 = ph;

  ph.generalized_affine_image(A, EQUAL, A + 2);
  ph2.generalized_affine_image(-2*A, EQUAL, -2*(A + 2));

  bool ok = (ph == ph2);

  print_generators(ph,
                   "*** after ph.generalized_affine_image"
                   "(A, EQUAL, A + 2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
scaled_multi_variable_image_preserves_semantics() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A + B));
  ph.add_generator(point(3*A + B));
  ph.add_generator(point(A + 3*B));
  ph.add_generator(point(3*A + 3*B));

  print_constraints(ph, "*** ph ***");

  C_Polyhedron ph2 = ph;

  ph.generalized_affine_image(A + B, GREATER_OR_EQUAL, 2*A - B + 2);
  ph2.generalized_affine_image(-3*(A + B),
                               LESS_OR_EQUAL,
                               -3*(2*A - B + 2));

  bool ok = (ph == ph2);

  print_generators(ph,
                   "*** after ph.generalized_affine_image"
                   "(A + B, GREATER_OR_EQUAL, 2*A - B + 2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 */
bool
strict_self_referential_lower_image() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2);
  ph.add_constraint(A == 1);
  ph.add_constraint(B > 1);
  ph.add_constraint(B < 2);

  print_constraints(ph, "*** ph ***");
  print_generators(ph, "*** ph ***");

  ph.generalized_affine_image(B, GREATER_THAN, A + B + 1);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A == 1);
  known_result.add_constraint(B > 3);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(B, GREATER_THAN, A + B + 1) ***");
  print_generators(ph, "*** after ph.generalized_affine_image"
                   "(B, GREATER_THAN, A + B + 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
constant_left_equality_image_refines_sum() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A >= 1);

  C_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(Linear_Expression(2), EQUAL, A + B);

  known_result.add_constraint(A + B == 2);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(Linear_Expression(2), EQUAL, A + B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
constant_left_upper_relation_refines_sum() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A - B >= 1);

  C_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(Linear_Expression(2),
                              GREATER_OR_EQUAL,
                              A + B);

  known_result.add_constraint(2 >= A + B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(Linear_Expression(2), GREATER_OR_EQUAL, A + B)"
                    "***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
constant_left_lower_relation_refines_sum() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A - B >= 1);

  C_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(Linear_Expression(2), LESS_OR_EQUAL, A + B);

  known_result.add_constraint(2 <= A + B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(Linear_Expression(2), LESS_OR_EQUAL, A + B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
constant_left_strict_upper_relation_refines_sum() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2);
  ph.add_constraint(B > 0);
  ph.add_constraint(A - B > 1);

  NNC_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(Linear_Expression(2), GREATER_THAN, A + B);

  known_result.add_constraint(2 > A + B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(Linear_Expression(2), GREATER_THAN, A + B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
constant_left_strict_lower_relation_refines_sum() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2);
  ph.add_constraint(B > 0);
  ph.add_constraint(A >= 1);

  NNC_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(Linear_Expression(2), LESS_THAN, A + B);

  known_result.add_constraint(2 < A + B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(Linear_Expression(2), LESS_THAN, A + B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
expression_equality_image_forgets_overwritten_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(C == 0);
  ph.add_constraint(A + 3*B == 2);

  print_constraints(ph, "*** ph ***");
  print_generators(ph, "*** ph ***");

  ph.generalized_affine_image(A - C, EQUAL, B + 3);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A - C == B + 3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.generalized_affine_image"
                    "(A - C, EQUAL, B + 3) ***");
  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - C, EQUAL, B + 3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
expression_lower_image_keeps_literal_halfspace() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(C == 0);
  ph.add_constraint(A - 2*B >= 2);

  print_constraints(ph, "*** ph ***");
  print_generators(ph, "*** ph ***");

  ph.generalized_affine_image(A - C, GREATER_OR_EQUAL, B + 3);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A - B - C >= 3);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - C, GREATER_OR_EQUAL, B + 3) ***");
  print_generators(ph, "*** after ph.generalized_affine_image"
                    "(A - C, GREATER_OR_EQUAL, B + 3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
expression_upper_image_keeps_existing_and_new_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(C == 0);
  ph.add_constraint(A >= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(A - C, LESS_OR_EQUAL, B - 1);

  C_Polyhedron known_result(ph);
  known_result.add_constraint(A - B - C <= 1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - C, LESS_OR_EQUAL, B - 1) ***");
  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - C, LESS_OR_EQUAL, B - 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
strict_expression_image_preserves_unaffected_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  NNC_Polyhedron ph(3);
  ph.add_constraint(A - C == 0);
  ph.add_constraint(A >= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(A - 2*C, LESS_THAN, B - 1);

  NNC_Polyhedron known_result(ph);
  known_result.add_constraint(A - B - 2*C < 1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - 2*C, LESS_THAN, B - 1) ***");
  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - 2*C, LESS_THAN, B - 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
shifted_strict_expression_image_preserves_unaffected_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  NNC_Polyhedron ph(3);
  ph.add_constraint(A - 2*C == 0);
  ph.add_constraint(A > B - 2);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(A - 2*C + 3, GREATER_THAN, B - 1);

  NNC_Polyhedron known_result(ph);
  known_result.add_constraint(A - B - 2*C + 4 > 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - 2*C + 3, GREATER_THAN, B - 1) ***");
  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A - 2*C + 3, GREATER_THAN, B - 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
multi_variable_strict_image_of_square() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 2);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 2);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(A + B, LESS_THAN, 2*A - 3*B);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A + B < 4);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.generalized_affine_image"
                    "(A + B, LESS_THAN, 2*A - 3*B) ***");

  return ok;
}


// This oracle uses the attained/unattained extrema of r*A+s*B on the
// literal rectangle. It never calls an image or preimage operation.
/*!
  @verifies PPL-SPEC-001350
*/
void
matrix_image_range(NNC_Polyhedron& expected,
                   const Linear_Expression& value, Relation_Symbol relation,
                   int lower, int upper, bool lower_open, bool upper_open) {
  if (relation == EQUAL || relation == GREATER_OR_EQUAL
      || relation == GREATER_THAN) {
    if (lower_open || relation == GREATER_THAN)
      expected.add_constraint(value > lower);
    else expected.add_constraint(value >= lower);
  }
  if (relation == EQUAL || relation == LESS_OR_EQUAL || relation == LESS_THAN) {
    if (upper_open || relation == LESS_THAN)
      expected.add_constraint(value < upper);
    else expected.add_constraint(value <= upper);
  }
}

/*!
  @verifies PPL-SPEC-001350
*/
template <typename PH>
void
matrix_image_cache(PH& input, int cache) {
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
 * @verifies PPL-SPEC-001350
 */
template <typename PH>
bool
matrix_overlap_image(int r, int s, int k, unsigned ends,
                      Relation_Symbol relation, int cache) {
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
  matrix_image_cache(actual, cache);
  const int lower = (r > 0 ? -r : 2*r) + (s > 0 ? 0 : 3*s);
  const int upper = (r > 0 ? 2*r : -r) + (s > 0 ? 3*s : 0);
  const bool lower_open = (r < 0 && (ends & 1)) || (s > 0 && (ends & 2));
  const bool upper_open = (r > 0 && (ends & 1)) || (s < 0 && (ends & 2));
  NNC_Polyhedron expected(3);
  expected.add_constraint(C >= 1);
  expected.add_constraint(C <= 2);
  matrix_image_range(expected, 2*A - B - C - k, relation,
                      lower, upper, lower_open, upper_open);
  actual.generalized_affine_image(2*A - B, relation, r*A + s*B + C + k);
  const bool ok = actual.OK() && actual.space_dimension() == 3
    && NNC_Polyhedron(actual) == expected;
  if (!ok) {
    nout << "overlap image " << r << ',' << s << ',' << k << ',' << ends
         << ',' << static_cast<int>(relation) << ',' << cache << '\n';
    print_constraints(actual, "*** actual ***");
    print_constraints(expected, "*** literal extremum image ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001350
*/
bool
overlapping_signed_image_matrix() {
  bool ok = true;
  for (int r : {-2, 1})
    for (int s : {-1, 3})
      for (int k : {-1, 2})
        for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                        GREATER_OR_EQUAL, GREATER_THAN}) {
          for (unsigned ends = 0; ends != 4; ++ends)
            ok = matrix_overlap_image<NNC_Polyhedron>
              (r, s, k, ends, relation, 0) && ok;
          if (relation != LESS_THAN && relation != GREATER_THAN)
            ok = matrix_overlap_image<C_Polyhedron>
              (r, s, k, 0, relation, 0) && ok;
        }
  return ok;
}

/*!
  @verifies PPL-SPEC-001350
*/
bool
generator_first_image_attainment() {
  bool ok = true;
  // Opposite signs select the excluded lower-B or upper-A endpoint.
  for (int cache : {1, 2})
    for (unsigned ends : {1U, 2U, 3U})
      for (Relation_Symbol relation : {LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL})
        ok = matrix_overlap_image<NNC_Polyhedron>
          (1, -1, 2, ends, relation, cache) && ok;
  for (int cache : {1, 2})
    ok = matrix_overlap_image<C_Polyhedron>(-2, 3, -1, 0, EQUAL, cache) && ok;
  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
template <typename PH>
bool
matrix_disjoint_image(bool ray_input, Relation_Symbol relation, int cache) {
  const Variable A(0), B(1), C(2);
  PH actual(3);
  actual.add_constraint(C >= 1);
  if (!ray_input) actual.add_constraint(C <= 2);
  actual.add_constraint(A >= C);
  actual.add_constraint(A <= C + 1);
  actual.add_constraint(B == 2*A - C);
  matrix_image_cache(actual, cache);
  NNC_Polyhedron expected(3);
  expected.add_constraint(C >= 1);
  if (!ray_input) expected.add_constraint(C <= 2);
  matrix_image_range(expected, 2*A - 3*B + 2*C - 2, relation, 0, 0, false, false);
  actual.generalized_affine_image(2*A - 3*B + 1, relation, -2*C + 3);
  return actual.OK() && actual.space_dimension() == 3
    && NNC_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001350
*/
bool
disjoint_expression_image_fibers() {
  bool ok = true;
  for (bool ray_input : {false, true})
    for (int cache : {0, 1, 2})
      for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                      GREATER_OR_EQUAL, GREATER_THAN}) {
        ok = matrix_disjoint_image<NNC_Polyhedron>
          (ray_input, relation, cache) && ok;
        if (relation != LESS_THAN && relation != GREATER_THAN)
          ok = matrix_disjoint_image<C_Polyhedron>
            (ray_input, relation, cache) && ok;
      }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
template <typename PH>
bool
matrix_constant_image(int k, Relation_Symbol relation, int cache) {
  const Variable A(0), B(1), C(2);
  PH actual(3);
  actual.add_constraint(A >= -1);
  actual.add_constraint(A <= 2);
  actual.add_constraint(B >= 0);
  actual.add_constraint(B <= 3);
  actual.add_constraint(C == A + B);
  matrix_image_cache(actual, cache);
  NNC_Polyhedron expected(3);
  expected.add_constraint(A >= -1);
  expected.add_constraint(A <= 2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  expected.add_constraint(C == A + B);
  // k relation 2*A-B is equivalent to k-2*A+B relation 0.
  matrix_image_range(expected, k - 2*A + B, relation, 0, 0, false, false);
  Linear_Expression lhs(k);
  lhs.set_space_dimension(3);
  actual.generalized_affine_image(lhs, relation, 2*A - B);
  return actual.OK() && actual.space_dimension() == 3
    && NNC_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001350
*/
bool
constant_image_guard_matrix() {
  bool ok = true;
  for (int k : {-2, 0, 3})
    for (int cache : {0, 1, 2})
      for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                      GREATER_OR_EQUAL, GREATER_THAN}) {
        ok = matrix_constant_image<NNC_Polyhedron>(k, relation, cache) && ok;
        if (relation != LESS_THAN && relation != GREATER_THAN)
          ok = matrix_constant_image<C_Polyhedron>(k, relation, cache) && ok;
      }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
pending_empty_expression_image_routes() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (bool marked : {false, true})
    for (int route : {0, 1, 2})
      for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                      GREATER_OR_EQUAL, GREATER_THAN}) {
        NNC_Polyhedron actual(3, marked ? EMPTY : UNIVERSE);
        if (!marked) {
          actual.add_constraint(A + B >= 2);
          actual.add_constraint(A + B <= 1);
        }
        // No observer is invoked before the pending contradiction reaches
        // the common-variable, disjoint-variable or constant-lhs dispatch.
        Linear_Expression lhs(route == 2 ? Linear_Expression(1) : A + B);
        lhs.set_space_dimension(3);
        const Linear_Expression rhs(route == 0 ? A + C : Linear_Expression(C));
        actual.generalized_affine_image(lhs, relation, rhs);
        ok = actual.is_empty() && actual.space_dimension() == 3
          && actual.OK() && ok;
      }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
sequential_overlapping_image_histories() {
  const Variable A(0), B(1), C(2), D(3);
  bool ok = true;
  for (int k : {-1, 2})
    for (unsigned ends = 0; ends != 4; ++ends)
      for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                      GREATER_OR_EQUAL, GREATER_THAN}) {
        NNC_Polyhedron actual(4);
        actual.add_constraint(A >= -1);
        actual.add_constraint(A <= 2);
        actual.add_constraint(B >= 0);
        actual.add_constraint(B <= 3);
        if (ends & 1) actual.add_constraint(C > 1);
        else actual.add_constraint(C >= 1);
        if (ends & 2) actual.add_constraint(C < 2);
        else actual.add_constraint(C <= 2);
        actual.add_constraint(D == 7);
        actual.generalized_affine_image(A + B, EQUAL, 2*A - B + C + k);
        NNC_Polyhedron first(4);
        if (ends & 1) first.add_constraint(C > 1);
        else first.add_constraint(C >= 1);
        if (ends & 2) first.add_constraint(C < 2);
        else first.add_constraint(C <= 2);
        first.add_constraint(D == 7);
        first.add_constraint(A + B - C - k >= -5);
        first.add_constraint(A + B - C - k <= 4);
        const bool first_ok = NNC_Polyhedron(actual) == first && actual.OK();
        actual.generalized_affine_image(B + C, relation, A - B + 2*C);
        NNC_Polyhedron second(4);
        second.add_constraint(D == 7);
        matrix_image_range(second, B + C - 2*A + k, relation,
                            -3, 7, ends & 1, ends & 2);
        const bool second_ok = NNC_Polyhedron(actual) == second && actual.OK()
          && actual.space_dimension() == 4;
        ok = first_ok && second_ok && ok;
      }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(strict_upper_image_of_half_open_polygon);
  DO_TEST(scaled_expression_lower_image_matches_variable_image);
  DO_TEST(scaled_negative_denominator_image_matches_variable_image);
  DO_TEST_F8A(scaled_self_referential_upper_image_matches_variable_image);
  DO_TEST(scaled_strict_image_matches_variable_image);
  DO_TEST(scaled_equality_image_matches_variable_image);
  DO_TEST(scaled_multi_variable_image_preserves_semantics);
  DO_TEST(strict_self_referential_lower_image);
  DO_TEST(constant_left_equality_image_refines_sum);
  DO_TEST(constant_left_upper_relation_refines_sum);
  DO_TEST(constant_left_lower_relation_refines_sum);
  DO_TEST(constant_left_strict_upper_relation_refines_sum);
  DO_TEST(constant_left_strict_lower_relation_refines_sum);
  DO_TEST(expression_equality_image_forgets_overwritten_equalities);
  DO_TEST(expression_lower_image_keeps_literal_halfspace);
  DO_TEST(expression_upper_image_keeps_existing_and_new_relations);
  DO_TEST(strict_expression_image_preserves_unaffected_bounds);
  DO_TEST(shifted_strict_expression_image_preserves_unaffected_bounds);
  DO_TEST(multi_variable_strict_image_of_square);
  DO_TEST(overlapping_signed_image_matrix);
  DO_TEST(generator_first_image_attainment);
  DO_TEST(disjoint_expression_image_fibers);
  DO_TEST(constant_image_guard_matrix);
  DO_TEST(pending_empty_expression_image_routes);
  DO_TEST(sequential_overlapping_image_histories);
END_MAIN
