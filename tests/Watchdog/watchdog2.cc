/* Deterministic tests for Watchdog construction failures.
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl-config.h"
#include <cerrno>
#include <climits>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include "throw_on_allocation.hh"

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION

#include <sys/time.h>

namespace {

namespace Timer {
itimerval value = {};
void (*handler)(int) = nullptr;
int signum = 0;
bool fail_get = false;
bool fail_set = false;
long allocations_at_failure = 0;

long
allocations() {
  // Replacement allocation functions can be called from deleting
  // destructors: read the observer rather than an optimizer's snapshot.
  return static_cast<const volatile long&>(Test_Allocation::outstanding);
}

int
get(int, itimerval* result) {
  if (fail_get) {
    fail_get = false;
    allocations_at_failure = allocations();
    errno = EIO;
    return -1;
  }
  *result = value;
  return 0;
}

int
set(int, const itimerval* next, itimerval* previous) {
  if (fail_set) {
    fail_set = false;
    allocations_at_failure = allocations();
    errno = EIO;
    return -1;
  }
  if (previous != nullptr)
    *previous = value;
  value = *next;
  return 0;
}

int
action(int signal_number, const struct sigaction* next,
       struct sigaction* previous) {
  if (previous != nullptr)
    std::memset(previous, 0, sizeof(*previous));
  signum = signal_number;
  handler = next->sa_handler;
  return 0;
}

bool
remaining(long csecs) {
  return value.it_value.tv_sec == csecs / 100
    && value.it_value.tv_usec == (csecs % 100) * 10000;
}

void
elapse(long remaining_csecs) {
  value.it_value.tv_sec = remaining_csecs / 100;
  value.it_value.tv_usec = (remaining_csecs % 100) * 10000;
}

void
fire() {
  elapse(0);
  handler(signum);
}
} // namespace Timer

} // namespace

// Compile the unchanged implementation in its own namespace. This keeps
// allocation interception reliable without replacing symbols in libppl.
// Parse the system headers before redirecting only the system-call sites.
#define Parma_Polyhedra_Library Watchdog_Test_Library
#define getitimer(which, result) Timer::get(which, result)
#define setitimer(which, next, previous) Timer::set(which, next, previous)
#define sigaction(signum, next, previous) Timer::action(signum, next, previous)
#include "../../src/Watchdog.cc"
#undef sigaction
#undef setitimer
#undef getitimer
#include "../../src/Handler.cc"
#include "../../src/Time.cc"
#undef Parma_Polyhedra_Library

namespace {

using Watchdog_Test_Library::Watchdog;

struct Flag {
  int priority() const {
    return 0;
  }
};

volatile std::sig_atomic_t new_interrupts = 0;
volatile std::sig_atomic_t existing_interrupts = 0;

void
new_interrupt() {
  ++new_interrupts;
}

void
existing_interrupt() {
  ++existing_interrupts;
}

bool
check(bool condition, const char* description) {
  if (!condition)
    std::cerr << description << '\n';
  return condition;
}

class Fail_Allocation {
public:
  explicit Fail_Allocation(long successful_allocations) {
    Test_Allocation::countdown = successful_allocations;
  }
  ~Fail_Allocation() {
    Test_Allocation::countdown = -1;
  }
};

template <bool Flag_Handler>
Watchdog
make_watchdog(long csecs, const Flag* volatile& holder, Flag& flag) {
  if constexpr (Flag_Handler)
    return Watchdog(csecs, holder, flag);
  else
    return Watchdog(csecs, new_interrupt);
}

template <bool Flag_Handler>
bool
retry(bool expire) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  {
    auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
    if (!check(Timer::remaining(5), "retry armed the wrong interval"))
      return false;
    if (expire)
      Timer::fire();
  }
  return check(Timer::remaining(0), "retry left an active timer")
    && check(Flag_Handler ? holder == (expire ? &flag : nullptr)
                         : new_interrupts == (expire ? 1 : 0),
             "retry did not expire or cancel as requested");
}

bool
warm_up() {
  return retry<false>(true);
}

bool
test01() {
  using namespace Watchdog_Test_Library::Implementation::Watchdog;
  const long before = Timer::allocations();
  // Explicit allocation avoids permitted new-expression elision.
  Handler* function
    = new (::operator new(sizeof(Handler_Function)))
      Handler_Function(new_interrupt);
  bool ok = Timer::allocations() == before + 1;
  delete function;
  ok &= Timer::allocations() == before;
  Flag flag;
  const Flag* volatile holder = nullptr;
  Handler* flag_handler
    = new (::operator new(sizeof(Handler_Flag<Flag, Flag>)))
      Handler_Flag<Flag, Flag>(holder, flag);
  ok &= Timer::allocations() == before + 1;
  delete flag_handler;
  ok &= Timer::allocations() == before;
  return check(ok, "handler allocation accounting did not calibrate");
}

template <bool Flag_Handler>
bool
rejected_duration(long csecs) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  const long before = Timer::allocations();
  bool rejected = false;
  try {
    // Keep this a run-time constructor argument, including rejected paths.
    const volatile long requested = csecs;
    auto watchdog = make_watchdog<Flag_Handler>(requested, holder, flag);
  }
  catch (const std::invalid_argument&) {
    rejected = true;
  }
  return check(rejected, "non-positive duration was not rejected")
    && check(Timer::allocations() == before,
             "rejected duration retained its handler")
    && check(Timer::remaining(0), "rejected duration armed a timer")
    && check(holder == nullptr, "rejected duration installed its flag");
}

bool
test02() {
  return rejected_duration<false>(0) && rejected_duration<true>(0);
}

bool
test03() {
  return rejected_duration<false>(-1) && rejected_duration<true>(-1)
    && rejected_duration<false>(LONG_MIN)
    && rejected_duration<true>(LONG_MIN);
}

template <bool Flag_Handler>
bool
failed_allocation(long countdown) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  const long before = Timer::allocations();
  bool rejected = false;
  try {
    Fail_Allocation failure(countdown);
    auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
  }
  catch (const std::bad_alloc&) {
    rejected = true;
  }
  return check(rejected, "allocation failure was not propagated")
    && check(Timer::allocations() == before,
             "allocation failure retained its handler")
    && check(Timer::remaining(0), "allocation failure armed a timer");
}

bool
test04() {
  // Run both first-node failures before a successful registration has
  // populated the pending queue's free list.
  return failed_allocation<false>(1) && failed_allocation<true>(1)
    && retry<false>(true) && retry<true>(false);
}

bool
test05() {
  return failed_allocation<false>(0) && failed_allocation<true>(0)
    && retry<false>(false) && retry<true>(true);
}

template <bool Flag_Handler>
bool
failed_initial_set() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  const long before = Timer::allocations();
  Timer::fail_set = true;
  bool rejected = false;
  try {
    auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
  }
  catch (const std::runtime_error& error) {
    rejected = std::strncmp(error.what(), "setitimer:", 10) == 0;
  }
  return check(rejected, "initial setitimer failure was not propagated")
    && check(Timer::allocations() == before,
             "initial setitimer failure retained its handler")
    && check(Timer::remaining(0), "failed setitimer changed the timer")
    && retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

bool
test06() {
  // The one cached node makes handler ownership measurable independently
  // of the pending queue's intentional node cache.
  return warm_up() && failed_initial_set<false>()
    && failed_initial_set<true>();
}

template <bool Flag_Handler>
bool
failed_existing(bool node_allocation, bool expire) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  existing_interrupts = 0;
  {
    Watchdog first(10, existing_interrupt);
    Timer::elapse(7);
    const long before = Timer::allocations();
    bool rejected = false;
    try {
      if (node_allocation) {
        Fail_Allocation failure(1);
        auto second = make_watchdog<Flag_Handler>(20, holder, flag);
      }
      else {
        Timer::fail_get = true;
        auto second = make_watchdog<Flag_Handler>(20, holder, flag);
      }
    }
    catch (const std::bad_alloc&) {
      rejected = node_allocation;
    }
    catch (const std::runtime_error& error) {
      rejected = !node_allocation
        && std::strncmp(error.what(), "getitimer:", 10) == 0;
    }
    if (!check(rejected, "existing-watcher failure was not propagated")
        || !check(Timer::allocations() == before,
                  "existing-watcher failure retained its handler")
        || !check(Timer::remaining(7),
                  "existing-watcher failure changed its timer"))
      return false;
    if (expire) {
      Timer::fire();
      if (!check(existing_interrupts == 1,
                 "existing watcher did not expire after failure"))
        return false;
    }
  }
  return check(existing_interrupts == (expire ? 1 : 0),
               "cancelled existing watcher expired")
    && check(Timer::remaining(0), "existing watcher left an active timer")
    && check(holder == nullptr, "failed watcher installed its flag")
    && retry<Flag_Handler>(true);
}

bool
test07() {
  return failed_existing<false>(false, true)
    && failed_existing<true>(false, false);
}

bool
test08() {
  // Until this point successful registrations need only one cached node.
  // The existing watcher consumes it, so the next node must be allocated.
  return failed_existing<false>(true, true)
    && failed_existing<true>(true, false);
}

template <bool Flag_Handler>
bool
failed_earlier_set(bool expire) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  existing_interrupts = 0;
  new_interrupts = 0;
  {
    Watchdog first(10, existing_interrupt);
    Timer::elapse(7);
    Timer::fail_set = true;
    bool rejected = false;
    try {
      auto second = make_watchdog<Flag_Handler>(2, holder, flag);
    }
    catch (const std::runtime_error& error) {
      rejected = std::strncmp(error.what(), "setitimer:", 10) == 0;
    }
    // A newly allocated node can remain cached; the failed handler must
    // be released, and its provisional event must not remain active.
    if (!check(rejected, "earlier setitimer failure was not propagated")
        || !check(Timer::allocations()
                    == Timer::allocations_at_failure - 1,
                  "earlier setitimer failure retained its handler")
        || !check(Timer::remaining(7),
                  "earlier setitimer failure changed the timer"))
      return false;
    {
      // Three centiseconds have elapsed. This deadline must occur two
      // centiseconds after the original watcher, despite the failed set.
      auto later = make_watchdog<Flag_Handler>(9, holder, flag);
      if (!check(Timer::remaining(7), "later retry changed the first timer"))
        return false;
      Timer::fire();
      if (!check(existing_interrupts == 1,
                 "first watcher did not expire after failed set")
          || !check(Timer::remaining(2),
                    "failed set corrupted the later watcher's deadline")
          || !check(new_interrupts == 0 && holder == nullptr,
                    "later watcher expired too early"))
        return false;
      if (expire)
        Timer::fire();
    }
  }
  return check(Timer::remaining(0), "later retry left an active timer")
    && check(Flag_Handler ? holder == (expire ? &flag : nullptr)
                         : new_interrupts == (expire ? 1 : 0),
             "later retry did not expire or cancel as requested")
    && retry<Flag_Handler>(true);
}

bool
test09() {
  return failed_earlier_set<false>(true)
    && failed_earlier_set<true>(false);
}

template <bool Flag_Handler>
bool
successful_rearm(bool expire) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  existing_interrupts = 0;
  new_interrupts = 0;
  {
    Watchdog first(10, existing_interrupt);
    Timer::elapse(7);
    {
      auto earlier = make_watchdog<Flag_Handler>(2, holder, flag);
      if (!check(Timer::remaining(2), "earlier watcher did not rearm timer"))
        return false;
      if (expire)
        Timer::fire();
    }
    if (!check(existing_interrupts == 0, "original watcher expired early")
        || !check(Timer::remaining(expire ? 5 : 7),
                  "earlier watcher changed the original deadline")
        || !check(Flag_Handler ? holder == (expire ? &flag : nullptr)
                              : new_interrupts == (expire ? 1 : 0),
                  "earlier watcher did not expire or cancel as requested"))
      return false;
    Timer::fire();
  }
  return check(existing_interrupts == 1, "original watcher did not expire")
    && check(Timer::remaining(0), "rearm left an active timer");
}

template <bool Flag_Handler>
bool
equal_deadlines() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  existing_interrupts = 0;
  new_interrupts = 0;
  {
    Watchdog first(10, existing_interrupt);
    Timer::elapse(7);
    auto second = make_watchdog<Flag_Handler>(7, holder, flag);
    if (!check(Timer::remaining(7), "equal deadline changed the timer"))
      return false;
    Timer::fire();
  }
  return check(existing_interrupts == 1
                 && (Flag_Handler ? holder == &flag : new_interrupts == 1),
               "equal-deadline watchers did not expire together")
    && check(Timer::remaining(0), "equal deadlines left an active timer");
}

bool
test10() {
  return successful_rearm<false>(true) && successful_rearm<true>(true)
    && successful_rearm<false>(false) && successful_rearm<true>(false)
    && equal_deadlines<false>() && equal_deadlines<true>();
}

} // namespace

int
main(int argc, char** argv) {
  Watchdog::initialize();
  bool (*const tests[])() = {
    test01, test02, test03, test04, test05,
    test06, test07, test08, test09, test10
  };
  const int count = static_cast<int>(sizeof(tests) / sizeof(tests[0]));
  int selected = 0;
  if (argc == 2)
    selected = std::atoi(argv[1]);
  if (argc > 2 || selected < 0 || selected > count)
    return 2;
  for (int i = 0; i != count; ++i) {
    if (selected != 0 && selected != i + 1)
      continue;
    if (std::getenv("PPL_NOISY_TESTS") != nullptr)
      std::cout << "=== test" << i + 1 << " ===\n";
    // Stop after a failure: an old implementation can leave an event
    // referring to the failed constructor's already unwound stack.
    if (!tests[i]()) {
      std::cerr << "test" << i + 1 << " failed\n";
      return 1;
    }
  }
  Watchdog::finalize();
  return 0;
}

#else // !PPL_HAVE_DECL_SETITIMER || !PPL_HAVE_DECL_SIGACTION

int
main() {
  return 0;
}

#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION
