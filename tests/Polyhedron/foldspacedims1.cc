/* Test Polyhedron::fold_space_dimensions().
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
#include <initializer_list>

namespace {

// Test with a universe polyhedron.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_universe_reduces_dimension() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3);

  print_generators(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  ph1.fold_space_dimensions(to_fold, B);

  C_Polyhedron known_result(2);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after folding {A} into B ***");

  return ok;
}

// Test with an empty polyhedron.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_empty_preserves_emptiness() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  ph1.fold_space_dimensions(to_fold, B);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {A} into B ***");

  return ok;
}

// Trivial fold.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
empty_fold_set_preserves_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B + C <= 2);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;

  ph1.fold_space_dimensions(to_fold, B);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B + C <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {} into B ***");

  return ok;
}

// Test as given in [GopanDMDRS04] on page 519.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_gopan_example_to_interval() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 1);
  ph1.add_constraint(A <= 3);
  ph1.add_constraint(B >= 7);
  ph1.add_constraint(B <= 12);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  ph1.fold_space_dimensions(to_fold, B);

  C_Polyhedron known_result(1);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(A <= 12);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {A} into B ***");

  return ok;
}

// Test that takes the expected result of the expand operation
// example given in [GopanDMDRS04] on page 519 and folds it to recover
// the unexpanded polyhedron.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_expanded_example_recovers_original() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(3, EMPTY);
  ph1.add_generator(point(A + 2*B + 2*C));
  ph1.add_generator(point(A + 2*B + 3*C));
  ph1.add_generator(point(A + 2*B + 4*C));
  ph1.add_generator(point(A + 3*B + 2*C));
  ph1.add_generator(point(A + 3*B + 3*C));
  ph1.add_generator(point(A + 3*B + 4*C));
  ph1.add_generator(point(A + 4*B + 2*C));
  ph1.add_generator(point(A + 4*B + 3*C));
  ph1.add_generator(point(A + 4*B + 4*C));

  print_generators(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(C);

  ph1.fold_space_dimensions(to_fold, B);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(A + 2*B));
  known_result.add_generator(point(A + 3*B));
  known_result.add_generator(point(A + 4*B));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after folding {C} into B ***");

  return ok;
}

// Test folding several dimensions into a higher dimension.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_multiple_coordinates_into_higher_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A >= 1);
  ph1.add_constraint(A <= 3);
  ph1.add_constraint(B >= 7);
  ph1.add_constraint(B <= 12);
  ph1.add_constraint(C == 15);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);
  to_fold.insert(B);

  ph1.fold_space_dimensions(to_fold, C);

  C_Polyhedron known_result(1);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(A <= 15);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {A,B} into C ***");

  return ok;
}

// Test fold_space_dimensions() when there are rays.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_rays_preserves_expected_cone() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(3, EMPTY);
  ph1.add_generator(point(A));
  ph1.add_generator(ray(A + B));
  ph1.add_generator(ray(A + 2*C));

  print_generators(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(C);

  ph1.fold_space_dimensions(to_fold, B);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(A));
  known_result.add_generator(ray(A));
  known_result.add_generator(ray(A + B));
  known_result.add_generator(ray(A + 2*B));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after folding {C} into B ***");

  return ok;
}

// Test folding dimensions into a lower dimension.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_coordinates_into_lower_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  C_Polyhedron ph1(4);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B <= 2);
  ph1.add_constraint(C >= 0);
  ph1.add_constraint(C + B <= 2);
  ph1.add_constraint(D >= 0);
  ph1.add_constraint(D + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(C);
  to_fold.insert(D);

  ph1.fold_space_dimensions(to_fold, A);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {C,D} into A ***");

  return ok;
}

// Test folding dimensions into an intermediate dimension.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_coordinates_into_intermediate_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  C_Polyhedron ph1(4);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);
  ph1.add_constraint(A + B <= 2);
  ph1.add_constraint(C >= 0);
  ph1.add_constraint(C + B <= 2);
  ph1.add_constraint(D >= 0);
  ph1.add_constraint(D + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(B);
  to_fold.insert(D);

  ph1.fold_space_dimensions(to_fold, C);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {B,D} into C ***");

  return ok;
}


/*!
 * @verifies PPL-SPEC-001359
 */
