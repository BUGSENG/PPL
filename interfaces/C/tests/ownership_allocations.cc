/* Allocation and identity regressions for C interface ownership.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl.hh"
#include "interfaced_boxes.hh"
#include "ppl_c.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <new>

using namespace Parma_Polyhedra_Library;

namespace {
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
long live_allocations = 0;
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
long allocation_attempts = 0;
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
long fail_at = -1;
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
unsigned failure_cases = 0;

/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
void check(bool ok, const char* expression, int line) {
  if (!ok) {
    std::cerr << "ownership_allocations:" << line << ": " << expression << '\n';
    std::abort();
  }
}
#define CHECK(e) check((e), #e, __LINE__)

/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
void ignore_error(enum ppl_enum_error_code, const char*) {}
}

// Fail exactly one C++ allocation. Disable injection before error reporting.
void* operator new(std::size_t size) {
  if (fail_at >= 0 && allocation_attempts++ == fail_at) {
    fail_at = -1;
    throw std::bad_alloc();
  }
  void* p = std::malloc(size != 0 ? size : 1);
  if (p == nullptr)
    throw std::bad_alloc();
  ++live_allocations;
  return p;
}
// GCC can misdiagnose the matching malloc/free pair after inlining this
// replacement deallocator into library calls.
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
void operator delete(void* p) noexcept {
  if (p != nullptr) {
    --live_allocations;
    std::free(p);
  }
}
void* operator new[](std::size_t size) { return ::operator new(size); }
void operator delete[](void* p) noexcept { ::operator delete(p); }
void operator delete(void* p, std::size_t) noexcept { ::operator delete(p); }
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
void operator delete[](void* p, std::size_t) noexcept { ::operator delete(p); }

namespace {
// The implementation uses direct opaque views of C++ objects. Checking identity
// distinguishes a real borrow from an equal but unnecessarily copied system.
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
template <typename Source, typename System, typename Source_Handle,
          typename System_Handle>
void check_borrow(const Source& source, const System& expected,
                  int (*get)(Source_Handle, System_Handle*)) {
  System_Handle result = nullptr;
  allocation_attempts = 0;
  fail_at = 0;
  const int status = get(reinterpret_cast<Source_Handle>(&source), &result);
  fail_at = -1;
  CHECK(status == 0);
  CHECK(allocation_attempts == 0);
  CHECK(reinterpret_cast<const System*>(result) == &expected);
}

// Warm lazy caches before each sweep. The pre-existing output must remain
// untouched on failure, and all allocations made by the failed call must go.
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
template <typename Source, typename Source_Handle, typename Output,
          typename Const_Output>
void check_constructor(const Source& source,
                       int (*create)(Output*, Source_Handle),
                       int (*destroy)(Const_Output)) {
  const Source_Handle input = reinterpret_cast<Source_Handle>(&source);
  Output existing = nullptr;
  CHECK(create(&existing, input) == 0);
  bool succeeded = false;
  for (long n = 0; n != 10000; ++n) {
    Output result = existing;
    const long before = live_allocations;
    allocation_attempts = 0;
    fail_at = n;
    const int status = create(&result, input);
    fail_at = -1;
    if (status == 0) {
      CHECK(result != existing);
      CHECK(destroy(result) == 0);
      CHECK(live_allocations == before);
      succeeded = true;
      break;
    }
    CHECK(status == PPL_ERROR_OUT_OF_MEMORY);
    CHECK(result == existing);
    CHECK(source.OK());
    CHECK(live_allocations == before);
    ++failure_cases;
  }
  CHECK(succeeded);
  CHECK(destroy(existing) == 0);
}

// Exercise all three linear-partition implementations: closed polyhedra,
// NNC polyhedra, and another domain. Output publication must be transactional.
/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
template <typename Source, typename Input, typename Output, typename Rest,
          typename Const_Output, typename Const_Rest>
void check_partition_failures(const Source& x, const Source& y,
                             int (*partition)(Input, Input, Output*, Rest*),
                             int (*delete_output)(Const_Output),
                             int (*delete_rest)(Const_Rest)) {
  const Input px = reinterpret_cast<Input>(&x);
  const Input py = reinterpret_cast<Input>(&y);
  Output initial_i;
  Rest initial_r;
  CHECK(partition(px, py, &initial_i, &initial_r) == 0);
  bool succeeded = false;
  for (long n = 0; n != 10000; ++n) {
    Output result_i = initial_i;
    Rest result_r = initial_r;
    const long before = live_allocations;
    allocation_attempts = 0;
    fail_at = n;
    const int status = partition(px, py, &result_i, &result_r);
    fail_at = -1;
    if (status == 0) {
      CHECK(result_i != initial_i && result_r != initial_r);
      CHECK(delete_output(result_i) == 0);
      CHECK(delete_rest(result_r) == 0);
      CHECK(live_allocations == before);
      succeeded = true;
      break;
    }
    CHECK(status == PPL_ERROR_OUT_OF_MEMORY);
    CHECK(result_i == initial_i && result_r == initial_r);
    CHECK(x.OK() && y.OK());
    CHECK(live_allocations == before);
    ++failure_cases;
  }
  CHECK(succeeded);
  CHECK(delete_output(initial_i) == 0);
  CHECK(delete_rest(initial_r) == 0);
}

#if defined(PPL_TEST_Grid) && defined(PPL_TEST_Pointset_Powerset_Grid)
void check_approximate_partition_failures(const Grid& x, const Grid& y,
                                          int expected_finite) {
  const ppl_const_Grid_t px = reinterpret_cast<ppl_const_Grid_t>(&x);
  const ppl_const_Grid_t py = reinterpret_cast<ppl_const_Grid_t>(&y);
  ppl_Grid_t initial_i;
  ppl_Pointset_Powerset_Grid_t initial_r;
  int finite;
  CHECK(ppl_Grid_approximate_partition(px, py, &initial_i, &initial_r,
                                       &finite) == 0);
  CHECK(finite == expected_finite);
  bool succeeded = false;
  for (long n = 0; n != 10000; ++n) {
    ppl_Grid_t result_i = initial_i;
    ppl_Pointset_Powerset_Grid_t result_r = initial_r;
    finite = -1;
    const long before = live_allocations;
    allocation_attempts = 0;
    fail_at = n;
    const int status
      = ppl_Grid_approximate_partition(px, py, &result_i, &result_r, &finite);
    fail_at = -1;
    if (status == 0) {
      CHECK(result_i != initial_i && result_r != initial_r);
      CHECK(finite == expected_finite);
      CHECK(ppl_delete_Grid(result_i) == 0);
      CHECK(ppl_delete_Pointset_Powerset_Grid(result_r) == 0);
      CHECK(live_allocations == before);
      succeeded = true;
      break;
    }
    CHECK(status == PPL_ERROR_OUT_OF_MEMORY);
    CHECK(result_i == initial_i && result_r == initial_r && finite == -1);
    CHECK(x.OK() && y.OK());
    CHECK(live_allocations == before);
    ++failure_cases;
  }
  CHECK(succeeded);
  CHECK(ppl_delete_Grid(initial_i) == 0);
  CHECK(ppl_delete_Pointset_Powerset_Grid(initial_r) == 0);
}
#endif

#define CHECK_OWNED(source, Class, System)                              \
  check_constructor(source, ppl_new_##System##_System_from_##Class,      \
                    ppl_delete_##System##_System);                     \
  check_constructor(source,                                            \
                    ppl_new_##System##_System_from_##Class##_minimized,\
                    ppl_delete_##System##_System)

#define CHECK_SHAPE(C_Class, CPP_Class)                                 \
  do {                                                                 \
    const CPP_Class source(cs);                                        \
    CHECK_OWNED(source, C_Class, Constraint);                           \
    CHECK_OWNED(source, C_Class, Congruence);                            \
  } while (false)

/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
void test() {
  Constraint_System cs;
  cs.insert(Variable(0) == 1);
  cs.insert(Variable(1) >= 0);
#ifdef PPL_TEST_Polyhedron
  C_Polyhedron ph(cs);
  check_borrow(ph, ph.constraints(), ppl_Polyhedron_get_constraints);
  check_borrow(ph, ph.minimized_constraints(),
               ppl_Polyhedron_get_minimized_constraints);
  check_borrow(ph, ph.generators(), ppl_Polyhedron_get_generators);
  check_borrow(ph, ph.minimized_generators(),
               ppl_Polyhedron_get_minimized_generators);
  CHECK_OWNED(ph, Polyhedron, Congruence);
#endif
#ifdef PPL_TEST_Grid
  Constraint_System grid_cs;
  grid_cs.insert(Variable(0) == 1);
  grid_cs.insert(Variable(1) == 2);
  Grid grid(grid_cs);
  check_borrow(grid, grid.congruences(), ppl_Grid_get_congruences);
  check_borrow(grid, grid.minimized_congruences(),
               ppl_Grid_get_minimized_congruences);
  check_borrow(grid, grid.grid_generators(), ppl_Grid_get_grid_generators);
  check_borrow(grid, grid.minimized_grid_generators(),
               ppl_Grid_get_minimized_grid_generators);
  CHECK_OWNED(grid, Grid, Constraint);
#endif
#ifdef PPL_TEST_Rational_Box
  CHECK_SHAPE(Rational_Box, Rational_Box);
#endif
#ifdef PPL_TEST_Double_Box
  CHECK_SHAPE(Double_Box, Double_Box);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CHECK_SHAPE(BD_Shape_mpz_class, BD_Shape<mpz_class>);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CHECK_SHAPE(BD_Shape_mpq_class, BD_Shape<mpq_class>);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CHECK_SHAPE(BD_Shape_double, BD_Shape<double>);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CHECK_SHAPE(Octagonal_Shape_mpz_class, Octagonal_Shape<mpz_class>);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CHECK_SHAPE(Octagonal_Shape_mpq_class, Octagonal_Shape<mpq_class>);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CHECK_SHAPE(Octagonal_Shape_double, Octagonal_Shape<double>);
#endif
#ifdef PPL_TEST_Pointset_Powerset_NNC_Polyhedron
  Constraint_System x_cs, y_cs;
  x_cs.insert(Variable(0) >= 1);
  x_cs.insert(Variable(0) <= 2);
  y_cs.insert(Variable(0) >= 0);
  y_cs.insert(Variable(0) <= 3);
#ifdef PPL_TEST_Polyhedron
  check_partition_failures(C_Polyhedron(x_cs), C_Polyhedron(y_cs),
                           ppl_Polyhedron_linear_partition,
                           ppl_delete_Polyhedron,
                           ppl_delete_Pointset_Powerset_NNC_Polyhedron);
  x_cs.insert(Variable(0) > 1);
  check_partition_failures(NNC_Polyhedron(x_cs), NNC_Polyhedron(y_cs),
                           ppl_Polyhedron_linear_partition,
                           ppl_delete_Polyhedron,
                           ppl_delete_Pointset_Powerset_NNC_Polyhedron);
#endif
#ifdef PPL_TEST_Rational_Box
  check_partition_failures(Rational_Box(x_cs), Rational_Box(y_cs),
                           ppl_Rational_Box_linear_partition,
                           ppl_delete_Rational_Box,
                           ppl_delete_Pointset_Powerset_NNC_Polyhedron);
#endif
#endif
#if defined(PPL_TEST_Grid) && defined(PPL_TEST_Pointset_Powerset_Grid)
  Grid even(1), integers(1);
  even.add_congruence((Variable(0) %= 0) / 2);
  integers.add_congruence((Variable(0) %= 0) / 1);
  check_approximate_partition_failures(even, integers, 1);

  // Exercise allocation failure while completing the intersection after
  // an initially nonfinite partition, including a disjoint final result.
  Grid point(2), universe(2), disjoint_line(2);
  point.add_constraint(Variable(0) == 1);
  point.add_constraint(Variable(1) == 2);
  disjoint_line.add_constraint(Variable(1) == 3);
  check_approximate_partition_failures(point, universe, 0);
  check_approximate_partition_failures(point, disjoint_line, 1);
#endif
}
}

/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001562 */
int main() {
  CHECK(ppl_initialize() == 0);
  CHECK(ppl_set_error_handler(ignore_error) == 0);
  test();
  CHECK(ppl_finalize() == 0);
  std::printf("Borrowed identity/allocation checks passed; %u allocation failures checked.\n",
              failure_cases);
}
