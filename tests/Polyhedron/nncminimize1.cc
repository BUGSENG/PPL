/* Test minimization of NNC polyhedra.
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
#include "throw_on_allocation.hh"
#include <algorithm>

namespace {

/*!
  \brief Check vertexless square has four boundary and four edge generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
vertexless_square_has_four_boundary_and_four_edge_generators() {
  Variable x(0);
  Variable y(1);

  // Building a square.
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 6);
  cs.insert(y >= 0);
  cs.insert(y <= 6);

  NNC_Polyhedron ph(cs);

  nout << "Topologically closed square" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  // Removing all the vertices using strict inequalities.
  cs.clear();
  cs.insert(x + y > 0);
  cs.insert(x + y < 12);
  cs.insert(x - y < 6);
  cs.insert(x - y > -6);

  ph.add_constraints(cs);

  nout << "After vertices removal:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  ph.minimized_generators();

  Generator_System gs;
  gs.insert(closure_point());
  gs.insert(closure_point(6*x));
  gs.insert(closure_point(6*y));
  gs.insert(closure_point(6*x + 6*y));
  gs.insert(point(3*x));
  gs.insert(point(3*y));
  gs.insert(point(3*x + 6*y));
  gs.insert(point(6*x + 3*y));

  NNC_Polyhedron known_result(gs);

  bool ok = (ph == known_result);

  const Generator_System& min_gs = ph.minimized_generators();
  bool ok1 = (std::distance(min_gs.begin(), min_gs.end()) == 8);

  nout << "After NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  return ok && ok1;
}

/*!
  \brief Check scaled vertexless square has minimal edge generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
scaled_vertexless_square_has_minimal_edge_generators() {
  Variable x(0);
  Variable y(1);

  // Building a square.
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(y >= 0);
  cs.insert(y <= 1);

  NNC_Polyhedron ph(cs);

  nout << "Topologically closed square" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  // Removing all the vertices using strict inequalities.
  cs.clear();
  cs.insert(x + y > 0);
  cs.insert(x + y < 2);
  cs.insert(x - y < 1);
  cs.insert(x - y > -1);

  ph.add_constraints(cs);

  nout << "After vertices removal:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  ph.minimized_generators();

  Generator_System gs;
  gs.insert(closure_point());
  gs.insert(closure_point(x));
  gs.insert(closure_point(y));
  gs.insert(closure_point(x + y));
  gs.insert(point(x, 10));
  gs.insert(point(y, 10));
  gs.insert(point(x + 10*y, 10));
  gs.insert(point(10*x + y, 10));

  NNC_Polyhedron known_result(gs);

  bool ok = (ph == known_result);

  const Generator_System& min_gs = ph.minimized_generators();
  bool ok1 = (std::distance(min_gs.begin(), min_gs.end()) == 8);

  nout << "After NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");
  nout << endl;
  nout << "known result" << endl;
  print_constraints(known_result.constraints(), "*** known constraints ***");
  print_generators(known_result.generators(), "*** known generators ***");

  return ok && ok1;
}

/*!
  \brief Check vertexless square redundant edge points are removed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
vertexless_square_redundant_edge_points_are_removed() {
  Variable x(0);
  Variable y(1);

  // Building a square.
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(y >= 0);
  cs.insert(y <= 1);

  NNC_Polyhedron ph(cs);

  nout << "Topologically closed square" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  // Removing all the vertices using strict inequalities.
  cs.clear();
  cs.insert(x + y > 0);
  cs.insert(x + y < 2);
  cs.insert(x - y < 1);
  cs.insert(x - y > -1);

  ph.add_constraints(cs);

  nout << "After vertices removal:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  Generator_System gs;
  gs.insert(point(x + y, 4));
  gs.insert(point(x + 5*y, 4));
  gs.insert(point(5*x + y, 4));
  gs.insert(point(5*x + 5*y, 4));

  NNC_Polyhedron ph2(gs);

  ph.intersection_assign(ph2);

  nout << "After intersection:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  ph.minimized_generators();

  gs.clear();
  gs.insert(closure_point(x + y));
  gs.insert(point(x + y, 4));
  gs.insert(point(x + 4*y, 4));
  gs.insert(point(4*x + y, 4));
  NNC_Polyhedron known_result(gs);

  bool ok = (ph == known_result);

  const Generator_System& min_gs = ph.minimized_generators();
  bool ok1 = (std::distance(min_gs.begin(), min_gs.end()) == 4);

  nout << "After NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  return ok && ok1;
}

/*!
  \brief Check open square needs one interior point.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
open_square_needs_one_interior_point() {
  Variable x(0);
  Variable y(1);

  // Building an open square.
  Generator_System gs;
  gs.insert(closure_point());
  gs.insert(closure_point(15*x));
  gs.insert(closure_point(15*y));
  gs.insert(closure_point(15*x + 15*y));

  // All of these points, but a (any) single one of them, are redundant.
  gs.insert(point(3*x + 3*y));
  gs.insert(point(6*x + y));
  gs.insert(point(9*x + y));
  gs.insert(point(12*x + 3*y));
  gs.insert(point(3*x + 12*y));
  gs.insert(point(6*x + 14*y));
  gs.insert(point(9*x + 14*y));
  gs.insert(point(12*x + 12*y));
  gs.insert(point(x + 6*y));
  gs.insert(point(x + 9*y));
  gs.insert(point(14*x + 6*y));
  gs.insert(point(14*x + 9*y));

  NNC_Polyhedron ph(gs);

  nout << endl << "Before NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  ph.minimized_constraints();

  nout << endl << "After NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  gs.clear();
  gs.insert(closure_point());
  gs.insert(closure_point(15*x));
  gs.insert(closure_point(15*y));
  gs.insert(closure_point(15*x + 15*y));
  gs.insert(point(x + y));

  NNC_Polyhedron known_result(gs);
  bool ok = (ph == known_result);

  const Generator_System& min_gs = ph.minimized_generators();
  bool ok1 = (std::distance(min_gs.begin(), min_gs.end()) == 5);

  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  print_constraints(known_result.constraints(),
                    "*** known_result constraints ***");
  print_generators(known_result.generators(),
                   "*** known_result generators ***");
  return ok && ok1;
}

/*!
  \brief Check minimize hulled open intervals removes redundant generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
minimize_hulled_open_intervals_removes_redundant_generators() {
  Variable x(0);

  Constraint_System cs;
  cs.insert(x > 0);
  cs.insert(x < 2);

  NNC_Polyhedron ph1(cs);

  cs.clear();
  cs.insert(x > 2);
  cs.insert(x < 3);

  NNC_Polyhedron ph2(cs);

  ph1.upper_bound_assign(ph2);
  (void) ph1.is_empty();

  nout << "(Weakly) minimized poly hull" << endl;
  print_constraints(ph1.constraints(), "*** ph1 constraints ***");
  print_generators(ph1.generators(), "*** ph1 generators ***");

  NNC_Polyhedron copy_ph1(ph1);

  const Constraint_System& ph1_cs = ph1.constraints();
  const auto num_constraints = std::distance(ph1_cs.begin(), ph1_cs.end());

  const Constraint_System& ph1_min_cs = ph1.minimized_constraints();
  const auto num_minimized_constraints = std::distance(ph1_min_cs.begin(),
                                                      ph1_min_cs.end());

  print_constraints(ph1, "*** after ph1.minimized_constraints() ***");
  nout << "num_constraints = " << num_constraints << endl;
  nout << "num_minimized_constraints = "
       << num_minimized_constraints << endl;

  int num_points = 0;
  for (const auto& generator : std::as_const(copy_ph1.generators()))
    if ((generator).is_point() || (generator).is_closure_point())
      ++num_points;

  copy_ph1.minimized_generators();

  int num_minimized_points = 0;
  for (const auto& generator : std::as_const(copy_ph1.generators()))
    if ((generator).is_point() || (generator).is_closure_point())
      ++num_minimized_points;

  bool ok = (num_constraints == num_minimized_constraints + 1
             && num_points == num_minimized_points + 1);

  print_generators(copy_ph1,
                   "*** after copy_ph1_minimized_generators() ***");
  nout << "num_points = " << num_points << endl;
  nout << "num_minimized_points = "
       << num_minimized_points << endl;

  return ok;
}

/*!
  \brief Check redundant strict bound is removed from closed subinterval.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
redundant_strict_bound_is_removed_from_closed_subinterval() {
  Variable x(0);

  Constraint_System cs;
  cs.insert(x > 0);

  NNC_Polyhedron ph(cs);

  cs.clear();
  cs.insert(3*x >= 1);
  cs.insert(2*x <= 1);

  ph.add_constraints(cs);

  nout << endl << "Before NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  ph.minimized_constraints();

  NNC_Polyhedron known_result(1);
  known_result.add_constraint(3*x >= 1);
  known_result.add_constraint(2*x <= 1);

  bool ok = (ph == known_result);

  nout << endl << "After NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  return ok;
}

/*!
  \brief Check coincident points and closure points minimize to endpoints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
coincident_points_and_closure_points_minimize_to_endpoints() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(closure_point(A + 2*B));
  gs.insert(closure_point(A + 2*B, 2));
  gs.insert(point(A + 2*B));
  gs.insert(point(A + 2*B, 2));

  NNC_Polyhedron ph(gs);

  nout << endl << "Before NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  const Generator_System& min_gs = ph.minimized_generators();
  bool ok = (2 == std::distance(min_gs.begin(), min_gs.end()));

  nout << endl << "After NNC minimization:" << endl;
  print_constraints(ph.constraints(), "*** ph constraints ***");
  print_generators(ph.generators(), "*** ph generators ***");

  return ok;
}

// For nonnegative A and B, either positive linear form below vanishes
// only at the origin.  Thus both strict rows remove precisely that vertex.
/* @verifies PPL-SPEC-001327 */
NNC_Polyhedron
triangle_without_origin() {
  const Variable A(0);
  const Variable B(1);
  NNC_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(2*A + 2*B <= 1);
  ph.add_constraint(A + 2*B > 0);
  ph.add_constraint(2*A + B > 0);
  return ph;
}

