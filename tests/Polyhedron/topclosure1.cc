/* Test Polyhedron::topological_closure_assign().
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

namespace {

/*!
 * @verifies PPL-SPEC-001364
 */
bool
closure_agrees_across_constraint_and_generator_representations() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A > 1);
  ph1.add_constraint(A - B > 0);
  Generator_System gs;
  gs.insert(point(2*A));
  gs.insert(closure_point(A + B));
  gs.insert(ray(-B));
  gs.insert(ray(A + B));
  NNC_Polyhedron ph2(gs);

  print_constraints(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.topological_closure_assign();
  ph2.topological_closure_assign();

  bool ok = (ph1 == ph2);

  print_constraints(ph1, "*** after ph1.topological_closure_assign() ***");
  print_generators(ph2, "*** after ph2.topological_closure_assign() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001364
 */
bool
closure_preserves_zero_universe_and_empty() {
  NNC_Polyhedron ph1;
  NNC_Polyhedron ph2(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result1 = ph1;
  NNC_Polyhedron known_result2 = ph2;

  ph1.topological_closure_assign();
  ph2.topological_closure_assign();

  bool ok = (ph1 == known_result1 && ph2 == known_result2);

  print_constraints(ph1, "*** after ph1.topological_closure_assign() ***");
  print_constraints(ph2, "*** after ph2.topological_closure_assign() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001364
 */
bool
closed_diagonal_halfline_is_unchanged() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A - B == 0);
  ph.add_constraint(A >= 0);

  C_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.topological_closure_assign();

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.topological_closure_assign() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001364
 */
bool
closure_relaxes_pending_strict_diagonal_bound() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A > 0);
  ph.add_constraint(A == B);

  print_constraints(ph, "*** ph ***");

  ph.topological_closure_assign();

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A == B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.topological_closure_assign() ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001364
 */
bool
closure_completes_pending_generator_quadrant() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A));
  ph.constraints();
  ph.add_generator(closure_point());
  ph.add_generator(ray(A));
  ph.add_generator(ray(B));

  print_generators(ph, "*** ph ***");

  ph.topological_closure_assign();

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.topological_closure_assign() ***");

  return ok;
}


} // namespace


