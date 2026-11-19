/* Test rollback and retry of incomplete initialization lifetimes.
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

// No linked translation unit may contribute an automatic library owner.
#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include "throw_on_allocation.hh"
#include <cstdio>
#include <csignal>
#include <initializer_list>
#include <stdexcept>
#ifdef PPL_TEST_ROUNDING_FAILURE
#include "initialization_rounding_failure.hh"
#endif
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
#include <pthread.h>
#include <sys/time.h>
#endif
#ifdef PPL_THREAD_SAFE
#include <thread>
#endif

using namespace Parma_Polyhedra_Library;

#ifdef PPL_GMP_INTEGERS
namespace Parma_Polyhedra_Library {

extern PPL_TLS const Coefficient* Coefficient_zero_p;
extern PPL_TLS const Coefficient* Coefficient_one_p;
} // namespace Parma_Polyhedra_Library
#endif

#if PPL_CAN_CONTROL_FPU && defined(PPL_ARM_CAN_CONTROL_FPU) &&               \
  PPL_ARM_CAN_CONTROL_FPU
namespace Parma_Polyhedra_Library {

namespace Implementation {

extern PPL_TLS int (*volatile ppl_check_function_p)();
}
} // namespace Parma_Polyhedra_Library
#endif

namespace {

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
void* (*original_allocate)(std::size_t);
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
void* (*original_reallocate)(void*, std::size_t, std::size_t);
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
void (*original_free)(void*, std::size_t);
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
std::size_t gmp_blocks;
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
std::size_t gmp_bytes;
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
unsigned long gmp_allocation_calls;

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
void*
counted_allocate(std::size_t bytes) {
  void* const result = original_allocate(bytes);
  if (result != nullptr) {
    ++gmp_blocks;
    gmp_bytes += bytes;
    ++gmp_allocation_calls;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
void*
counted_reallocate(void* address, std::size_t old_bytes,
                   std::size_t new_bytes) {
  void* const result = original_reallocate(address, old_bytes, new_bytes);
  if (result != nullptr) {
    if (address == nullptr) {
      ++gmp_blocks;
    } else {
      gmp_bytes -= old_bytes;
    }
    gmp_bytes += new_bytes;
    ++gmp_allocation_calls;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
void
counted_free(void* address, std::size_t bytes) {
  if (address != nullptr) {
    --gmp_blocks;
    gmp_bytes -= bytes;
  }
  original_free(address, bytes);
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
bool
gmp_observer_installed() {
  void* (*allocate)(std::size_t);
  void* (*reallocate)(void*, std::size_t, std::size_t);
  void (*free)(void*, std::size_t);
  mp_get_memory_functions(&allocate, &reallocate, &free);
  return allocate == counted_allocate && reallocate == counted_reallocate &&
         free == counted_free;
}

/*!
  \brief Check install gmp observer.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
*/
bool
install_gmp_observer() {
  // Keep this allocator family installed until process exit. All GMP objects
  // observed here, including partial initializers, use this same family.
  mp_get_memory_functions(&original_allocate, &original_reallocate,
                          &original_free);
  mp_set_memory_functions(counted_allocate, counted_reallocate, counted_free);
  const auto before = gmp_allocation_calls;
  mpz_t probe;
  mpz_init2(probe, 64);
  mpz_clear(probe);
  return gmp_allocation_calls != before && gmp_blocks == 0 &&
         gmp_bytes == 0 && gmp_observer_installed();
}

/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032
   @verifies PPL-SPEC-000033
   @verifies PPL-SPEC-000034
   @verifies PPL-SPEC-000047 */