bool
folding_correlated_coordinates_into_middle() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron actual(3), expected(1);
  actual.add_constraint(A == 1);
  actual.add_constraint(B-C == 2);
  actual.add_constraint(C >= 0);
  actual.add_constraint(C <= 2);
  actual.minimized_generators();
  Variables_Set folded(A);
  folded.insert(C);
  actual.fold_space_dimensions(folded, B);
  // The retained coordinate ranges over {1}, [2,4], and [0,2].
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 4);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001359
 */
bool
folding_parallel_affine_fibers() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(4), expected(2);
  actual.add_constraint(A-D == 1);
  actual.add_constraint(B-D == 3);
  actual.add_constraint(C-D == -2);
  actual.add_constraint(D >= 0);
  actual.add_constraint(D <= 2);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_constraint(D <= 1);
  actual.fold_space_dimensions(Variables_Set(B, C), A);
  // At each retained D, convexify the offsets {-2,1,3}. Old D is now B.
  expected.add_constraint(A-B >= -2);
  expected.add_constraint(A-B <= 3);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 1);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001359
 */
bool
folding_pending_generator_interval() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(2*B+7*C));
  gs.insert(point(A+3*B+7*C));
  C_Polyhedron actual(gs), expected(2);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_generator(point(2*A+4*B+7*C));
  actual.fold_space_dimensions(Variables_Set(B), A);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 4);
  expected.add_constraint(B == 7);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001359
 */
bool
folding_open_parameter_keeps_closed_offset_faces() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron actual(3), expected(2);
  actual.add_constraint(A-C == 1);
  actual.add_constraint(B-C == 3);
  actual.add_constraint(C > 0);
  actual.add_constraint(C < 2);
  actual.minimized_generators();
  actual.fold_space_dimensions(Variables_Set(B), A);
  expected.add_constraint(A-B >= 1);
  expected.add_constraint(A-B <= 3);
  expected.add_constraint(B > 0);
  expected.add_constraint(B < 2);
  Coefficient numerator, denominator;
  bool included = false;
  Generator witness = point();
  const bool min_ok = actual.minimize(A-B, numerator, denominator,
                                      included, witness)
    && numerator == denominator && included && witness.is_point();
  const bool max_ok = actual.maximize(A-B, numerator, denominator,
                                      included, witness)
    && numerator == 3*denominator && included && witness.is_point();
  return actual == expected && min_ok && max_ok && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001359
 */
bool
folding_free_line_preserves_strict_other_coordinate() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron actual(3), expected(2);
  actual.add_constraint(A == 0);
  actual.add_constraint(B > 0);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.fold_space_dimensions(Variables_Set(C), A);
  expected.add_constraint(B > 0);
  return actual == expected && actual.OK();
}


/*!
 * @verifies PPL-SPEC-001359
 */
bool
folding_unique_affine_copies_recovers_source() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  C_Polyhedron actual(3), expected(3);
  expected.add_constraint(A-B == 1);
  expected.add_constraint(A+C <= 4);
  expected.add_constraint(C >= 0);
  actual = expected;
  actual.expand_space_dimension(A, 2);
  actual.minimized_generators();
  actual.fold_space_dimensions(Variables_Set(D, E), A);
  // Every copy is forced to equal B+1, so folding changes no original point.
  return actual == expected && actual.OK();
}

} // namespace


namespace {
/*!
 * @verifies PPL-SPEC-001359
 */
bool fold_admission_checks_destination_sources_and_self_membership_before_empty_shortcuts() {
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    for (unsigned bad : {0U,1U,2U}) {
      C_Polyhedron actual(3,kind);const C_Polyhedron before(actual);
      Variables_Set sources;Variable destination(1);
      if (bad==0)destination=Variable(3);
      if (bad==1)sources.insert(Variable(3));
      if (bad==2)sources.insert(destination);
      bool caught=false;try { actual.fold_space_dimensions(sources,destination); }
      catch (const std::invalid_argument&) { caught=true; }
      if (!caught || actual!=before)return false;
      actual.fold_space_dimensions(Variables_Set(Variable(0)),Variable(2));
      if (actual!=C_Polyhedron(2,kind) || !actual.OK())return false;
    }
  }
  C_Polyhedron zero(0);bool caught=false;
  try { zero.fold_space_dimensions(Variables_Set(),Variable(0)); }
  catch (const std::invalid_argument&) { caught=true; }
  return caught && zero==C_Polyhedron(0);
}
/*!
 * @verifies PPL-SPEC-001359
 */
