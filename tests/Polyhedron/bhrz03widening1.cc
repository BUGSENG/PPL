/* Test Polyhedron::BHRZ03_widening_assign().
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
 * @verifies PPL-SPEC-001366
 */
bool
widening_preserves_cube_above_square_face() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(point(A));
  gs1.insert(point(B));
  gs1.insert(point(A + B));
  gs1.insert(point(C));
  gs1.insert(point(A + C));
  gs1.insert(point(B + C));
  gs1.insert(point(A + B + C));
  C_Polyhedron ph1(gs1);

  C_Polyhedron ph1_copy(ph1);

  Generator_System gs2;
  gs2.insert(point(0*C));
  gs2.insert(point(A));
  gs2.insert(point(B));
  gs2.insert(point(A + B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.BHRZ03_widening_assign(ph2);

  bool ok = (ph1 == ph1_copy);

  print_constraints(ph1, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_preserves_containing_halfspace() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);

  C_Polyhedron ph1_copy(ph1);

  C_Polyhedron ph2(2);
  ph2.add_constraint(A >= 0);
  ph2.add_constraint(B >= 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.BHRZ03_widening_assign(ph2);

  bool ok = (ph1 == ph1_copy);

  print_constraints(ph1, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_preserves_triangle_above_square() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(point(2*A));
  gs1.insert(point(2*B));

  C_Polyhedron ph1(gs1);
  C_Polyhedron ph1_copy(ph1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(point(A));
  gs2.insert(point(B));
  gs2.insert(point(A + B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.BHRZ03_widening_assign(ph2);

  bool ok = (ph1 == ph1_copy);

  print_constraints(ph1, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_open_triangles_retains_horizontal_strip() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point(2*A));
  gs1.insert(closure_point(A+B));
  gs1.insert(closure_point(3*A+B));
  NNC_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point(2*A));
  gs2.insert(closure_point(B));
  gs2.insert(closure_point(4*A+B));
  NNC_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B < 1);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_relaxed_triangle_adds_combined_facets() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A - B >= 0);
  ph1.add_constraint(A + B <= 2);
  ph1.add_constraint(B >= 0);

  C_Polyhedron ph2(2);
  ph2.add_constraint(2*A - B >= 0);
  ph2.add_constraint(B >= 0);
  ph2.add_constraint(2*A + B <= 4);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(2*A + B >= 0);
  known_result.add_constraint(2*A - B <= 4);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_nested_sloping_cones_reaches_quadrant() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A - B <= 0);

  C_Polyhedron ph2(2);
  ph2.add_constraint(A >= 0);
  ph2.add_constraint(2*A - B <= 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.BHRZ03_widening_assign(ph2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A >= 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_three_dimensional_rays_reaches_orthant() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(A));
  gs1.insert(ray(B));
  gs1.insert(ray(A + 4*B + 2*C));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(A));
  gs2.insert(ray(B));
  gs2.insert(ray(A + 2*B + 4*C));
  C_Polyhedron ph2(gs2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_with_horizontal_line_retains_remaining_orthant() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(line(A));
  gs1.insert(ray(B));
  gs1.insert(ray(A + B + C));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(line(A));
  gs2.insert(ray(B));
  gs2.insert(ray(A + B + 2*C));
  C_Polyhedron ph2(gs2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** after BHRZ03_widening_assign ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001366
*/
const Generator_System&
aux1_widening_five_dimensional_chain_stabilizes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  static Generator_System gs;
  static bool initialized = false;
  if (!initialized) {
    gs.insert(point());
    gs.insert(ray(C));
    gs.insert(ray(D));
    gs.insert(ray(E));
    gs.insert(ray(A + D));
    gs.insert(ray(A + B + E));
    initialized = true;
  }
  return gs;
}

/*!
  @verifies PPL-SPEC-001366
*/
C_Polyhedron
aux2_widening_five_dimensional_chain_stabilizes(unsigned n) {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  C_Polyhedron ph(aux1_widening_five_dimensional_chain_stabilizes());
  n += 2;
  ph.add_generator(ray(A + (n-1)*B + E));
  if (n % 2 == 0) {
    // Even.
    unsigned m = n / 2;
    ph.add_generator(ray(m*B + E));
    ph.add_generator(ray(A + (m-1)*B + D));
  }
  else {
    // Odd.
    ph.add_generator(ray(n*B + 2*E));
    ph.add_generator(ray(2*A + (n-2)*B + 2*D));
  }
  return ph;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_five_dimensional_chain_stabilizes() {
  // Chain condition for widenings:
  // for each increasing chain of descriptions p_0, p_1, ..., p_i, ...,
  // the sequence q_0, q_1, ..., q_i, ... defined by q_0 = p_0 and
  // for each i >= 1, q_i = q_{i-1} \nabla p_i is ultimately stationary.
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  // Initialization: set q_0.
  C_Polyhedron q_i_minus_1 = aux2_widening_five_dimensional_chain_stabilizes(0);

  for (unsigned i = 1; i <= 100; ++i) {
    print_generators(q_i_minus_1.generators(),
                     "*** Result of the previous iteration ***");

    C_Polyhedron p_i = aux2_widening_five_dimensional_chain_stabilizes(i);
    print_generators(p_i.generators(), "*** New stuff ***");

    C_Polyhedron q_i = q_i_minus_1;
    q_i.upper_bound_assign(p_i);
    print_generators(q_i.generators(),
                     "*** Poly-hull of previous with new ***");

    q_i.BHRZ03_widening_assign(q_i_minus_1);
    print_generators(q_i.generators(),
                     "*** Result of widening poly-hull with new ***");

    if (q_i == q_i_minus_1) {

      C_Polyhedron known_result(5);
      known_result.add_constraint(A >= 0);
      known_result.add_constraint(B >= 0);
      known_result.add_constraint(C >= 0);
      known_result.add_constraint(D >= 0);
      known_result.add_constraint(E >= 0);
      known_result.add_constraint(-A + B + D >= 0);

      bool ok = (q_i == known_result);

      print_constraints(q_i, "*** The constraints of the fix point ***");
      print_generators(q_i, "*** The generators of the fix point ***");

      return ok;
    }
    q_i_minus_1 = q_i;
  }
  return false;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_zero_dimensional_universe_above_empty() {
  C_Polyhedron ph1;
  C_Polyhedron ph2(0, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.BHRZ03_widening_assign(ph2);

  C_Polyhedron known_result;

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.H79_widening_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_halfspace_above_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(B >= 0);

  C_Polyhedron ph2(2);
  ph2.add_constraint(A >= 2);
  ph2.add_constraint(A <= 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.BHRZ03_widening_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.BHRZ03_widening_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_steeper_positive_ray_reaches_first_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(A));
  gs1.insert(ray(A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(A));
  gs2.insert(ray(A + 2*B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_steeper_negative_horizontal_ray_reaches_second_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(-A));
  gs1.insert(ray(-A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(-A));
  gs2.insert(ray(-A + 2*B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_negative_rays_reaches_third_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(-A));
  gs1.insert(ray(-A - B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(-A));
  gs2.insert(ray(-A - 2*B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B <= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_downward_positive_ray_reaches_fourth_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(A));
  gs1.insert(ray(A - B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(A));
  gs2.insert(ray(A - 2*B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_shallower_positive_ray_reaches_first_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(B));
  gs1.insert(ray(A + 2*B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(B));
  gs2.insert(ray(A + B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_shallower_negative_ray_reaches_second_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(B));
  gs1.insert(ray(-A + 2*B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(B));
  gs2.insert(ray(-A + B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_shallower_negative_downward_ray_reaches_third_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(-B));
  gs1.insert(ray(-A - 2*B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(-B));
  gs2.insert(ray(-A - B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B <= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_shallower_positive_downward_ray_reaches_fourth_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(-B));
  gs1.insert(ray(A - 2*B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(-B));
  gs2.insert(ray(A - B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_opposite_horizontal_rays_reaches_upper_halfplane() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(A));
  gs1.insert(ray(A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(A));
  gs2.insert(ray(-A + B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

// The stable case of widening with tokens in Section 7 of
// BagnaraHRZ05SCP must preserve the token budget, including when the
// inputs have different constraint representations.
/*!
 * @verifies PPL-SPEC-001366
 */
bool
stable_widening_keeps_tokens() {
  Variable A(0);

  C_Polyhedron previous(1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  C_Polyhedron current(previous);
  current.add_constraint(2*A >= 0);
  current.add_constraint(A <= 2);

  unsigned tokens = 2;
  current.BHRZ03_widening_assign(previous, &tokens);

  bool ok = current == previous && tokens == 2;
  print_constraints(current, "*** stable widening with tokens ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}

// Increasing the affine dimension is stabilizing for the BHRZ03
// certificate (Definition 11 of BagnaraHRZ05SCP).  The exact interval
// can therefore be retained without spending a token, even though the
// arguments differ.
/*!
 * @verifies PPL-SPEC-001366
 */
bool
certificate_decrease_keeps_tokens() {
  Variable A(0);

  C_Polyhedron previous(1);
  previous.add_constraint(A == 0);
  C_Polyhedron current(1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 1);
  const C_Polyhedron known_result(current);

  unsigned tokens = 2;
  current.BHRZ03_widening_assign(previous, &tokens);

  bool ok = current == known_result && tokens == 2;
  print_constraints(current, "*** precise dimension-increasing widening ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}

// Expanding intervals have the same certificate.  The last token keeps
// the first upper bound; the next widening must produce the half-line
// with the unchanged lower bound.  See BagnaraHRZ05SCP, Section 7.
/*!
 * @verifies PPL-SPEC-001366
 */
bool
widening_spends_last_token_before_extrapolating() {
  Variable A(0);

  C_Polyhedron previous(1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  C_Polyhedron current(1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 2);
  const C_Polyhedron first_expected(current);

  unsigned tokens = 1;
  current.BHRZ03_widening_assign(previous, &tokens);
  bool ok = current == first_expected && tokens == 0;

  previous = current;
  current = C_Polyhedron(1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 3);
  current.BHRZ03_widening_assign(previous, &tokens);

  C_Polyhedron known_result(1);
  known_result.add_constraint(A >= 0);
  ok = ok && current == known_result && tokens == 0;
  print_constraints(current, "*** widening after the last token ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}

// Common boundary points can disappear under H79 widening.  Definition 13
// of BagnaraHRZ05SCP combines the two tilted facets meeting at the origin,
// retaining the strip's lower boundary.  Combining a strict and a
// non-strict facet must retain a strict lower bound in the NNC examples.
// The extra coordinates test an affine hull
// equality and an unconstrained line without changing the planar geometry.
/*!
 * @verifies PPL-SPEC-001365
 * @verifies PPL-SPEC-001366
 */
template <typename PH>
bool
check_combined_facets(const bool strict, const bool embedded,
                      const bool from_generators) {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  const dimension_type dim = embedded ? 4 : 2;
  PH previous(dim);
  previous.add_constraint(strict ? B - A > 0 : B - A >= 0);
  previous.add_constraint(B + A >= 0);
  previous.add_constraint(B <= 1);
  PH current(dim);
  current.add_constraint(strict ? 2*B - A > 0 : 2*B - A >= 0);
  current.add_constraint(2*B + A >= 0);
  current.add_constraint(B <= 1);
  PH expected(dim);
  expected.add_constraint(strict ? B > 0 : B >= 0);
  expected.add_constraint(B <= 1);
  PH h79_expected(dim);
  h79_expected.add_constraint(B <= 1);
  if (embedded) {
    previous.add_constraint(C == 0);
    current.add_constraint(C == 0);
    expected.add_constraint(C == 0);
    h79_expected.add_constraint(C == 0);
  }
  if (from_generators) {
    previous = PH(previous.minimized_generators());
    current = PH(current.minimized_generators());
  }
  const PH previous_copy(previous);
  const PH current_copy(current);
  PH standard(current);
  standard.H79_widening_assign(previous);
  current.BHRZ03_widening_assign(previous);
  const bool ok = current_copy.contains(previous_copy)
    && previous == previous_copy && current.contains(current_copy)
    && standard == h79_expected && current == expected
    && current != standard;
  print_constraints(current, "*** widening by combining tilted facets ***");
  return ok;
}

/*!
  @verifies PPL-SPEC-001365
  @verifies PPL-SPEC-001366
*/
bool
combined_facet_widening_across_topologies_and_representations() {
  bool ok = true;
  for (unsigned embedded = 0; embedded != 2; ++embedded) {
    for (unsigned generators = 0; generators != 2; ++generators) {
      ok &= check_combined_facets<C_Polyhedron>(false, embedded, generators);
      ok &= check_combined_facets<NNC_Polyhedron>(true, embedded, generators);
    }
  }
  return ok;
}

// Each old axis vertex saturates only one discarded facet of the larger
// pentagon.  Keeping those singleton facets recovers the triangle bounded
// by the axes and A+B<=3; H79 retains only the diagonal upper bound.
/*!
 * @verifies PPL-SPEC-001365
 * @verifies PPL-SPEC-001366
 */
template <typename PH>
bool
check_singleton_facets(const bool strict, const bool from_generators) {
  Variable A(0);
  Variable B(1);
  PH previous(2);
  previous.add_constraint(strict ? A < 2 : A <= 2);
  previous.add_constraint(strict ? B < 2 : B <= 2);
  previous.add_constraint(strict ? A + B > 2 : A + B >= 2);
  previous.add_constraint(A + B <= 3);
  PH current(2);
  current.add_constraint(strict ? A > 0 : A >= 0);
  current.add_constraint(strict ? B > 0 : B >= 0);
  current.add_constraint(2*A <= 5);
  current.add_constraint(2*B <= 5);
  current.add_constraint(A + B <= 3);
  PH expected(2);
  expected.add_constraint(strict ? A > 0 : A >= 0);
  expected.add_constraint(strict ? B > 0 : B >= 0);
  expected.add_constraint(A + B <= 3);
  PH h79_expected(2);
  h79_expected.add_constraint(A + B <= 3);
  if (from_generators) {
    previous = PH(previous.minimized_generators());
    current = PH(current.minimized_generators());
  }
  const PH previous_copy(previous);
  const PH current_copy(current);
  PH standard(current);
  standard.H79_widening_assign(previous);
  current.BHRZ03_widening_assign(previous);
  const bool ok = current_copy.contains(previous_copy)
    && previous == previous_copy && current.contains(current_copy)
    && standard == h79_expected && standard.contains(current)
    && current == expected;
  print_constraints(current, "*** widening with singleton boundary facets ***");
  return ok;
}

/*!
  @verifies PPL-SPEC-001365
  @verifies PPL-SPEC-001366
*/
bool
singleton_facet_widening_across_topologies() {
  bool ok = true;
  for (unsigned generators = 0; generators != 2; ++generators) {
    ok &= check_singleton_facets<C_Polyhedron>(false, generators);
    ok &= check_singleton_facets<NNC_Polyhedron>(true, generators);
  }
  return ok;
}

// The three old vertices remain vertices of a surrounding hexagon.
// Combining the incident facets gives another bounded triangle: its
// certificate has the same dimensions and three facets/vertices as the
// previous triangle, so it cannot certify convergence.  The new outward
// points then give evolution rays spanning the plane.  Widening must not
// return the bounded intermediate triangle merely because it improves H79.
/*!
 * @verifies PPL-SPEC-001366
 */
bool
unstable_facet_combination_widens_to_universe() {
  Variable A(0);
  Variable B(1);
  Generator_System old_gs;
  old_gs.insert(point(0*B));
  old_gs.insert(point(4*A));
  old_gs.insert(point(4*B));
  C_Polyhedron previous(old_gs);
  Generator_System new_gs(old_gs);
  new_gs.insert(point(2*A - B));
  new_gs.insert(point(3*A + 3*B));
  new_gs.insert(point(-A + 2*B));
  C_Polyhedron current(new_gs);
  const C_Polyhedron previous_copy(previous);
  const C_Polyhedron current_copy(current);
  current.BHRZ03_widening_assign(previous);
  print_constraints(current, "*** widening after non-stabilizing combination ***");
  return current_copy.contains(previous_copy)
    && previous == previous_copy && current.is_universe();
}

/*!
 * @verifies PPL-SPEC-001365
 * @verifies PPL-SPEC-001366
 */
bool
genuine_h79_boundary_does_not_keep_spurious_facet() {
  Variable A(0);
  Variable B(1);
  for (unsigned strict = 0; strict != 2; ++strict) {
    NNC_Polyhedron previous(2);
    previous.add_constraint(A >= 0);
    previous.add_constraint(strict ? B > 0 : B >= 0);
    previous.add_constraint(A + B <= 1);
    NNC_Polyhedron current(2);
    current.add_constraint(strict ? B > 0 : B >= 0);
    current.add_constraint(A + B >= 0);
    current.add_constraint(2*A + B <= 4);
    current.add_constraint(-A + 2*B <= 3);
    NNC_Polyhedron expected(2);
    expected.add_constraint(strict ? B > 0 : B >= 0);
    const NNC_Polyhedron previous_copy(previous);
    const NNC_Polyhedron current_copy(current);
    NNC_Polyhedron standard(current);
    standard.H79_widening_assign(previous);
    current.BHRZ03_widening_assign(previous);
    // The origin saturates the discarded A+B>=0, but is already on
    // H79's genuine boundary B=0, even when B>0 excludes that boundary.
    // It must not retain the extra facet.  The other old vertices give
    // no new facets, and evolution rays span the plane before intersecting
    // H79.  The result is exactly the halfplane, not the smaller wedge.
    print_constraints(current, "*** widening on a genuine H79 boundary ***");
    if (!current_copy.contains(previous_copy) || previous != previous_copy
        || !current.contains(current_copy) || standard != expected
        || current != expected) {
      print_constraints(expected, "*** expected halfplane ***");
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(widening_preserves_cube_above_square_face);
  DO_TEST(widening_preserves_containing_halfspace);
  DO_TEST(widening_preserves_triangle_above_square);
  DO_TEST(widening_open_triangles_retains_horizontal_strip);
  DO_TEST(widening_relaxed_triangle_adds_combined_facets);
  DO_TEST(widening_nested_sloping_cones_reaches_quadrant);
  DO_TEST(widening_three_dimensional_rays_reaches_orthant);
  DO_TEST(widening_with_horizontal_line_retains_remaining_orthant);
  DO_TEST(widening_five_dimensional_chain_stabilizes);
  DO_TEST(widening_zero_dimensional_universe_above_empty);
  DO_TEST(widening_halfspace_above_empty);
  DO_TEST(widening_steeper_positive_ray_reaches_first_quadrant);
  DO_TEST(widening_steeper_negative_horizontal_ray_reaches_second_quadrant);
  DO_TEST(widening_negative_rays_reaches_third_quadrant);
  DO_TEST(widening_downward_positive_ray_reaches_fourth_quadrant);
  DO_TEST(widening_shallower_positive_ray_reaches_first_quadrant);
  DO_TEST(widening_shallower_negative_ray_reaches_second_quadrant);
  DO_TEST(widening_shallower_negative_downward_ray_reaches_third_quadrant);
  DO_TEST(widening_shallower_positive_downward_ray_reaches_fourth_quadrant);
  DO_TEST(widening_opposite_horizontal_rays_reaches_upper_halfplane);
  DO_TEST(stable_widening_keeps_tokens);
  DO_TEST(certificate_decrease_keeps_tokens);
  DO_TEST(widening_spends_last_token_before_extrapolating);
  DO_TEST(combined_facet_widening_across_topologies_and_representations);
  DO_TEST(singleton_facet_widening_across_topologies);
  DO_TEST(unstable_facet_combination_widens_to_universe);
  DO_TEST(genuine_h79_boundary_does_not_keep_spurious_facet);
END_MAIN
