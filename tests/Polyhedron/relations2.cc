/* Test Polyhedron::relation_with(c) and Polyhedron::relation_with(g).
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
#include <limits>

using namespace IO_Operators;

namespace {

/*!
 * @verifies PPL-SPEC-001332
 */
bool
line_and_halfstrip_strictly_intersect_equality() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(line(A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(ray(A));
  gs2.insert(point(B));
  gs2.insert(point(-B));
  C_Polyhedron ph2(gs2);

  Poly_Con_Relation rel1 = ph1.relation_with(A == 0);
  Poly_Con_Relation rel2 = ph2.relation_with(A == 0);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  nout << "ph1.relation_with(A == 0) == " << rel1 << endl;
  nout << "ph2.relation_with(A == 0) == " << rel2 << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();
  return rel1 == known_result && rel2 == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
vertical_line_strictly_intersects_open_halfspace() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(A));
  gs.insert(line(B));
  C_Polyhedron ph(gs);

  Poly_Con_Relation rel = ph.relation_with(B > 0);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(B > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();
  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001333
 */
bool
pending_constraints_exclude_diagonal_ray() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 2);
  ph.add_constraint(B == 0);

  Poly_Gen_Relation rel = ph.relation_with(ray(A + B));

  Poly_Gen_Relation known_rel = Poly_Gen_Relation::nothing();

  bool ok = (rel == known_rel);

  print_constraints(ph, "*** ph ***");
  nout << "ph.relation_with(ray(A + B)) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
pending_generator_quadrant_strictly_intersects_equality() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  ph.constraints();
  ph.add_generator(ray(A));
  ph.add_generator(ray(B));

  Poly_Con_Relation rel = ph.relation_with(A == 0);

  Poly_Con_Relation known_rel = Poly_Con_Relation::strictly_intersects();

  bool ok = (rel == known_rel);

  print_constraints(ph, "*** ph ***");
  nout << "ph.relation_with(A == 0) == " << rel << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
line_and_halfstrip_strictly_intersect_periodic_layers() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(line(A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(ray(A));
  gs2.insert(point(B));
  gs2.insert(point(-B));
  C_Polyhedron ph2(gs2);

  Poly_Con_Relation rel1 = ph1.relation_with((A %= 0) / 5);
  Poly_Con_Relation rel2 = ph2.relation_with((A %= 0) / 5);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  nout << "ph1.relation_with((A %= 0) / 5) == " << rel1 << endl;
  nout << "ph2.relation_with((A %= 0) / 5) == " << rel2 << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();
  return rel1 == known_result && rel2 == known_result;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
singleton_saturates_integral_congruence() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(A));
  C_Polyhedron ph(gs);

  Poly_Con_Relation rel = ph.relation_with(A %= 0);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(A %= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();
  return rel == known_result;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
bounded_interval_is_disjoint_from_shifted_layers() {
  Variable A(0);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 2);
  ph.add_constraint(A <= 4);

  Poly_Con_Relation rel = ph.relation_with((A %= 1) / 4);

  Poly_Con_Relation known_rel = Poly_Con_Relation::is_disjoint();

  bool ok = (rel == known_rel);

  print_constraints(ph, "*** ph ***");
  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with((A %= 1) / 4) == " << rel << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
rational_fixed_coordinate_misses_periodic_layers() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(2*A, 3));
//  ph.add_generator(point(-A));
  ph.add_generator(ray(B));

  Poly_Con_Relation rel1 = ph.relation_with(A %= 0);

  Poly_Con_Relation rel2 = ph.relation_with((A %= 1) / 5);

  Poly_Con_Relation known_rel = Poly_Con_Relation::is_disjoint();

  bool ok = (rel1 == known_rel && rel2 == known_rel);

  print_constraints(ph, "*** ph ***");
  nout << "ph.relation_with(A %= 0) == " << rel1 << endl;
  nout << "ph.relation_with((A %= 1) / 5) == " << rel2 << endl;

  return ok;
}


// A query may update the representations, but must preserve the represented
// set. Expected relations below follow directly from each stated projection.
/*! @verifies PPL-SPEC-001334 Checks literal congruence relations before and after representation changes. */
template <typename PH>
bool
check_congruence_relation(PH& ph, const Congruence& cg,
                          const Poly_Con_Relation& expected) {
  const PH before(ph);
  const Poly_Con_Relation first = ph.relation_with(cg);
  const Poly_Con_Relation second = ph.relation_with(cg);
  nout << "cg = " << cg << ", relation = " << first
       << ", expected = " << expected << '\n';
  return first == expected && second == expected && ph == before && ph.OK();
}

/*!
  @verifies PPL-SPEC-001334
*/
template <typename PH>
bool
check_incompatible_congruence(PH& ph) {
  const PH before(ph);
  const Variable outside(ph.space_dimension());
  try {
    ph.relation_with((outside %= 0) / 2);
    return false;
  }
  catch (const std::invalid_argument&) {
    return ph == before && ph.OK();
  }
}

/*!
  @verifies PPL-SPEC-001334
*/
template <typename PH>
bool
check_rational_singleton(int numerator, unsigned denominator,
                         const Coefficient& scale) {
  const Variable A(0);
  PH ph(1);
  ph.add_constraint(denominator*A == numerator);
  // The left hand side is exactly scale*numerator on the singleton.
  // A residue shifted by 1 misses it, whereas a shift by 0 includes it.
  const Congruence included
    = (denominator*scale*A %= scale*numerator) / 3;
  const Congruence disjoint
    = (denominator*scale*A %= scale*numerator+1) / 3;
  const Poly_Con_Relation lies_on_layer = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();
  return check_congruence_relation(ph, included, lies_on_layer)
    && check_congruence_relation(ph, disjoint,
                                 Poly_Con_Relation::is_disjoint());
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
normalized_singletons_preserve_congruence_coefficients() {
  // Equality normalization may reverse the sign and remove common factors.
  // Point divisors must also be retained when selecting congruence layers.
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2)
    for (int numerator = -5; numerator <= 5; numerator += 10)
      for (unsigned denominator = 1; denominator <= 3; ++denominator) {
        ok = check_rational_singleton<C_Polyhedron>(numerator, denominator,
                                                    sign*6) && ok;
        ok = check_rational_singleton<NNC_Polyhedron>(numerator, denominator,
                                                      sign*6) && ok;
      }
  // The equality 3*A=0 normalizes to A=0, but 3*A at A=2 is 6,
  // a congruence layer modulo 2. Its common factor must be preserved.
  const Variable A(0);
  C_Polyhedron closed(1);
  closed.add_constraint(A == 2);
  NNC_Polyhedron nnc(closed);
  const Poly_Con_Relation included = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();
  ok = check_congruence_relation(closed, (3*A %= 0) / 2, included) && ok;
  ok = check_congruence_relation(nnc, (3*A %= 0) / 2, included) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
large_negative_cancellation_preserves_layer_shift() {
  // Preserve the originally observed large, negative shifted cancellation.
  // A-B=-1, B=0 makes -K*(A-B)-(K-1) equal to 1, which is not 2 modulo 3.
  const Variable A(0), B(1);
  Coefficient k = 1;
  mul_2exp_assign(k, k,
                  std::numeric_limits<Coefficient>::is_bounded
                    ? 2U : 80);
  ++k;
  const Linear_Expression objective = -k*(A-B)-(k-1);
  const Congruence cg = (objective %= 2) / 3;
  C_Polyhedron closed(2);
  closed.add_constraint(A-B == -1);
  closed.add_constraint(B == 0);
  NNC_Polyhedron nnc(closed);
  return check_congruence_relation(closed, cg,
                                  Poly_Con_Relation::is_disjoint())
    && check_congruence_relation(nnc, cg,
                                 Poly_Con_Relation::is_disjoint());
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
rational_interval_endpoint_layer_contacts() {
  // The congruence layers are A=1/2+2*k. The interval [-5/2,-3/2]
  // meets only the layer at its upper endpoint, while [-11/6,-5/3]
  // lies strictly between the adjacent layers -7/2 and -3/2.
  const Variable A(0);
  const Congruence grid = (2*A %= 1) / 4;
  const Congruence signed_grid = (-2*A %= -1) / 4;
  const Congruence scaled_grid = (6*A %= 3) / 12;
  C_Polyhedron touching(1);
  touching.add_constraint(2*A >= -5);
  touching.add_constraint(2*A <= -3);
  C_Polyhedron between(1);
  between.add_constraint(6*A >= -11);
  between.add_constraint(3*A <= -5);
  C_Polyhedron crossing(1);
  crossing.add_constraint(6*A >= -11);
  crossing.add_constraint(3*A <= -4);
  bool ok = true;
  const Congruence variants[] = { grid, signed_grid, scaled_grid };
  for (const Congruence& variant : variants) {
    ok = check_congruence_relation(touching, variant,
                                  Poly_Con_Relation::strictly_intersects())
      && ok;
    ok = check_congruence_relation(between, variant,
                                  Poly_Con_Relation::is_disjoint()) && ok;
    ok = check_congruence_relation(crossing, variant,
                                  Poly_Con_Relation::strictly_intersects())
      && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
open_interval_endpoints_control_layer_intersection() {
  // Opening the only congruence-layer endpoint removes the intersection.
  // Conversely, A in (-3/2,1/2) misses both neighboring layers: each
  // closed variant meets the corresponding retained endpoint.
  const Variable A(0);
  const Congruence cg = (2*A %= 1) / 4;
  bool ok = true;
  for (unsigned endpoints = 0; endpoints != 4; ++endpoints) {
    NNC_Polyhedron ph(1);
    ph.add_constraint((endpoints & 1) != 0 ? 2*A > -3 : 2*A >= -3);
    ph.add_constraint((endpoints & 2) != 0 ? 2*A < 1 : 2*A <= 1);
    const Poly_Con_Relation expected = endpoints == 3
      ? Poly_Con_Relation::is_disjoint()
      : Poly_Con_Relation::strictly_intersects();
    ok = check_congruence_relation(ph, cg, expected) && ok;
  }
  NNC_Polyhedron upper_open(1);
  upper_open.add_constraint(2*A >= -5);
  upper_open.add_constraint(2*A < -3);
  ok = check_congruence_relation(upper_open, cg,
                                Poly_Con_Relation::is_disjoint()) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
rational_generator_projection_preserves_layer_contacts() {
  // Exercise normalized divisor signs in a generator representation:
  // A=-11/6 and A=-5/3. Its projection stays between congruence layers.
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point(11*A-2*B, -6));
  gs.insert(point(-10*A+2*B, 6));
  C_Polyhedron closed(gs);
  NNC_Polyhedron nnc(gs);
  const Congruence cg = (2*A %= 1) / 4;
  bool ok = check_congruence_relation(closed, cg,
                                     Poly_Con_Relation::is_disjoint());
  ok = check_congruence_relation(nnc, cg,
                                Poly_Con_Relation::is_disjoint()) && ok;
  // A+B projects to [-3/2,-4/3]; its lower endpoint is a layer.
  const Congruence shifted = (2*(A+B) %= 1) / 4;
  ok = check_congruence_relation(closed, shifted,
                                Poly_Con_Relation::strictly_intersects()) && ok;
  ok = check_congruence_relation(nnc, shifted,
                                Poly_Con_Relation::strictly_intersects()) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
unbounded_projection_meets_layers_while_fixed_projection_misses() {
  // Unbounded projection meets infinitely many layers, whereas a free
  // orthogonal coordinate does not change a fixed non-layer projection.
  const Variable A(0), B(1);
  const Congruence cg = (2*A %= 1) / 4;
  C_Polyhedron above(2);
  above.add_constraint(3*A >= -5);
  NNC_Polyhedron below(2);
  below.add_constraint(3*A < -5);
  C_Polyhedron fixed(2);
  fixed.add_constraint(3*A == -5);
  bool ok = check_congruence_relation(above, cg,
                                     Poly_Con_Relation::strictly_intersects());
  ok = check_congruence_relation(below, cg,
                                Poly_Con_Relation::strictly_intersects()) && ok;
  ok = check_congruence_relation(fixed, cg,
                                Poly_Con_Relation::is_disjoint()) && ok;
  ok = check_congruence_relation(fixed, (B %= 1) / 4,
                                Poly_Con_Relation::strictly_intersects()) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001334
*/
bool
scalar_congruence_truth_and_zero_modulus_relations() {
  const Congruence true_cg = (Linear_Expression(0) %= 0) / 2;
  const Congruence false_cg = (Linear_Expression(1) %= 0) / 2;
  const Poly_Con_Relation included = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();
  const Poly_Con_Relation empty = included && Poly_Con_Relation::is_disjoint();
  bool ok = true;
  for (unsigned dimension = 0; dimension != 3; ++dimension) {
    C_Polyhedron closed(dimension);
    NNC_Polyhedron nnc(dimension);
    C_Polyhedron empty_closed(dimension, EMPTY);
    NNC_Polyhedron empty_nnc(dimension, EMPTY);
    ok = check_congruence_relation(closed, true_cg, included) && ok;
    ok = check_congruence_relation(nnc, true_cg, included) && ok;
    ok = check_congruence_relation(closed, false_cg,
                                  Poly_Con_Relation::is_disjoint()) && ok;
    ok = check_congruence_relation(nnc, false_cg,
                                  Poly_Con_Relation::is_disjoint()) && ok;
    ok = check_congruence_relation(empty_closed, true_cg, empty) && ok;
    ok = check_congruence_relation(empty_nnc, false_cg, empty) && ok;
    // Dimension errors precede even the empty/zero-dimensional shortcuts.
    ok = check_incompatible_congruence(closed) && ok;
    ok = check_incompatible_congruence(nnc) && ok;
    ok = check_incompatible_congruence(empty_closed) && ok;
    ok = check_incompatible_congruence(empty_nnc) && ok;
  }
  // Processing pending inconsistent constraints must discover emptiness.
  const Variable A(0);
  C_Polyhedron pending_closed(1);
  pending_closed.add_constraint(A >= 1);
  pending_closed.add_constraint(A <= 0);
  NNC_Polyhedron pending_nnc(1);
  pending_nnc.add_constraint(A > 0);
  pending_nnc.add_constraint(A <= 0);
  ok = check_congruence_relation(pending_closed, (A %= 0) / 2, empty) && ok;
  ok = check_congruence_relation(pending_nnc, (A %= 0) / 2, empty) && ok;

  // Cached generators take the distinct pending-constraint processing path.
  C_Polyhedron cached_closed(1);
  cached_closed.add_constraint(A >= 0);
  cached_closed.generators();
  cached_closed.add_constraint(A <= -1);
  NNC_Polyhedron cached_nnc(1);
  cached_nnc.add_constraint(A > 0);
  cached_nnc.generators();
  cached_nnc.add_constraint(A <= 0);
  ok = check_congruence_relation(cached_closed, (A %= 0) / 2, empty) && ok;
  ok = check_congruence_relation(cached_nnc, (A %= 0) / 2, empty) && ok;

  // Equality congruences retain the ordinary equality-relation contract.
  C_Polyhedron singleton(1);
  singleton.add_constraint(2*A == -5);
  NNC_Polyhedron interval(1);
  interval.add_constraint(2*A > -5);
  interval.add_constraint(2*A <= -3);
  ok = check_congruence_relation(singleton, (2*A %= -5) / 0, included)
    && ok;
  ok = check_congruence_relation(singleton, (2*A %= -4) / 0,
                                Poly_Con_Relation::is_disjoint()) && ok;
  ok = check_congruence_relation(interval, (2*A %= -3) / 0,
                                Poly_Con_Relation::strictly_intersects())
    && ok;
  return ok;
}


/*!
  @verifies PPL-SPEC-001334
*/
bool
retained_boundary_point_witnesses_congruence_intersection() {
  // Select an off-layer point before the endpoint on the layer. Merely
  // containing the polyhedron in the slab between layers does not imply
  // disjointness: a retained boundary point is an intersection witness.
  const Variable A(0);
  const Congruence zero_layer = (A %= 0) / 3;
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    Generator_System closed_gs;
    closed_gs.insert(point(sign*A));
    closed_gs.insert(point());
    C_Polyhedron closed(closed_gs);
    ok = check_congruence_relation(closed, zero_layer,
                                  Poly_Con_Relation::strictly_intersects())
      && ok;

    // [0,1) and (-1,0] meet the layer 0; [0,1) is represented with
    // the off-layer midpoint first and 0 as a retained endpoint.
    Generator_System zero_gs;
    zero_gs.insert(point(sign*A, 2));
    zero_gs.insert(point());
    zero_gs.insert(closure_point(sign*A));
    NNC_Polyhedron zero_included(zero_gs);
    ok = check_congruence_relation(zero_included, zero_layer,
                                  Poly_Con_Relation::strictly_intersects())
      && ok;

    // (0,1] and [-1,0) exclude 0 but retain the other endpoint.
    Generator_System other_gs;
    other_gs.insert(point(sign*A, 2));
    other_gs.insert(point(sign*A));
    other_gs.insert(closure_point());
    NNC_Polyhedron zero_excluded(other_gs);
    ok = check_congruence_relation(zero_excluded, zero_layer,
                                  Poly_Con_Relation::is_disjoint()) && ok;
    ok = check_congruence_relation(zero_excluded, (A %= sign) / 3,
                                  Poly_Con_Relation::strictly_intersects())
      && ok;

    // Neither closure endpoint belongs to the open segment. With modulus
    // 1, they are both layers, but the whole actual segment lies between.
    Generator_System open_gs;
    open_gs.insert(point(sign*A, 2));
    open_gs.insert(closure_point());
    open_gs.insert(closure_point(sign*A));
    NNC_Polyhedron open(open_gs);
    ok = check_congruence_relation(open, (A %= 0) / 1,
                                  Poly_Con_Relation::is_disjoint()) && ok;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(line_and_halfstrip_strictly_intersect_equality);
  DO_TEST(vertical_line_strictly_intersects_open_halfspace);
  DO_TEST(pending_constraints_exclude_diagonal_ray);
  DO_TEST(pending_generator_quadrant_strictly_intersects_equality);
  DO_TEST(line_and_halfstrip_strictly_intersect_periodic_layers);
  DO_TEST(singleton_saturates_integral_congruence);
  DO_TEST(bounded_interval_is_disjoint_from_shifted_layers);
  DO_TEST(rational_fixed_coordinate_misses_periodic_layers);
  DO_TEST(normalized_singletons_preserve_congruence_coefficients);
  DO_TEST(large_negative_cancellation_preserves_layer_shift);
  DO_TEST(rational_interval_endpoint_layer_contacts);
  DO_TEST(open_interval_endpoints_control_layer_intersection);
  DO_TEST(rational_generator_projection_preserves_layer_contacts);
  DO_TEST(unbounded_projection_meets_layers_while_fixed_projection_misses);
  DO_TEST(scalar_congruence_truth_and_zero_modulus_relations);
  DO_TEST(retained_boundary_point_witnesses_congruence_intersection);
END_MAIN
