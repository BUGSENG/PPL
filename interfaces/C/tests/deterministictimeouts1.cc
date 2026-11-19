/* C interface deterministic timeout ownership and thread lifecycle.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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
#include "ppl_c_implementation_common_defs.hh"
#include <cstdio>
#include <stdexcept>
#ifdef PPL_THREAD_SAFE
#include <barrier>
#include <thread>
#endif

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::Interfaces::C;
namespace {
/* @verifies PPL-SPEC-001553 */
using Traits = Weightwatch_Traits;
/* @verifies PPL-SPEC-001553 */
static PPL_TLS unsigned local_calls = 0;
/* @verifies PPL-SPEC-001553 */
void require_at(bool ok, const char* expression, unsigned line) {
  if (!ok) {
    std::fprintf(stderr,
                 "C timeout contract line %u: %s; weight=%llu calls=%u\n",
                 line, expression,
                 static_cast<unsigned long long>(Traits::weight), local_calls);
    throw std::runtime_error("C timeout contract");
  }
}
#define require(ok) require_at((ok), #ok, __LINE__)
/* @verifies PPL-SPEC-001553 */
int checkpoint() try { maybe_abandon(); return 0; } CATCH_ALL
/* @verifies PPL-SPEC-001553 */
void local_expiry() { ++local_calls; }
/* @verifies PPL-SPEC-001553 */
struct Foreign_Request : Throwable { /* @verifies PPL-SPEC-001553 */ void throw_me() const override {} };

/* @verifies PPL-SPEC-001553 */
void local_lifecycle_and_mixed_module_queue() {
  Traits::weight = 0;
  local_calls = 0;
  {
    // A client-instantiated watcher and a binding-instantiated watcher must
    // share the current thread's queue across the executable/library boundary.
    Threshold_Watcher<Traits> client(2, local_expiry);
    require(ppl_set_deterministic_timeout(4, 0) == 0);
    Traits::weight = 2;
    require(checkpoint() == 0 && local_calls == 1);
    Traits::weight = 4;
    require(checkpoint() == PPL_TIMEOUT_EXCEPTION);
    require(checkpoint() == 0 && Traits::check_function == nullptr);
  }
  require(ppl_set_deterministic_timeout(10, 0) == 0);
  Foreign_Request foreign;
  abandon_expensive_computations = &foreign;
  require(ppl_reset_deterministic_timeout() == 0);
  require(abandon_expensive_computations == &foreign);
  abandon_expensive_computations = nullptr;
  require(ppl_set_deterministic_timeout(0, 0) == PPL_ERROR_INVALID_ARGUMENT);
  require(Traits::check_function == nullptr);
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED && !defined(PPL_THREAD_SAFE)
  require(ppl_set_timeout(1000000) == 0);
  require(ppl_set_deterministic_timeout(1, 0) == 0);
  ++Traits::weight;
  bool caught = false;
  try { maybe_abandon(); }
  catch (const deterministic_timeout_exception&) { caught = true; }
  const Throwable* request = abandon_expensive_computations;
  require(caught && request != nullptr);
  require(ppl_reset_timeout() == 0);
  require(abandon_expensive_computations == request);
  require(ppl_reset_deterministic_timeout() == 0);
  require(abandon_expensive_computations == nullptr);
#endif
}

#ifdef PPL_THREAD_SAFE
void concurrent_binding_budgets_and_thread_finalization() {
  std::barrier phase(2);
  bool passed[2] = {false, false};
  std::thread workers[2];
  for (unsigned id = 0; id < 2; ++id) {
    workers[id] = std::thread([&, id] {
      bool entered = false;
      try {
        require(ppl_thread_initialize() == 0); entered = true;
        for (unsigned round = 0; round < 32; ++round) {
          const auto start = Traits::weight;
          require(ppl_set_deterministic_timeout(3 + id, 0) == 0);
          phase.arrive_and_wait();
          if (id == 0) {
            require(ppl_reset_deterministic_timeout() == 0);
            Traits::weight = start + 100;
            require(checkpoint() == 0);
          }
          phase.arrive_and_wait();
          if (id == 1) {
            Traits::weight = start + 4;
            require(checkpoint() == PPL_TIMEOUT_EXCEPTION);
            require(checkpoint() == 0);
          }
          phase.arrive_and_wait();
        }
        require(ppl_set_deterministic_timeout(1, 0) == 0);
        require(ppl_thread_finalize() == 0); entered = false;
        require(ppl_thread_initialize() == 0); entered = true;
        Traits::weight += 2;
        require(checkpoint() == 0 && Traits::check_function == nullptr);
        require(ppl_thread_finalize() == 0); entered = false;
        passed[id] = true;
      } catch (...) {
        if (entered) (void)ppl_thread_finalize();
        phase.arrive_and_drop();
      }
    });
  }
  for (auto& worker : workers) worker.join();
  require(passed[0] && passed[1]);
}
#endif
} // namespace

/*! @verifies PPL-SPEC-001553
 * @verifies PPL-SPEC-001515 Concurrent budgets, mixed-module queues,
 * foreign requests, expiry translation and cancellation at thread exit. */
int main() {
  try {
    require(ppl_initialize() == 0);
    local_lifecycle_and_mixed_module_queue();
#ifdef PPL_THREAD_SAFE
    concurrent_binding_budgets_and_thread_finalization();
#endif
    require(ppl_finalize() == 0);
    return 0;
  } catch (const std::exception& e) {
    std::fprintf(stderr, "%s\n", e.what());
    return 1;
  }
}
