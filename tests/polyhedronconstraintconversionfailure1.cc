/* Polyhedron constraint-conversion allocation-failure guarantees.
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
#include "Polyhedron_simplify_templates.hh"
#include <limits>
#include <optional>

namespace Parma_Polyhedra_Library {

struct Polyhedron_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001049
  */
  static bool
  fresh_constraints(const Polyhedron& value, Representation representation) {
    return value.constraints_are_up_to_date() &&
           !value.generators_are_up_to_date() &&
           !value.has_something_pending() && !value.marked_empty() &&
           value.con_sys.representation() == representation;
  }

  /*!
    @verifies PPL-SPEC-001049
  */
  static bool
  pending_constraints(const Polyhedron& value) {
    return value.has_pending_constraints() &&
           !value.has_pending_generators() && !value.marked_empty();
  }

  // The two copies have the same already minimized inequality system and
  // saturation matrix. Only the compile-time checkpoint selection differs.
  /*!
    @verifies PPL-SPEC-001049
  */
  template <bool preserve>
  static long
  simplify_allocations(const Polyhedron& value) {
    Constraint_System rows(value.con_sys);
    Bit_Matrix saturation(value.sat_g);
    if (!value.sat_g_is_up_to_date()) {
      return -1;
    }
    for (const auto& row : rows) {
      if (row.is_equality()) {
        return -1;
      }
    }
    const long limit = std::numeric_limits<long>::max();
    Test_Allocation::countdown = limit;
    try {
      Polyhedron::simplify<Constraint_System, preserve>(rows, saturation);
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    const long allocations = limit - Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    return allocations;
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

/*!
  @verifies PPL-SPEC-001049
*/
enum History {
  FULL_DIMENSIONAL,
  EXISTING_EQUALITY,
  DISCOVERED_EQUALITY
};

/*!
  @verifies PPL-SPEC-001049
*/
Constraint
sum_lower_bound(const Variable& x, const Variable& y, bool closed) {
  return closed ? x + y >= 1 : x + y > 1;
}

/*!
  @verifies PPL-SPEC-001049
*/
template <class Poly>
Poly
fresh_source(History history, Representation representation, bool closed) {
  const Variable x(0), y(1);
  Constraint_System rows(representation);
  if (history == EXISTING_EQUALITY) {
    rows.insert(x + y == 1);
    rows.insert(x <= 4);
    rows.insert(y <= 3);
  } else {
    rows.insert(sum_lower_bound(x, y, closed));
    rows.insert(x <= (history == DISCOVERED_EQUALITY ? 2 : 1));
    rows.insert(y <= 3);
    if (history == DISCOVERED_EQUALITY) {
      rows.insert(x + y >= 2);
      rows.insert(x + y <= 2);
    }
  }
  Poly source(rows);
  if (!Polyhedron_Status_Test_Access::fresh_constraints(source,
                                                        representation)) {
    throw std::logic_error(
      "fresh constraint fixture has an unexpected cache");
  }
  return source;
}

/*!
  @verifies PPL-SPEC-001049
*/
template <class Poly>
Poly
pending_source(History history, Representation representation, bool closed) {
  const Variable x(0), y(1), z(2);
  Constraint_System rows(representation);
  rows.insert(sum_lower_bound(x, y, closed));
  rows.insert(x <= 3);
  rows.insert(y <= 2);
  if (history == EXISTING_EQUALITY) {
    rows.insert(z == x + y);
  }
  Poly source(rows);
  (void)source.minimized_constraints();
  (void)source.minimized_generators();
  Partial_Function permutation;
  permutation.insert(0, 1);
  permutation.insert(1, 0);
  if (history == EXISTING_EQUALITY) {
    permutation.insert(2, 2);
  }
  source.map_space_dimensions(permutation);
  if (history == DISCOVERED_EQUALITY) {
    source.add_constraint(x + y >= 2);
    source.add_constraint(x + y <= 2);
  } else {
    source.add_constraint(x <= 1);
  }
  if (!Polyhedron_Status_Test_Access::pending_constraints(source)) {
    throw std::logic_error(
      "pending constraint fixture has an unexpected cache");
  }
  return source;
}

// These final-coordinate conjunctions do not use a dimension permutation or
// a pending representation. They independently describe each source value.
/*!
  @verifies PPL-SPEC-001049
*/
template <class Poly>
Poly
expected_polyhedron(History history, bool pending, bool closed) {
  const Variable x(0), y(1), z(2);
  const dimension_type dimension =
    pending && history == EXISTING_EQUALITY ? 3 : 2;
  Poly expected(dimension);
  if (!pending && history == EXISTING_EQUALITY) {
    expected.add_constraint(x + y == 1);
    expected.add_constraint(x <= 4);
    expected.add_constraint(y <= 3);
  } else if (history == DISCOVERED_EQUALITY) {
    expected.add_constraint(x + y == 2);
    expected.add_constraint(x <= 2);
    expected.add_constraint(y <= 3);
  } else {
    expected.add_constraint(sum_lower_bound(x, y, closed));
    expected.add_constraint(x <= 1);
    expected.add_constraint(y <= 3);
    if (pending && history == EXISTING_EQUALITY) {
      expected.add_constraint(z == x + y);
    }
  }
  (void)expected.minimized_constraints();
  (void)expected.minimized_generators();
  return expected;
}

/*!
  @verifies PPL-SPEC-001049
*/
Rational_Box
expected_box(History history, bool pending, bool closed) {
  const Variable x(0), y(1), z(2);
  Rational_Box expected(pending && history == EXISTING_EQUALITY ? 3 : 2);
  if (!pending && history == EXISTING_EQUALITY) {
    // y = 1-x, x <= 4, y <= 3.
    expected.add_constraint(x >= -2);
    expected.add_constraint(x <= 4);
    expected.add_constraint(y >= -3);
    expected.add_constraint(y <= 3);
  } else if (history == DISCOVERED_EQUALITY) {
    // y = 2-x, x <= 2, y <= 3.
    expected.add_constraint(x >= -1);
    expected.add_constraint(x <= 2);
    expected.add_constraint(y >= 0);
    expected.add_constraint(y <= 3);
  } else {
    // x+y > 1 (or >= 1), x <= 1, y <= 3.
    expected.add_constraint(closed ? x >= -2 : x > -2);
    expected.add_constraint(x <= 1);
    expected.add_constraint(closed ? y >= 0 : y > 0);
    expected.add_constraint(y <= 3);
    if (pending && history == EXISTING_EQUALITY) {
      expected.add_constraint(closed ? z >= 1 : z > 1);
      expected.add_constraint(z <= 4);
    }
  }
  return expected;
}

/*!
  @verifies PPL-SPEC-001049
*/
struct Attempt {
  long allocations = 0;
  bool injected = false;
  bool completed = false;
  bool valid = false;
};

// Preparation, invariant checks and the successful retry are outside the
// injected operation. The prepared oracle is reused throughout the frontier.
/*!
  @verifies PPL-SPEC-001049
*/
template <class Make, class Poly>
Attempt
trial(const Make& make, const Poly& oracle, const Rational_Box& expected,
      long position) {
  auto source = make();
  std::optional<Rational_Box> result;
  Attempt attempt;
  Test_Allocation::countdown = position;
  try {
    result.emplace(source, ANY_COMPLEXITY);
    attempt.completed = true;
  } catch (const std::bad_alloc&) {
  } catch (...) {
    Test_Allocation::countdown = -1;
    throw;
  }
  const long remaining = Test_Allocation::observed_countdown();
  attempt.injected = position >= 0 && remaining < 0;
  if (position >= 0 && !attempt.injected) {
    attempt.allocations = position - remaining;
  }
  Test_Allocation::countdown = -1;

  // Check the retained representation before an observer can normalize it.
  attempt.valid = source.OK();
  if (attempt.completed) {
    attempt.valid = attempt.valid && result->OK() && *result == expected;
  }
  if (attempt.valid) {
    // Retry the same public conversion after every injected failure. This
    // also exercises recovery from a retained authoritative conjunction.
    const Rational_Box retry(source, ANY_COMPLEXITY);
    attempt.valid = retry.OK() && retry == expected && source == oracle;
  }
  return attempt;
}

/*!
  @verifies PPL-SPEC-001049
*/
template <class Poly>
bool
frontier(History history, bool pending, Representation representation,
         bool closed) {
  const Poly oracle = expected_polyhedron<Poly>(history, pending, closed);
  const Rational_Box expected = expected_box(history, pending, closed);
  const Poly seed = pending
                      ? pending_source<Poly>(history, representation, closed)
                      : fresh_source<Poly>(history, representation, closed);
  // Copying retains the pending rows, source representation and cache flags;
  // preparing their history again at each fault position is unnecessary.
  const auto make = [&seed] {
    return Poly(seed);
  };
  const auto warm = trial(make, oracle, expected, -1);
  if (!warm.completed || !warm.valid) {
    return false;
  }
  const long limit = std::numeric_limits<long>::max();
  const auto measured = trial(make, oracle, expected, limit);
  if (!measured.completed || !measured.valid || measured.injected ||
      measured.allocations >= limit) {
    return false;
  }
  nout << (closed ? "closed " : "NNC ") << (pending ? "pending " : "fresh ")
       << (representation == SPARSE ? "sparse " : "dense ") << history << ": "
       << measured.allocations << " allocation sites\n";
  for (long position = 0; position <= measured.allocations; ++position) {
    const auto attempt = trial(make, oracle, expected, position);
    if (!attempt.valid ||
        (position < measured.allocations && !attempt.injected) ||
        (position == measured.allocations &&
         (!attempt.completed || attempt.injected))) {
      nout << "allocation position " << position << " failed\n";
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001049
*/
template <class Poly>
bool
histories(bool pending, bool closed) {
  for (const auto representation : {DENSE, SPARSE}) {
    for (const auto history :
         {FULL_DIMENSIONAL, EXISTING_EQUALITY, DISCOVERED_EQUALITY}) {
      if (!frontier<Poly>(history, pending, representation, closed)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001049 */
bool
fresh_closed_constraint_conversion_failures() {
  return histories<C_Polyhedron>(false, true);
}

/*! @verifies PPL-SPEC-001049 */
bool
fresh_nnc_constraint_conversion_failures() {
  return histories<NNC_Polyhedron>(false, false);
}

/*! @verifies PPL-SPEC-001049 */
bool
pending_closed_constraint_conversion_failures() {
  return histories<C_Polyhedron>(true, true);
}

/*! @verifies PPL-SPEC-001049 */
bool
pending_nnc_constraint_conversion_failures() {
  return histories<NNC_Polyhedron>(true, false);
}

/*! @verifies PPL-SPEC-001049 */
bool
inequality_only_checkpoint_allocates_nothing() {
  auto source =
    expected_polyhedron<C_Polyhedron>(FULL_DIMENSIONAL, false, true);
  // Warm both selections before comparing their C++ allocation counts.
  (void)Polyhedron_Status_Test_Access::simplify_allocations<false>(source);
  (void)Polyhedron_Status_Test_Access::simplify_allocations<true>(source);
  const long unprotected =
    Polyhedron_Status_Test_Access::simplify_allocations<false>(source);
  const long protected_count =
    Polyhedron_Status_Test_Access::simplify_allocations<true>(source);
  return unprotected >= 0 && protected_count == unprotected;
}

/*! @verifies PPL-SPEC-001049 */
bool
generator_only_conversion_retains_its_value() {
  const Variable x(0), y(1);
  Generator_System generators;
  generators.insert(point(0 * x + 0 * y));
  generators.insert(point(2 * x));
  generators.insert(ray(y));
  C_Polyhedron source(generators);
  const Rational_Box expected = [&] {
    Rational_Box value(2);
    value.add_constraint(x >= 0);
    value.add_constraint(x <= 2);
    value.add_constraint(y >= 0);
    return value;
  }();
  // This public normalization uses the unprotected generator-source path.
  (void)source.minimized_constraints();
  return source.OK() && Rational_Box(source, ANY_COMPLEXITY) == expected;
}

/*!
  @verifies PPL-SPEC-001049
*/
template <class Poly>
bool
disposable_constraint_profile(Representation representation, bool closed) {
  const auto source =
    fresh_source<Poly>(DISCOVERED_EQUALITY, representation, closed);
  const auto oracle =
    expected_polyhedron<Poly>(DISCOVERED_EQUALITY, false, closed);
  const auto expected = expected_box(DISCOVERED_EQUALITY, false, closed);
  // OK(true) minimizes a disposable constraint copy. The authoritative rows
  // must still be fresh and describe the entry conjunction afterwards.
  if (!source.OK(true) || !Polyhedron_Status_Test_Access::fresh_constraints(
                            source, representation)) {
    return false;
  }
  return source.OK() && source == oracle &&
         Rational_Box(source, ANY_COMPLEXITY) == expected;
}

/*! @verifies PPL-SPEC-001049 Checks that equality discovery in a disposable
    validation copy preserves the authoritative source and exact projections.
 */
bool
disposable_constraint_minimization_retains_its_value() {
  for (const auto representation : {DENSE, SPARSE}) {
    if (!disposable_constraint_profile<C_Polyhedron>(representation, true) ||
        !disposable_constraint_profile<NNC_Polyhedron>(representation,
                                                       false)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001049
*/
template <class Poly>
bool
opposite_ray_profile(Representation representation) {
  const Variable x(0), y(1);
  Generator_System generators(representation);
  generators.insert(point(0 * x + 0 * y));
  generators.insert(point(2 * x));
  generators.insert(ray(y));
  generators.insert(ray(-y));
  Poly source(generators);
  Poly oracle(2);
  oracle.add_constraint(x >= 0);
  oracle.add_constraint(x <= 2);
  Rational_Box expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 2);
  // Convex combinations give 0 <= x <= 2. The two opposite rays make y
  // arbitrary, so discovering their line must leave the full strip intact.
  (void)source.minimized_constraints();
  return source.OK(true) && source == oracle &&
         Rational_Box(source, ANY_COMPLEXITY) == expected;
}

/*! @verifies PPL-SPEC-001049 Checks that generator-source line discovery
    from opposite rays preserves the full unbounded strip and its projections.
 */
bool
generator_line_discovery_retains_its_value() {
  for (const auto representation : {DENSE, SPARSE}) {
    if (!opposite_ray_profile<C_Polyhedron>(representation) ||
        !opposite_ray_profile<NNC_Polyhedron>(representation)) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(fresh_closed_constraint_conversion_failures);
DO_TEST(fresh_nnc_constraint_conversion_failures);
DO_TEST(pending_closed_constraint_conversion_failures);
DO_TEST(pending_nnc_constraint_conversion_failures);
DO_TEST(inequality_only_checkpoint_allocates_nothing);
DO_TEST(generator_only_conversion_retains_its_value);
DO_TEST(disposable_constraint_minimization_retains_its_value);
DO_TEST(generator_line_discovery_retains_its_value);
END_MAIN
