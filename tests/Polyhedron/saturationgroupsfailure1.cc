/* Exact H/V answers for conversion with reused saturation rows.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include "Polyhedron_simplify_templates.hh"
#include <iterator>
#include <limits>
#include <sstream>
#include <vector>

namespace Parma_Polyhedra_Library {

struct Polyhedron_Status_Test_Access {
  /* @verifies PPL-SPEC-000427
     @verifies PPL-SPEC-000401 */
  template <bool preserve>
  static dimension_type
  simplify(Constraint_System& rows, Bit_Matrix& saturation) {
    return Polyhedron::simplify<Constraint_System, preserve>(rows, saturation);
  }

  /* @verifies PPL-SPEC-000427
     @verifies PPL-SPEC-000401 */
  static bool
  same_layout(const Constraint_System& x, const Constraint_System& y) {
    std::ostringstream x_dump, y_dump;
    x.ascii_dump(x_dump);
    y.ascii_dump(y_dump);
    return x_dump.str() == y_dump.str();
  }

  /* @verifies PPL-SPEC-000427
     @verifies PPL-SPEC-000401 */
  static void
  fill_saturation(const Constraint_System& rows, const Generator_System& points,
                  Bit_Matrix& saturation) {
    saturation.resize(std::distance(rows.begin(), rows.end()),
                      std::distance(points.begin(), points.end()));
    dimension_type i = 0;
    for (const auto& c : rows) {
      dimension_type j = 0;
      for (const auto& g : points) {
        Coefficient product = c.inhomogeneous_term() * g.divisor();
        for (dimension_type k = 0; k != rows.space_dimension(); ++k)
          product += c.coefficient(Variable(k)) * g.coefficient(Variable(k));
        if (product < 0) throw std::logic_error("invalid saturation fixture");
        if (product != 0) saturation[i].set(j);
        ++j;
      }
      ++i;
    }
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
class Groups_Interrupted : public std::exception {
public:
  /* @verifies PPL-SPEC-000427
     @verifies PPL-SPEC-000401 */
  const char* what() const noexcept override {
    return "saturation groups checkpoint interrupted";
  }
};

/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
long visits = 0;
/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
long until_interrupt = -1;

/*!
  \brief Check visit checkpoint.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
void
visit_checkpoint() {
  ++visits;
  if (until_interrupt >= 0 && until_interrupt-- == 0)
    throw Groups_Interrupted();
}

// No threshold watcher is live in this executable. The saved function pointer
// value works in both ordinary and thread-safe Checkpoint_Hook builds.
/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
struct Checkpoint_Visits {
  void (*saved)();
  /* @verifies PPL-SPEC-000427
     @verifies PPL-SPEC-000401 */
  explicit Checkpoint_Visits(long position)
    : saved(Weightwatch_Traits::check_function) {
    visits = 0;
    until_interrupt = position;
    Weightwatch_Traits::check_function = visit_checkpoint;
  }
  /* @verifies PPL-SPEC-000427
     @verifies PPL-SPEC-000401 */
  ~Checkpoint_Visits() noexcept {
    Weightwatch_Traits::check_function = saved;
    until_interrupt = -1;
  }
};

/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
void
relation_fixture(Constraint_System& rows, Bit_Matrix& saturation,
                 dimension_type size) {
  const Variable x(0);
  for (dimension_type i = 0; i != size; ++i)
    rows.insert(x >= static_cast<int>(i % 3));
  saturation.resize(size, 5);
  const unsigned masks[] = {3, 5, 6};
  for (dimension_type i = 0; i != size; ++i)
    for (unsigned bit = 0; bit != 5; ++bit)
      if ((masks[i % 3] & (1U << bit)) != 0) saturation[i].set(bit);
}