/*!
  \brief Check triangle minimization control.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
triangle_minimization_control() {
  const Variable A(0);
  const Variable B(1);
  NNC_Polyhedron ph = triangle_without_origin();
  (void) ph.minimized_constraints();

  NNC_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B >= 0);
  expected.add_constraint(2*A + 2*B <= 1);
  expected.add_constraint(A+B > 0);
  return ph.OK() && ph == expected
    && !ph.relation_with(point()).implies(Poly_Gen_Relation::subsumes())
    && ph.relation_with(point(A, 2)).implies(Poly_Gen_Relation::subsumes())
    && ph.relation_with(point(B, 2)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  \brief Check allocation failures restore nnc minimization topology.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
allocation_failures_restore_nnc_minimization_topology() {
  // Warm retained temporaries before observing replacement allocation calls.
  if (!triangle_minimization_control())
    return false;

  Test_Allocation::Balance_Observations balances;
  long failures = 0;
  long successful_calls = -1;
  bool completed = false;
  // Keep this portable single-threaded sweep finite even if a future
  // implementation uses many more allocation calls for this tiny input.
  const long maximum_calls = 2048;
  for (long index = 0; index <= maximum_calls; ++index) {
    const long before = Test_Allocation::observed_outstanding();
    {
      NNC_Polyhedron ph = triangle_without_origin();
      // Weak minimization prepares conversion outside the injected scope.
      // Strong generator minimization would remove the strict redundancy.
      (void) ph.generators();
      Test_Allocation::countdown = index;
      try {
        (void) ph.minimized_constraints();
        const long remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        if (remaining < -1 || remaining > index)
          return false;
        successful_calls = remaining < 0 ? -1 : index - remaining;
        if (!ph.OK())
          return false;
        NNC_Polyhedron expected(2);
        const Variable A(0);
        const Variable B(1);
        expected.add_constraint(A >= 0);
        expected.add_constraint(B >= 0);
        expected.add_constraint(2*A + 2*B <= 1);
        expected.add_constraint(A+B > 0);
        if (ph != expected)
          return false;
        completed = true;
      }
      catch (const std::bad_alloc&) {
        const long remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        // This must be our consumed one-shot failure, not an unrelated throw.
        if (remaining != -1)
          return false;
        ++failures;
        // This receiver is only destroyed.  No strong cache, geometry or
        // representation guarantee is assumed for exceptional completion.
      }
      catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
    }
    // A shared library need not route both allocation and deletion through
    // the executable's replacements. Retain the raw observer, not a leak test.
    balances.record(before, Test_Allocation::observed_outstanding());
    if (!triangle_minimization_control())
      return false;
    if (completed)
      break;
  }
  if (balances.nonzero_count != 0) {
    nout << "minimization replacement observer deltas: nonzero="
         << balances.nonzero_count << ", min=" << balances.minimum
         << ", max=" << balances.maximum
         << "; not complete ownership accounting" << endl;
  }
  nout << "minimization allocation calls=" << successful_calls
       << ", injected failures=" << failures
       << ", completions=" << completed << endl;
  // Zero failures would not establish that allocation injection worked.
  return failures > 0 && completed;
}

/* @verifies PPL-SPEC-001327 */
NNC_Polyhedron
open_cube() {
  NNC_Polyhedron ph(3);
  for (dimension_type i = 0; i < 3; ++i) {
    ph.add_constraint(Variable(i) > 0);
    ph.add_constraint(Variable(i) < 1);
  }
  return ph;
}