struct Storage {
  long cpp;
  std::size_t blocks;
  std::size_t bytes;

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032
     @verifies PPL-SPEC-000033
     @verifies PPL-SPEC-000034
     @verifies PPL-SPEC-000047 */
  Storage()
    : cpp(Test_Allocation::observed_outstanding()), blocks(gmp_blocks),
      bytes(gmp_bytes) {
  }

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032
     @verifies PPL-SPEC-000033
     @verifies PPL-SPEC-000034
     @verifies PPL-SPEC-000047 */
  bool
  restored() const {
    const bool ok = Test_Allocation::observed_outstanding() == cpp &&
                    gmp_blocks == blocks && gmp_bytes == bytes &&
                    gmp_observer_installed();
    if (!ok) {
      std::fprintf(stderr,
                   "storage balance: C++ %ld -> %ld, GMP %zu/%zu"
                   " -> %zu/%zu\n",
                   cpp, Test_Allocation::observed_outstanding(), blocks,
                   bytes, gmp_blocks, gmp_bytes);
    }
    return ok;
  }
};

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
void
preceding_formatter(std::ostream& stream, const Variable variable) {
  stream << "previous" << variable.id();
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
void
active_formatter(std::ostream& stream, const Variable variable) {
  stream << "active" << variable.id();
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
void
prepare_preceding_state() {
  Variable::set_output_function(preceding_formatter);
  set_irrational_precision(72);
#if PPL_CAN_CONTROL_FPU
  fpu_set_rounding_direction(round_fpu_dir(ROUND_DOWN));
#endif
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
bool
preceding_state_restored() {
  return Variable::get_output_function() == preceding_formatter &&
         irrational_precision() == 72
#if PPL_CAN_CONTROL_FPU
         && fpu_get_rounding_direction() == round_fpu_dir(ROUND_DOWN)
#endif
    ;
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000889
*/
bool
preceding_rounding_restored() {
#if PPL_CAN_CONTROL_FPU
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_DOWN);
#else
  return true;
#endif
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
*/
bool
coefficient_stage_unpublished() {
#ifdef PPL_GMP_INTEGERS
  return Coefficient_zero_p == nullptr && Coefficient_one_p == nullptr;
#else
  return true;
#endif
}

#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
/* @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889 */
struct sigaction old_alarm_action;
/* @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889 */
struct sigaction old_profile_action;

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
void
preceding_signal_handler(int) {
}

/*!
  \brief Check install signal handlers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
bool
install_signal_handlers() {
  struct sigaction action = {};
  action.sa_handler = preceding_signal_handler;
  action.sa_flags = SA_RESTART;
  sigemptyset(&action.sa_mask);
  sigaddset(&action.sa_mask, SIGUSR1);
  if (sigaction(SIGALRM, &action, &old_alarm_action) != 0) {
    return false;
  }
  if (sigaction(SIGPROF, &action, &old_profile_action) != 0) {
    sigaction(SIGALRM, &old_alarm_action, nullptr);
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
bool
signal_handlers_restored() {
  for (const int signal : {SIGALRM, SIGPROF}) {
    struct sigaction action;
    if (sigaction(signal, nullptr, &action) != 0 ||
        action.sa_handler != preceding_signal_handler ||
        (action.sa_flags & SA_RESTART) == 0 ||
        sigismember(&action.sa_mask, SIGUSR1) != 1) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check restore original signal handlers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
bool
restore_original_signal_handlers() {
  const int alarm = sigaction(SIGALRM, &old_alarm_action, nullptr);
  const int profile = sigaction(SIGPROF, &old_profile_action, nullptr);
  return alarm == 0 && profile == 0;
}
#else
bool
install_signal_handlers() {
  return true;
}

bool
signal_handlers_restored() {
  return true;
}

bool
restore_original_signal_handlers() {
  return true;
}
#endif

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
bool
initialized_defaults() {
  return Variable::get_output_function() ==
           Variable::default_output_function &&
         irrational_precision() == 128
#if PPL_CAN_CONTROL_FPU
         && fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP)
#endif
    ;
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
bool
usable_numerical_state() {
  // Only call this after initialized_defaults(): a failed retry must not
  // dereference unpublished constants merely to diagnose its failure.
  const Variable A(0);
  const Linear_Expression expression = 2 * A + Coefficient_one();
  const Linear_Expression zero;
  const Constraint constraint = A >= 0;
  const Congruence congruence = (A %= 1) / 2;
  const Generator generator = point(A);
  const Grid_Generator grid_generator = grid_point(A);
  const Constraint_System no_constraints;
  const Generator_System no_generators;
  const Congruence_System no_congruences;
  const Grid_Generator_System no_grid_generators;
  const C_Polyhedron universe(no_constraints);
  const NNC_Polyhedron empty(no_generators);
  const Grid grid_universe(no_congruences);
  const Grid grid_empty(no_grid_generators);
  C_Polyhedron bounded(1);
  bounded.add_constraint(A >= 0);
  bounded.add_constraint(A <= 2);
  const Generator_System origin(point(0 * A));
  const C_Polyhedron expected(origin);
  return Coefficient_zero() == 0 && Coefficient_one() == 1 &&
         zero.is_zero() && zero.OK() && expression.coefficient(A) == 2 &&
         expression.inhomogeneous_term() == 1 && expression.OK() &&
         constraint.OK() && congruence.OK() && generator.OK() &&
         grid_generator.OK() && no_constraints.OK() && no_generators.OK() &&
         no_congruences.OK() && no_grid_generators.OK() &&
         universe.is_universe() && universe.OK() && empty.is_empty() &&
         empty.OK() && grid_universe.is_universe() && grid_universe.OK() &&
         grid_empty.is_empty() && grid_empty.OK() && bounded.OK() &&
         bounded.contains(expected) && !bounded.is_universe();
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
bool
check_live_owner(bool direct) {
  if (!initialized_defaults() || !usable_numerical_state()) {
    return false;
  }
  Variable::set_output_function(active_formatter);
  set_irrational_precision(96);
  if (!direct) {
    initialize();
  }
  {
    const Init nested;
    if (Variable::get_output_function() != active_formatter ||
        irrational_precision() != 96 || !usable_numerical_state()) {
      return false;
    }
  }
  return Variable::get_output_function() == active_formatter &&
         irrational_precision() == 96 && usable_numerical_state();
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
*/
bool
attempt_library_entry(bool direct, long failure, bool& threw) {
  threw = false;
  bool construction = true;
  Test_Allocation::countdown = failure;
  try {
    if (direct) {
      const Init owner;
      construction = false;
      Test_Allocation::countdown = -1;
      return check_live_owner(direct);
    }
    initialize();
    construction = false;
    Test_Allocation::countdown = -1;
    const bool ok = check_live_owner(direct);
    finalize();
    return ok;
  } catch (const std::bad_alloc&) {
    Test_Allocation::countdown = -1;
    threw = construction;
    return construction;
  } catch (...) {
    Test_Allocation::countdown = -1;
    return false;
  }
}

/*! \brief Checks every observed first-owner allocation failure and retry.
  @verifies PPL-SPEC-000031 Checks rollback, nested ownership and final-owner
  cleanup.
  @verifies PPL-SPEC-000032 Checks failed explicit entry leaves no owner and
  permits retry.
  @verifies PPL-SPEC-000033 Checks cleanup of partially constructed numerical
  state.
  @verifies PPL-SPEC-000034 Checks rounding restoration across failed and
  balanced lifetimes.
  @verifies PPL-SPEC-000047 Checks coefficient-stage acquisition rollback and
  retry.
*/
bool
library_failure_retries(bool direct) {
  for (long failure = 0; failure != 1024; ++failure) {
    prepare_preceding_state();
    const Storage before;
    bool threw;
    if (!attempt_library_entry(direct, failure, threw)) {
      std::fprintf(stderr,
                   "library entry failed: direct=%d, allocation=%ld\n",
                   direct, failure);
      return false;
    }
    if (threw &&
        (!preceding_state_restored() || !coefficient_stage_unpublished())) {
      std::fprintf(stderr,
                   "library state not restored: direct=%d,"
                   " allocation=%ld\n",
                   direct, failure);
      return false;
    }
    if (!before.restored() || !preceding_rounding_restored() ||
        !signal_handlers_restored()) {
      std::fprintf(stderr,
                   "library cleanup failed: direct=%d, allocation=%ld\n",
                   direct, failure);
      return false;
    }
    if (!threw) {
      std::printf("PASS: %s, %ld allocation failures followed by success\n",
                  direct ? "direct Init rollback" : "initialize rollback",
                  failure);
      return failure > 0;
    }
    bool retry_threw;
    if (!attempt_library_entry(direct, -1, retry_threw) || retry_threw ||
        !before.restored() || !preceding_rounding_restored() ||
        !signal_handlers_restored()) {
      std::fprintf(stderr,
                   "library retry failed: direct=%d, allocation=%ld\n",
                   direct, failure);
      return false;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
*/
bool
check_live_thread(bool direct) {
  if (!initialized_defaults() || !usable_numerical_state()) {
    return false;
  }
  Variable::set_output_function(active_formatter);
  set_irrational_precision(96);
  if (!direct) {
    thread_initialize();
  }
  return Variable::get_output_function() == active_formatter &&
         irrational_precision() == 96 && usable_numerical_state();
}

/*!
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
*/
bool
attempt_thread_entry(bool direct, long failure, bool& threw) {
  threw = false;
  bool construction = true;
  Test_Allocation::countdown = failure;
  try {
    if (direct) {
      const Thread_Init owner;
      construction = false;
      Test_Allocation::countdown = -1;
      return check_live_thread(direct);
    }
    thread_initialize();
    construction = false;
    Test_Allocation::countdown = -1;
    const bool ok = check_live_thread(direct);
    thread_finalize();
    return ok;
  } catch (const std::bad_alloc&) {
    Test_Allocation::countdown = -1;
    threw = construction;
    return construction;
  } catch (...) {
    Test_Allocation::countdown = -1;
    return false;
  }
}

/*! \brief Checks manual and direct thread entry after each allocation
  failure.
  @verifies PPL-SPEC-000033 Checks partial-state cleanup, retry and idempotent
  thread entry.
  @verifies PPL-SPEC-000034 Checks worker rounding restoration after failure
  and cleanup.
  @verifies PPL-SPEC-000047 Checks coefficient-stage cleanup during failed
  thread entry.
*/
bool
thread_failure_retries(bool direct) {
  for (long failure = 0; failure != 1024; ++failure) {
    prepare_preceding_state();
    const Storage before;
    bool threw;
    if (!attempt_thread_entry(direct, failure, threw)) {
      std::fprintf(stderr, "thread entry failed: direct=%d, allocation=%ld\n",
                   direct, failure);
      return false;
    }
    if (threw &&
        (!preceding_state_restored() || !coefficient_stage_unpublished())) {
      std::fprintf(stderr,
                   "thread state not restored: direct=%d,"
                   " allocation=%ld\n",
                   direct, failure);
      return false;
    }
    if (!before.restored() || !preceding_rounding_restored()) {
      std::fprintf(stderr,
                   "thread cleanup failed: direct=%d, allocation=%ld\n",
                   direct, failure);
      return false;
    }
    if (!threw) {
      std::printf("PASS: %s, %ld allocation failures followed by success\n",
                  direct ? "direct Thread_Init rollback"
                         : "thread_initialize rollback",
                  failure);
      return failure > 0;
    }
    bool retry_threw;
    if (!attempt_thread_entry(direct, -1, retry_threw) || retry_threw ||
        !before.restored() || !preceding_rounding_restored()) {
      std::fprintf(stderr, "thread retry failed: direct=%d, allocation=%ld\n",
                   direct, failure);
      return false;
    }
  }
  return false;
}

/*!
  \brief Check thread entry failures.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000033
*/
bool
thread_entry_failures() {
  initialize();
  Variable::set_output_function(active_formatter);
  set_irrational_precision(96);
  bool ok;
#ifdef PPL_THREAD_SAFE
  std::thread worker([&ok]() {
    // Normalization retains reusable Dirty_Temp pools until thread exit.
    // Establish them before measuring initializer-owned resource rollback.
    bool threw;
    ok = attempt_thread_entry(false, -1, threw) && !threw &&
         thread_failure_retries(false) && thread_failure_retries(true);
  });
  worker.join();
  ok = ok && Variable::get_output_function() == active_formatter &&
       irrational_precision() == 96 && usable_numerical_state();
#else
  // Retain the library owner while replacing its single thread lifetime.
  thread_finalize();
  ok = thread_failure_retries(false) && thread_failure_retries(true);
  if (!ok) {
    return false;
  }
  thread_initialize();
  ok = initialized_defaults() && usable_numerical_state();
#endif
  if (!ok) {
    return false;
  }
  finalize();
  return signal_handlers_restored();
}

#if defined(PPL_TEST_ROUNDING_FAILURE) && PPL_CAN_CONTROL_FPU
/* @verifies PPL-SPEC-000034 */
struct Signal_Actions {
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  struct sigaction alarm;
  struct sigaction profile;
  bool captured;

  /* @verifies PPL-SPEC-000034 */
  Signal_Actions()
    : captured(sigaction(SIGALRM, nullptr, &alarm) == 0 &&
               sigaction(SIGPROF, nullptr, &profile) == 0) {
  }

  /* @verifies PPL-SPEC-000034 */
  bool
  restored() const {
    if (!captured) {
      return false;
    }
    const int signals[] = {SIGALRM, SIGPROF};
    const struct sigaction* actions[] = {&alarm, &profile};
    for (unsigned i = 0; i != 2; ++i) {
      struct sigaction current;
      if (sigaction(signals[i], nullptr, &current) != 0 ||
          current.sa_handler != actions[i]->sa_handler ||
          current.sa_flags != actions[i]->sa_flags) {
        return false;
      }
      for (int signal = 1; signal < NSIG; ++signal) {
        if (sigismember(&current.sa_mask, signal) !=
            sigismember(&actions[i]->sa_mask, signal)) {
          return false;
        }
      }
    }
    return true;
  }
#else
  bool
  restored() const {
    return true;
  }
#endif
};

/* @verifies PPL-SPEC-000034 */
bool
native_rounding_failure_retry(bool direct, bool library) {
  prepare_preceding_state();
  const Storage before;
  const Signal_Actions signal_actions;
  Initialization_Test::arm_rounding_failure();
  bool threw = false;
  try {
    if (library) {
      if (direct) {
        const Init owner;
      } else {
        initialize();
        finalize();
      }
    } else if (direct) {
      const Thread_Init owner;
    } else {
      thread_initialize();
      thread_finalize();
    }
  } catch (const std::logic_error&) {
    threw = true;
  } catch (...) {
  }
  // Check the failed attempt before a successful retry can replace its state.
  const bool restored =
    threw && Initialization_Test::rounding_failure_was_injected() &&
    preceding_state_restored() && coefficient_stage_unpublished() &&
    before.restored() && signal_actions.restored();
  if (!restored) {
    std::fprintf(stderr, "FAIL: native rounding rollback, %s %s entry\n",
                 direct ? "direct" : "manual",
                 library ? "library" : "thread");
    return false;
  }
  bool retry_threw;
  const bool retry = library ? attempt_library_entry(direct, -1, retry_threw)
                             : attempt_thread_entry(direct, -1, retry_threw);
  const bool ok = retry && !retry_threw && before.restored() &&
                  preceding_rounding_restored() && signal_actions.restored();
  std::printf("%s: native rounding failure/retry, %s %s entry\n",
              ok ? "PASS" : "FAIL", direct ? "direct" : "manual",
              library ? "library" : "thread");
  return ok;
}

/*! \brief Checks first-owner rollback after native FPU initialization.
  @verifies PPL-SPEC-000031 Checks late manual and direct first-owner failure
  releases resources.
  @verifies PPL-SPEC-000032 Checks successful explicit entry after a late
  first-owner failure.
  @verifies PPL-SPEC-000033 Checks numerical singleton cleanup after all
  initialization stages.
  @verifies PPL-SPEC-000034 Checks restoration after native FPU setup changes
  rounding and throws.
*/
bool
native_library_rounding_failures() {
  return native_rounding_failure_retry(false, true) &&
         native_rounding_failure_retry(true, true);
}

/*! \brief Checks worker rollback after native FPU initialization.
  @verifies PPL-SPEC-000033 Checks direct and manual thread entry can retry
  after late failure.
  @verifies PPL-SPEC-000034 Checks failed native FPU setup restores the
  worker's preceding state.
*/
bool
native_thread_rounding_failures() {
  initialize();
  Variable::set_output_function(active_formatter);
  set_irrational_precision(96);
  const Signal_Actions signal_actions;
  bool manual = false;
  bool direct = false;
#ifdef PPL_THREAD_SAFE
  std::thread worker([&manual, &direct]() {
    bool threw;
    if (!attempt_thread_entry(false, -1, threw) || threw) {
      return;
    }
    manual = native_rounding_failure_retry(false, false);
    if (!manual) {
      return;
    }
    direct = native_rounding_failure_retry(true, false);
  });
  worker.join();
  if (!manual || !direct) {
    return false;
  }
  const bool owner_usable =
    Variable::get_output_function() == active_formatter &&
    irrational_precision() == 96 && usable_numerical_state();
#else
  // Keep the library owner while replacing its single thread lifetime.
  thread_finalize();
  manual = native_rounding_failure_retry(false, false);
  if (!manual) {
    return false;
  }
  direct = native_rounding_failure_retry(true, false);
  if (!direct) {
    return false;
  }
  thread_initialize();
  const bool owner_usable =
    initialized_defaults() && usable_numerical_state();
#endif
  const bool signals_unchanged = signal_actions.restored();
  finalize();
  return manual && direct && owner_usable && signals_unchanged &&
         signal_handlers_restored();
}
#endif // defined(PPL_TEST_ROUNDING_FAILURE) && PPL_CAN_CONTROL_FPU

#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
#if defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
const int timer_signal = SIGALRM;
const int timer_kind = ITIMER_REAL;
#else
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
const int timer_signal = SIGPROF;
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000888
*/
const int timer_kind = ITIMER_PROF;
#endif

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
bool
pending_timer_signal(bool expected) {
  sigset_t pending;
  return sigpending(&pending) == 0 &&
         (sigismember(&pending, timer_signal) == 1) == expected;
}

/*! \brief Checks first-owner rollback preserves the preceding signal
  facility.
  @verifies PPL-SPEC-000031 Checks failed setup preserves caller handler and
  pending signal.
  @verifies PPL-SPEC-000032 Checks cleanup after explicit first-owner
  acquisition fails.
*/
/*! @verifies PPL-SPEC-000888 */
bool
failed_entry_preserves_caller_signal() {
  sigset_t one_signal;
  sigemptyset(&one_signal);
  sigaddset(&one_signal, timer_signal);
  sigset_t old_mask;
  if (pthread_sigmask(SIG_BLOCK, &one_signal, &old_mask) != 0) {
    return false;
  }
  sigset_t current_mask;
  sigemptyset(&current_mask);
  if (pthread_sigmask(SIG_SETMASK, nullptr, &current_mask) != 0 ||
      sigismember(&current_mask, timer_signal) != 1) {
    std::fprintf(stderr, "FAIL: signal mask did not block the timer signal\n");
    return false;
  }
  struct itimerval old_timer;
  struct itimerval timer = {};
  timer.it_value.tv_sec = 3600;
  if (getitimer(timer_kind, &old_timer) != 0 ||
      setitimer(timer_kind, &timer, nullptr) != 0 ||
      std::raise(timer_signal) != 0 || !pending_timer_signal(true)) {
    return false;
  }
  prepare_preceding_state();
  const Storage before;
  bool threw;
  // Allocation 0 obtains the explicit Init owner; allocation 1 obtains its
  // Thread_Init after Watchdog has installed the library's signal handler.
  const bool entry = attempt_library_entry(false, 1, threw);
  struct itimerval remaining;
  bool ok =
    entry && threw && preceding_state_restored() && before.restored() &&
    signal_handlers_restored() && pending_timer_signal(true) &&
    getitimer(timer_kind, &remaining) == 0 &&
    remaining.it_value.tv_sec > 3500 && remaining.it_value.tv_sec <= 3600;
  // Consume the caller's notification while it remains blocked.
  if (pending_timer_signal(true)) {
    int signal;
    ok = sigwait(&one_signal, &signal) == 0 && signal == timer_signal && ok;
  }
  ok = setitimer(timer_kind, &old_timer, nullptr) == 0 && ok;
  ok = pthread_sigmask(SIG_SETMASK, &old_mask, nullptr) == 0 && ok;
  std::printf("%s: failed entry preserves caller signal/timer\n",
              ok ? "PASS" : "FAIL");
  return ok;
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000889
*/
volatile std::sig_atomic_t unexpected_expiration;

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000889
*/
void
unexpected_watchdog_expiration() {
  unexpected_expiration = 1;
}

/*! \brief Checks last-owner cleanup consumes a pending library notification.
  @verifies PPL-SPEC-000031 Checks signal resource cleanup before returning
  caller ownership.
  @verifies PPL-SPEC-000032 Checks balanced explicit finalization restores the
  caller handler.
*/
/*! @verifies PPL-SPEC-000889 */
bool
finalization_discards_library_signal() {
  prepare_preceding_state();
  initialize();
  sigset_t one_signal;
  sigemptyset(&one_signal);
  sigaddset(&one_signal, timer_signal);
  sigset_t old_mask;
  if (pthread_sigmask(SIG_BLOCK, &one_signal, &old_mask) != 0) {
    return false;
  }
  bool ok;
  {
    const Watchdog watchdog(6000, unexpected_watchdog_expiration);
    // A blocked notification is deterministic; no real timer expiry is
    // needed.
    ok = std::raise(timer_signal) == 0 && pending_timer_signal(true);
  }
  ok = pending_timer_signal(true) && ok;
  finalize();
  sigset_t current_mask;
  ok = pending_timer_signal(false) && signal_handlers_restored() &&
       pthread_sigmask(SIG_SETMASK, nullptr, &current_mask) == 0 &&
       sigismember(&current_mask, timer_signal) == 1 &&
       unexpected_expiration == 0 && preceding_rounding_restored() && ok;
  ok = pthread_sigmask(SIG_SETMASK, &old_mask, nullptr) == 0 && ok;
  std::printf("%s: finalization discards pending library signal\n",
              ok ? "PASS" : "FAIL");
  return ok;
}
#endif

#if PPL_CAN_CONTROL_FPU && defined(PPL_ARM_CAN_CONTROL_FPU) &&               \
  PPL_ARM_CAN_CONTROL_FPU
int
reject_rounding_diagnostic() {
  return 1;
}

/*! \brief Forces failure after numerical setup and rounding changes.
  @verifies PPL-SPEC-000031 Checks late first-owner failure leaves no acquired
  owner.
  @verifies PPL-SPEC-000032 Checks successful retry after a rounding
  diagnostic failure.
  @verifies PPL-SPEC-000033 Checks cleanup after the final
  thread-initialization stages.
  @verifies PPL-SPEC-000034 Checks restoration after the rounding diagnostic
  changed direction.
*/
bool
late_rounding_failure() {
  prepare_preceding_state();
  const Storage before;
  using Implementation::ppl_check_function_p;
  int (*const saved)() = ppl_check_function_p;
  ppl_check_function_p = reject_rounding_diagnostic;
  bool threw = false;
  try {
    initialize();
  } catch (const std::logic_error&) {
    threw = true;
  } catch (...) {
  }
  ppl_check_function_p = saved;
  if (!threw || !preceding_state_restored() || !before.restored() ||
      !signal_handlers_restored()) {
    return false;
  }
  bool retry_threw;
  const bool ok = attempt_library_entry(false, -1, retry_threw) &&
                  !retry_threw && before.restored() &&
                  preceding_rounding_restored() && signal_handlers_restored();
  std::printf("%s: late rounding diagnostic failure\n", ok ? "PASS" : "FAIL");
  return ok;
}
#endif

} // namespace

/*!
  \brief Run the initialization3 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
  @verifies PPL-SPEC-000047
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
*/
int
main() {
  if (!install_gmp_observer() || !install_signal_handlers()) {
    std::fprintf(stderr, "FAIL: allocation/signal observer setup\n");
    return 1;
  }
  // Dirty_Temp free lists intentionally outlive library lifetimes. Warm the
  // numerical operations once, then require exact storage balance for every
  // failed attempt and its subsequent successful retry.
  bool threw;
  if (!attempt_library_entry(false, -1, threw) || threw ||
      !library_failure_retries(false) || !library_failure_retries(true) ||
      !thread_entry_failures()
#if defined(PPL_TEST_ROUNDING_FAILURE) && PPL_CAN_CONTROL_FPU
      || !native_library_rounding_failures() ||
      !native_thread_rounding_failures()
#endif
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
      || !failed_entry_preserves_caller_signal() ||
      !finalization_discards_library_signal()
#endif
#if PPL_CAN_CONTROL_FPU && defined(PPL_ARM_CAN_CONTROL_FPU) &&               \
  PPL_ARM_CAN_CONTROL_FPU
      || !late_rounding_failure()
#endif
      || !restore_original_signal_handlers()) {
    std::fprintf(stderr, "FAIL: initialization rollback/retry\n");
    return 1;
  }
  return 0;
}
