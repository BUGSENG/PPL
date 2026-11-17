/* Test Polyhedron::refine_with_constraints().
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
#include <utility>

namespace {

/*!
 * @verifies PPL-SPEC-001338
 */
bool
empty_refinement_system_preserves_quadrant() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.refine_with_constraint(A >= 0);
  ph.refine_with_constraint(B >= 0);

  Constraint_System cs;

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  C_Polyhedron known_result(ph);

  ph.refine_with_constraints(cs);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
inconsistent_scalar_refinement_empties_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs1;
  cs1.insert(A + B >= 0);
  C_Polyhedron ph(cs1);

  print_constraints(ph, "*** ph ***");

  Linear_Expression e(1);
  Constraint_System cs2;
  cs2.insert(e == 0);
  ph.refine_with_constraints(cs2);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.refine_with_constraints(cs2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
weaker_refinement_preserves_existing_bound() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(3);
  ph.refine_with_constraint(A >= 1);

  print_constraints(ph, "*** ph ***");

  Constraint_System cs;
  cs.insert(A >= 0);

  C_Polyhedron computed_result(ph);

  computed_result.add_constraints(cs);

  bool ok = (computed_result == ph);

  print_constraints(computed_result,
                    "*** after refine_with_constraints ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
refinement_system_preserves_empty() {
  Variable A(0);

  C_Polyhedron ph(3, EMPTY);

  Constraint_System cs;
  cs.insert(A >= 4);

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.refine_with_constraints(cs);

  C_Polyhedron computed_result(3, EMPTY);

  bool ok = (ph == computed_result);

  print_constraints(ph, "*** after refine_with_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
scalar_refinement_preserves_zero_dimensional_empty() {
  C_Polyhedron ph;
  ph.refine_with_constraint(Linear_Expression(-2) >= 0);

  Constraint_System cs;
  cs.insert(Linear_Expression(-1) >= 0);

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.refine_with_constraints(cs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after refine_with_constraints ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
strict_refinement_clips_closed_generator_cone() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A));
  gs.insert(ray(A + B));

  C_Polyhedron ph(gs);

  Constraint_System cs;
  cs.insert(A < 3);

  print_generators(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.refine_with_constraints(cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - B >= 0);
  known_result.add_constraint(A <= 3);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after refine_with_constraints ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
equality_system_refines_to_diagonal() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Constraint_System cs;
  cs.insert(A - B == 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");

  ph1.refine_with_constraints(cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
closed_refinement_relaxes_strict_diagonal_bound() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Constraint_System cs;
  cs.insert(A - B > 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");

  ph1.refine_with_constraints(cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B >= 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
mixed_refinement_keeps_equality_and_halfspace() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Constraint_System cs;
  cs.insert(A - B > 1);
  cs.insert(A + B >= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");

  ph1.refine_with_constraints(cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B >= 1);
  known_result.add_constraint(A + B >= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
nnc_refinement_preserves_strict_diagonal_bound() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);

  Constraint_System cs;
  cs.insert(A - B > 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");

  ph1.refine_with_constraints(cs);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A - B > 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
nnc_mixed_refinement_preserves_strictness() {
  Variable A(0);
  Variable B(1);


  NNC_Polyhedron ph1(2);
  Constraint_System cs;
  cs.insert(A - B > 1);
  cs.insert(A + B >= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");

  ph1.refine_with_constraints(cs);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A - B > 1);
  known_result.add_constraint(A + B >= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_constraints(cs) ***");

  return ok;
}


// NNC_Polyhedron::constraints() retains NNC topology even when every
// represented half-space is closed.  Refinement of a C_Polyhedron must
// preserve equalities while adapting the constraint-system topology.
/*!
 * @verifies PPL-SPEC-001338
 */
bool
check_nnc_equality_refinement(C_Polyhedron& ph, NNC_Polyhedron& donor,
                              const C_Polyhedron& known_result,
                              const Generator& first_endpoint,
                              const Generator& second_endpoint,
                              const Generator& excluded_point) {
  const NNC_Polyhedron original_donor(donor);
  const Constraint_System cs(donor.constraints());
  bool has_equality = false;
  for (const auto& constraint : std::as_const(cs)) {
    has_equality = has_equality || constraint.is_equality();
  }
  ph.refine_with_constraints(cs);
  const bool ok = has_equality
    && ph == known_result
    && ph.relation_with(first_endpoint).implies(Poly_Gen_Relation::subsumes())
    && ph.relation_with(second_endpoint).implies(Poly_Gen_Relation::subsumes())
    && !ph.relation_with(excluded_point).implies(Poly_Gen_Relation::subsumes())
    && donor == original_donor
    && NNC_Polyhedron(cs) == original_donor
    && ph.OK() && donor.OK();
  print_constraints(ph, "*** closed refinement of NNC equality rows ***");
  return ok;
}

/*!
  @verifies PPL-SPEC-001338
*/
C_Polyhedron
rectangle() {
  Variable A(0);
  Variable B(1);
  C_Polyhedron ph(2);
  ph.add_constraint(A >= -2);
  ph.add_constraint(A <= 6);
  ph.add_constraint(B >= -3);
  ph.add_constraint(B <= 5);
  return ph;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
refine_constraint_only_rectangle_with_nnc_equality() {
  Variable A(0);
  Variable B(1);
  // A constraint-only receiver has not materialized its generators.
  C_Polyhedron ph(rectangle());
  NNC_Polyhedron donor(2);
  donor.add_constraint(A - B == 1);
  donor.add_constraint(B >= -1);
  donor.add_constraint(B <= 3);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 1);
  known_result.add_constraint(B >= -1);
  known_result.add_constraint(B <= 3);
  // A=B+1, -1<=B<=3; the rectangle imposes no further bound.
  return check_nnc_equality_refinement(ph, donor, known_result,
                                      point(-B), point(4*A + 3*B),
                                      point(A - B));
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
refine_cached_rectangle_with_nnc_antidiagonal() {
  Variable A(0);
  Variable B(1);
  C_Polyhedron ph(rectangle());
  (void) ph.minimized_constraints();
  (void) ph.minimized_generators();
  NNC_Polyhedron donor(2);
  donor.add_constraint(A + B == 1);
  donor.add_constraint(A >= -1);
  donor.add_constraint(A <= 3);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A + B == 1);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(A <= 3);
  // A+B=1, -1<=A<=3; both closed endpoints remain included.
  return check_nnc_equality_refinement(ph, donor, known_result,
                                      point(-A + 2*B), point(3*A - 2*B),
                                      point(3*A - B));
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
refine_generator_box_with_coupled_rational_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  // The eight vertices give exactly [-2,6] x [-3,5] x [0,4].
  Generator_System gs;
  gs.insert(point(-2*A - 3*B));
  gs.insert(point(6*A - 3*B));
  gs.insert(point(-2*A + 5*B));
  gs.insert(point(6*A + 5*B));
  gs.insert(point(-2*A - 3*B + 4*C));
  gs.insert(point(6*A - 3*B + 4*C));
  gs.insert(point(-2*A + 5*B + 4*C));
  gs.insert(point(6*A + 5*B + 4*C));
  C_Polyhedron ph(gs);
  NNC_Polyhedron donor(3);
  donor.add_constraint(A - B == 1);
  donor.add_constraint(2*C == 3);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A - B == 1);
  known_result.add_constraint(2*C == 3);
  known_result.add_constraint(B >= -3);
  known_result.add_constraint(B <= 5);
  // Substitution leaves -3<=B<=5 and fixes C=3/2.
  return check_nnc_equality_refinement(ph, donor, known_result,
                                      point(-4*A - 6*B + 3*C, 2),
                                      point(12*A + 10*B + 3*C, 2),
                                      point(12*A + 10*B + 4*C, 2));
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
refine_pending_generator_square_with_nnc_equality() {
  Variable A(0);
  Variable B(1);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  gs.insert(point(2*B));
  C_Polyhedron ph(gs);
  (void) ph.minimized_constraints();
  (void) ph.minimized_generators();
  // Adding the fourth corner completes the square [0,2]^2 and leaves
  // a public pending-generator history before refinement.
  ph.add_generator(point(2*A + 2*B));
  NNC_Polyhedron donor(2);
  donor.add_constraint(A - B == 1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 1);
  return check_nnc_equality_refinement(ph, donor, known_result,
                                      point(A), point(2*A + B),
                                      point(2*A + 2*B));
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
refine_pending_bounds_with_nnc_rational_equality() {
  Variable A(0);
  Variable B(1);
  C_Polyhedron ph(rectangle());
  (void) ph.minimized_constraints();
  (void) ph.minimized_generators();
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 3);
  NNC_Polyhedron donor(2);
  donor.add_constraint(2*A - B == 1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(2*A - B == 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 3);
  // A=(B+1)/2 lies inside [-2,6] for all 0<=B<=3.
  return check_nnc_equality_refinement(ph, donor, known_result,
                                      point(A, 2), point(2*A + 3*B),
                                      point(3*A + 3*B));
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
repeated_nnc_equalities_reduce_affine_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  C_Polyhedron ph(3);
  ph.add_constraint(A >= -2);
  ph.add_constraint(A <= 6);
  ph.add_constraint(B >= -3);
  ph.add_constraint(B <= 5);
  ph.add_constraint(C >= 0);
  ph.add_constraint(C <= 4);
  NNC_Polyhedron first_donor(3);
  first_donor.add_constraint(A - B == 1);
  const Constraint_System first_cs(first_donor.constraints());
  ph.refine_with_constraints(first_cs);
  (void) ph.minimized_constraints();
  (void) ph.minimized_generators();

  NNC_Polyhedron donor(3);
  donor.add_constraint(C - A == 0);
  donor.add_constraint(B >= -1);
  donor.add_constraint(B <= 2);
  C_Polyhedron known_result(3);
  known_result.add_constraint(A - B == 1);
  known_result.add_constraint(C - A == 0);
  known_result.add_constraint(B >= -1);
  known_result.add_constraint(B <= 2);
  // (A,B,C)=(B+1,B,B+1), -1<=B<=2, a lower-dimensional
  // receiver followed by a second NNC equality refinement.
  return check_nnc_equality_refinement(ph, donor, known_result,
                                      point(-B), point(3*A + 2*B + 3*C),
                                      point(3*A + 2*B + 2*C))
    && first_donor == NNC_Polyhedron(first_cs);
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
cached_closed_polyhedra_accept_individual_nnc_closed_rows() {
  const Variable A(0), B(1);
  NNC_Polyhedron donor(2);
  donor.add_constraint(2*A - B == 1);
  donor.add_constraint(A + B >= 2);
  Constraint equality(2*A - B == 1);
  Constraint inequality(A + B >= 2);
  for (const Constraint& row : donor.constraints()) {
    if (row.is_equality())
      equality = row;
    else if (row.is_nonstrict_inequality() && row.coefficient(A) == 1
             && row.coefficient(B) == 1 && row.inhomogeneous_term() == -2)
      inequality = row;
  }
  if (!equality.is_equality() || !inequality.is_nonstrict_inequality())
    return false;
  const NNC_Polyhedron original_donor(donor);

  Generator_System endpoints;
  endpoints.insert(point(A + B));
  endpoints.insert(point(5*A + 8*B, 2));
  const C_Polyhedron expected(endpoints);
  // On B=2*A-1, the box gives -1/2<=A<=5/2, while A+B>=2
  // strengthens the lower bound to A>=1.
  for (bool reverse : {false, true}) {
    for (bool refine : {false, true}) {
      C_Polyhedron receiver(2);
      receiver.add_constraint(A >= -2);
      receiver.add_constraint(A <= 4);
      receiver.add_constraint(B >= -2);
      receiver.add_constraint(B <= 4);
      (void) receiver.minimized_constraints();
      (void) receiver.minimized_generators();
      for (unsigned i = 0; i != 2; ++i) {
        const Constraint& row = ((i == 0) != reverse) ? equality : inequality;
        if (refine)
          receiver.refine_with_constraint(row);
        else
          receiver.add_constraint(row);
      }
      if (!receiver.OK() || receiver != expected || donor != original_donor
          || !equality.is_equality() || !inequality.is_nonstrict_inequality())
        return false;
    }
  }
  return true;
}

} // namespace


namespace {

/*!
 * @verifies PPL-SPEC-001338
 */
template <typename Shape>
bool
stored_scalar_tautologies_preserve_zero_dimensional_kind() {
  for (Representation representation : {DENSE, SPARSE})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (unsigned variant = 0; variant != 3; ++variant) {
        Constraint_System constraints(representation);
        if (variant == 0) constraints.insert(Linear_Expression(0) == 0);
        else if (variant == 1) constraints.insert(Linear_Expression(1) >= 0);
        else constraints.insert(Linear_Expression(1) > 0);
        Shape actual(0, kind);
        actual.refine_with_constraints(constraints);
        if (actual != Shape(0, kind) || actual.space_dimension() != 0
            || !actual.OK() || !constraints.OK())
          return false;
      }
  return true;
}

/*!
  @verifies PPL-SPEC-001338
*/
bool
zero_dimensional_refinement_ignores_stored_tautological_rows() {
  return stored_scalar_tautologies_preserve_zero_dimensional_kind<C_Polyhedron>()
    && stored_scalar_tautologies_preserve_zero_dimensional_kind<NNC_Polyhedron>();
}

/*! @verifies PPL-SPEC-001338 Checks false strict constants and ordinary
    strict relaxation with both row representations and cache histories. */
bool
closed_system_refinement_preserves_false_strict_constants() {
  for (dimension_type n : {0U, 1U, 3U}) {
    for (Representation rep : {DENSE, SPARSE}) {
      for (bool padded : {false, true}) {
        for (unsigned history = 0; history != 3; ++history) {
          for (unsigned form = 0; form != (n ? 5U : 3U); ++form) {
            Linear_Expression e(rep);
            if (padded) e.set_space_dimension(n);
            if (form == 1) e.set_inhomogeneous_term(1);
            else if (form == 2) e.set_inhomogeneous_term(-1);
            else if (form >= 3) {
              if (!padded) e.set_space_dimension(1);
              e.set_coefficient(Variable(0), 1);
              if (form == 4) e.set_inhomogeneous_term(1);
            }
            const Constraint c(e > 0);
            std::ostringstream before;
            c.ascii_dump(before);
            C_Polyhedron actual(n);
            if (n) actual.add_constraint(Variable(0) >= -2);
            if (history) (void)actual.minimized_generators();
            if (history == 2 && n) actual.add_constraint(Variable(0) <= 3);
            C_Polyhedron expected(actual);
            if (form == 0 || form == 2) expected = C_Polyhedron(n, EMPTY);
            else expected.add_constraint(e >= 0);
            Constraint_System cs(rep); cs.insert(c); actual.refine_with_constraints(cs);
            std::ostringstream after;
            c.ascii_dump(after);
            if (!actual.OK() || actual != expected || before.str() != after.str()
                || actual.space_dimension() != n) return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001338 Checks dimension rejection and preservation. */
bool
system_refinement_rejects_excess_dimension() {
  C_Polyhedron value(1);
  const C_Polyhedron before(value);
  Constraint_System cs;
  cs.insert(Variable(1) >= 0);
  try {
    value.refine_with_constraints(cs);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return value.OK() && value == before;
}


} // namespace

BEGIN_MAIN
  DO_TEST(empty_refinement_system_preserves_quadrant);
  DO_TEST(inconsistent_scalar_refinement_empties_halfspace);
  DO_TEST(weaker_refinement_preserves_existing_bound);
  DO_TEST(refinement_system_preserves_empty);
  DO_TEST(scalar_refinement_preserves_zero_dimensional_empty);
  DO_TEST(strict_refinement_clips_closed_generator_cone);
  DO_TEST(equality_system_refines_to_diagonal);
  DO_TEST(closed_refinement_relaxes_strict_diagonal_bound);
  DO_TEST(mixed_refinement_keeps_equality_and_halfspace);
  DO_TEST(nnc_refinement_preserves_strict_diagonal_bound);
  DO_TEST(nnc_mixed_refinement_preserves_strictness);
  DO_TEST(refine_constraint_only_rectangle_with_nnc_equality);
  DO_TEST(refine_cached_rectangle_with_nnc_antidiagonal);
  DO_TEST(refine_generator_box_with_coupled_rational_equalities);
  DO_TEST(refine_pending_generator_square_with_nnc_equality);
  DO_TEST(refine_pending_bounds_with_nnc_rational_equality);
  DO_TEST(repeated_nnc_equalities_reduce_affine_dimension);
  DO_TEST(cached_closed_polyhedra_accept_individual_nnc_closed_rows);
  DO_TEST(zero_dimensional_refinement_ignores_stored_tautological_rows);
DO_TEST(closed_system_refinement_preserves_false_strict_constants);
DO_TEST(system_refinement_rejects_excess_dimension);
END_MAIN