bool folding_three_affine_offsets_keeps_attained_offset_faces_and_open_parameter_faces() {
  const Variable A(0),B(1),C(2),D(3);
  for (bool lower_open : {false,true}) for (bool upper_open : {false,true}) {
    NNC_Polyhedron actual(5),expected(3);
    actual.add_constraint(A-D==-2);actual.add_constraint(B-D==1);actual.add_constraint(C-D==4);
    actual.add_constraint(lower_open ? D>0 : D>=0);actual.add_constraint(upper_open ? D<2 : D<=2);
    Variables_Set folded(A);folded.insert(C);
    actual.fold_space_dimensions(folded,B);
    expected.add_constraint(A-B>=-2);expected.add_constraint(A-B<=4);
    expected.add_constraint(lower_open ? B>0 : B>=0);expected.add_constraint(upper_open ? B<2 : B<=2);
    if (actual!=expected || !actual.OK())return false;
    Coefficient n,d;bool attained=false;Generator witness=point();
    if (!actual.minimize(A-B,n,d,attained,witness) || n!=-2*d || !attained
        || !witness.is_point())return false;
    if (!actual.maximize(A-B,n,d,attained,witness) || n!=4*d || !attained
        || !witness.is_point())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001359
 */
bool folding_a_skew_triangle_produces_the_independently_enumerated_quadrilateral() {
  const Variable A(0),B(1),C(2);
  for (bool reverse : {false,true}) {
    Generator_System points;points.set_space_dimension(3);points.insert(point());
    points.insert(point(reverse ? 2*B : A+C));points.insert(point(reverse ? A+C : 2*B));
    C_Polyhedron actual(points);
    actual.fold_space_dimensions(Variables_Set(B),A);
    C_Polyhedron expected(2);expected.add_constraint(A>=0);expected.add_constraint(B>=0);
    expected.add_constraint(B<=1);expected.add_constraint(A+B<=2);
    Generator_System vertices;vertices.insert(point());vertices.insert(point(2*A));
    vertices.insert(point(A+B));vertices.insert(point(B));
    if (actual!=expected || actual!=C_Polyhedron(vertices) || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001359
 */
bool fold_noop_and_latent_empty_histories_preserve_or_reduce_the_literal_frame() {
  const Variable A(0),B(1),C(2);
  NNC_Polyhedron actual(3);actual.add_constraint(A-B==1);actual.add_constraint(C>0);
  const NNC_Polyhedron before(actual);actual.fold_space_dimensions(Variables_Set(),B);
  if (actual!=before || !actual.OK())return false;
  for (dimension_type destination : {0U,1U,2U}) {
    C_Polyhedron empty(3);empty.add_constraint(A==1);empty.add_constraint(A==2);
    const Variable source((destination+1)%3);
    empty.fold_space_dimensions(Variables_Set(source),Variable(destination));
    if (empty!=C_Polyhedron(2,EMPTY) || !empty.OK())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(fold_universe_reduces_dimension);
  DO_TEST(fold_empty_preserves_emptiness);
  DO_TEST(empty_fold_set_preserves_constraints);
  DO_TEST(fold_gopan_example_to_interval);
  DO_TEST(fold_expanded_example_recovers_original);
  // fold_multiple_coordinates_into_higher_coordinate() only fails when using C_Polyhedron and 8 bit coefficients.
#ifdef DERIVED_TEST
  DO_TEST(fold_multiple_coordinates_into_higher_coordinate);
#else
  DO_TEST_F8(fold_multiple_coordinates_into_higher_coordinate);
#endif // !defined(DERIVED_TEST)
  DO_TEST(fold_rays_preserves_expected_cone);
  DO_TEST(fold_coordinates_into_lower_coordinate);
  DO_TEST(fold_coordinates_into_intermediate_coordinate);
  DO_TEST(folding_correlated_coordinates_into_middle);
  DO_TEST(folding_parallel_affine_fibers);
  DO_TEST(folding_pending_generator_interval);
  DO_TEST(folding_open_parameter_keeps_closed_offset_faces);
  DO_TEST(folding_free_line_preserves_strict_other_coordinate);
  DO_TEST(folding_unique_affine_copies_recovers_source);
  DO_TEST(fold_admission_checks_destination_sources_and_self_membership_before_empty_shortcuts);
  DO_TEST(folding_three_affine_offsets_keeps_attained_offset_faces_and_open_parameter_faces);
  DO_TEST(folding_a_skew_triangle_produces_the_independently_enumerated_quadrilateral);
  DO_TEST(fold_noop_and_latent_empty_histories_preserve_or_reduce_the_literal_frame);
END_MAIN