/*!
  \brief Check open cube conversion control.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
open_cube_conversion_control() {
  NNC_Polyhedron ph = open_cube();
  NNC_Polyhedron converted(ph.generators());
  return ph.OK() && converted.OK() && converted == ph;
}

/*!
  \brief Check allocation failures during strict generator conversion.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
allocation_failures_during_strict_generator_conversion() {
  // Warm retained temporaries before sweeping C++ allocation failures.  GMP
  // malloc/realloc failures in this scenario are covered by memory2.
  if (!open_cube_conversion_control())
    return false;
  long failures = 0;
  bool completed = false;
  const long maximum_calls = 2048;
  for (long index = 0; index <= maximum_calls; ++index) {
    {
      NNC_Polyhedron ph = open_cube();
      Test_Allocation::countdown = index;
      try {
        const Generator_System& gs = ph.generators();
        const long remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        if (remaining < 0 || remaining > index)
          return false;
        NNC_Polyhedron converted(gs);
        if (!ph.OK() || !converted.OK() || converted != open_cube())
          return false;
        completed = true;
      }
      catch (const std::bad_alloc&) {
        const long remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        if (remaining != -1)
          return false;
        ++failures;
        // Only destruction is required after failure.  Do not assume a
        // stronger representation or geometry guarantee for this receiver.
      }
      catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
    }
    // A fresh conversion must still succeed after each failed computation.
    if (!open_cube_conversion_control())
      return false;
    if (completed)
      break;
  }
  nout << "strict generator conversion: injected C++ failures=" << failures
       << ", completed=" << completed << endl;
  return failures > 0 && completed;
}

} // namespace

BEGIN_MAIN
  DO_TEST(vertexless_square_has_four_boundary_and_four_edge_generators);
  DO_TEST(scaled_vertexless_square_has_minimal_edge_generators);
  DO_TEST(vertexless_square_redundant_edge_points_are_removed);
  DO_TEST_F8(open_square_needs_one_interior_point);
  DO_TEST(minimize_hulled_open_intervals_removes_redundant_generators);
  DO_TEST(redundant_strict_bound_is_removed_from_closed_subinterval);
  DO_TEST(coincident_points_and_closure_points_minimize_to_endpoints);
  DO_TEST(allocation_failures_restore_nnc_minimization_topology);
  DO_TEST(allocation_failures_during_strict_generator_conversion);
END_MAIN
