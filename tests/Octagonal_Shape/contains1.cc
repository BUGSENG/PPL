/* Test Octagonal_Shape::contains().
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
    @verifies PPL-SPEC-001156
*/
bool
zero_dimensional_universe_contains_itself() {
  TOctagonal_Shape oc1;
  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2;
  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
octagonal_halfspaces_contain_an_additional_fixed_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(C >= 0);
  oc1.add_constraint(B + C >= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(A == 0);
  oc2.add_constraint(C >= 0);
  oc2.add_constraint(B + C >= 1);

  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
orthant_contains_its_redundant_sum_refinement() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(D >= 0);
  cs.insert(C >= 0);
  cs.insert(B >= 0);
  cs.insert(A >= 0);

  TOctagonal_Shape oc1(cs);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(cs);
  oc2.add_constraint(A + B >= 0);

  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
nonnegative_octagon_contains_the_origin() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs1;
  cs1.insert(A + D >= 0);
  cs1.insert(C >= 0);
  cs1.insert(B >= 0);
  cs1.insert(A == 0);
  TOctagonal_Shape oc1(cs1);

  print_constraints(oc1, "*** oc1 ***");

  Constraint_System cs2;
  cs2.insert(D == 0);
  cs2.insert(C == 0);
  cs2.insert(B == 0);
  cs2.insert(A == 0);
  TOctagonal_Shape oc2(cs2);

  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
zero_dimensional_universe_contains_empty_and_universe() {
  TOctagonal_Shape oc1(0);
  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(0, EMPTY);
  print_constraints(oc2, "*** oc2 ***");

  TOctagonal_Shape oc3(0);
  print_constraints(oc3, "*** oc3 ***");

  bool contained1 = oc1.contains(oc2);
  bool contained2 = oc1.contains(oc3);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained1 ? "true" : "false") << endl;
  nout << "*** oc1.contains(oc3) ***" << endl;
  nout << (contained2 ? "true" : "false") << endl;

  return contained1 && contained2;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
successive_equality_refinements_remain_contained() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs1;
  cs1.insert(C + D == 0);
  cs1.insert(A - B <= 0);
  cs1.insert(A == 0);
  TOctagonal_Shape oc1(4);
  oc1.add_constraints(cs1);

  print_constraints(oc1, "*** oc1 ***");

  Constraint_System cs2(cs1);
  cs2.insert(D == 0);
  TOctagonal_Shape oc2(4);
  oc2.add_constraints(cs2);

  print_constraints(oc2, "*** oc2 ***");

  Constraint_System cs3(cs2);
  cs3.insert(B == 0);
  cs3.insert(B + C <= 0);
  TOctagonal_Shape oc3(4);
  oc3.add_constraints(cs3);

  print_constraints(oc3, "*** oc3 ***");

  bool contained1 = oc1.contains(oc2);
  bool contained2 = oc1.contains(oc3);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained1 ? "true" : "false") << endl;
  nout << "*** oc1.contains(oc3) ***" << endl;
  nout << (contained2 ? "true" : "false") << endl;

  return contained1 && contained2;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
negative_cycles_and_unary_conflicts_are_contained_as_empty_sets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs1;
  cs1.insert(A - B <= 0);
  TOctagonal_Shape oc1(4);
  oc1.add_constraints(cs1);

  print_constraints(oc1, "*** oc1 ***");

  Constraint_System cs2(cs1);
  cs2.insert(D == 0);
  cs2.insert(A - B <= 0);
  cs2.insert(B - C <= 3);
  cs2.insert(C - D <= -1);
  cs2.insert(D - A <= -3);
  TOctagonal_Shape oc2(4);

  // The octagon oc2 is empty, since it has a negative cycle.
  oc2.add_constraints(cs2);

  print_constraints(oc2, "*** oc2 ***");

  Constraint_System cs3(cs1);
  cs3.insert(B <= 2);
  cs3.insert(B >= 5);
  TOctagonal_Shape oc3(4);

  // The octagon oc3 is empty.
  oc3.add_constraints(cs3);

  print_constraints(oc3, "*** oc3 ***");

  bool contained1 = oc1.contains(oc2);
  bool contained2 = oc1.contains(oc3);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained1 ? "true" : "false") << endl;
  nout << "*** oc1.contains(oc3) ***" << endl;
  nout << (contained2 ? "true" : "false") << endl;

  return contained1 && contained2;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
