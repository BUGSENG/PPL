/* Test the allocation error recovery facility of the library.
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
#include <new>
#include <cstdlib>
#include <limits>
#include <stdexcept>

// If GMP does not support exceptions the test is pointless.
#if !PPL_GMP_SUPPORTS_EXCEPTIONS

int
main() TRY {
  std::cerr << "GMP does not support allocation exceptions; skipping memory2."
            << std::endl;
  return 77;
}
CATCH

#else // PPL_GMP_SUPPORTS_EXCEPTIONS

namespace {

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
bool before_main;

/*!
  \brief Check disable allocator logging.
  @verifies PPL-SPEC-001316
  @verifies PPL-SPEC-001374
*/
void
disable_allocator_logging() {
  before_main = true;
}

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
unsigned long mallocated = 0;
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
unsigned long reallocated = 0;
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
unsigned long freed = 0;
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
unsigned long malloc_threshold = 0;
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
unsigned long realloc_threshold = 0;

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
void
reset_allocators(unsigned long new_malloc_threshold,
                 unsigned long new_realloc_threshold) {
  mallocated = reallocated = freed = 0;
  malloc_threshold = new_malloc_threshold;
  realloc_threshold = new_realloc_threshold;
}

/*!
  \brief Check fail if leaked.
  @verifies PPL-SPEC-001316
  @verifies PPL-SPEC-001374
*/
void
fail_if_leaked() {
  if (mallocated != freed) {
    nout << "Memory leak: allocated " << mallocated
         << ", freed " << freed
         << endl;
    exit(1);
  }
  else {
    nout << "allocated = freed = " << mallocated
         << endl;
  }
}

extern "C" {
  /* @verifies PPL-SPEC-001374 */
  void* cxx_malloc(size_t size);
  /* @verifies PPL-SPEC-001374 */
  void cxx_free(void* p, size_t size);
  /* @verifies PPL-SPEC-001374 */
  void* cxx_realloc(void* p, size_t old_size, size_t new_size);
}

extern "C" void*
cxx_malloc(size_t size) {
  if (mallocated >= malloc_threshold) {
    if (!before_main)
      nout << "std::bad_alloc thrown from cxx_malloc()" << endl;
    throw std::bad_alloc();
  }

  void* p = malloc(size);
  if (p != nullptr || size == 0) {
    if (!before_main)
      vnout << "allocated " << size << " @ " << p << endl;
    ++mallocated;
    return p;
  }

  if (!before_main)
    nout << "malloc() returned 0: std::bad_alloc thrown from cxx_malloc()"
         << endl;
  throw std::bad_alloc();
}

extern "C" void
cxx_free(void* p, size_t) {
  if (!before_main)
    vnout << "freeing " << p << endl;
  free(p);
  ++freed;
}

extern "C" void*
cxx_realloc(void* q, size_t old_size, size_t new_size) {
  if (q == nullptr) {
    return cxx_malloc(new_size);
  }

  if (new_size == 0) {
    cxx_free(q, old_size);
    return nullptr;
  }

  if (new_size <= old_size) {
    void* p = realloc(q, new_size);
    if (p != nullptr || new_size == 0) {
      if (!before_main)
        vnout << "reallocated " << old_size << " @ " << p
              << " down to " << new_size << " @ " << p
              << endl;
      return p;
    }

    if (!before_main)
      nout << "malloc() returned 0: std::bad_alloc thrown from cxx_malloc()"
           << endl;
    throw std::bad_alloc();
  }

  assert(new_size > old_size);
  if (reallocated >= realloc_threshold) {
    if (!before_main)
      nout << "std::bad_alloc thrown from cxx_realloc()" << endl;
    throw std::bad_alloc();
  }

  void* p = realloc(q, new_size);
  if (p != nullptr || new_size == 0) {
    if (!before_main)
      vnout << "reallocated " << old_size
            << " up to " << new_size << " @ " << p
            << endl;
    ++reallocated;
    return p;
  }

  if (!before_main)
    nout << "malloc() returned 0: std::bad_alloc thrown from cxx_malloc()"
         << endl;
  throw std::bad_alloc();
}