/*!
  \brief Check workspace allocation failures leave rows and saturations
  untouched.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool
workspace_allocation_failures_leave_rows_and_saturations_untouched() {
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System seed(rep);
    Bit_Matrix sat;
    relation_fixture(seed, sat, 8);
    // Warm the legacy coefficient-count scratch buffer before measuring the
    // two newly introduced entry workspace allocations.
    {
      Constraint_System rows(seed); Bit_Matrix matrix(sat);
      Polyhedron_Status_Test_Access::simplify<true>(rows, matrix);
    }
    for (long position = 0; position != 2; ++position) {
      Constraint_System rows(seed); Bit_Matrix matrix(sat);
      bool failed = false;
      Test_Allocation::countdown = position;
      try {
        Polyhedron_Status_Test_Access::simplify<true>(rows, matrix);
      } catch (const std::bad_alloc&) {
        failed = true;
      } catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      const long remaining = Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (!failed || remaining >= 0
          || !Polyhedron_Status_Test_Access::same_layout(rows, seed)
          || matrix != sat || !rows.OK() || !matrix.OK()) return false;
      Polyhedron_Status_Test_Access::simplify<true>(rows, matrix);
      if (!rows.OK() || !matrix.OK()) return false;
    }
  }
  return true;
}

/*!
  \brief Check zero or one inequality uses only legacy backsub storage.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool
zero_or_one_inequality_uses_only_legacy_backsub_storage() {
  for (Representation rep : {DENSE, SPARSE}) {
    for (unsigned size : {0, 1}) {
      Constraint_System seed(rep); Bit_Matrix sat;
      relation_fixture(seed, sat, size);
      {
        Constraint_System rows(seed); Bit_Matrix matrix(sat);
        Polyhedron_Status_Test_Access::simplify<true>(rows, matrix);
      }
      Constraint_System rows(seed); Bit_Matrix matrix(sat);
      Linear_System<Constraint> legacy(NECESSARILY_CLOSED, rep);
      for (const auto& row : seed) legacy.insert(row);
      const long limit = std::numeric_limits<long>::max();
      long grouped_allocations, legacy_allocations;
      Test_Allocation::countdown = limit;
      try {
        Polyhedron_Status_Test_Access::simplify<true>(rows, matrix);
        grouped_allocations = limit - Test_Allocation::observed_countdown();
        Test_Allocation::countdown = limit;
        (void) legacy.gauss(0);
        legacy.back_substitute(0);
        legacy_allocations = limit - Test_Allocation::observed_countdown();
      } catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      Test_Allocation::countdown = -1;
      if (grouped_allocations != legacy_allocations
          || !rows.OK() || !matrix.OK()) return false;
    }
  }
  return true;
}

/*!
  \brief Check sort and plan cancellation changes no owning row.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool
sort_and_plan_cancellation_changes_no_owning_row() {
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System seed(rep); Bit_Matrix sat;
    relation_fixture(seed, sat, 2048);
    long checkpoints;
    {
      Constraint_System rows(seed); Bit_Matrix matrix(sat);
      Checkpoint_Visits hook(-1);
      Polyhedron_Status_Test_Access::simplify<false>(rows, matrix);
      checkpoints = visits;
    }
    // Start, periodic sorting/plan checks and the pre-commit check must run.
    if (checkpoints < 4) return false;
    for (long position = 0; position != checkpoints; ++position) {
      Constraint_System rows(seed); Bit_Matrix matrix(sat);
      bool interrupted = false;
      try {
        Checkpoint_Visits hook(position);
        Polyhedron_Status_Test_Access::simplify<false>(rows, matrix);
      } catch (const Groups_Interrupted&) { interrupted = true; }
      if (!interrupted || !Polyhedron_Status_Test_Access::same_layout(rows, seed)
          || matrix != sat || !rows.OK() || !matrix.OK()) return false;
      // The same objects can be retried after every cancellation position.
      Polyhedron_Status_Test_Access::simplify<false>(rows, matrix);
      if (!rows.OK() || !matrix.OK()) return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
void
plane_rows(Constraint_System& h, Generator_System& v, bool open) {
  const Variable x(0), y(1), z(2);
  h.insert(z == x + y);
  h.insert(open ? x > 0 : x >= 0);
  h.insert(open ? x < 2 : x <= 2);
  h.insert(open ? y > 0 : y >= 0);
  h.insert(open ? y < 3 : y <= 3);
  // A distinct row has the same saturation as x>=0 on the equality plane.
  h.insert(open ? x + z - y > 0 : x + z - y >= 0);
  for (int a : {0, 2}) for (int b : {0, 3}) {
    const Linear_Expression p = a*x + b*y + (a+b)*z;
    v.insert(open ? closure_point(p) : point(p));
  }
  if (open) v.insert(point(x + y + 2*z));
}

/*!
  \brief Check protected equalities restore after planning cancellation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool
protected_equalities_restore_after_planning_cancellation() {
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System seed(rep); Generator_System v(rep);
    plane_rows(seed, v, false);
    Bit_Matrix sat;
    Polyhedron_Status_Test_Access::fill_saturation(seed, v, sat);
    for (long position : {0L, 1L}) {
      Constraint_System rows(seed); Bit_Matrix matrix(sat);
      bool interrupted = false;
      try {
        Checkpoint_Visits hook(position);
        Polyhedron_Status_Test_Access::simplify<true>(rows, matrix);
      } catch (const Groups_Interrupted&) { interrupted = true; }
      if (!interrupted || !Polyhedron_Status_Test_Access::same_layout(rows, seed)
          || !rows.OK()) return false;
      // This is the caller contract: restored authoritative rows are reused
      // after discarding incomplete dual/saturation caches.
      C_Polyhedron retry(rows);
      if (retry != C_Polyhedron(v) || !retry.OK(true)) return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
template <typename Poly>
bool
public_allocation_frontier(bool open) {
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System h(rep); Generator_System v(rep);
    plane_rows(h, v, open);
    const Poly seed(h), oracle(v);
    const auto attempt = [&](long position, long& allocations) {
      Poly source(seed);
      bool completed = false;
      bool injected = false;
      Test_Allocation::countdown = position;
      try {
        (void) source.minimized_generators();
        completed = true;
      } catch (const std::bad_alloc&) {
      } catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      const long remaining = Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      injected = position >= 0 && remaining < 0;
      if (position >= 0 && !injected) allocations = position - remaining;
      if (!source.OK()) return false;
      if (position != std::numeric_limits<long>::max()
          && (injected != (position < allocations) || completed == injected))
        return false;
      // Retry is deliberately outside the fault boundary.
      (void) source.minimized_generators();
      return (completed || injected) && source == oracle && source.OK(true);
    };
    long allocations = 0;
    const long limit = std::numeric_limits<long>::max();
    if (!attempt(limit, allocations) || allocations < 2) return false;
    nout << (open ? "NNC " : "closed ")
         << (rep == DENSE ? "dense " : "sparse ")
         << "groups conversion: " << allocations << " allocation sites\n";
    for (long position = 0; position <= allocations; ++position)
      if (!attempt(position, allocations)) return false;
  }
  return true;
}

/*!
  \brief Check closed allocation failures recover the conjunction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool closed_allocation_failures_recover_the_conjunction() {
  return public_allocation_frontier<C_Polyhedron>(false);
}
/*!
  \brief Check nnc allocation failures recover the conjunction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool nnc_allocation_failures_recover_the_conjunction() {
  return public_allocation_frontier<NNC_Polyhedron>(true);
}

/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
template <typename Poly>
bool
public_constraint_checkpoints(bool open, bool pending) {
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System h(rep); Generator_System v(rep);
    plane_rows(h, v, open);
    Poly seed = pending ? Poly(v) : Poly(h);
    if (pending) {
      (void) seed.minimized_constraints();
      (void) seed.minimized_generators();
      // A pending row touches the same facet as a current row; distinct
      // coefficients survive syntactic duplicate filtering until simplify.
      const Variable x(0), y(1), z(2);
      seed.add_constraint(open ? 2*x + z - y > 0 : 2*x + z - y >= 0);
    }
    const Poly oracle(v);
    long checkpoints;
    {
      Poly source(seed);
      Checkpoint_Visits hook(-1);
      (void) source.minimized_generators();
      checkpoints = visits;
    }
    if (checkpoints == 0) return false;
    for (long position = 0; position != checkpoints; ++position) {
      Poly source(seed);
      bool interrupted = false;
      try {
        Checkpoint_Visits hook(position);
        (void) source.minimized_generators();
      } catch (const Groups_Interrupted&) { interrupted = true; }
      if (!interrupted || !source.OK()) return false;
      (void) source.minimized_generators();
      if (source != oracle || !source.OK(true)) return false;
    }
  }
  return true;
}

/*!
  \brief Check fresh and pending constraint cancellation recovers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool
fresh_and_pending_constraint_cancellation_recovers() {
  for (bool pending : {false, true})
    if (!public_constraint_checkpoints<C_Polyhedron>(false, pending)
        || !public_constraint_checkpoints<NNC_Polyhedron>(true, pending))
      return false;
  return true;
}

/* @verifies PPL-SPEC-000427
   @verifies PPL-SPEC-000401 */
