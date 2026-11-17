/* Test Polyhedron::simplify_using_context_assign() with NNC polyhedra.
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
#include "throw_on_allocation.hh"
#include <array>
#include <iterator>

namespace {

/*!
 * @verifies PPL-SPEC-001344
 */
bool
strict_halfline_under_opposite_context_keeps_separator() {
  Variable A(0);

  NNC_Polyhedron ph1(1);
  ph1.add_constraint(0 < A);

  NNC_Polyhedron ph2(1);
  ph2.add_constraint(A <= 0);

  NNC_Polyhedron computed_result = ph1;
  computed_result.simplify_using_context_assign(ph2);

  NNC_Polyhedron known_result(1);
  known_result.add_constraint(0 < A);

  bool ok = (computed_result == known_result);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(computed_result,
                    "*** ph1.simplify_using_context_assign(ph2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

// Check the contract without choosing a particular simplified constraint basis.
// For self-aliasing, the context of the meet is the saved original polyhedron.
/*!
 * @verifies PPL-SPEC-001344
 */
bool
check_simplification(const char* label, NNC_Polyhedron& actual,
                     NNC_Polyhedron& context,
                     const NNC_Polyhedron& expected_meet) {
  const NNC_Polyhedron original(actual), saved_context(context);
  const bool self_alias = &actual == &context;
  const dimension_type dimension = original.space_dimension();
  NNC_Polyhedron original_meet(original);
  original_meet.intersection_assign(saved_context);
  const bool returned = actual.simplify_using_context_assign(context);
  const bool valid = actual.OK() && context.OK();
  const bool dimensions_ok = actual.space_dimension() == dimension
    && context.space_dimension() == dimension
    && expected_meet.space_dimension() == dimension;
  const bool context_ok = self_alias || context == saved_context;
  // Intersection, equality and containment with these saved NNC operands
  // also check topology compatibility through the public interface.
  NNC_Polyhedron simplified_meet(actual);
  simplified_meet.intersection_assign(saved_context);
  const bool meet_ok = original_meet == expected_meet
    && simplified_meet == expected_meet;
  const bool enlargement_ok = actual.contains(original);
  const Constraint_System& original_cs = original.minimized_constraints();
  const Constraint_System& simplified_cs = actual.minimized_constraints();
  const auto original_count
    = std::distance(original_cs.begin(), original_cs.end());
  const auto simplified_count
    = std::distance(simplified_cs.begin(), simplified_cs.end());
  const bool count_ok = simplified_count <= original_count;
  // An empty meet need not cause false; false must imply an empty meet.
  const bool return_ok = returned || expected_meet.is_empty();
  nout << label << ": returned=" << returned << ", meet_ok=" << meet_ok
       << ", enlargement_ok=" << enlargement_ok
       << ", context_ok=" << context_ok << ", dimensions_ok=" << dimensions_ok
       << ", valid=" << valid
       << ", constraints=" << original_count << " -> " << simplified_count
       << '\n';
  return valid && dimensions_ok && context_ok && meet_ok
    && enlargement_ok && count_ok && return_ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
empty_input_remains_disjoint_under_varied_nnc_contexts() {
  const Variable A(0);
  const std::array<Constraint, 3> contexts = {{A == 0, A >= 0, A > 0}};
  const std::array<const char*, 3> labels
    = {{"empty input, equality context", "empty input, nonstrict context",
        "empty input, strict context"}};
  const NNC_Polyhedron empty(2, EMPTY);
  bool ok = true;
  for (unsigned i = 0; i < contexts.size(); ++i) {
    NNC_Polyhedron actual(empty), context(2);
    context.add_constraint(contexts[i]);
    ok = check_simplification(labels[i], actual, context, empty) && ok;
  }
  NNC_Polyhedron actual(empty), universe(2);
  return check_simplification("empty input, universe context", actual,
                              universe, empty) && ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
jointly_inconsistent_bounds_under_open_simplex() {
  const Variable A(0), B(1);
  NNC_Polyhedron context(2);
  context.add_constraint(A > 0);
  context.add_constraint(B > 0);
  context.add_constraint(A+B < 3);
  NNC_Polyhedron actual(2);
  actual.add_constraint(A >= 2);
  actual.add_constraint(B >= 2);
  // Either lower bound alone admits positive epsilon in the open simplex;
  // both together are infeasible, independently of their insertion order.
  NNC_Polyhedron only_a(context), only_b(context);
  only_a.add_constraint(A >= 2);
  only_b.add_constraint(B >= 2);
  return !only_a.is_empty() && !only_b.is_empty()
    && check_simplification("positive epsilon then infeasible", actual,
                             context, NNC_Polyhedron(2, EMPTY));
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
excluded_touching_boundary_preserves_empty_context_meet() {
  const Variable A(0), B(1);
  NNC_Polyhedron context(2);
  context.add_constraint(A >= 0);
  context.add_constraint(B >= 0);
  context.add_constraint(A+B <= 1);
  NNC_Polyhedron actual(2);
  actual.add_constraint(2*A >= 1);
  actual.add_constraint(2*B > 1);
  // The closed relaxation meets at (1/2,1/2); the strict bound excludes it.
  NNC_Polyhedron relaxation(actual), boundary(2);
  relaxation.topological_closure_assign();
  relaxation.intersection_assign(context);
  boundary.add_constraint(2*A == 1);
  boundary.add_constraint(2*B == 1);
  return relaxation == boundary
    && check_simplification("excluded touching boundary", actual, context,
                             NNC_Polyhedron(2, EMPTY));
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
open_halfspace_and_strip_contexts_exclude_closure_only_contacts() {
  const Variable A(0), B(1);
  const NNC_Polyhedron empty(2, EMPTY);
  NNC_Polyhedron halfspace(2), outside(2);
  halfspace.add_constraint(A > 0);
  outside.add_constraint(A == -1);
  outside.add_constraint(B == 0);
  // The free B coordinate supplies a line; the open halfspace also has a
  // ray, an interior point and a closure point at its excluded boundary.
  bool ok = check_simplification("equality outside open halfspace", outside,
                                 halfspace, empty);
  NNC_Polyhedron strip(2), beyond(2);
  strip.add_constraint(A > 0);
  strip.add_constraint(A < 1);
  beyond.add_constraint(A == 2);
  beyond.add_constraint(B == 0);
  ok = check_simplification("equality outside open strip", beyond, strip,
                            empty) && ok;
  NNC_Polyhedron touching(2);
  touching.add_constraint(A >= 1);
  // A closure point can saturate this nonstrict bound while no point meets it.
  return check_simplification("nonstrict bound at open strip closure", touching,
                              strip, empty) && ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
context_preserves_masked_equalities_and_strict_boundaries() {
  const Variable A(0), B(1);
  NNC_Polyhedron actual(2), context(2), expected(2);
  actual.add_constraint(A <= 0);
  actual.add_constraint(B > 0);
  context.add_constraint(A >= 0);
  context.add_constraint(B >= 0);
  expected.add_constraint(A == 0);
  expected.add_constraint(B > 0);
  bool ok = check_simplification("masked equality and strict boundary", actual,
                                 context, expected);
  NNC_Polyhedron equality(2), positive(2), equal_meet(2);
  equality.add_constraint(A == B);
  equality.add_constraint(B > 0);
  positive.add_constraint(B >= 1);
  equal_meet.add_constraint(A == B);
  equal_meet.add_constraint(B >= 1);
  return check_simplification("independent equality, redundant strict bound",
                              equality, positive, equal_meet) && ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
strict_self_context_preserves_meet() {
  const Variable A(0), B(1);
  NNC_Polyhedron actual(2);
  actual.add_constraint(A > 0);
  actual.add_constraint(B > 0);
  actual.add_constraint(A+B < 3);
  const NNC_Polyhedron expected(actual);
  return check_simplification("strict self-context", actual, actual, expected);
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
context_degenerate_and_contained_cases_preserve_semantics() {
  const Variable A(0);
  NNC_Polyhedron original(2), contained(2);
  original.add_constraint(A > 0);
  original.add_constraint(A < 3);
  contained.add_constraint(A >= 1);
  contained.add_constraint(A <= 2);
  NNC_Polyhedron actual(original);
  const NNC_Polyhedron expected(contained);
  bool ok = check_simplification("contained context", actual, contained,
                                 expected);
  actual = original;
  NNC_Polyhedron universe(2);
  ok = check_simplification("universe context", actual, universe, original)
    && ok;
  actual = original;
  NNC_Polyhedron empty(2, EMPTY);
  return check_simplification("empty context", actual, empty, empty) && ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
NNC_Polyhedron allocation_positive_halfline() {
  NNC_Polyhedron value(1);
  value.add_constraint(Variable(0) > 0);
  return value;
}
/*!
  @verifies PPL-SPEC-001344
*/
NNC_Polyhedron allocation_nonpositive_halfline() {
  NNC_Polyhedron value(1);
  value.add_constraint(Variable(0) <= 0);
  return value;
}
/*!
  @verifies PPL-SPEC-001344
*/
void allocation_prepare_descriptions(const NNC_Polyhedron& value) {
  (void) value.minimized_constraints();
  (void) value.minimized_generators();
}
/*!
 * @verifies PPL-SPEC-001344
 */
bool allocation_context_recovery(const NNC_Polyhedron& context) {
  NNC_Polyhedron fresh = allocation_positive_halfline();
  if (fresh.simplify_using_context_assign(context) || !fresh.OK())
    return false;
  fresh.intersection_assign(context);
  return fresh.is_empty() && context.OK();
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool allocation_failures_restore_nnc_context_topology() {
  // Warm retained library temporaries before observing replacement calls.
  const NNC_Polyhedron literal_context = allocation_nonpositive_halfline();
  if (!allocation_context_recovery(literal_context)) return false;
  constexpr long ceiling = 1048576;
  long remaining;
  {
    NNC_Polyhedron value = allocation_positive_halfline();
    const NNC_Polyhedron context = allocation_nonpositive_halfline();
    allocation_prepare_descriptions(value);
    allocation_prepare_descriptions(context);
    Test_Allocation::countdown = ceiling;
    try {
      const bool nonempty = value.simplify_using_context_assign(context);
      remaining = Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (nonempty || !value.OK() || !context.OK()) return false;
    }
    catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
  }
  const long allocations = ceiling - remaining;
  // A zero count means that this executable has not intercepted the
  // production allocation sites. Never claim fault coverage in that case.
  if (allocations <= 0 || allocations > 4096) {
    nout << "context allocation sweep: unsupported count " << allocations
         << std::endl;
    return false;
  }
  Test_Allocation::Balance_Observations balances;
  long failures = 0;
  long completed = 0;
  for (long index = 0; index <= allocations; ++index) {
    const long outstanding_before = Test_Allocation::observed_outstanding();
    bool caught = false;
    {
      NNC_Polyhedron value = allocation_positive_halfline();
      const NNC_Polyhedron context = allocation_nonpositive_halfline();
      allocation_prepare_descriptions(value);
      allocation_prepare_descriptions(context);
      const NNC_Polyhedron saved_context(context);
      Test_Allocation::countdown = index;
      try {
        const bool nonempty = value.simplify_using_context_assign(context);
        remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        if (nonempty || !value.OK()) return false;
        NNC_Polyhedron intersection(value);
        intersection.intersection_assign(context);
        if (!intersection.is_empty()) return false;
        ++completed;
      }
      catch (const std::bad_alloc&) {
        remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        caught = true;
        ++failures;
        // The exceptional receiver is only destroyed. In particular,
        // neither equality nor OK() assumes a strong guarantee for it.
      }
      catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      // A>0 and A<=0 have an empty intersection. Their independent
      // geometry requires false on normal return and permits recovery
      // with a fresh receiver and the same const context after a throw.
      if ((caught && remaining != -1) || !context.OK()
          || context != saved_context || context != literal_context
          || !allocation_context_recovery(context)
          || context != saved_context)
        return false;
    }
    // The raw delta can include lifetimes whose allocation and deletion bind
    // in different modules; its sign is not an ownership or leak predicate.
    balances.record(outstanding_before,
                    Test_Allocation::observed_outstanding());
  }
  if (balances.nonzero_count != 0) {
    nout << "context replacement observer deltas: nonzero="
         << balances.nonzero_count << ", min=" << balances.minimum
         << ", max=" << balances.maximum
         << "; not complete ownership accounting" << std::endl;
  }
  nout << "context allocation sweep: allocation calls=" << allocations
       << " failures=" << failures << " completed=" << completed << std::endl;
  return failures > 0 && completed > 0;
}

} // namespace

BEGIN_MAIN
  DO_TEST(strict_halfline_under_opposite_context_keeps_separator);
  DO_TEST(empty_input_remains_disjoint_under_varied_nnc_contexts);
  DO_TEST(jointly_inconsistent_bounds_under_open_simplex);
  DO_TEST(excluded_touching_boundary_preserves_empty_context_meet);
  DO_TEST(open_halfspace_and_strip_contexts_exclude_closure_only_contacts);
  DO_TEST(context_preserves_masked_equalities_and_strict_boundaries);
  DO_TEST(strict_self_context_preserves_meet);
  DO_TEST(context_degenerate_and_contained_cases_preserve_semantics);
  DO_TEST(allocation_failures_restore_nnc_context_topology);
END_MAIN
