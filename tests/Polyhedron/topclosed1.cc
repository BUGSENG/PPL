/* Test Polyhedron::is_topologically_closed().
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
 * @verifies PPL-SPEC-001329
 */
bool
closed_empty_and_zero_universe_are_topologically_closed() {
  Variable A(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(A >= 0);

  NNC_Polyhedron ph2(2, EMPTY);

  NNC_Polyhedron ph3;

  bool ok = ph1.is_topologically_closed()
    && ph2.is_topologically_closed()
    && ph3.is_topologically_closed();

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(ph3, "*** ph3 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
missing_interval_endpoint_is_not_closed() {
  Variable A(0);

  NNC_Polyhedron ph1(1, EMPTY);

  Generator_System gs1;
  gs1.insert(point(A));
  gs1.insert(closure_point());
  gs1.insert(closure_point(A));
  ph1.add_generators(gs1);

  bool ok = !ph1.is_topologically_closed();

  print_generators(ph1, "*** ph1 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
redundant_closure_points_on_line_are_closed() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(0*B));
  gs.insert(closure_point(-A));
  gs.insert(closure_point(A));
  gs.insert(line(A));

  NNC_Polyhedron ph(gs);

  bool ok = ph.is_topologically_closed();

  print_constraints(ph, "*** ph ***");
  print_generators(ph, "*** ph ***");

  return ok;
}


/*!
 * @verifies PPL-SPEC-001329
 */
bool
check_closed_history(NNC_Polyhedron& actual,
                      const NNC_Polyhedron& expected,
                      bool expected_closed, const char* label) {
  // Observe the pending history before equality or output can normalize it.
  const bool closed = actual.is_topologically_closed();
  const bool geometry = actual == expected;
  const bool valid = actual.OK();
  nout << label << ": closed=" << closed << ", geometry=" << geometry
       << ", OK=" << valid << '\n';
  return closed == expected_closed && geometry && valid;
}

/*!
  \brief Check pending endpoints progressively close interval.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001329
*/
bool
pending_endpoints_progressively_close_interval() {
  const Variable A(0);
  Generator_System generators;
  generators.insert(closure_point());
  generators.insert(point(A, 2));
  generators.insert(closure_point(A));
  NNC_Polyhedron ph(generators);
  (void) ph.minimized_generators();

  NNC_Polyhedron expected_open(1);
  expected_open.add_constraint(A > 0);
  expected_open.add_constraint(A < 1);
  bool ok = check_closed_history(ph, expected_open, false, "open interval");

  (void) ph.minimized_generators();
  ph.add_generator(point());
  NNC_Polyhedron expected_half_open(1);
  expected_half_open.add_constraint(A >= 0);
  expected_half_open.add_constraint(A < 1);
  ok = check_closed_history(ph, expected_half_open, false,
                            "pending lower endpoint") && ok;

  (void) ph.minimized_generators();
  ph.add_generator(point(A));
  NNC_Polyhedron expected_closed(1);
  expected_closed.add_constraint(A >= 0);
  expected_closed.add_constraint(A <= 1);
  return check_closed_history(ph, expected_closed, true,
                              "pending upper endpoint closes interval") && ok;
}

/*!
  \brief Check latent empty strict contradiction is closed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001329
*/
bool
latent_empty_strict_contradiction_is_closed() {
  const Variable A(0);
  Constraint_System constraints;
  constraints.insert(A > 0);
  constraints.insert(A <= 0);
  NNC_Polyhedron ph(constraints);
  const NNC_Polyhedron expected(1, EMPTY);

  // No point can satisfy both constraints; the empty set is closed.
  return check_closed_history(ph, expected, true,
                              "constraint-only latent empty shape");
}

} // namespace


namespace {

/*!
 * @verifies PPL-SPEC-001329
 */
bool
closedness_tracks_pending_contradictions_recovery_and_endpoint_completion() {
  for (Representation representation : {DENSE, SPARSE})
    for (dimension_type dim : {1U, 3U})
      for (dimension_type axis = 0; axis != dim; ++axis) {
        const Variable v(axis);
        Constraint_System initial(representation);
        initial.insert(v >= 1);
        initial.insert(v <= 3);
        NNC_Polyhedron actual(initial);
        actual.add_space_dimensions_and_embed(dim-actual.space_dimension());
        (void) actual.minimized_constraints();
        (void) actual.minimized_generators();
        // These inconsistent cuts are pending on a nonempty minimized
        // receiver. Closedness is the first query that discovers emptiness.
        actual.add_constraint(v < 1);
        if (!actual.is_topologically_closed() || !actual.is_empty()
            || actual.space_dimension() != dim || !actual.OK()
            || !actual.is_topologically_closed())
          return false;
        const Linear_Expression at_two = 2*v + 0*Variable(dim-1);
        const Linear_Expression at_three = 3*v + 0*Variable(dim-1);
        actual.add_generator(point(at_two, 1, representation));
        NNC_Polyhedron singleton(dim);
        for (dimension_type i = 0; i != dim; ++i)
          singleton.add_constraint(Variable(i) == (i == axis ? 2 : 0));
        if (!actual.is_topologically_closed() || actual != singleton)
          return false;
        actual.add_generator(closure_point(at_three, 1, representation));
        NNC_Polyhedron half_open(singleton);
        half_open.unconstrain(v);
        half_open.add_constraint(v >= 2);
        half_open.add_constraint(v < 3);
        if (actual.is_topologically_closed() || actual != half_open)
          return false;
        actual.add_generator(point(at_three, 1, representation));
        NNC_Polyhedron interval(singleton);
        interval.unconstrain(v);
        interval.add_constraint(v >= 2);
        interval.add_constraint(v <= 3);
        if (!actual.is_topologically_closed() || actual != interval || !actual.OK())
          return false;
      }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(closed_empty_and_zero_universe_are_topologically_closed);
  DO_TEST(missing_interval_endpoint_is_not_closed);
  DO_TEST(redundant_closure_points_on_line_are_closed);
  DO_TEST(pending_endpoints_progressively_close_interval);
  DO_TEST(latent_empty_strict_contradiction_is_closed);
  DO_TEST(closedness_tracks_pending_contradictions_recovery_and_endpoint_completion);
END_MAIN