/*!
  \brief Check matrix construction allocation failure releases storage.
  @verifies PPL-SPEC-000362
*/
void
matrix_construction_allocation_failure_releases_storage() {
  nout << "matrix_construction_allocation_failure_releases_storage()" << endl;

  reset_allocators(6, ULONG_MAX);
  try {
    Matrix<Dense_Row>* matrix = new Matrix<Dense_Row>(2, 5);
    // We will get here only if no exception is thrown:
    // this happens when using native coefficients.
    delete matrix;
  }
  catch (const std::bad_alloc&) {
    nout << "std::bad_alloc caught" << endl;
    fail_if_leaked();
  }
  catch (...) {
    nout << "exception different from std::bad_alloc caught" << endl;
    fail_if_leaked();
    throw;
  }
}

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
enum Threshold { Malloc, Realloc };
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
enum Allocation_Fixture { Dense_Chain, Open_Hypercube };

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001374 */
void
test_every_allocation(const dimension_type d, const Threshold threshold,
                      const Allocation_Fixture fixture = Dense_Chain) {
  // Keep large coefficients to exercise GMP allocations and reallocations.
  // Use a unit multiplier for bounded coefficients: the point coordinates
  // are powers of this value, so a representable larger value could overflow
  // in the chains of dimension 5 and 10.
#if PPL_COEFFICIENT_BITS == 0
  const unsigned long multiplier = ULONG_MAX;
#else
  const unsigned long multiplier = 1;
#endif
  // Run once without checking so as to allow for the allocation of
  // statically allocated coefficients.
  bool dry_run = true;
  unsigned long k = ULONG_MAX;
  bool go_ahead;
  do {
    nout << "**************** k = " << k << " ****************" << endl;
    if (dry_run)
      nout << "*************** dry run ***************" << endl;
    go_ahead = dry_run;
    if (threshold == Malloc)
      reset_allocators(k, ULONG_MAX);
    else
      reset_allocators(ULONG_MAX, k);
    try {
      if (fixture == Open_Hypercube) {
        NNC_Polyhedron ph(d);
        for (dimension_type i = 0; i < d; ++i) {
          ph.add_constraint(Variable(i) > 0);
          ph.add_constraint(Variable(i) < multiplier);
        }
        const Generator_System& gs = ph.generators();
        // Only construction and conversion are subject to injection.  Verify
        // the resulting open set with injection disabled.
        malloc_threshold = realloc_threshold = ULONG_MAX;
        NNC_Polyhedron converted(gs);
        NNC_Polyhedron expected(d);
        for (dimension_type i = 0; i < d; ++i) {
          expected.add_constraint(Variable(i) > 0);
          expected.add_constraint(Variable(i) < multiplier);
        }
        if (!ph.OK() || !converted.OK() || converted != expected)
          throw std::runtime_error("Incorrect open-hypercube generators.");
      }
      else {
        C_Polyhedron ph(d);
        ph.add_constraint(Variable(0) == multiplier);
        for (dimension_type i = 1; i < d; ++i)
          ph.add_constraint(Variable(i) == multiplier*Variable(i-1));

        const Generator_System& gs = ph.minimized_generators();
#if PPL_COEFFICIENT_BITS != 0
        // Check that the bounded fixture completed with its exact singleton.
        Generator_System::const_iterator i = gs.begin();
        if (i == gs.end() || !i->is_point() || i->divisor() != 1)
          throw std::runtime_error("Unexpected bounded allocation-test point.");
        for (dimension_type j = 0; j < d; ++j)
          if (i->coefficient(Variable(j)) != 1)
            throw std::runtime_error("Incorrect bounded allocation-test point.");
        if (++i != gs.end())
          throw std::runtime_error("Extra bounded allocation-test generator.");
        nout << "Verified bounded singleton in dimension " << d << endl;
#else
        (void) gs;
#endif
      }
    }
    catch (const std::bad_alloc&) {
      nout << "std::bad_alloc caught" << endl;
      fail_if_leaked();
      go_ahead = true;
      ++k;
      if (fixture == Open_Hypercube && k > 4096)
        throw std::runtime_error("Open-hypercube allocation sweep exhausted.");
    }
    catch (...) {
      nout << "exception different from std::bad_alloc caught" << endl;
      fail_if_leaked();
      throw;
    }
    // The dry run may retain coefficient temporaries.  Once warmed, every
    // GMP allocation of the strict-conversion fixture must be released.
    if (fixture == Open_Hypercube && !dry_run)
      fail_if_leaked();
    if (dry_run) {
      dry_run = false;
      k = 0;
    }
  } while (go_ahead);
  if (fixture == Open_Hypercube) {
    nout << "Open-hypercube injected GMP failures=" << k << endl;
#if PPL_COEFFICIENT_BITS == 0
    if (threshold == Malloc && k == 0)
      throw std::runtime_error("No open-hypercube GMP allocation was exercised.");
#endif
  }
}

/*!
  \brief Check exhaust malloc failures in dense matrix growth.
  @verifies PPL-SPEC-001316
  @verifies PPL-SPEC-001374
*/
void
exhaust_malloc_failures_in_dense_matrix_growth() {
  nout << "exhaust_malloc_failures_in_dense_matrix_growth()" << endl;
  test_every_allocation(5, Malloc);
}

/*!
  \brief Check exhaust realloc failures in dense matrix growth.
  @verifies PPL-SPEC-001316
  @verifies PPL-SPEC-001374
*/
void
exhaust_realloc_failures_in_dense_matrix_growth() {
  nout << "exhaust_realloc_failures_in_dense_matrix_growth()" << endl;
  test_every_allocation(10, Realloc);
}