template <typename Poly>
bool
public_generator_checkpoints(bool open) {
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System h(rep); Generator_System v(rep);
    plane_rows(h, v, open);
    // Generator-source paths retain the existing false-checkpoint selection.
    // The new checks occur after complete Gauss and before independent commit.
    const Variable x(0), y(1), z(2);
    v.insert(point(x + 2*y + 3*z));
    const Poly seed(v), oracle(h);
    long checkpoints;
    {
      Poly source(seed);
      Checkpoint_Visits hook(-1);
      (void) source.minimized_constraints();
      checkpoints = visits;
    }
    if (checkpoints == 0) return false;
    for (long position = 0; position != checkpoints; ++position) {
      Poly source(seed);
      bool interrupted = false;
      try {
        Checkpoint_Visits hook(position);
        (void) source.minimized_constraints();
      } catch (const Groups_Interrupted&) { interrupted = true; }
      if (!interrupted || !source.OK()) return false;
      (void) source.minimized_constraints();
      if (source != oracle || !source.OK(true)) return false;
    }
  }
  return true;
}

/*!
  \brief Check generator cancellation retains the dual value.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000401
*/
bool
generator_cancellation_retains_the_dual_value() {
  return public_generator_checkpoints<C_Polyhedron>(false)
      && public_generator_checkpoints<NNC_Polyhedron>(true);
}

} // namespace

