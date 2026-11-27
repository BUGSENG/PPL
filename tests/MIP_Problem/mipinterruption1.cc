/* Test MIP_Problem queries after an interruption at a solver checkpoint.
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

struct Interruption {};

// Throws at the k-th checkpoint that observes it.
class Counting_Request : public Throwable {
public:
  explicit Counting_Request(long k) : left(k) {}
  void throw_me() const override {
    if (--left == 0) {
      throw Interruption{};
    }
  }
private:
  mutable long left;
};

MIP_Problem
model() {
  Variable A(0), B(1), C(2);
  Constraint_System cs;
#if PPL_COEFFICIENT_BITS == 8
  // Keep the simplex arithmetic and retry within the coefficient range.
  for (Variable v : {A, B, C}) {
    cs.insert(v >= 0);
    cs.insert(v <= 2);
  }
  cs.insert(2*A + B + C <= 5);
  cs.insert(A + 2*B + C <= 5);
  return MIP_Problem(3, cs.begin(), cs.end(), Variables_Set(A, C),
                     A + B + C, MAXIMIZATION);
#else
  cs.insert(-A >= -1);
  cs.insert(B >= -2);
  cs.insert(-2*B - C >= 2);
  cs.insert(-C >= -4);
  cs.insert(C >= 1);
  cs.insert(-B >= -1);
  cs.insert(-3*B >= -4);
  cs.insert(A >= -3);
  cs.insert(-3*A + 2*B - C >= 0);
  return MIP_Problem(3, cs.begin(), cs.end(), Variables_Set(A, C),
                     -2*A - 2*B + 3*C, MAXIMIZATION);
#endif
}

// After an interruption at any checkpoint the problem stays valid and a
// later query gives the uninterrupted answer.
/*! @verifies PPL-SPEC-001475
    @verifies PPL-SPEC-001476 */
bool
queries_after_interruption() {
  const MIP_Problem reference = model();
  const bool sat = reference.is_satisfiable();
  const MIP_Problem_Status status = reference.solve();
  Coefficient num, den;
  if (status == OPTIMIZED_MIP_PROBLEM) {
    reference.optimal_value(num, den);
  }
  unsigned interrupted = 0;
  for (long k = 1; k <= 60; ++k) {
    for (int query = 0; query < 2; ++query) {
      MIP_Problem p = model();
      const Counting_Request request(k);
      abandon_expensive_computations = &request;
      try {
        if (query == 0) {
          (void) p.is_satisfiable();
        }
        else {
          (void) p.solve();
        }
      }
      catch (const Interruption&) {
        ++interrupted;
      }
      abandon_expensive_computations = nullptr;
      if (!p.OK() || p.is_satisfiable() != sat || p.solve() != status) {
        nout << "checkpoint " << k << ", query " << query
             << ": wrong state after interruption" << endl;
        return false;
      }
      if (status == OPTIMIZED_MIP_PROBLEM) {
        Coefficient n, d;
        p.optimal_value(n, d);
        if (n != num || d != den) {
          nout << "checkpoint " << k << ": optimal value differs" << endl;
          return false;
        }
      }
    }
  }
  nout << interrupted << " interrupted queries" << endl;
  return interrupted > 0;
}

#ifndef PPL_TEST_USE_SYSTEM_ALLOCATOR
class Allocation_Failure_Request : public Throwable {
public:
  void throw_me() const override {
    Test_Allocation::countdown = 0;
    throw Interruption{};
  }
};

/*! @verifies PPL-SPEC-001475 */
bool
interruption_preserves_original_exception_without_allocation() {
  MIP_Problem p = model();
  const Allocation_Failure_Request request;
  bool interrupted = false;
  abandon_expensive_computations = &request;
  try {
    (void) p.is_satisfiable();
  }
  catch (const Interruption&) {
    interrupted = true;
  }
  catch (...) {
    // A replacement bad_alloc loses the original client's exception.
  }
  Test_Allocation::countdown = -1;
  abandon_expensive_computations = nullptr;
  if (!interrupted || !p.OK()) {
    return false;
  }

  std::stringstream dump;
  p.ascii_dump(dump);
  MIP_Problem reloaded;
  return reloaded.ascii_load(dump) && reloaded.OK()
    && p.is_satisfiable() && reloaded.is_satisfiable();
}
#endif

} // namespace

BEGIN_MAIN
  DO_TEST(queries_after_interruption);
#ifndef PPL_TEST_USE_SYSTEM_ALLOCATOR
  DO_TEST(interruption_preserves_original_exception_without_allocation);
#endif
END_MAIN