/*!
  \brief Check dense row shift failure preserves live coefficients.
  @verifies PPL-SPEC-001316
  @verifies PPL-SPEC-001374
*/
void
dense_row_shift_failure_preserves_live_coefficients() {
#if PPL_COEFFICIENT_BITS == 0
  nout << "dense_row_shift_failure_preserves_live_coefficients()" << endl;
  // Reallocation constructs the zeroes before transferring any ownership;
  // an in-place shift consumes the source slots before reconstructing them.
  const dimension_type capacities[] = { 8, 32 };
  for (const dimension_type capacity : capacities) {
    // GMP can optimize constant-zero construction to allocation-free init.
    // Measure the library's actual behavior before injecting failures.
    reset_allocators(ULONG_MAX, ULONG_MAX);
    unsigned long allocations;
    {
      Dense_Row row(8, capacity);
      for (dimension_type i = 0; i != row.size(); ++i)
        row[i] = i + 1;
      const unsigned long before = mallocated;
      row.add_zeroes_and_shift(3, 3);
      allocations = mallocated - before;
    }
    fail_if_leaked();
    // Each of GMP 6.3's three zero constructors either allocates one limb
    // or uses allocation-free initialization.
    if (allocations != 0 && allocations != 3) {
      nout << "Unexpected GMP zero-construction allocation count: "
           << allocations << endl;
      exit(1);
    }
    nout << "Dense row insertion with capacity " << capacity << " uses "
         << allocations << " GMP allocations." << endl;
    for (unsigned long failure = 0; failure <= allocations; ++failure) {
      reset_allocators(ULONG_MAX, ULONG_MAX);
      {
        Dense_Row row(8, capacity);
        for (dimension_type i = 0; i != row.size(); ++i)
          row[i] = i + 1;
        malloc_threshold = mallocated + failure;
        bool caught = false;
        try {
          row.add_zeroes_and_shift(3, 3);
        }
        catch (const std::bad_alloc&) {
          caught = true;
        }
        malloc_threshold = ULONG_MAX;
        const bool expect_failure = failure < allocations;
        const dimension_type expected_size
          = !expect_failure ? 11 : capacity == 8 ? 8 : 3 + failure;
        if (caught != expect_failure
            || row.size() != expected_size || !row.OK()) {
          nout << "Dense row insertion failed to recover from GMP allocation "
               << failure << " with capacity " << capacity << endl;
          exit(1);
        }
        for (dimension_type i = 0; i != row.size(); ++i) {
          const dimension_type expected
            = expect_failure ? (capacity == 8 || i < 3 ? i + 1 : 0)
                             : (i < 3 ? i + 1 : i < 6 ? 0 : i - 2);
          if (row[i] != expected) {
            nout << "Dense row insertion changed the retained prefix." << endl;
            exit(1);
          }
        }
        // Reconstruct the discarded suffix, including any consumed slots.
        row.resize(12);
        for (dimension_type i = expected_size; i != row.size(); ++i) {
          if (row[i] != 0) {
            nout << "Dense row storage could not be reused after failure."
                 << endl;
            exit(1);
          }
        }
      }
      fail_if_leaked();
    }
  }
#endif // PPL_COEFFICIENT_BITS == 0
}

} // namespace

extern "C" /* @verifies PPL-SPEC-001374 */ void ppl_set_GMP_memory_allocation_functions();

extern "C" void
ppl_set_GMP_memory_allocation_functions() {
  before_main = true;
  // Allow the static coefficients of the library to be allocated
  // without any limit.
  reset_allocators(ULONG_MAX, ULONG_MAX);
  mp_set_memory_functions(cxx_malloc, cxx_realloc, cxx_free);
}

/*!
  \brief Run the memory2 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000294
  @verifies PPL-SPEC-001320
*/
int
main() TRY {
  // Exit callbacks run in reverse registration order.  Disable diagnostics
  // before nout and vnout are destroyed, including exit() and exception paths.
  if (std::atexit(disable_allocator_logging) != 0)
    throw std::runtime_error("Cannot register allocator logging cleanup.");
  before_main = false;

  // Some shared-library linkers bind the initialization hook inside the
  // library instead of interposing this executable's definition.  Such a
  // run cannot exercise allocation failures: report it as skipped.
  void* (*allocate)(size_t);
  void* (*reallocate)(void*, size_t, size_t);
  void (*release)(void*, size_t);
  mp_get_memory_functions(&allocate, &reallocate, &release);
  if (allocate != cxx_malloc || reallocate != cxx_realloc || release != cxx_free) {
    std::cerr << "GMP allocation hooks are not installed; use a static core "
                 "to run memory2." << std::endl;
    return 77;
  }

  set_handlers();

  matrix_construction_allocation_failure_releases_storage();
  exhaust_malloc_failures_in_dense_matrix_growth();
  exhaust_realloc_failures_in_dense_matrix_growth();
  // Recover the useful strict constraint-to-generator scenario of memory1
  // without process resource limits or an unbounded dimension search.
  nout << "Open-hypercube GMP malloc failure sweep" << endl;
  test_every_allocation(3, Malloc, Open_Hypercube);
  nout << "Open-hypercube GMP realloc failure sweep" << endl;
  test_every_allocation(3, Realloc, Open_Hypercube);
  dense_row_shift_failure_preserves_live_coefficients();

  return 0;
}
CATCH

#endif // PPL_GMP_SUPPORTS_EXCEPTIONS