BEGIN_MAIN
  std::cerr << "saturation-groups phase: workspace_allocation_failures_leave_rows_and_saturations_untouched\n";
  DO_TEST(workspace_allocation_failures_leave_rows_and_saturations_untouched);
  std::cerr << "saturation-groups phase: zero_or_one_inequality_uses_only_legacy_backsub_storage\n";
  DO_TEST(zero_or_one_inequality_uses_only_legacy_backsub_storage);
  std::cerr << "saturation-groups phase: sort_and_plan_cancellation_changes_no_owning_row\n";
  DO_TEST(sort_and_plan_cancellation_changes_no_owning_row);
  std::cerr << "saturation-groups phase: protected_equalities_restore_after_planning_cancellation\n";
  DO_TEST(protected_equalities_restore_after_planning_cancellation);
  std::cerr << "saturation-groups phase: closed_allocation_failures_recover_the_conjunction\n";
  DO_TEST(closed_allocation_failures_recover_the_conjunction);
  std::cerr << "saturation-groups phase: nnc_allocation_failures_recover_the_conjunction\n";
  DO_TEST(nnc_allocation_failures_recover_the_conjunction);
  std::cerr << "saturation-groups phase: fresh_and_pending_constraint_cancellation_recovers\n";
  DO_TEST(fresh_and_pending_constraint_cancellation_recovers);
  std::cerr << "saturation-groups phase: generator_cancellation_retains_the_dual_value\n";
  DO_TEST(generator_cancellation_retains_the_dual_value);
END_MAIN