positive_dimensional_universe_strictly_contains_empty() {
  TOctagonal_Shape oc1(3, UNIVERSE);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3, EMPTY);

  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);
  bool strictly_contained = oc1.strictly_contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  nout << "*** oc1.strictly_contains(oc2) ***" << endl;
  nout << (strictly_contained ? "true" : "false") << endl;

  return contained && strictly_contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
containment_rejects_incompatible_dimensions() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(x - y >= 0);

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x - y == 0);

  try {
    // This is an invalid use of Polyhedron::contains(): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    oc1.contains(oc2);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
zero_dimensional_empty_does_not_contain_universe() {
  TOctagonal_Shape oc1(0, EMPTY);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(0);

  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (!contained ? "true" : "false") << endl;

  return !contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
weaker_sum_bound_prevents_containment_despite_a_fixed_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(C <= 0);
  oc1.add_constraint(B + C <= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(A == 0);
  oc2.add_constraint(C <= 0);
  oc2.add_constraint(B + C <= 2);

  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (!contained ? "true" : "false") << endl;

  return !contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
empty_octagon_does_not_contain_universe() {
  TOctagonal_Shape oc1(3, EMPTY);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3, UNIVERSE);

  print_constraints(oc2, "*** oc2 ***");

  bool contained = oc1.contains(oc2);

  nout << "*** oc1.contains(oc2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return !contained;
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_signed_segment() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape outer(2);
  outer.add_constraint(A + B == 2);
  outer.add_constraint(A >= 0);
  outer.add_constraint(A <= 4);
  TOctagonal_Shape inner(outer);
  inner.add_constraint(A >= 1);
  inner.add_constraint(A <= 3);
  // (t, 2-t), 1 <= t <= 3, is a proper subsegment of 0 <= t <= 4.
  return outer.strictly_contains(inner) && !inner.strictly_contains(outer)
    && outer.contains(inner) && !inner.contains(outer);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_equal_signed_presentations() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape by_A(2);
  by_A.add_constraint(A + B == 2);
  by_A.add_constraint(A >= 0);
  by_A.add_constraint(A <= 4);
  TOctagonal_Shape by_B(2);
  by_B.add_constraint(A + B == 2);
  by_B.add_constraint(B >= -2);
  by_B.add_constraint(B <= 2);
  // Substituting B=2-A makes the two interval descriptions identical.
  return !by_A.strictly_contains(by_B) && !by_B.strictly_contains(by_A)
    && by_A.contains(by_B) && by_B.contains(by_A);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_nested_diamonds() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape outer(2);
  outer.add_constraint(A + B <= 4);
  outer.add_constraint(A - B <= 4);
  outer.add_constraint(-A + B <= 4);
  outer.add_constraint(-A - B <= 4);
  TOctagonal_Shape inner(2);
  inner.add_constraint(A + B <= 2);
  inner.add_constraint(A - B <= 2);
  inner.add_constraint(-A + B <= 2);
  inner.add_constraint(-A - B <= 2);
  // These are |A|+|B| <= 4 and |A|+|B| <= 2; (4,0) proves properness.
  return outer.strictly_contains(inner) && !inner.strictly_contains(outer)
    && outer.contains(inner) && !inner.contains(outer);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_incomparable_diamonds() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape origin(2);
  origin.add_constraint(A + B <= 2);
  origin.add_constraint(A - B <= 2);
  origin.add_constraint(-A + B <= 2);
  origin.add_constraint(-A - B <= 2);
  TOctagonal_Shape shifted(2);
  shifted.add_constraint(A + B <= 4);
  shifted.add_constraint(A - B <= 4);
  shifted.add_constraint(-A + B <= 0);
  shifted.add_constraint(-A - B <= 0);
  // Radius-two diamonds centered at (0,0) and (2,0): witnesses (-2,0),(4,0).
  return !origin.strictly_contains(shifted) && !shifted.strictly_contains(origin)
    && !origin.contains(shifted) && !shifted.contains(origin);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_disjoint_signed_lines() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape through_origin(2);
  through_origin.add_constraint(A + B == 0);
  TOctagonal_Shape translated(2);
  translated.add_constraint(A + B == 2);
  return !through_origin.strictly_contains(translated)
    && !translated.strictly_contains(through_origin)
    && !through_origin.contains(translated) && !translated.contains(through_origin);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_triangle_and_signed_face() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape triangle(2);
  triangle.add_constraint(A >= 0);
  triangle.add_constraint(B >= 0);
  triangle.add_constraint(A + B <= 4);
  TOctagonal_Shape face(triangle);
  face.add_constraint(A + B == 4);
  // (0,0) is excluded by the face; its endpoints are (0,4) and (4,0).
  return triangle.strictly_contains(face) && !face.strictly_contains(triangle)
    && triangle.contains(face) && !face.contains(triangle);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_signed_closure_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TOctagonal_Shape outer(3);
  outer.add_constraint(A + B <= 4);
  outer.add_constraint(A - B <= 4);
  outer.add_constraint(-A + B <= 4);
  outer.add_constraint(-A - B <= 4);
  outer.add_constraint(C - A == 2);
  TOctagonal_Shape inner(outer);
  inner.add_constraint(B + C <= 4);
  // C=A+2: the new cut is A+B<=2. (4,0,6) separates; (0,0,2) is common.
  const bool pending = outer.strictly_contains(inner)
    && !inner.strictly_contains(outer);
  (void) outer.minimized_constraints();
  (void) inner.minimized_constraints();
  return pending && outer.strictly_contains(inner)
    && !inner.strictly_contains(outer);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_pending_signed_contradiction() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TOctagonal_Shape nonempty(3);
  nonempty.add_constraint(A + B <= 0);
  TOctagonal_Shape latent(3);
  latent.add_constraint(A + B <= 0);
  latent.add_constraint(C - B <= 0);
  latent.add_constraint(A + C >= 2);
  TOctagonal_Shape empty(3, EMPTY);
  // C<=B and A+B<=0 imply A+C<=0, contradicting A+C>=2.
  const bool pending = nonempty.strictly_contains(latent)
    && !latent.strictly_contains(nonempty)
    && !latent.strictly_contains(empty) && !empty.strictly_contains(latent);
  (void) latent.minimized_constraints();
  return pending && nonempty.strictly_contains(latent)
    && !latent.strictly_contains(nonempty);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_empty_self_and_zero_dimension() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape line(2);
  line.add_constraint(A + B == 1);
  TOctagonal_Shape empty(2, EMPTY);
  TOctagonal_Shape universe(2);
  TOctagonal_Shape universe0(0);
  TOctagonal_Shape empty0(0, EMPTY);
  return line.strictly_contains(empty) && universe.strictly_contains(line)
    && !empty.strictly_contains(line) && !line.strictly_contains(universe)
    && !line.strictly_contains(line) && !empty.strictly_contains(empty)
    && !universe.strictly_contains(universe)
    && universe0.strictly_contains(empty0) && !empty0.strictly_contains(universe0)
    && !universe0.strictly_contains(universe0) && !empty0.strictly_contains(empty0);
}

/*!
    @verifies PPL-SPEC-001156
*/
bool
strict_dimension_exceptions() {
  Variable A(0);
  Variable B(1);
  TOctagonal_Shape small(1);
  small.add_constraint(A == 1);
  TOctagonal_Shape large(2);
  large.add_constraint(A + B == 0);
  const TOctagonal_Shape saved_small(small);
  const TOctagonal_Shape saved_large(large);
  TOctagonal_Shape empty0(0, EMPTY);
  TOctagonal_Shape empty1(1, EMPTY);
  bool caught_small = false;
  bool caught_large = false;
  bool caught_empty = false;
  try {
    small.strictly_contains(large);
  }
  catch (const std::invalid_argument&) {
    caught_small = true;
  }
  try {
    large.strictly_contains(small);
  }
  catch (const std::invalid_argument&) {
    caught_large = true;
  }
  try {
    empty0.strictly_contains(empty1);
  }
  catch (const std::invalid_argument&) {
    caught_empty = true;
  }
  return caught_small && caught_large && caught_empty
    && small == saved_small && large == saved_large
    && empty0.space_dimension() == 0 && empty1.space_dimension() == 1
    && empty0.is_empty() && empty1.is_empty();
}

#if PPL_SUPPORTED_FLOAT && defined(PPL_GMP_INTEGERS)
/*! @verifies PPL-SPEC-001156 Checks exact path implication after rounding. */
bool
rounded_paths_prove_containment_and_equality() {
  const Variable a(0), b(1), c(2), d(3);
  Coefficient large = 1;
  large <<= std::numeric_limits<float>::digits + 1;
  Octagonal_Shape<float> chain(4);
  chain.add_constraint(a - b <= large);
  chain.add_constraint(b - c <= 1);
  chain.add_constraint(c - d <= -large);

  // Both ways of parenthesizing the three path weights can round upward,
  // but their exact sum is 1 and that bound is attained.
  Octagonal_Shape<float> explicit_bound(chain);
  explicit_bound.add_constraint(a - d <= 1);
  Octagonal_Shape<float> strict_bound(chain);
  strict_bound.add_constraint(a - d <= 0);
  return explicit_bound.contains(chain) && chain.contains(explicit_bound)
    && explicit_bound == chain && !(explicit_bound != chain)
    && explicit_bound.hash_code() == chain.hash_code()
    && !explicit_bound.strictly_contains(chain)
    && !chain.strictly_contains(explicit_bound)
    && !strict_bound.contains(chain) && chain.strictly_contains(strict_bound)
    && chain.contains(chain) && !chain.strictly_contains(chain);
}
#endif

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_universe_contains_itself);
  DO_TEST(octagonal_halfspaces_contain_an_additional_fixed_coordinate);
  DO_TEST(orthant_contains_its_redundant_sum_refinement);
  DO_TEST(nonnegative_octagon_contains_the_origin);
  DO_TEST(zero_dimensional_universe_contains_empty_and_universe);
  DO_TEST(successive_equality_refinements_remain_contained);
  DO_TEST(negative_cycles_and_unary_conflicts_are_contained_as_empty_sets);
  DO_TEST(positive_dimensional_universe_strictly_contains_empty);
  DO_TEST(containment_rejects_incompatible_dimensions);
  DO_TEST(zero_dimensional_empty_does_not_contain_universe);
  DO_TEST(weaker_sum_bound_prevents_containment_despite_a_fixed_coordinate);
  DO_TEST(empty_octagon_does_not_contain_universe);
  DO_TEST(strict_signed_segment);
  DO_TEST(strict_equal_signed_presentations);
  DO_TEST(strict_nested_diamonds);
  DO_TEST(strict_incomparable_diamonds);
  DO_TEST(strict_disjoint_signed_lines);
  DO_TEST(strict_triangle_and_signed_face);
  DO_TEST(strict_signed_closure_history);
  DO_TEST(strict_pending_signed_contradiction);
  DO_TEST(strict_empty_self_and_zero_dimension);
  DO_TEST(strict_dimension_exceptions);
#if PPL_SUPPORTED_FLOAT && defined(PPL_GMP_INTEGERS)
  DO_TEST(rounded_paths_prove_containment_and_equality);
#endif
END_MAIN
