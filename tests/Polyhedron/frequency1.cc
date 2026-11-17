/* Test Polyhedron::frequency().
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// Universe and empty polyhedron.
/*!
 * @verifies PPL-SPEC-001337
 */
bool
variable_frequency_fails_for_universe_and_empty() {
  Variable A(0);

  C_Polyhedron ph1(1);

  C_Polyhedron ph2(1, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (!ph1.frequency(A, num1, den1, valn1, vald1)
             && !ph2.frequency(A, num2, den2, valn2, vald2));
  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

// 0-dimension polyhedra.
/*!
 * @verifies PPL-SPEC-001337
 */
bool
constant_frequency_in_zero_dimensions() {
  C_Polyhedron ph1(0);

  C_Polyhedron ph2(0, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (ph1.frequency(Linear_Expression(3), num1, den1, valn1, vald1)
             && num1 == 0 && den1 == 1 && valn1 == 3 && vald1 == 1
             && !ph2.frequency(Linear_Expression(3), num2, den2, valn2, vald2));
  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

// Non-relational test.
/*!
 * @verifies PPL-SPEC-001337
 */
bool
singleton_coordinate_has_zero_frequency() {
  Variable A(0);

  C_Polyhedron ph(1);
  ph.add_constraint(A == 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (ph.frequency(Linear_Expression(A), num, den, valn, vald)
             && num == 0 && den == 1 && valn == 0 && vald == 1);
  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001337
 */
bool
halfspace_coordinate_has_no_discrete_frequency() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!ph.frequency(Linear_Expression(A), num, den, valn, vald));
  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001337
 */
bool
relationally_unbounded_coordinate_has_no_frequency() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A <= 0);
  ph.add_constraint(A + B >= 5);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!ph.frequency(Linear_Expression(B), num, den, valn, vald));
  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001337
 */
bool
singleton_affine_expression_has_rational_value() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A == 1);
  ph.add_constraint(B == 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (ph.frequency(Linear_Expression(A + B - 3), num, den, valn, vald)
             && num == 0 && den == 1 && valn == -1 && vald == 2);
  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001337
 */
bool
open_interval_expression_has_no_frequency() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2);
  ph.add_constraint(A < 1);
  ph.add_constraint(A >= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!ph.frequency(Linear_Expression(A - 3), num, den, valn, vald));
  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001337
 */
bool
equality_reduction_computes_fractional_constant_frequency() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(2*A - 2*B == 1);
  ph.add_constraint(3*C == 2);
  ph.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (ph.frequency(Linear_Expression(A - B + C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == 13 && vald == 6);
  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001337
 */
bool
equality_reduction_computes_integral_constant_frequency() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(2*A - 2*B == 1);
  ph.add_constraint(2*C == 1);
  ph.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (ph.frequency(Linear_Expression(A - B + C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == 2 && vald == 1);
  print_constraints(ph, "*** ph ***");

  return ok;
}

// Query before comparing or exporting geometry, so the first call can see
// pending/stale representations. On false the public contract preserves all
// four outputs; no unspecified failed output is used as an oracle.
/*!
 * @verifies PPL-SPEC-001337
 */
template <typename Poly>
bool
check_literal_level(const Poly& actual, const Poly& expected,
                    const Linear_Expression& expression, bool unique,
                    int numerator, int denominator, const char* label) {
  Coefficient freq_n = 13, freq_d = -17, val_n = 19, val_d = -23;
  const bool found = actual.frequency(expression, freq_n, freq_d, val_n, val_d);
  const bool value_ok = found
    ? freq_n == 0 && freq_d == 1 && val_d != 0
      && val_n*denominator == numerator*val_d
    : freq_n == 13 && freq_d == -17 && val_n == 19 && val_d == -23;
  const bool geometry = actual == expected;
  const bool valid = actual.OK() && expected.OK();
  nout << label << ": found=" << found << ", expected=" << unique
       << ", output=" << value_ok << ", geometry=" << geometry
       << ", OK=" << valid << '\n';
  return found == unique && value_ok && geometry && valid;
}

/*!
  @verifies PPL-SPEC-001337
*/
template <typename Poly>
Poly
literal_level_segment(bool open_lower = false, bool open_upper = false) {
  const Variable A(0), B(1);
  Poly result(2);
  result.add_constraint(3*A-2*B == 1);
  result.add_constraint(open_lower ? 2*A > 1 : 2*A >= 1);
  result.add_constraint(open_upper ? 2*A < 5 : 2*A <= 5);
  return result;
}

/*!
  @verifies PPL-SPEC-001337
*/
Generator_System
level_segment_generators(bool reverse = false) {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(reverse ? 10*A+13*B : 2*A+B, 4));
  generators.insert(point(reverse ? 2*A+B : 10*A+13*B, 4));
  return generators;
}

// Two distinct points have the same rational affine-functional level.
/*!
  @verifies PPL-SPEC-001337
*/
bool
rational_segment_common_level() {
  const Variable A(0), B(1);
  for (const int orientation : {-1, 1}) {
    const C_Polyhedron actual(level_segment_generators());
    const C_Polyhedron expected = literal_level_segment<C_Polyhedron>();
    if (!check_literal_level(actual, expected, orientation*(3*A-2*B)-2,
                             true, orientation-2, 1, "common segment level"))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
rational_segment_varying_levels() {
  const Variable A(0), B(1);
  for (const bool reverse : {false, true}) {
    const C_Polyhedron actual(level_segment_generators(reverse));
    const C_Polyhedron expected = literal_level_segment<C_Polyhedron>();
    if (!check_literal_level(actual, expected, -A+B+1, false, 0, 1,
                             "different endpoint levels")) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
nnc_open_segment_common_level() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(closure_point(2*A+B, 4));
  generators.insert(closure_point(10*A+13*B, 4));
  generators.insert(point(6*A+7*B, 4));
  const NNC_Polyhedron actual(generators);
  const NNC_Polyhedron expected = literal_level_segment<NNC_Polyhedron>(true,
                                                                       true);
  return check_literal_level(actual, expected, 6*A-4*B+3, true, 5, 1,
                              "open segment common level")
    && check_literal_level(actual, expected, A+B, false, 0, 1,
                            "open segment varying level");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
nnc_endpoint_inclusion_level_history() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(closure_point(2*A+B, 4));
  generators.insert(point(10*A+13*B, 4));
  NNC_Polyhedron actual(generators);
  const NNC_Polyhedron half_open = literal_level_segment<NNC_Polyhedron>(true);
  if (!check_literal_level(actual, half_open, 3*A-2*B+1, true, 2, 1,
                           "half-open segment level")) return false;
  (void) actual.minimized_generators();
  actual.add_generator(point(2*A+B, 4));
  const NNC_Polyhedron closed = literal_level_segment<NNC_Polyhedron>();
  return check_literal_level(actual, closed, 3*A-2*B+1, true, 2, 1,
                              "included endpoint level");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
oblique_line_level_and_transverse_control() {
  const Variable A(0), B(1), C(2);
  Generator_System generators;
  generators.insert(point(6*A+3*B+8*C, 12));
  generators.insert(line(2*A+3*B));
  const C_Polyhedron actual(generators);
  C_Polyhedron expected(3);
  expected.add_constraint(3*A-2*B == 1);
  expected.add_constraint(3*C == 2);
  return check_literal_level(actual, expected, 3*A-2*B+2*C, true, 7, 3,
                              "oblique line annihilator")
    && check_literal_level(actual, expected, A+C, false, 0, 1,
                            "oblique line transverse");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
oblique_ray_level_and_transverse_control() {
  const Variable A(0), B(1), C(2);
  for (const int orientation : {-1, 1}) {
    Generator_System generators;
    generators.insert(point(6*A+3*B+8*C, 12));
    generators.insert(ray(orientation*(2*A+3*B)));
    const C_Polyhedron actual(generators);
    C_Polyhedron expected(3);
    expected.add_constraint(3*A-2*B == 1);
    expected.add_constraint(3*C == 2);
    expected.add_constraint(orientation > 0 ? 2*A >= 1 : 2*A <= 1);
    if (!check_literal_level(actual, expected, 3*A-2*B+2*C, true, 7, 3,
                             "oblique ray annihilator")
        || !check_literal_level(actual, expected, A+C, false, 0, 1,
                                 "oblique ray transverse")) return false;
  }
  return true;
}

// Adding (1,2) to the two segment endpoints produces this literal triangle.
/*!
  @verifies PPL-SPEC-001337
*/
template <typename Poly>
Poly
literal_level_triangle() {
  const Variable A(0), B(1);
  Poly result(2);
  result.add_constraint(3*A-2*B <= 1);
  result.add_constraint(6*B-5*A <= 7);
  result.add_constraint(7*A-2*B >= 3);
  return result;
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
pending_point_breaks_common_level() {
  const Variable A(0), B(1);
  C_Polyhedron actual(level_segment_generators());
  (void) actual.minimized_generators();
  actual.add_generator(point(A+2*B));
  const C_Polyhedron expected = literal_level_triangle<C_Polyhedron>();
  return check_literal_level(actual, expected, 3*A-2*B, false, 0, 1,
                              "pending point breaks level");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
pending_cut_recovers_common_level() {
  const Variable A(0), B(1);
  Generator_System generators = level_segment_generators();
  generators.insert(point(A+2*B));
  C_Polyhedron actual(generators);
  (void) actual.minimized_generators();
  actual.add_constraint(3*A-2*B >= 1);
  const C_Polyhedron expected = literal_level_segment<C_Polyhedron>();
  return check_literal_level(actual, expected, 3*A-2*B+2, true, 3, 1,
                              "pending cut recovers level");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
pending_strict_cut_removes_common_level() {
  const Variable A(0), B(1);
  NNC_Polyhedron actual(level_segment_generators());
  (void) actual.minimized_generators();
  actual.add_constraint(3*A-2*B > 1);
  const NNC_Polyhedron expected(2, EMPTY);
  return check_literal_level(actual, expected, A-B+1, false, 0, 1,
                              "pending strict cut removes level");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
constraint_first_inconsistent_level() {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(3*A-2*B >= 2);
  constraints.insert(3*A-2*B <= 1);
  const C_Polyhedron actual(constraints);
  const C_Polyhedron expected(2, EMPTY);
  return check_literal_level(actual, expected, A+B, false, 0, 1,
                              "constraint-first inconsistent level");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
level_projection_and_embedding_history() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(level_segment_generators());
  actual.add_space_dimensions_and_project(1);
  C_Polyhedron projected(3);
  projected.add_constraint(3*A-2*B == 1);
  projected.add_constraint(2*A >= 1);
  projected.add_constraint(2*A <= 5);
  projected.add_constraint(C == 0);
  if (!check_literal_level(actual, projected, 3*A-2*B+5*C+1, true, 2, 1,
                           "zero-added coordinate level")) return false;
  actual.add_space_dimensions_and_embed(1);
  C_Polyhedron embedded(4);
  embedded.add_constraints(projected.constraints());
  if (!check_literal_level(actual, embedded, 3*A-2*B+5*C+1, true, 2, 1,
                           "free-added coordinate level")
      || !check_literal_level(actual, embedded, D, false, 0, 1,
                               "free-added varying coordinate")) return false;
  Variables_Set removed;
  removed.insert(B);
  removed.insert(C);
  actual.remove_space_dimensions(removed);
  // Old D becomes coordinate1, old A remains coordinate0.
  C_Polyhedron renumbered(2);
  renumbered.add_constraint(2*A >= 1);
  renumbered.add_constraint(2*A <= 5);
  if (!check_literal_level(actual, renumbered, B, false, 0, 1,
                           "renumbered free coordinate")) return false;
  actual.remove_higher_space_dimensions(0);
  const C_Polyhedron zero(0);
  if (!check_literal_level(actual, zero, Linear_Expression(-3), true, -3, 1,
                           "zero-dimensional negative level")) return false;
  actual.add_space_dimensions_and_project(2);
  C_Polyhedron origin(2);
  origin.add_constraint(A == 0);
  origin.add_constraint(B == 0);
  return check_literal_level(actual, origin, A-B+5, true, 5, 1,
                              "restored zero-coordinate level");
}

/*!
  @verifies PPL-SPEC-001337
*/
bool
level_affine_copy_and_cut_history() {
  const Variable A(0), B(1);
  C_Polyhedron actual(level_segment_generators());
  const C_Polyhedron untouched(actual);
  actual.affine_image(A, 3*A+B);
  C_Polyhedron transformed(2);
  transformed.add_constraint(A-3*B == 1);
  transformed.add_constraint(4*B >= 1);
  transformed.add_constraint(4*B <= 13);
  if (!check_literal_level(actual, transformed, A-3*B+2, true, 3, 1,
                           "affine transformed level")) return false;
  actual.add_constraint(4*B <= 1);
  C_Polyhedron singleton(2);
  singleton.add_constraint(4*A == 7);
  singleton.add_constraint(4*B == 1);
  const C_Polyhedron original = literal_level_segment<C_Polyhedron>();
  return check_literal_level(actual, singleton, A, true, 7, 4,
                              "cut fixes transformed coordinate")
    && check_literal_level(untouched, original, 3*A-2*B, true, 1, 1,
                            "unmodified copy retains level");
}

} // namespace

BEGIN_MAIN
  DO_TEST(variable_frequency_fails_for_universe_and_empty);
  DO_TEST(constant_frequency_in_zero_dimensions);
  DO_TEST(singleton_coordinate_has_zero_frequency);
  DO_TEST(halfspace_coordinate_has_no_discrete_frequency);
  DO_TEST(relationally_unbounded_coordinate_has_no_frequency);
  DO_TEST(singleton_affine_expression_has_rational_value);
  DO_TEST(open_interval_expression_has_no_frequency);
  DO_TEST(equality_reduction_computes_fractional_constant_frequency);
  DO_TEST(equality_reduction_computes_integral_constant_frequency);
  DO_TEST(rational_segment_common_level);
  DO_TEST(rational_segment_varying_levels);
  DO_TEST(nnc_open_segment_common_level);
  DO_TEST(nnc_endpoint_inclusion_level_history);
  DO_TEST(oblique_line_level_and_transverse_control);
  DO_TEST(oblique_ray_level_and_transverse_control);
  DO_TEST(pending_point_breaks_common_level);
  DO_TEST(pending_cut_recovers_common_level);
  DO_TEST(pending_strict_cut_removes_common_level);
  DO_TEST(constraint_first_inconsistent_level);
  DO_TEST(level_projection_and_embedding_history);
  DO_TEST(level_affine_copy_and_cut_history);
END_MAIN
