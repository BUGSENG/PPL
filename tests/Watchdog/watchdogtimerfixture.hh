/* Controlled timer and signal fixtures for watchdog owner tests.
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

#ifndef PPL_TEST_WATCHDOG_TIMER_FIXTURE_HH
#define PPL_TEST_WATCHDOG_TIMER_FIXTURE_HH 1

#include "ppl-config.h"
#include <cerrno>
#include <climits>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include "test_sanitizers.hh"

#if PPL_TEST_ADDRESS_SANITIZER || PPL_TEST_THREAD_SANITIZER
#define PPL_TEST_USE_SYSTEM_ALLOCATOR 1
#endif
#include "throw_on_allocation.hh"
#undef PPL_TEST_USE_SYSTEM_ALLOCATOR

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION &&                    \
  PPL_HAVE_PTHREAD_SIGMASK

#include <pthread.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

namespace Parma_Polyhedra_Library::Implementation::Test_Watchdog {

namespace Timer {

/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline itimerval value = {};
/* @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
inline struct sigaction signal_action = {};
/* @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline void (*handler)(int) = nullptr;
/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline int signum = 0;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline bool fail_get = false;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline bool fail_set = false;
/* @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline bool queued_signal = false;
/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline bool in_handler = false;
/* @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline bool clobber_get_errno = false;
/* @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline bool clobber_set_errno = false;
/* @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
enum class Malformed_Get {
  none,
  negative_seconds,
  negative_microseconds,
  large_microseconds
};
/* @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline Malformed_Get malformed_get = Malformed_Get::none;
/* @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline bool expire_after_set = false;
/* @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000884 */
inline bool deliver_after_get = false;
/* @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884 */
inline bool deliver_before_block = false;
/* @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883 */
inline bool fail_block = false;
/* @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883 */
inline bool fail_restore = false;
/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline sigset_t blocked_signals = {};
/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline long now = 0;
/* @verifies PPL-SPEC-000883 */
inline unsigned int mask_calls = 0;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000882 */
inline unsigned int get_calls = 0;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline unsigned int set_calls = 0;
/* @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
inline unsigned int action_calls = 0;
/* @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
inline unsigned int fail_action_at = 0;
/* @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
inline bool clobber_action_errno = false;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline long allocations_at_failure = 0;
/* @verifies PPL-SPEC-000883 */
inline void (*before_restore_mask)() = nullptr;

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000878
*/
inline long
allocations() {
  // Replacement allocation functions can be called from deleting
  // destructors: read the observer rather than an optimizer's snapshot.
  return static_cast<const volatile long&>(Test_Allocation::outstanding);
}

// Sanitizers own the allocation boundary. Model tests continue to verify
// behavior under instrumentation and check replacement events in normal builds.
inline constexpr bool observes_allocations =
  !PPL_TEST_ADDRESS_SANITIZER && !PPL_TEST_THREAD_SANITIZER;

inline bool
allocation_balance_matches(long expected) {
  return !observes_allocations || allocations() == expected;
}

inline bool
no_injected_allocations() {
  return !observes_allocations || Test_Allocation::observed_countdown() == 0;
}

/*!
  \brief Supplies the values, independent reference computation, resource
  observation or scoped environment used by the recorded allocated controls;
  the linked specifications govern those controls, not an unrelated
  production API.
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000880
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
  @verifies PPL-SPEC-000887
  @verifies PPL-SPEC-000890
*/
void
fire();
/*!
  \brief Supplies the values, independent reference computation, resource
  observation or scoped environment used by the recorded allocated controls;
  the linked specifications govern those controls, not an unrelated
  production API.
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000880
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
  @verifies PPL-SPEC-000887
  @verifies PPL-SPEC-000890
*/
void
deliver();

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
*/
inline bool
blocked(int signal_number) {
  return sigismember(&blocked_signals, signal_number) == 1;
}

/* @verifies PPL-SPEC-000883 */
inline int
mask(int how, const sigset_t* next, sigset_t* previous) {
  ++mask_calls;
  // pthread_sigmask returns an error number without changing errno.
  if ((how == SIG_BLOCK && fail_block) ||
      (how == SIG_SETMASK && fail_restore)) {
    fail_block = false;
    fail_restore = false;
    return EIO;
  }
  if (deliver_before_block && how == SIG_BLOCK) {
    deliver_before_block = false;
    deliver();
  }
  if (previous != nullptr) {
    *previous = blocked_signals;
  }
  if (next == nullptr) {
    return 0;
  }
  const int saved_errno = errno;
  if (how == SIG_SETMASK) {
    if (before_restore_mask != nullptr) {
      before_restore_mask();
    }
    blocked_signals = *next;
  } else if (how == SIG_BLOCK || how == SIG_UNBLOCK) {
    for (int signal_number = 1; signal_number < NSIG; ++signal_number) {
      if (sigismember(next, signal_number) == 1) {
        if (how == SIG_BLOCK) {
          sigaddset(&blocked_signals, signal_number);
        } else {
          sigdelset(&blocked_signals, signal_number);
        }
      }
    }
  } else {
    return EINVAL;
  }
  errno = saved_errno;
  // Unblocking delivers a pending instance before returning to the caller.
  deliver();
  return 0;
}

