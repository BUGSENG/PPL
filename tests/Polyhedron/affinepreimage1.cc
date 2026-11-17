/* Test Polyhedron::affine_preimage().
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
#include <type_traits>

namespace {

/*!
 * @verifies PPL-SPEC-001347
 */
bool
translate_generator_strip_backward() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A + B));
  gs.insert(point(A));

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  ph.affine_preimage(A, A+2);

  Generator_System gs_known_result;
  gs_known_result.insert(point(-2*A));
  gs_known_result.insert(ray(A + B));
  gs_known_result.insert(point(-A));

  C_Polyhedron known_result(gs_known_result);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after ph.affine_preimage(A, A+2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
substitute_sum_into_equalities_and_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(A + C == 0);
  ph.add_constraint(A + B >= 0);
  ph.add_constraint(A + B - 1 >= 0);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(A, A + B);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A + B + C == 0);
  known_result.add_constraint(A + 2*B >= 0);
  known_result.add_constraint(A + 2*B -1 >= 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph after ph.affine_preimage(A, A+B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
noninvertible_preimage_forgets_replaced_coordinate() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A + B - 3 >= 0);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(A, B+1);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(B));
  known_result.add_generator(line(A));
  known_result.add_generator(ray(B));

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after ph.affine_preimage(A, B+2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
generator_cone_preimage_is_halfspace() {
  Variable x(0);
  Variable y(1);

  Generator_System gs;
  gs.insert(point(x + y));
  gs.insert(ray(x + 2*y));
  gs.insert(ray(x));

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  ph.affine_preimage(x, y+1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(y >= 1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after affine_preimage(x, y+1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
divide_affine_self_preimage() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 2);
  ph.add_constraint(B >= 0);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(A, A + 1, 2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 3);
  known_result.add_constraint(B >= 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.affine_preimage(A, A + 1, 2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
divide_noninvertible_preimage() {
  Variable A(0);
  Variable B(1);
  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 2);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(B, A + 1, 2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 3);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.affine_preimage(B, A + 1, 2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
reflection_with_negative_denominator() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A));
  gs.insert(ray(A + B));
  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  ph.affine_preimage(B, A - B, -1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B <= 0);
  known_result.add_constraint(2*A - B >= 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.affine_preimage(B, A - B, -1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
affine_preimage_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(A, 2*A +B + 1);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.affine_preimage(A, 2*A + B + 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
translate_square_backward_with_double_negation() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A <= 1);
  ph.add_constraint(B <= 1);

  ph.affine_preimage(A, -A - 1, -1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(B >= 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.affine_preimage(A, -A - 1, -1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
copy_coordinate_preimage_forces_boundary() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A <= 1);
  ph.add_constraint(B <= 1);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(B, -A - 1, -1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A == 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.affine_preimage(B, -A - 1, -1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
equivalent_self_preimages_after_pending_constraints() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  C_Polyhedron copy_ph(ph);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(A, A + 1);
  copy_ph.affine_preimage(A, -A - 1, -1);

  bool ok = (ph == copy_ph);

  print_generators(ph, "*** after ph.affine_preimage(A, A + 1) ***");
  print_generators(copy_ph,
                   "*** after copy_ph.affine_preimage(A, -A - 1, -1) ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
equivalent_noninvertible_preimages_after_pending_constraints() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  C_Polyhedron copy_ph(ph);

  print_constraints(ph, "*** ph ***");

  ph.affine_preimage(B, A + 1);
  copy_ph.affine_preimage(B, -A - 1, -1);

  bool ok = (ph == copy_ph);

  print_generators(ph, "*** after ph.affine_preimage(B, A + 1) ***");
  print_generators(copy_ph,
                   "*** after copy_ph.affine_preimage(B, -A - 1, -1) ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
bool
constant_preimage_creates_free_line() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A + B));
  gs.insert(point(A));

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  ph.affine_preimage(B, Linear_Expression(1));

  Generator_System gs_known_result;
  gs_known_result.insert(point(A));
  gs_known_result.insert(point(2*A));
  gs_known_result.insert(line(B));

  C_Polyhedron known_result(gs_known_result);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after ph.affine_preimage(B, 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001346
 * @verifies PPL-SPEC-001347
 */
bool
invertible_image_preimage_roundtrip() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(0*A + 3*B));
  gs.insert(point(3*A + 0*B));
  gs.insert(point(3*A + 3*B));

  C_Polyhedron ph(gs);

  C_Polyhedron known_result = ph;

  print_generators(ph, "*** ph before ph.affine_image(A, A + 2*B + 4) ***");

  ph.affine_image(A, A + 2*B + 4);

  print_generators(ph, "*** ph after ph.affine_image(A, A + 2*B + 4) ***");

  ph.affine_preimage(A, A + 2*B + 4);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after ph.affine_preimage(A, A + 2*B + 4) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001346
 * @verifies PPL-SPEC-001347
 */
bool
noninvertible_image_preimage_loses_old_coordinate() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(0*A + 3*B));
  gs.insert(point(3*A + 0*B));
  gs.insert(point(3*A + 3*B));

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph before ph.affine_image(A, B) ***");

  ph.affine_image(A, B);

  print_generators(ph, "*** ph after ph.affine_image(A, B) ***");

  ph.affine_preimage(A, B);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after ph.affine_preimage(A, B) ***");

  return ok;
}


// Literal substitution into 0 <= A' <= 2, -1 <= B <= 1. Multiplying
// by a negative denominator reverses both comparisons, not their openness.
/*!
 * @verifies PPL-SPEC-001347
 */
template <typename PH>
bool
matrix_affine_case(int s, int t, int k, int d, unsigned ends,
                   int correlation, int cache) {
  const Variable A(0), B(1);
  PH post(2);
  if (ends & 1) post.add_constraint(A > 0);
  else post.add_constraint(A >= 0);
  if (ends & 2) post.add_constraint(A < 2);
  else post.add_constraint(A <= 2);
  post.add_constraint(B >= -1);
  post.add_constraint(B <= 1);
  if (correlation == 1) post.add_constraint(A - B <= 1);
  if (correlation == 2) post.add_constraint(A - B == 1);
  const PH saved(post);
  if (cache == 1) {
    PH generated(post.minimized_generators());
    post = generated;
  }
  else if (cache == 2) {
    post.minimized_constraints();
    post.minimized_generators();
  }
  const Linear_Expression numerator(s*A + t*B + k);
  const Linear_Expression oriented(d > 0 ? numerator : -numerator);
  const int magnitude = d > 0 ? d : -d;
  NNC_Polyhedron expected(2);
  if (ends & 1) expected.add_constraint(oriented > 0);
  else expected.add_constraint(oriented >= 0);
  if (ends & 2) expected.add_constraint(oriented < 2*magnitude);
  else expected.add_constraint(oriented <= 2*magnitude);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 1);
  const Linear_Expression residual(numerator - d*(B + 1));
  if (correlation == 1) {
    if (d > 0) expected.add_constraint(residual <= 0);
    else expected.add_constraint(residual >= 0);
  }
  if (correlation == 2) expected.add_constraint(residual == 0);
  post.affine_preimage(A, numerator, d);
  const bool ok = post.space_dimension() == 2 && post.OK()
    && NNC_Polyhedron(post) == expected && saved.OK();
  if (!ok) {
    nout << "affine substitution " << s << ',' << t << ',' << k << ','
         << d << ',' << ends << ',' << correlation << ',' << cache << '\n';
    print_constraints(post, "*** actual ***");
    print_constraints(expected, "*** literal substituted facets ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001347
*/
bool
signed_affine_endpoint_matrix() {
  bool ok = true;
  for (int s : {-2, 3})
    for (int t : {-1, 0, 2})
      for (int d : {-3, 1, 2})
        for (int k : {-1, 2}) {
          for (unsigned ends = 0; ends != 4; ++ends)
            ok = matrix_affine_case<NNC_Polyhedron>(s, t, k, d, ends, 0, 0)
              && ok;
          ok = matrix_affine_case<C_Polyhedron>(s, t, k, d, 0, 0, 0) && ok;
        }
  return ok;
}

/*!
  @verifies PPL-SPEC-001347
*/
bool
noninvertible_affine_endpoint_matrix() {
  bool ok = true;
  // A disappears from every resulting facet; a constant outside the
  // post-interval produces EMPTY, while a valid constant leaves A free.
  for (int t : {-1, 0, 2})
    for (int d : {-3, 1, 2})
      for (int k : {-1, 0, 2, 7}) {
        for (unsigned ends = 0; ends != 4; ++ends)
          ok = matrix_affine_case<NNC_Polyhedron>(0, t, k, d, ends, 0, 0)
            && ok;
        ok = matrix_affine_case<C_Polyhedron>(0, t, k, d, 0, 0, 0) && ok;
      }
  return ok;
}

/*!
  @verifies PPL-SPEC-001347
*/
bool
correlated_affine_substitution_matrix() {
  bool ok = true;
  // A' - B <= 1 and A' - B == 1 become signed, nonunit facets.
  for (int s : {-2, 0, 3})
    for (int t : {-1, 2})
      for (int d : {-3, 2})
        for (int k : {-1, 2})
          for (int correlation : {1, 2}) {
            ok = matrix_affine_case<NNC_Polyhedron>
              (s, t, k, d, 1, correlation, 0) && ok;
            ok = matrix_affine_case<C_Polyhedron>
              (s, t, k, d, 0, correlation, 0) && ok;
          }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001347
 */
template <typename PH>
bool
matrix_sequential_affine(bool open, int cache) {
  const Variable A(0), B(1), C(2);
  PH actual(3);
  if (open) actual.add_constraint(A > 0);
  else actual.add_constraint(A >= 0);
  actual.add_constraint(A <= 2);
  actual.add_constraint(B >= -1);
  actual.add_constraint(B <= 1);
  actual.add_constraint(C == A + B);
  if (cache == 1) {
    PH generated(actual.minimized_generators());
    actual = generated;
  }
  else if (cache == 2) {
    actual.minimized_constraints();
    actual.minimized_generators();
  }
  actual.affine_preimage(A, 2*A - B + 1, -2);
  NNC_Polyhedron first(3);
  if (open) first.add_constraint(2*A - B + 1 < 0);
  else first.add_constraint(2*A - B + 1 <= 0);
  first.add_constraint(2*A - B + 1 >= -4);
  first.add_constraint(B >= -1);
  first.add_constraint(B <= 1);
  first.add_constraint(2*C == -2*A + 3*B - 1);
  const bool first_ok = actual.OK() && NNC_Polyhedron(actual) == first;
  actual.affine_preimage(B, B + 1, 3);
  NNC_Polyhedron second(3);
  if (open) second.add_constraint(-6*A + B > 2);
  else second.add_constraint(-6*A + B >= 2);
  second.add_constraint(-6*A + B <= 14);
  second.add_constraint(B >= -4);
  second.add_constraint(B <= 2);
  second.add_constraint(2*C == -2*A + B);
  const bool second_ok = actual.OK() && actual.space_dimension() == 3
    && NNC_Polyhedron(actual) == second;
  if (!first_ok || !second_ok)
    print_constraints(actual, "*** sequential affine substitution ***");
  return first_ok && second_ok;
}

/*!
  @verifies PPL-SPEC-001347
*/
bool
sequential_affine_cache_histories() {
  bool ok = true;
  for (int cache : {0, 1, 2}) {
    ok = matrix_sequential_affine<NNC_Polyhedron>(true, cache) && ok;
    ok = matrix_sequential_affine<C_Polyhedron>(false, cache) && ok;
  }
  return ok;
}


/*!
  @verifies PPL-SPEC-001347
*/
template <typename Domain>
bool
affine_normalization_states() {
  const Variable x(0), y(1), z(2);
  for (Representation r : {DENSE, SPARSE}) {
    for (bool strict : {false, true}) {
      if (strict && std::is_same<Domain, C_Polyhedron>::value) {
        continue;
      }
      Constraint_System input(r);
      input.insert(strict ? 2*x + 4*y > 2 : 2*x + 4*y >= 2);
      input.insert(4*y <= 8);
      input.insert(2*z == 2);
      Domain result(input);
      result.affine_preimage(x, x + y + 1, Coefficient(2));
      Domain expected(3);
      expected.add_constraint(strict ? x + 5*y > 1 : x + 5*y >= 1);
      expected.add_constraint(y <= 2);
      expected.add_constraint(z == 1);
      if (!result.OK() || result != expected) {
        return false;
      }
    }
    for (bool constrained : {false, true}) {
      Constraint_System input(r);
      input.set_space_dimension(3);
      if (constrained) {
        input.insert(x >= 1);
      }
      Domain result(input);
      result.affine_preimage(x, x + 2, Coefficient(2));
      Domain expected(3);
      if (constrained) {
        expected.add_constraint(x >= 0);
      }
      if (!result.OK() || result != expected) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks literal affine substitutions with unchanged rows and strict bounds.
    @verifies PPL-SPEC-001347 Checks normalized constraints in both storage
    representations, empty descriptions, single restrictions and NNC boundaries.
*/
bool
affine_preimage_preserves_normalized_constraint_descriptions() {
  return affine_normalization_states<C_Polyhedron>() &&
         affine_normalization_states<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(translate_generator_strip_backward);
  DO_TEST(substitute_sum_into_equalities_and_bounds);
  DO_TEST(noninvertible_preimage_forgets_replaced_coordinate);
  DO_TEST(generator_cone_preimage_is_halfspace);
  DO_TEST(divide_affine_self_preimage);
  DO_TEST(divide_noninvertible_preimage);
  DO_TEST(reflection_with_negative_denominator);
  DO_TEST(affine_preimage_preserves_empty);
  DO_TEST(translate_square_backward_with_double_negation);
  DO_TEST(copy_coordinate_preimage_forces_boundary);
  DO_TEST(equivalent_self_preimages_after_pending_constraints);
  DO_TEST(equivalent_noninvertible_preimages_after_pending_constraints);
  DO_TEST(constant_preimage_creates_free_line);
  DO_TEST(invertible_image_preimage_roundtrip);
  DO_TEST(noninvertible_image_preimage_loses_old_coordinate);
  DO_TEST(signed_affine_endpoint_matrix);
  DO_TEST(noninvertible_affine_endpoint_matrix);
  DO_TEST(correlated_affine_substitution_matrix);
  DO_TEST(sequential_affine_cache_histories);
DO_TEST(affine_preimage_preserves_normalized_constraint_descriptions);
END_MAIN