namespace {
/*!
 * @verifies PPL-SPEC-001364
 */
bool every_strict_triangle_face_closes_to_the_literal_closed_triangle_in_both_cache_origins() {
  const Variable A(0),B(1);
  for (bool lower_a : {false,true}) for (bool lower_b : {false,true})
    for (bool diagonal : {false,true}) for (bool generator_origin : {false,true}) {
      NNC_Polyhedron source(3);source.add_constraint(lower_a ? A>0 : A>=0);
      source.add_constraint(lower_b ? B>0 : B>=0);
      source.add_constraint(diagonal ? A+B<3 : A+B<=3);
      const NNC_Polyhedron donor(source);
      const Generator_System rows(donor.minimized_generators());
      NNC_Polyhedron actual=generator_origin ? NNC_Polyhedron(rows) : source;
      actual.topological_closure_assign();
      NNC_Polyhedron expected(3);expected.add_constraint(A>=0);expected.add_constraint(B>=0);
      expected.add_constraint(A+B<=3);
      if (actual!=expected || source!=donor || NNC_Polyhedron(rows)!=donor || !actual.OK())return false;
      actual.topological_closure_assign();if (actual!=expected)return false;
    }
  return true;
}
/*!
 * @verifies PPL-SPEC-001364
 */
bool pending_inconsistent_strict_cuts_close_to_empty_without_an_emptiness_prequery() {
  const Variable A(0),B(1),C(2);
  for (bool strict_left : {false,true}) {
    NNC_Polyhedron actual(3);actual.add_constraint(C==5);
    actual.minimized_generators();actual.minimized_constraints();
    actual.add_constraint(strict_left ? A>0 : A>=0);
    actual.add_constraint(strict_left ? A<=0 : A<0);
    actual.add_constraint(B==1);
    actual.topological_closure_assign();
    if (actual!=NNC_Polyhedron(3,EMPTY) || !actual.OK())return false;
    actual.topological_closure_assign();if (!actual.is_empty())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001364
 */
bool closing_a_lower_dimensional_open_segment_attains_both_literal_affine_endpoints() {
  const Variable A(0),B(1),C(2);Generator_System rows;
  rows.insert(point(2*A+B+7*C));rows.insert(closure_point(A+7*C));
  rows.insert(closure_point(3*A+2*B+7*C));const NNC_Polyhedron donor(rows);
  NNC_Polyhedron actual(rows);actual.topological_closure_assign();
  NNC_Polyhedron expected(3);expected.add_constraint(A-B==1);expected.add_constraint(C==7);
  expected.add_constraint(B>=0);expected.add_constraint(B<=2);
  const Generator lower=point(A+7*C),upper=point(3*A+2*B+7*C);
  return actual==expected && actual.relation_with(lower).implies(Poly_Gen_Relation::subsumes())
    && actual.relation_with(upper).implies(Poly_Gen_Relation::subsumes())
    && donor!=actual && NNC_Polyhedron(rows)==donor && actual.OK();
}
/*!
 * @verifies PPL-SPEC-001364
 */
bool closure_commutes_with_the_independently_eliminated_invertible_shear() {
  const Variable A(0),B(1);NNC_Polyhedron source(3);
  source.add_constraint(A-B>-1);source.add_constraint(A-B<2);
  source.add_constraint(B>=0);source.add_constraint(B<1);
  NNC_Polyhedron map_first(source),close_first(source);
  map_first.affine_image(A,2*A-B+3);map_first.topological_closure_assign();
  close_first.topological_closure_assign();close_first.affine_image(A,2*A-B+3);
  NNC_Polyhedron expected(3);expected.add_constraint(A-B>=1);expected.add_constraint(A-B<=7);
  expected.add_constraint(B>=0);expected.add_constraint(B<=1);
  return map_first==expected && close_first==expected && map_first.OK() && close_first.OK();
}

// Keep the original cache state: invariant checks on a copy cannot normalize it.
/*!
 * @verifies PPL-SPEC-001364
 */
bool
closure_integrates_unsorted_boundary_points() {
  for (const Representation rep : {DENSE, SPARSE}) {
    for (const unsigned count : {1U, 2U, 8U}) {
      Generator_System gs(rep);
      Generator_System closed(rep);
      for (unsigned k = 0; k < count; ++k) {
        Linear_Expression e(rep);
        e.set_space_dimension(2);
        e.set_coefficient(Variable(k % 2), Coefficient(k % 5 + 1));
        gs.insert(closure_point(e, 3));
        gs.insert(point(e + Variable((k + 1) % 2), 3));
        closed.insert(point(e, 3));
        closed.insert(point(e + Variable((k + 1) % 2), 3));
      }
      NNC_Polyhedron actual(gs);
      actual.minimized_constraints();
      actual.minimized_generators();
      const NNC_Polyhedron input_copy(actual);
      if (!input_copy.OK(true)) {
        return false;
      }
      actual.topological_closure_assign();
      const NNC_Polyhedron expected(closed);
      if (actual != expected || !actual.OK(true)) {
        return false;
      }
      actual.topological_closure_assign();
      if (actual != expected) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(closure_integrates_unsorted_boundary_points);
  DO_TEST(closure_agrees_across_constraint_and_generator_representations);
  DO_TEST(closure_preserves_zero_universe_and_empty);
  DO_TEST(closed_diagonal_halfline_is_unchanged);
  DO_TEST(closure_relaxes_pending_strict_diagonal_bound);
  DO_TEST(closure_completes_pending_generator_quadrant);
  DO_TEST(every_strict_triangle_face_closes_to_the_literal_closed_triangle_in_both_cache_origins);
  DO_TEST(pending_inconsistent_strict_cuts_close_to_empty_without_an_emptiness_prequery);
  DO_TEST(closing_a_lower_dimensional_open_segment_attains_both_literal_affine_endpoints);
  DO_TEST(closure_commutes_with_the_independently_eliminated_invertible_shear);
END_MAIN