/* @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline int
get(int, itimerval* result) {
  ++get_calls;
  if (fail_get) {
    fail_get = false;
    allocations_at_failure = allocations();
    errno = EIO;
    return -1;
  }
  *result = value;
  // Corrupt only the successful read's snapshot, never the physical timer.
  switch (malformed_get) {
  case Malformed_Get::negative_seconds:
    result->it_value.tv_sec = -1;
    break;
  case Malformed_Get::negative_microseconds:
    result->it_value.tv_usec = -1;
    break;
  case Malformed_Get::large_microseconds:
    result->it_value.tv_usec = 1000000;
    break;
  case Malformed_Get::none:
    break;
  }
  malformed_get = Malformed_Get::none;
  if (deliver_after_get && !in_handler) {
    deliver_after_get = false;
    deliver();
  }
  if (clobber_get_errno) {
    clobber_get_errno = false;
    errno = ERANGE;
  }
  return 0;
}

/* @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline int
set(int, const itimerval* next, itimerval* previous) {
  ++set_calls;
  if (fail_set) {
    fail_set = false;
    allocations_at_failure = allocations();
    errno = EIO;
    return -1;
  }
  if (previous != nullptr) {
    *previous = value;
  }
  // Stop/rearm does not consume an already queued notification.
  value = *next;
  if (expire_after_set && !in_handler &&
      (value.it_value.tv_sec != 0 || value.it_value.tv_usec != 0)) {
    expire_after_set = false;
    fire();
  }
  if (clobber_set_errno) {
    clobber_set_errno = false;
    errno = ERANGE;
  }
  return 0;
}

/* @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
inline int
action(int signal_number, const struct sigaction* next,
       struct sigaction* previous) {
  ++action_calls;
  if (fail_action_at != 0 && action_calls == fail_action_at) {
    errno = EIO;
    return -1;
  }
  if (previous != nullptr) {
    *previous = signal_action;
  }
  if (next != nullptr) {
    signal_action = *next;
    signum = signal_number;
    handler = next->sa_handler;
    if (handler == SIG_IGN) {
      queued_signal = false;
    }
  }
  if (clobber_action_errno) {
    errno = ERANGE;
  }
  return 0;
}

/*!
  @verifies PPL-SPEC-000878
*/
inline bool
remaining(long csecs) {
  return value.it_value.tv_sec == csecs / 100 &&
         value.it_value.tv_usec == (csecs % 100) * 10000;
}

/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
inline void
elapse(long remaining_csecs) {
  const long before =
    value.it_value.tv_sec * 100 + value.it_value.tv_usec / 10000;
  now += before - remaining_csecs;
  value.it_value.tv_sec = remaining_csecs / 100;
  value.it_value.tv_usec = (remaining_csecs % 100) * 10000;
}

/*!
  @verifies PPL-SPEC-000883
*/
inline void
expire() {
  elapse(0);
  queued_signal = true;
}

void
deliver() {
  // sigaction blocks its own signal while the handler is running.
  while (queued_signal && !in_handler && !blocked(signum)) {
    queued_signal = false;
    if (handler == SIG_IGN) {
      continue;
    }
    if (handler == SIG_DFL) {
      std::abort();
    }
    const sigset_t previous = blocked_signals;
    sigaddset(&blocked_signals, signum);
    in_handler = true;
    handler(signum);
    in_handler = false;
    blocked_signals = previous;
  }
}

void
fire() {
  expire();
  deliver();
}
} // namespace Timer

} // namespace Parma_Polyhedra_Library::Implementation::Test_Watchdog

namespace PPL_Test_Timer =
  Parma_Polyhedra_Library::Implementation::Test_Watchdog::Timer;

// Compile the unchanged implementation in its own namespace. This keeps
// allocation interception reliable without replacing symbols in libppl.
// Parse the system headers before redirecting only the system-call sites.
#define Parma_Polyhedra_Library Watchdog_Test_Library
#define getitimer(which, result) PPL_Test_Timer::get(which, result)
#define setitimer(which, next, previous)                                     \
  PPL_Test_Timer::set(which, next, previous)
#define sigaction(signum, next, previous)                                    \
  PPL_Test_Timer::action(signum, next, previous)
#define pthread_sigmask(how, next, previous)                                 \
  PPL_Test_Timer::mask(how, next, previous)
#include "../../src/Watchdog.cc"
#undef pthread_sigmask
#undef sigaction
#undef setitimer
#undef getitimer
#include "../../src/Handler.cc"
#include "../../src/Time.cc"
#undef Parma_Polyhedra_Library

#ifdef PPL_THREAD_SAFE
namespace Watchdog_Test_Library {

// Handler.cc uses the shared hook, but this isolated fixture does not link
// globals.cc or the main library's separately named global objects.
PPL_TLS constinit Implementation::Watchdog::Checkpoint_Hook
  Weightwatch_Traits::check_function;
} // namespace Watchdog_Test_Library
#endif // defined(PPL_THREAD_SAFE)

#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION &&
       // PPL_HAVE_PTHREAD_SIGMASK
#endif // !defined(PPL_TEST_WATCHDOG_TIMER_FIXTURE_HH)
