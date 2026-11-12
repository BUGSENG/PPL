/* Exact integer-answer regressions for original PIP row tightening.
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
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include "integerrows_helpers.hh"
#include <algorithm>

namespace {
/*! @verifies PPL-SPEC-001489 */
bool cpp_allocation_failures_preserve_input_and_fresh_retry() {
  // Injection covers C++ new only, not GMP C malloc. Public solve does not
  // promise a strong unchanged-tableau guarantee after arbitrary bad_alloc;
  // discard that private problem and retry from its preserved original input.
  for (Representation storage : {DENSE,SPARSE}) {
    const auto cut = PIP_Problem::CUTTING_STRATEGY_FIRST;
    const auto pivot = PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;
    auto warm = tiny_problem(storage,false,cut,pivot);
    if (!check_tiny(warm)) {
      std::cerr << "integerrowsallocations1: warm oracle failed; storage="
                << (storage == DENSE ? "dense" : "sparse") << '\n';
      return false;
    }
    long sites = 0;
    {
      auto probe = tiny_problem(storage,false,cut,pivot);
      Test_Allocation::countdown = 4096;
      try { (void) probe.solve(); }
      catch (...) { Test_Allocation::countdown = -1; throw; }
      sites = 4096 - Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
    }
    if (sites <= 0 || sites >= 4096) {
      std::cerr << "integerrowsallocations1: allocation count out of range; storage="
                << (storage == DENSE ? "dense" : "sparse")
                << " sites=" << sites << '\n';
      return false;
    }
    const long tested = std::min(sites,12L);
    nout << "C++ solve allocation frontiers: " << tested << '/' << sites << '\n';
    for (long position = 0; position != tested; ++position) {
      {
        auto attempt = tiny_problem(storage,false,cut,pivot);
        const auto before = original_rows(attempt);
        bool failed = false;
        Test_Allocation::countdown = position;
        try { (void) attempt.solve(); }
        catch (const std::bad_alloc&) { failed = true; }
        catch (...) { Test_Allocation::countdown = -1; throw; }
        Test_Allocation::countdown = -1;
        if (!failed) {
          std::cerr << "integerrowsallocations1: injection did not throw; storage="
                    << (storage == DENSE ? "dense" : "sparse")
                    << " site=" << position << " sites=" << sites << '\n';
          return false;
        }
        if (before != original_rows(attempt)) {
          std::cerr << "integerrowsallocations1: input changed after failure; storage="
                    << (storage == DENSE ? "dense" : "sparse")
                    << " site=" << position << '\n';
          return false;
        }
      }
      auto retry = tiny_problem(storage,false,cut,pivot);
      if (!check_tiny(retry)) {
        std::cerr << "integerrowsallocations1: fresh retry failed; storage="
                  << (storage == DENSE ? "dense" : "sparse")
                  << " site=" << position << '\n';
        return false;
      }
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(cpp_allocation_failures_preserve_input_and_fresh_retry);
END_MAIN
