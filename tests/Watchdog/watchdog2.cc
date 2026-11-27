/* Deterministic tests for Watchdog timer and signal transactions.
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

#include "watchdogtimerfixture.hh"

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION &&                    \
  PPL_HAVE_PTHREAD_SIGMASK

namespace {

namespace Timer = PPL_Test_Timer;

using Watchdog_Test_Library::Watchdog;

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000878
*/
struct Flag {
  /*!
    @verifies PPL-SPEC-000815
    @verifies PPL-SPEC-000878
  */
  int
  priority() const {
    return 0;
  }
};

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
volatile std::sig_atomic_t new_interrupts = 0;
/* @verifies PPL-SPEC-000876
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
volatile std::sig_atomic_t existing_interrupts = 0;
/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000890 */
long new_time = -1;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000880
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
long existing_time = -1;
/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
bool callback_context = true;
/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000878
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000887
   @verifies PPL-SPEC-000890 */
bool clobber_callback_errno = false;

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000878
*/
void
new_interrupt() {
  callback_context &= Timer::in_handler && Timer::blocked(Timer::signum);
  new_time = Timer::now;
  new_interrupts = new_interrupts + 1;
  if (clobber_callback_errno) {
    clobber_callback_errno = false;
    errno = ERANGE;
  }
}

/*!
  @verifies PPL-SPEC-000882
*/
void
existing_interrupt() {
  callback_context &= Timer::in_handler && Timer::blocked(Timer::signum);
  existing_time = Timer::now;
  existing_interrupts = existing_interrupts + 1;
}

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000878
*/
bool
check(bool condition, const char* description) {
  if (!condition) {
    std::cerr << description << '\n';
  }
  return condition;
}

/*!
  @verifies PPL-SPEC-000883
*/
class Caller_Mask {
public:
  /*!
    @verifies PPL-SPEC-000883
  */
  explicit Caller_Mask(int signal_number) {
    sigset_t requested;
    sigemptyset(&requested);
    sigaddset(&requested, signal_number);
    if (Timer::mask(SIG_BLOCK, &requested, &previous) != 0) {
      throw std::runtime_error("cannot block the model signal");
    }
  }

  /* @verifies PPL-SPEC-000877
     @verifies PPL-SPEC-000878
     @verifies PPL-SPEC-000881
     @verifies PPL-SPEC-000882
     @verifies PPL-SPEC-000883
     @verifies PPL-SPEC-000884
     @verifies PPL-SPEC-000885
     @verifies PPL-SPEC-000887
     @verifies PPL-SPEC-000890 */
  ~Caller_Mask() {
    restore();
  }

  /*!
    @verifies PPL-SPEC-000883
  */
  void
  restore() {
    if (active) {
      active = false;
      if (Timer::mask(SIG_SETMASK, &previous, nullptr) != 0) {
        std::terminate();
      }
    }
  }

private:
  sigset_t previous;
  bool active = true;
};

/*!
  @verifies PPL-SPEC-000878
*/
class Fail_Allocation {
public:
  /*!
    @verifies PPL-SPEC-000878
  */
  explicit Fail_Allocation(long successful_allocations) {
    Test_Allocation::countdown = successful_allocations;
  }

  /*!
    @verifies PPL-SPEC-000878
  */
  ~Fail_Allocation() {
    Test_Allocation::countdown = -1;
  }
};

/*!
  @verifies PPL-SPEC-000878
*/
template <bool Flag_Handler>
Watchdog
make_watchdog(long csecs, const Flag* volatile& holder, Flag& flag) {
  if constexpr (Flag_Handler) {
    return Watchdog(csecs, holder, flag);
  } else {
    return Watchdog(csecs, new_interrupt);
  }
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000880
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000887
  @verifies PPL-SPEC-000890
*/
template <bool Flag_Handler>
void
make_optional_watchdog(std::optional<Watchdog>& watchdog, long csecs,
                       const Flag* volatile& holder, Flag& flag) {
  if constexpr (Flag_Handler) {
    watchdog.emplace(csecs, holder, flag);
  } else {
    watchdog.emplace(csecs, new_interrupt);
  }
}

/*!
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000880
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000887
*/
template <bool Flag_Handler>
bool
retry(bool expire) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  {
    auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
    if (!check(Timer::remaining(5), "retry armed the wrong interval")) {
      return false;
    }
    if (expire) {
      Timer::fire();
    }
  }
  return check(Timer::remaining(0), "retry left an active timer") &&
         check(Flag_Handler ? holder == (expire ? &flag : nullptr)
                            : new_interrupts == (expire ? 1 : 0),
               "retry did not expire or cancel as requested");
}

/*!
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000880
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000887
*/
bool
warm_up() {
  return retry<false>(true);
}

/*! @verifies PPL-SPEC-000815 */
bool
calibrate_virtual_handler_allocation_accounting() {
  using namespace Watchdog_Test_Library::Implementation::Watchdog;
  const long before = Timer::allocations();
  // Explicit allocation avoids permitted new-expression elision.
  Handler* function = new (::operator new(sizeof(Handler_Function)))
    Handler_Function(new_interrupt);
  bool ok = Timer::allocations() == before + 1;
  delete function;
  ok &= Timer::allocations() == before;
  Flag flag;
  const Flag* volatile holder = nullptr;
  Handler* flag_handler =
    new (::operator new(sizeof(Handler_Flag<Flag, Flag>)))
      Handler_Flag<Flag, Flag>(holder, flag);
  ok &= Timer::allocations() == before + 1;
  delete flag_handler;
  ok &= Timer::allocations() == before;
  return check(ok, "handler allocation accounting did not calibrate");
}

/*!
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000878
*/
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
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  return check(rejected, "non-positive duration was not rejected") &&
         check(Timer::allocation_balance_matches(before),
               "rejected duration retained its handler") &&
         check(Timer::remaining(0), "rejected duration armed a timer") &&
         check(holder == nullptr, "rejected duration installed its flag");
}

/*! @verifies PPL-SPEC-000872
    @verifies PPL-SPEC-000873
    @verifies PPL-SPEC-000874
    @verifies PPL-SPEC-000878 */
bool
reject_zero_watchdog_duration() {
  return rejected_duration<false>(0) && rejected_duration<true>(0);
}

/*! @verifies PPL-SPEC-000872
    @verifies PPL-SPEC-000873
    @verifies PPL-SPEC-000874
    @verifies PPL-SPEC-000878 */
bool
reject_negative_watchdog_durations() {
  return rejected_duration<false>(-1) && rejected_duration<true>(-1) &&
         rejected_duration<false>(LONG_MIN) &&
         rejected_duration<true>(LONG_MIN);
}

/*!
  @verifies PPL-SPEC-000878
*/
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
  } catch (const std::bad_alloc&) {
    rejected = true;
  }
  return check(rejected, "allocation failure was not propagated") &&
         check(Timer::allocation_balance_matches(before),
               "allocation failure retained its handler") &&
         check(Timer::remaining(0), "allocation failure armed a timer");
}

/*! @verifies PPL-SPEC-000878 */
bool
first_pending_node_allocation_failure_rolls_back() {
  // Run both first-node failures before a successful registration has
  // populated the pending queue's free list.
  return failed_allocation<false>(1) && failed_allocation<true>(1) &&
         retry<false>(true) && retry<true>(false);
}

/*! @verifies PPL-SPEC-000878 */
bool
handler_allocation_failure_rolls_back() {
  return failed_allocation<false>(0) && failed_allocation<true>(0) &&
         retry<false>(false) && retry<true>(true);
}

/*!
  @verifies PPL-SPEC-000878
*/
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
  } catch (const std::runtime_error& error) {
    rejected = std::strncmp(error.what(), "setitimer:", 10) == 0;
  }
  return check(rejected, "initial setitimer failure was not propagated") &&
         check(Timer::allocation_balance_matches(before),
               "initial setitimer failure retained its handler") &&
         check(Timer::remaining(0), "failed setitimer changed the timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000878 */
bool
initial_timer_set_failure_releases_handler() {
  // The one cached node makes handler ownership measurable independently
  // of the pending queue's intentional node cache.
  return warm_up() && failed_initial_set<false>() &&
         failed_initial_set<true>();
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000887
*/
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
      } else {
        Timer::fail_get = true;
        auto second = make_watchdog<Flag_Handler>(20, holder, flag);
      }
    } catch (const std::bad_alloc&) {
      rejected = node_allocation;
    } catch (const std::runtime_error& error) {
      rejected =
        !node_allocation && std::strncmp(error.what(), "getitimer:", 10) == 0;
    }
    if (!check(rejected, "existing-watcher failure was not propagated") ||
        !check(Timer::allocation_balance_matches(before),
               "existing-watcher failure retained its handler") ||
        !check(Timer::remaining(7),
               "existing-watcher failure changed its timer")) {
      return false;
    }
    if (expire) {
      Timer::fire();
      if (!check(existing_interrupts == 1,
                 "existing watcher did not expire after failure")) {
        return false;
      }
    }
  }
  return check(existing_interrupts == (expire ? 1 : 0),
               "cancelled existing watcher expired") &&
         check(Timer::remaining(0),
               "existing watcher left an active timer") &&
         check(holder == nullptr, "failed watcher installed its flag") &&
         retry<Flag_Handler>(true);
}

/*! @verifies PPL-SPEC-000878
    @verifies PPL-SPEC-000887 */
bool
existing_timer_failure_preserves_registered_watchdog() {
  return failed_existing<false>(false, true) &&
         failed_existing<true>(false, false);
}

/*! @verifies PPL-SPEC-000876
    @verifies PPL-SPEC-000878 */
bool
second_pending_node_failure_preserves_registered_watchdog() {
  // Until this point successful registrations need only one cached node.
  // The existing watcher consumes it, so the next node must be allocated.
  return failed_existing<false>(true, true) &&
         failed_existing<true>(true, false);
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000878
*/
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
    } catch (const std::runtime_error& error) {
      rejected = std::strncmp(error.what(), "setitimer:", 10) == 0;
    }
    // A newly allocated node can remain cached; the failed handler must
    // be released, and its provisional event must not remain active.
    if (!check(rejected, "earlier setitimer failure was not propagated") ||
        !check(Timer::allocation_balance_matches(
                 Timer::allocations_at_failure - 1),
               "earlier setitimer failure retained its handler") ||
        !check(Timer::remaining(7),
               "earlier setitimer failure changed the timer")) {
      return false;
    }
    {
      // Three centiseconds have elapsed. This deadline must occur two
      // centiseconds after the original watcher, despite the failed set.
      auto later = make_watchdog<Flag_Handler>(9, holder, flag);
      if (!check(Timer::remaining(7),
                 "later retry changed the first timer")) {
        return false;
      }
      Timer::fire();
      if (!check(existing_interrupts == 1,
                 "first watcher did not expire after failed set") ||
          !check(Timer::remaining(2),
                 "failed set corrupted the later watcher's deadline") ||
          !check(new_interrupts == 0 && holder == nullptr,
                 "later watcher expired too early")) {
        return false;
      }
      if (expire) {
        Timer::fire();
      }
    }
  }
  return check(Timer::remaining(0), "later retry left an active timer") &&
         check(Flag_Handler ? holder == (expire ? &flag : nullptr)
                            : new_interrupts == (expire ? 1 : 0),
               "later retry did not expire or cancel as requested") &&
         retry<Flag_Handler>(true);
}

/*! @verifies PPL-SPEC-000876
    @verifies PPL-SPEC-000877
    @verifies PPL-SPEC-000878 */
bool
earlier_deadline_timer_set_failure_rolls_back() {
  return failed_earlier_set<false>(true) && failed_earlier_set<true>(false);
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000884
*/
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
      if (!check(Timer::remaining(2),
                 "earlier watcher did not rearm timer")) {
        return false;
      }
      if (expire) {
        Timer::fire();
      }
    }
    if (!check(existing_interrupts == 0, "original watcher expired early") ||
        !check(Timer::remaining(expire ? 5 : 7),
               "earlier watcher changed the original deadline") ||
        !check(Flag_Handler ? holder == (expire ? &flag : nullptr)
                            : new_interrupts == (expire ? 1 : 0),
               "earlier watcher did not expire or cancel as requested")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1, "original watcher did not expire") &&
         check(Timer::remaining(0), "rearm left an active timer");
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000884
*/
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
    if (!check(Timer::remaining(7), "equal deadline changed the timer")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1 &&
                 (Flag_Handler ? holder == &flag : new_interrupts == 1),
               "equal-deadline watchers did not expire together") &&
         check(Timer::remaining(0), "equal deadlines left an active timer");
}

/*! @verifies PPL-SPEC-000876
    @verifies PPL-SPEC-000877
    @verifies PPL-SPEC-000884 */
bool
successful_rearm_preserves_pending_order() {
  return successful_rearm<false>(true) && successful_rearm<true>(true) &&
         successful_rearm<false>(false) && successful_rearm<true>(false) &&
         equal_deadlines<false>() && equal_deadlines<true>();
}

// Code review found that timer-call failures during destruction escaped
// the nonthrowing destructor. The cancellation failure cases reproduce that
// termination in the pre-repair implementation and check the recovery paths.
/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000880
*/
template <bool Flag_Handler>
bool
failed_last_stop(bool replace_before_expiration, long replacement_duration) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  const long before = Timer::allocations();
  {
    auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
    Timer::fail_set = true;
  }
  if (!check(!Timer::fail_set,
             "last cancellation did not attempt timer stop") ||
      !check(Timer::allocation_balance_matches(before),
             "failed last cancellation retained its handler") ||
      !check(Timer::remaining(5), "failed stop changed the timer") ||
      !check(new_interrupts == 0 && holder == nullptr,
             "cancellation invoked its handler")) {
    return false;
  }
  if (replace_before_expiration) {
    // An empty pending queue can still have the cancelled event's timer.
    // A new deadline must be measured from this registration, whether it
    // precedes or follows the old remaining interval.
    auto replacement =
      make_watchdog<Flag_Handler>(replacement_duration, holder, flag);
    const bool old_checkpoint = replacement_duration > 5;
    if (!check(Timer::remaining(old_checkpoint ? 5 : replacement_duration),
               "replacement armed the wrong interval")) {
      return false;
    }
    Timer::fire();
    if (old_checkpoint) {
      if (!check(new_interrupts == 0 && holder == nullptr,
                 "old expiration invoked the replacement early") ||
          !check(Timer::remaining(replacement_duration - 5),
                 "old expiration changed the replacement deadline")) {
        return false;
      }
      Timer::fire();
    }
    if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "replacement did not expire at its deadline")) {
      return false;
    }
  } else {
    Timer::fire();
    if (!check(Timer::remaining(0),
               "stale expiration rearmed an empty queue") ||
        !check(new_interrupts == 0 && holder == nullptr,
               "stale expiration invoked a cancelled handler")) {
      return false;
    }
  }
  return retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000879
    @verifies PPL-SPEC-000880 */
bool
failed_last_timer_stop_has_safe_fallback() {
  return warm_up() && failed_last_stop<false>(false, 0) &&
         failed_last_stop<true>(false, 0) &&
         failed_last_stop<false>(true, 2) &&
         failed_last_stop<true>(true, 2) &&
         failed_last_stop<false>(true, 20) &&
         failed_last_stop<true>(true, 20);
}

/*!
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000880
*/
template <bool Flag_Handler>
bool
failed_first_cancellation(bool fail_read) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  {
    std::optional<Watchdog> first;
    make_optional_watchdog<Flag_Handler>(first, 10, holder, flag);
    Watchdog later(20, existing_interrupt);
    Timer::elapse(7);
    const long before = Timer::allocations();
    Timer::fail_get = fail_read;
    Timer::fail_set = !fail_read;
    first.reset();
    if (!check(!Timer::fail_get && !Timer::fail_set,
               "cancellation did not consume the timer failure") ||
        !check(Timer::allocation_balance_matches(before - 1),
               "failed cancellation retained its handler") ||
        !check(Timer::remaining(7),
               "failed cancellation changed the old timer")) {
      return false;
    }
    Timer::fire();
    if (!check(new_interrupts == 0 && holder == nullptr,
               "old expiration invoked a cancelled handler") ||
        !check(existing_interrupts == 0,
               "old expiration invoked a later handler early") ||
        !check(Timer::remaining(10),
               "old expiration changed the later deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1,
               "later watcher did not expire at its deadline") &&
         check(Timer::remaining(0), "later watcher left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000877
    @verifies PPL-SPEC-000880 */
bool
failed_first_cancellation_restores_earlier_expiration() {
  return failed_first_cancellation<false>(true) &&
         failed_first_cancellation<true>(true);
}

/*! @verifies PPL-SPEC-000877
    @verifies PPL-SPEC-000880 */
bool
failed_first_cancellation_preserves_later_expiration() {
  return failed_first_cancellation<false>(false) &&
         failed_first_cancellation<true>(false);
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000879
*/
template <bool Flag_Handler>
bool
cancel_without_timer_change(bool equal_deadline) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  {
    std::optional<Watchdog> cancelled;
    Watchdog retained(10, existing_interrupt);
    // A newly inserted equal deadline precedes the existing event, so
    // this covers first-event removal with an equal-deadline successor.
    make_optional_watchdog<Flag_Handler>(cancelled, equal_deadline ? 10 : 20,
                                         holder, flag);
    const unsigned int gets_before = Timer::get_calls;
    const unsigned int sets_before = Timer::set_calls;
    const long allocations_before = Timer::allocations();
    cancelled.reset();
    if (!check(Timer::get_calls == gets_before &&
                 Timer::set_calls == sets_before,
               "non-earliest cancellation called a timer syscall") ||
        !check(Timer::allocation_balance_matches(allocations_before - 1),
               "non-earliest cancellation retained its handler") ||
        !check(Timer::remaining(10),
               "non-earliest cancellation changed the deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1, "retained watcher did not expire") &&
         check(new_interrupts == 0 && holder == nullptr,
               "non-earliest cancellation invoked its handler") &&
         check(Timer::remaining(0), "retained watcher left an active timer");
}

/*! @verifies PPL-SPEC-000876
    @verifies PPL-SPEC-000879 */
bool
nonleading_cancellation_does_not_rearm_timer() {
  return cancel_without_timer_change<false>(false) &&
         cancel_without_timer_change<true>(false) &&
         cancel_without_timer_change<false>(true) &&
         cancel_without_timer_change<true>(true);
}

/*!
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000880
*/
template <bool Flag_Handler>
bool
chained_cancellation(bool fail_second_read) {
  Flag flag;
  const Flag* volatile first_holder = nullptr;
  const Flag* volatile second_holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  {
    std::optional<Watchdog> first;
    std::optional<Watchdog> second;
    make_optional_watchdog<Flag_Handler>(first, 5, first_holder, flag);
    make_optional_watchdog<Flag_Handler>(second, 10, second_holder, flag);
    Watchdog later(15, existing_interrupt);
    Timer::fail_get = true;
    first.reset();
    if (!check(!Timer::fail_get,
               "first cancellation did not read the timer")) {
      return false;
    }
    Timer::elapse(2);
    Timer::fail_get = fail_second_read;
    second.reset();
    if (!check(!Timer::fail_get,
               "second cancellation did not consume the timer failure") ||
        !check(Timer::remaining(fail_second_read ? 2 : 12),
               "chained cancellation changed the later deadline")) {
      return false;
    }
    if (fail_second_read) {
      Timer::fire();
      if (!check(existing_interrupts == 0 && new_interrupts == 0 &&
                   first_holder == nullptr && second_holder == nullptr,
                 "old expiration invoked a cancelled or future handler") ||
          !check(Timer::remaining(10),
                 "repeated read failure changed the later deadline")) {
        return false;
      }
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1,
               "later watcher did not expire after chained cancellation") &&
         check(new_interrupts == 0 && first_holder == nullptr &&
                 second_holder == nullptr,
               "chained cancellation invoked a cancelled handler") &&
         check(Timer::remaining(0),
               "chained cancellation left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000877
    @verifies PPL-SPEC-000880 */
bool
chained_cancellation_preserves_pending_deadlines() {
  return chained_cancellation<false>(false) &&
         chained_cancellation<true>(false) &&
         chained_cancellation<false>(true) &&
         chained_cancellation<true>(true);
}

/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000880
*/
template <bool Flag_Handler>
bool
failed_stop_while_unwinding() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  const long before = Timer::allocations();
  bool caught = false;
  try {
    auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
    Timer::fail_set = true;
    throw 7;
  } catch (int value) {
    caught = value == 7;
  }
  if (!check(caught, "failed stop lost the original exception") ||
      !check(!Timer::fail_set, "unwinding did not attempt timer stop") ||
      !check(Timer::allocation_balance_matches(before),
             "failed stop during unwinding retained its handler")) {
    return false;
  }
  Timer::fire();
  return check(
           new_interrupts == 0 && holder == nullptr,
           "stale expiration invoked a handler destroyed during unwinding") &&
         check(Timer::remaining(0), "unwinding left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000879
    @verifies PPL-SPEC-000880 */
bool
timer_stop_failure_during_unwinding_is_contained() {
  return warm_up() && failed_stop_while_unwinding<false>() &&
         failed_stop_while_unwinding<true>();
}

// Code review found that a zero timer snapshot could be paired with a
// newer span when its queued notification was delivered during cancellation.
// This precision regression originated in the cancellation repair in commit
// 47fd944b3.
/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000884
*/
template <bool Flag_Handler>
bool
queued_cancellation() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  {
    std::optional<Watchdog> first;
    make_optional_watchdog<Flag_Handler>(first, 10, holder, flag);
    Watchdog second(15, existing_interrupt);
    Watchdog later(20, new_interrupt);
    Timer::expire();
    Timer::deliver_after_get = true;
    first.reset();
    if (!check(!Timer::deliver_after_get,
               "cancellation did not read the expired timer") ||
        !check(Timer::remaining(5),
               "queued cancellation changed the second deadline") ||
        !check(existing_interrupts == 0 && new_interrupts == 0 &&
                 holder == nullptr,
               "queued alarm invoked a handler during cancellation")) {
      return false;
    }
    Timer::fire();
    if (!check(existing_interrupts == 1 && new_interrupts == 0,
               "second watchdog did not expire after cancellation") ||
        !check(Timer::remaining(5),
               "queued cancellation changed the later deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1 && new_interrupts == 1 &&
                 holder == nullptr,
               "queued cancellation lost an event or invoked its handler") &&
         check(Timer::remaining(0), "cancellation left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000879
    @verifies PPL-SPEC-000882
    @verifies PPL-SPEC-000884 */
bool
queued_expiration_survives_other_cancellation() {
  return queued_cancellation<false>() && queued_cancellation<true>();
}

/*!
  @verifies PPL-SPEC-000878
*/
bool
error_message_allocation_is_interceptable(bool& interceptable) {
  bool reported = false;
  long remaining = 0;
  {
    Fail_Allocation failure(0);
    try {
      // This is the exact helper and input used by the failed timer stop.
      throw_syscall_error("setitimer", EIO);
    } catch (const std::bad_alloc&) {
      reported = true;
    } catch (const std::runtime_error&) {
      reported = true;
    }
    remaining = Test_Allocation::observed_countdown();
  }
  interceptable = remaining == -1;
  return check(reported && (remaining == -1 || remaining == 0),
               "error-message allocation capability control failed");
}

/*!
  @verifies PPL-SPEC-000878
*/
template <bool Flag_Handler>
bool
failed_error_allocation() {
  bool interceptable = false;
  if (!error_message_allocation_is_interceptable(interceptable)) {
    return false;
  }
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  std::optional<Watchdog> watchdog;
  make_optional_watchdog<Flag_Handler>(watchdog, 5, holder, flag);
  const long before = Timer::allocations();
  long remaining = 0;
  {
    // Error-message construction can itself fail. Some standard-library
    // implementations do not route its allocations through our replacement
    // observer. Both paths must remove the event and release its handler.
    Fail_Allocation failure(0);
    Timer::fail_set = true;
    watchdog.reset();
    remaining = Test_Allocation::observed_countdown();
  }
  // Record the handler lifetime before any diagnostic output can allocate.
  const long after = Timer::allocations();
  if (
    !check(remaining == -1 || remaining == 0,
           "error reporting corrupted the one-shot allocation observer") ||
    !check(
      !interceptable || remaining == -1,
      "error reporting did not consume an interceptable allocation failure") ||
    !check(!Timer::fail_set, "cancellation did not attempt timer stop") ||
    !check(after == before - 1,
           "failed error reporting retained its handler")) {
    return false;
  }
  if (remaining == 0) {
    std::cout << "Error-message allocations were not intercepted ("
              << (Flag_Handler ? "flag" : "function")
              << " handler); cancellation and handler-lifetime checks"
                 " remain active.\n";
  }
  Timer::fire();
  return check(new_interrupts == 0 && holder == nullptr,
               "stale expiration invoked the failed-error handler") &&
         check(Timer::remaining(0),
               "failed error reporting left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000878 */
bool
error_reporting_with_allocation_failure_armed_preserves_ownership() {
  return failed_error_allocation<false>() && failed_error_allocation<true>();
}

/*!
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
*/
template <bool Flag_Handler>
bool
preserved_caller_mask() {
  Caller_Mask unrelated(SIGUSR1);
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  {
    Watchdog first(10, existing_interrupt);
    Caller_Mask blocked_timer(Timer::signum);
    Timer::expire();
    auto second = make_watchdog<Flag_Handler>(5, holder, flag);
    if (!check(Timer::blocked(Timer::signum) && Timer::blocked(SIGUSR1),
               "construction changed the caller's blocked signals") ||
        !check(Timer::queued_signal && existing_interrupts == 0 &&
                 new_interrupts == 0 && holder == nullptr,
               "construction delivered the caller's blocked signal")) {
      return false;
    }
    blocked_timer.restore();
    if (!check(!Timer::blocked(Timer::signum) && Timer::blocked(SIGUSR1),
               "unblocking the timer changed an unrelated blocked signal") ||
        !check(existing_interrupts == 1 && Timer::remaining(5),
               "unblocking did not process the expired first event")) {
      return false;
    }
    Timer::fire();
  }
  return check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "preserving the caller mask lost the second event") &&
         check(Timer::remaining(0),
               "mask preservation left an active timer") &&
         check(!Timer::blocked(Timer::signum) && Timer::blocked(SIGUSR1),
               "destruction changed the caller's blocked signals");
}

/*! @verifies PPL-SPEC-000881
    @verifies PPL-SPEC-000882 */
bool
watchdog_transactions_preserve_caller_signal_mask() {
  return preserved_caller_mask<false>() && preserved_caller_mask<true>();
}

// Code review found that a notification queued by an earlier physical
// expiration can be delivered after a successful stop or rearm. Cases20/21
// reproduce early callback invocation in the pre-repair implementation.
/*!
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
*/
template <bool Flag_Handler>
bool
stale_notification(bool retime, bool coalesce) {
  Caller_Mask caller_mask(Timer::signum);
  Flag flag;
  const Flag* volatile old_holder = nullptr;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  std::optional<Watchdog> old;
  make_optional_watchdog<Flag_Handler>(old, 10, old_holder, flag);
  std::optional<Watchdog> current;
  if (retime) {
    make_optional_watchdog<Flag_Handler>(current, 20, holder, flag);
  }
  Timer::expire();
  old.reset();
  if (!retime) {
    make_optional_watchdog<Flag_Handler>(current, 20, holder, flag);
  }
  const long expected_interval = retime ? 10 : 20;
  if (!check(Timer::queued_signal,
             "timer stop consumed a queued notification") ||
      !check(Timer::remaining(expected_interval),
             "replacement armed the wrong interval")) {
    return false;
  }
  if (coalesce) {
    Timer::expire();
  }
  errno = EDOM;
  Timer::clobber_get_errno = !coalesce;
  caller_mask.restore();
  const int after_delivery = errno;
  if (!check(after_delivery == EDOM, "timer sampling changed errno") ||
      !check(!Timer::queued_signal, "delivery retained the queued signal") ||
      !check(old_holder == nullptr,
             "old notification installed a cancelled flag")) {
    return false;
  }
  if (!coalesce) {
    if (!check(new_interrupts == 0 && holder == nullptr,
               "old notification invoked a future handler") ||
        !check(Timer::remaining(expected_interval),
               "old notification changed the physical timer")) {
      return false;
    }
    Timer::fire();
  }
  return check(
           Flag_Handler ? holder == &flag : new_interrupts == 1,
           "current expiration did not invoke its handler exactly once") &&
         check(old_holder == nullptr,
               "current expiration installed a cancelled flag") &&
         check(Timer::remaining(0),
               "current expiration retained an active timer");
}

/*! @verifies PPL-SPEC-000883 */
bool
stale_notification_does_not_expire_replacement() {
  // Repeated stale deliveries come from successive timer generations;
  // a one-shot expiration itself can leave only one pending instance.
  return stale_notification<false>(false, false) &&
         stale_notification<true>(false, false) &&
         stale_notification<false>(false, false) &&
         stale_notification<true>(false, false);
}

/*! @verifies PPL-SPEC-000883 */
bool
delayed_stale_notification_does_not_expire_replacement() {
  return stale_notification<false>(true, false) &&
         stale_notification<true>(true, false) &&
         stale_notification<false>(true, false) &&
         stale_notification<true>(true, false);
}

/*! @verifies PPL-SPEC-000883
    @verifies PPL-SPEC-000884 */
bool
coalesced_stale_and_current_notification_expires_once() {
  // The old and current expirations coalesce into a single pending signal.
  // Sampling zero must still allow the current event to expire once.
  return stale_notification<false>(false, true) &&
         stale_notification<true>(false, true) &&
         stale_notification<false>(true, true) &&
         stale_notification<true>(true, true);
}

/*!
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000884
*/
template <bool Flag_Handler>
bool
sample_expiration(bool fail_read) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  {
    auto current = make_watchdog<Flag_Handler>(5, holder, flag);
    errno = EDOM;
    Timer::fail_get = fail_read;
    Timer::clobber_get_errno = !fail_read;
    Timer::fire();
    const int after_expiration = errno;
    if (!check(!Timer::fail_get && !Timer::clobber_get_errno,
               "expiration did not sample the physical timer") ||
        !check(after_expiration == EDOM,
               "expiration sampling changed errno") ||
        !check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "timer-read failure lost a genuine expiration")) {
      return false;
    }
  }
  return check(Timer::remaining(0),
               "expiration sampling left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000882
    @verifies PPL-SPEC-000884 */
bool
timer_sample_expiration_is_dispatched_once() {
  return sample_expiration<false>(false) && sample_expiration<true>(false) &&
         sample_expiration<false>(true) && sample_expiration<true>(true);
}

// A physical expiration between setitimer success and span publication
// exposed a longstanding deadline error. The post-success publication
// overwrite mechanism was introduced in commit 19684e925.
/*!
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
*/
template <bool Flag_Handler>
bool
publication_expiration() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  callback_context = true;
  const long start = Timer::now;
  {
    Watchdog first(10, existing_interrupt);
    Timer::elapse(7);
    Timer::expire_after_set = true;
    auto second = make_watchdog<Flag_Handler>(2, holder, flag);
    if (!check(!Timer::expire_after_set && Timer::now == start + 5,
               "replacement did not expire before span publication") ||
        !check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "unblocking did not process the replacement expiration") ||
        !check(existing_interrupts == 0 && Timer::remaining(5),
               "span publication changed the original deadline") ||
        !check(!Timer::blocked(Timer::signum) && callback_context,
               "expiration escaped the normal signal-handler context")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1 && existing_time == start + 10,
               "the original event did not expire at its deadline") &&
         check(Timer::remaining(0), "publication left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000882
    @verifies PPL-SPEC-000884
    @verifies PPL-SPEC-000885 */
bool
expiration_during_timer_publication_is_dispatched_once() {
  return publication_expiration<false>() && publication_expiration<true>();
}

/*!
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000884
*/
template <bool Flag_Handler>
bool
construction_failure_with_pending_expiration() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  callback_context = true;
  {
    Watchdog first(10, existing_interrupt);
    Timer::expire();
    const long before = Timer::allocations();
    Timer::fail_get = true;
    bool caught = false;
    try {
      auto failed = make_watchdog<Flag_Handler>(2, holder, flag);
    } catch (const std::runtime_error&) {
      caught = true;
    }
    if (!check(caught && !Timer::fail_get,
               "failed construction did not report its timer read") ||
        !check(Timer::allocation_balance_matches(before),
               "failed construction retained its handler") ||
        !check(
          existing_interrupts == 1 && new_interrupts == 0 &&
            holder == nullptr && !Timer::queued_signal,
          "failed construction lost or misdirected a pending expiration") ||
        !check(!Timer::blocked(Timer::signum) && callback_context,
               "failed construction did not restore signal delivery")) {
      return false;
    }
  }
  return check(Timer::remaining(0),
               "failed construction left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000878
    @verifies PPL-SPEC-000884 */
bool
constructor_failure_preserves_pending_expiration() {
  return warm_up() && construction_failure_with_pending_expiration<false>() &&
         construction_failure_with_pending_expiration<true>();
}

/*!
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000882
*/
template <bool Flag_Handler>
bool
failed_constructor_block() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  {
    Watchdog first(10, existing_interrupt);
    Timer::elapse(7);
    const long before = Timer::allocations();
    const unsigned int gets_before = Timer::get_calls;
    const unsigned int sets_before = Timer::set_calls;
    Timer::fail_block = true;
    errno = EDOM;
    bool caught = false;
    try {
      auto failed = make_watchdog<Flag_Handler>(2, holder, flag);
    } catch (const std::runtime_error& error) {
      caught = std::strstr(error.what(), "pthread_sigmask") != nullptr &&
               std::strstr(error.what(), std::strerror(EIO)) != nullptr;
    }
    if (!check(caught && !Timer::fail_block,
               "failed signal block did not report pthread_sigmask") ||
        !check(Timer::get_calls == gets_before &&
                 Timer::set_calls == sets_before,
               "failed signal block performed timer work") ||
        !check(Timer::allocation_balance_matches(before),
               "failed signal block retained its handler") ||
        !check(!Timer::blocked(Timer::signum) && Timer::remaining(7) &&
                 holder == nullptr && new_interrupts == 0,
               "failed signal block changed the existing watcher")) {
      std::cerr << "constructor signal-block rollback: handler="
                << (Flag_Handler ? "flag" : "function")
                << " signal_blocked=" << Timer::blocked(Timer::signum)
                << " remaining_seconds="
                << static_cast<long long>(Timer::value.it_value.tv_sec)
                << " remaining_microseconds="
                << static_cast<long long>(Timer::value.it_value.tv_usec)
                << " expected_remaining_microseconds=70000"
                << " holder_is_null=" << (holder == nullptr)
                << " new_interrupts=" << new_interrupts
                << " existing_interrupts=" << existing_interrupts
                << " caught=" << caught
                << " fail_block_pending=" << Timer::fail_block
                << " get_calls=" << Timer::get_calls
                << " expected_get_calls=" << gets_before
                << " set_calls=" << Timer::set_calls
                << " expected_set_calls=" << sets_before
                << " allocations=" << Timer::allocations()
                << " expected_allocations=" << before << '\n';
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1 && Timer::remaining(0),
               "signal block failure lost the existing expiration") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000878
    @verifies PPL-SPEC-000882 */
bool
constructor_signal_block_failure_rolls_back() {
  return warm_up() && failed_constructor_block<false>() &&
         failed_constructor_block<true>();
}

/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000884
*/
template <bool Flag_Handler>
bool
expiration_before_destructor_block() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  callback_context = true;
  std::optional<Watchdog> watchdog;
  make_optional_watchdog<Flag_Handler>(watchdog, 5, holder, flag);
  Timer::expire();
  // The handler can run immediately before the kernel applies the mask.
  // The destructor must inspect expired only after blocking the signal.
  Timer::deliver_before_block = true;
  watchdog.reset();
  return check(!Timer::deliver_before_block && !Timer::queued_signal,
               "destruction did not encounter the queued expiration") &&
         check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "the pre-block expiration did not run exactly once") &&
         check(!Timer::blocked(Timer::signum) && callback_context,
               "destruction changed signal delivery or callback context") &&
         check(Timer::remaining(0),
               "expired destruction left an active timer") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000879
    @verifies PPL-SPEC-000882
    @verifies PPL-SPEC-000884 */
bool
expiration_before_destructor_block_is_safe() {
  return expiration_before_destructor_block<false>() &&
         expiration_before_destructor_block<true>();
}

/*!
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000882
*/
enum class Fatal_Mask_Failure {
  destructor_block,
  destructor_restore,
  constructor_restore,
  unwinding_restore
};

/*!
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000882
*/
template <bool Flag_Handler>
bool
fatal_mask_failure(Fatal_Mask_Failure failure) {
  // Fatal mask errors cannot safely continue a noexcept cancellation or
  // leave the caller's mask changed. A child keeps this control isolated.
  std::cout.flush();
  std::cerr.flush();
  const pid_t child = fork();
  if (child == -1) {
    return check(false, "cannot fork the mask-failure control");
  }
  if (child == 0) {
    std::set_terminate([]() {
      _exit(77);
    });
    Flag flag;
    const Flag* volatile holder = nullptr;
    if (failure == Fatal_Mask_Failure::constructor_restore) {
      Timer::fail_restore = true;
      auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
    } else if (failure == Fatal_Mask_Failure::unwinding_restore) {
      Watchdog first(10, existing_interrupt);
      Timer::fail_get = true;
      Timer::fail_restore = true;
      try {
        auto watchdog = make_watchdog<Flag_Handler>(2, holder, flag);
      } catch (...) {
        _exit(0);
      }
    } else {
      auto watchdog = make_watchdog<Flag_Handler>(5, holder, flag);
      Timer::fail_block = failure == Fatal_Mask_Failure::destructor_block;
      Timer::fail_restore = failure == Fatal_Mask_Failure::destructor_restore;
    }
    _exit(0);
  }
  int status;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited == -1 && errno == EINTR);
  return check(waited == child && WIFEXITED(status) &&
                 WEXITSTATUS(status) == 77,
               "an unsafe mask failure did not terminate its child");
}

/*! @verifies PPL-SPEC-000882 */
bool
fatal_destructor_block_failure_calls_terminate() {
  return fatal_mask_failure<false>(Fatal_Mask_Failure::destructor_block) &&
         fatal_mask_failure<true>(Fatal_Mask_Failure::destructor_block);
}

/*! @verifies PPL-SPEC-000882 */
bool
fatal_destructor_mask_restore_failure_calls_terminate() {
  return fatal_mask_failure<false>(Fatal_Mask_Failure::destructor_restore) &&
         fatal_mask_failure<true>(Fatal_Mask_Failure::destructor_restore);
}

/*! @verifies PPL-SPEC-000878
    @verifies PPL-SPEC-000882 */
bool
fatal_constructor_mask_restore_failure_calls_terminate() {
  return fatal_mask_failure<false>(Fatal_Mask_Failure::constructor_restore) &&
         fatal_mask_failure<true>(Fatal_Mask_Failure::constructor_restore);
}

/*! @verifies PPL-SPEC-000878
    @verifies PPL-SPEC-000882 */
bool
fatal_unwinding_mask_restore_failure_calls_terminate() {
  return fatal_mask_failure<false>(Fatal_Mask_Failure::unwinding_restore) &&
         fatal_mask_failure<true>(Fatal_Mask_Failure::unwinding_restore);
}

// Returning from a signal handler must preserve the interrupted code's
// errno, including changes made by a legal callback or a successful rearm.
/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000890
*/
template <bool Flag_Handler>
bool
dispatch_errno(bool survivor) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  callback_context = true;
  {
    auto first = make_watchdog<Flag_Handler>(5, holder, flag);
    std::optional<Watchdog> later;
    if (survivor) {
      later.emplace(10, existing_interrupt);
    }
    Timer::clobber_set_errno = survivor;
    clobber_callback_errno = !Flag_Handler;
    errno = EDOM;
    Timer::fire();
    if (!check(errno == EDOM,
               "dispatch changed the interrupted code's errno") ||
        !check(!Timer::clobber_set_errno && !clobber_callback_errno,
               "dispatch did not exercise the requested errno changes") ||
        !check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "dispatch did not invoke the due handler exactly once") ||
        !check(existing_interrupts == 0 && Timer::remaining(survivor ? 5 : 0),
               "dispatch changed the next event's deadline")) {
      return false;
    }
    if (survivor) {
      Timer::fire();
    }
  }
  return check(existing_interrupts == (survivor ? 1 : 0) && callback_context,
               "dispatch lost an event or changed callback context") &&
         check(Timer::remaining(0), "dispatch retained an unexpected timer");
}

/*! @verifies PPL-SPEC-000884
    @verifies PPL-SPEC-000890 */
bool
signal_dispatch_preserves_errno() {
  return dispatch_errno<false>(false) && dispatch_errno<true>(false) &&
         dispatch_errno<false>(true) && dispatch_errno<true>(true);
}

// Access checking does not apply to explicit template-instantiation
// arguments. This narrow fixture exercises the retained private critical
// branch without changing production visibility or adding a production hook.
/* @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000890 */
struct Critical_Access {
  using type = volatile bool*;
  /* @verifies PPL-SPEC-000877
     @verifies PPL-SPEC-000884
     @verifies PPL-SPEC-000885
     @verifies PPL-SPEC-000886
     @verifies PPL-SPEC-000890 */
  friend type critical_flag(Critical_Access);
};

/* @verifies PPL-SPEC-000885 */
template <typename Tag, typename Tag::type Address>
struct Private_Access {
  /* @verifies PPL-SPEC-000877
     @verifies PPL-SPEC-000884
     @verifies PPL-SPEC-000885
     @verifies PPL-SPEC-000886
     @verifies PPL-SPEC-000890 */
  friend typename Tag::type
  critical_flag(Tag) {
    return Address;
  }
};

template struct Private_Access<Critical_Access,
                               &Watchdog::in_critical_section>;

/* @verifies PPL-SPEC-000877
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000885
   @verifies PPL-SPEC-000886
   @verifies PPL-SPEC-000890 */
class Legacy_Critical_State {
public:
  /* @verifies PPL-SPEC-000877
     @verifies PPL-SPEC-000884
     @verifies PPL-SPEC-000885
     @verifies PPL-SPEC-000886
     @verifies PPL-SPEC-000890 */
  explicit Legacy_Critical_State(bool enable)
    : flag(critical_flag(Critical_Access{})), previous(*flag) {
    if (enable) {
      *flag = true;
    }
  }

  /* @verifies PPL-SPEC-000877
     @verifies PPL-SPEC-000884
     @verifies PPL-SPEC-000885
     @verifies PPL-SPEC-000886
     @verifies PPL-SPEC-000890 */
  ~Legacy_Critical_State() {
    *flag = previous;
  }

private:
  volatile bool* const flag;
  const bool previous;
};

/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
*/
bool abort_flag_handler = false;
/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
*/
bool abort_first_due = false;
/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
*/
const Flag* volatile* abort_holder = nullptr;
/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
*/
const Flag* abort_flag = nullptr;

/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
*/
void
dispatch_abort(int) {
  // abort raises this signal synchronously. Only observe the prepared
  // single-threaded model state and exit, avoiding a core file.
  const bool first_due =
    abort_flag_handler ? *abort_holder == abort_flag : new_interrupts == 1;
  const bool ok = !Timer::fail_set && Timer::no_injected_allocations() &&
                  existing_interrupts == 0 && first_due == abort_first_due;
  _exit(ok ? 78 : 81);
}

/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
*/
template <bool Flag_Handler>
bool
failed_dispatch_rearm(bool legacy_critical) {
  std::cout.flush();
  std::cerr.flush();
  const pid_t child = fork();
  if (child == -1) {
    return check(false, "cannot fork the dispatcher-failure control");
  }
  if (child == 0) {
    std::set_terminate([]() {
      _exit(79);
    });
    if (std::signal(SIGABRT, dispatch_abort) == SIG_ERR) {
      _exit(82);
    }
    Flag flag;
    const Flag* volatile holder = nullptr;
    new_interrupts = 0;
    existing_interrupts = 0;
    auto first = make_watchdog<Flag_Handler>(5, holder, flag);
    Watchdog later(10, existing_interrupt);
    abort_flag_handler = Flag_Handler;
    abort_first_due = !legacy_critical;
    abort_holder = &holder;
    abort_flag = &flag;
    Legacy_Critical_State critical(legacy_critical);
    // Normal transactions mask this signal, making their old critical
    // reschedule branch unreachable. The compatibility fixture deliberately
    // prepares that private state with the model signal unblocked, then
    // expires one genuinely armed one-shot timer. No callback reenters PPL.
    if (Timer::blocked(Timer::signum) || !Timer::remaining(5)) {
      _exit(83);
    }
    Fail_Allocation allocation(0);
    Timer::fail_set = true;
    try {
      Timer::fire();
    } catch (...) {
      _exit(80);
    }
    _exit(84);
  }
  int status;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited == -1 && errno == EINTR);
  return check(waited == child && WIFEXITED(status) &&
                 WEXITSTATUS(status) == 78,
               "signal-side rearm failure did not abort without allocation");
}

/*! @verifies PPL-SPEC-000885
    @verifies PPL-SPEC-000886 */
bool
dispatch_rearm_failure_preserves_timer_progress() {
  return failed_dispatch_rearm<false>(false) &&
         failed_dispatch_rearm<true>(false);
}

/*!
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000886
*/
template <bool Flag_Handler>
bool
legacy_dispatch_rearm() {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  {
    auto first = make_watchdog<Flag_Handler>(5, holder, flag);
    Watchdog later(10, existing_interrupt);
    {
      Legacy_Critical_State critical(true);
      Timer::clobber_set_errno = true;
      errno = EDOM;
      Timer::fire();
      if (!check(errno == EDOM && !Timer::clobber_set_errno,
                 "legacy reschedule changed errno or did not rearm") ||
          !check(
            Timer::remaining(1) && holder == nullptr && new_interrupts == 0 &&
              existing_interrupts == 0,
            "legacy reschedule invoked a handler or lost its interval")) {
        return false;
      }
    }
    Timer::fire();
    if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "the deferred first event did not expire") ||
        !check(Timer::remaining(4),
               "legacy reschedule changed the later deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1 && Timer::remaining(0),
               "legacy reschedule lost the later event");
}

/*! @verifies PPL-SPEC-000884
    @verifies PPL-SPEC-000885
    @verifies PPL-SPEC-000886 */
bool
legacy_dispatch_rearm_uses_correct_callback() {
  return legacy_dispatch_rearm<false>() && legacy_dispatch_rearm<true>() &&
         failed_dispatch_rearm<false>(true) &&
         failed_dispatch_rearm<true>(true);
}

/*!
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000880
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000887
  @verifies PPL-SPEC-000890
*/
const Timer::Malformed_Get malformed_values[] = {
  Timer::Malformed_Get::negative_seconds,
  Timer::Malformed_Get::negative_microseconds,
  Timer::Malformed_Get::large_microseconds};

/*!
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000887
*/
bool
valid_upper_fraction() {
  Caller_Mask mask(Timer::signum);
  new_interrupts = 0;
  existing_interrupts = 0;
  std::optional<Watchdog> old;
  old.emplace(5, new_interrupt);
  Timer::expire();
  old.reset();
  {
    Watchdog current(100, existing_interrupt);
    // One microsecond elapses on the valid new physical timer. This
    // boundary check does not use the centisecond callback-time oracle.
    Timer::value.it_value.tv_sec = 0;
    Timer::value.it_value.tv_usec = 999999;
    mask.restore();
    Watchdog later(200, existing_interrupt);
    if (!check(new_interrupts == 0 && existing_interrupts == 0 &&
                 Timer::value.it_value.tv_sec == 0 &&
                 Timer::value.it_value.tv_usec == 999999,
               "a valid upper fractional snapshot was rejected or changed")) {
      return false;
    }
  }
  return check(Timer::remaining(0),
               "valid snapshot retained an active timer");
}

/*!
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-000887
*/
template <bool Flag_Handler>
bool
malformed_registration(Timer::Malformed_Get kind) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  const long start = Timer::now;
  {
    Watchdog first(10, existing_interrupt);
    Timer::elapse(7);
    const long before = Timer::allocations();
    const unsigned int sets = Timer::set_calls;
    Timer::malformed_get = kind;
    bool rejected = false;
    try {
      auto invalid = make_watchdog<Flag_Handler>(2, holder, flag);
    } catch (const std::runtime_error& error) {
      rejected =
        std::strcmp(error.what(),
                    "getitimer returned an invalid timer interval") == 0;
    }
    if (!check(rejected && Timer::malformed_get == Timer::Malformed_Get::none,
               "malformed read did not reject the new registration") ||
        !check(Timer::allocation_balance_matches(before) && holder == nullptr,
               "malformed read retained the rejected handler") ||
        !check(Timer::remaining(7) && Timer::set_calls == sets,
               "malformed read changed the existing timer")) {
      return false;
    }
    auto second = make_watchdog<Flag_Handler>(2, holder, flag);
    Timer::fire();
    if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "registration did not recover after a malformed read") ||
        !check(existing_interrupts == 0 && Timer::remaining(5),
               "registration retry changed the original deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1 && existing_time == start + 10,
               "malformed read or retry lost the original expiration") &&
         check(Timer::remaining(0),
               "malformed registration retained a timer");
}

/*! @verifies PPL-SPEC-000878
    @verifies PPL-SPEC-000887 */
bool
malformed_registration_timeval_is_rejected() {
  if (!warm_up() || !valid_upper_fraction()) {
    return false;
  }
  for (const auto kind : malformed_values) {
    if (!malformed_registration<false>(kind) ||
        !malformed_registration<true>(kind)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000880
  @verifies PPL-SPEC-000887
*/
template <bool Flag_Handler>
bool
malformed_cancellation(Timer::Malformed_Get kind) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  const long start = Timer::now;
  {
    std::optional<Watchdog> first;
    make_optional_watchdog<Flag_Handler>(first, 5, holder, flag);
    Watchdog later(10, existing_interrupt);
    Timer::elapse(2);
    const unsigned int sets = Timer::set_calls;
    Timer::malformed_get = kind;
    first.reset();
    if (!check(Timer::malformed_get == Timer::Malformed_Get::none &&
                 Timer::remaining(2) && Timer::set_calls == sets,
               "malformed cancellation did not retain the old checkpoint")) {
      return false;
    }
    Timer::fire();
    if (!check(new_interrupts == 0 && holder == nullptr &&
                 existing_interrupts == 0 && Timer::remaining(5),
               "retained checkpoint invoked a cancelled or future handler")) {
      return false;
    }
    Timer::fire();
  }
  return check(new_interrupts == 0 && holder == nullptr &&
                 existing_interrupts == 1 && existing_time == start + 10,
               "malformed cancellation lost the later deadline") &&
         check(Timer::remaining(0),
               "malformed cancellation retained a timer");
}

/*! @verifies PPL-SPEC-000880
    @verifies PPL-SPEC-000887 */
bool
malformed_cancellation_timeval_is_contained() {
  for (const auto kind : malformed_values) {
    if (!malformed_cancellation<false>(kind) ||
        !malformed_cancellation<true>(kind)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000887
  @verifies PPL-SPEC-000890
*/
template <bool Flag_Handler>
bool
malformed_expiration(Timer::Malformed_Get kind, bool survivor) {
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  callback_context = true;
  {
    auto first = make_watchdog<Flag_Handler>(5, holder, flag);
    std::optional<Watchdog> later;
    if (survivor) {
      later.emplace(10, existing_interrupt);
    }
    Timer::malformed_get = kind;
    Timer::clobber_get_errno = true;
    Timer::clobber_set_errno = survivor;
    clobber_callback_errno = !Flag_Handler;
    errno = EDOM;
    bool allocation_free;
    {
      Fail_Allocation failure(0);
      Timer::fire();
      allocation_free = Timer::no_injected_allocations();
    }
    if (!check(
          allocation_free && errno == EDOM &&
            Timer::malformed_get == Timer::Malformed_Get::none &&
            !Timer::clobber_get_errno && !Timer::clobber_set_errno &&
            !clobber_callback_errno,
          "malformed signal read allocated or failed to preserve errno") ||
        !check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "malformed signal read lost a genuine expiration") ||
        !check(existing_interrupts == 0 && Timer::remaining(survivor ? 5 : 0),
               "malformed signal read lost its later event")) {
      return false;
    }
    if (survivor) {
      Timer::fire();
    }
  }
  return check(
           existing_interrupts == (survivor ? 1 : 0) && callback_context,
           "malformed signal read changed callback context or delivery") &&
         check(Timer::remaining(0), "malformed expiration retained a timer");
}

/*!
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000887
  @verifies PPL-SPEC-000890
*/
template <bool Flag_Handler>
bool
unavailable_stale_snapshot() {
  Caller_Mask mask(Timer::signum);
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  std::optional<Watchdog> old;
  old.emplace(5, new_interrupt);
  Timer::expire();
  old.reset();
  auto current = make_watchdog<Flag_Handler>(20, holder, flag);
  Timer::malformed_get = Timer::Malformed_Get::negative_seconds;
  Timer::clobber_get_errno = true;
  errno = EDOM;
  bool allocation_free;
  {
    Fail_Allocation failure(0);
    mask.restore();
    allocation_free = Timer::no_injected_allocations();
  }
  // An unusable snapshot follows the existing failed-read policy. With an
  // old notification, that fallback can invoke a future handler early;
  // it cannot promise the timing guarantees of a valid positive snapshot.
  const bool ok = allocation_free && errno == EDOM &&
                  Timer::malformed_get == Timer::Malformed_Get::none &&
                  !Timer::clobber_get_errno && Timer::remaining(20) &&
                  (Flag_Handler ? holder == &flag : new_interrupts == 1);
  // Delivery never clears the new physical timer, even when the fallback
  // has marked its event expired. Explicitly disarm it for fixture cleanup.
  itimerval stopped = {};
  Timer::set(0, &stopped, nullptr);
  return check(
    ok, "unavailable stale snapshot did not follow failed-read policy");
}

/*! @verifies PPL-SPEC-000883
    @verifies PPL-SPEC-000884
    @verifies PPL-SPEC-000887
    @verifies PPL-SPEC-000890 */
bool
malformed_expiration_snapshots_are_contained() {
  for (const auto kind : malformed_values) {
    if (!malformed_expiration<false>(kind, false) ||
        !malformed_expiration<true>(kind, false) ||
        !malformed_expiration<false>(kind, true) ||
        !malformed_expiration<true>(kind, true)) {
      return false;
    }
  }
  return unavailable_stale_snapshot<false>() &&
         unavailable_stale_snapshot<true>();
}

// Long logical deadlines are reached through bounded physical checkpoints.
// Advance only a few one-day arms, keeping the model's centisecond clock
// representable even when long has 32 bits. Never fire LONG_MAX itself.
/*!
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000890
*/
const long timer_chunk = 86400L * 100;

/*!
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000890
*/
bool
chunk_clock_room() {
  return check(Timer::now >= 0 &&
                 Timer::now <= LONG_MAX - 3 * timer_chunk - 20,
               "the bounded timer fixture has exhausted its clock range");
}

/*!
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000877
*/
template <bool Flag_Handler>
bool
chunk_boundary(long duration) {
  if (!chunk_clock_room()) {
    return false;
  }
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  callback_context = true;
  const long start = Timer::now;
  {
    auto current = make_watchdog<Flag_Handler>(duration, holder, flag);
    const long first_arm = duration > timer_chunk ? timer_chunk : duration;
    // Check before advancing: the old full-duration implementation must
    // fail cleanly, without overflowing the independent model clock.
    if (!check(Timer::remaining(first_arm),
               "the boundary duration armed the wrong physical interval")) {
      return false;
    }
    long remaining = duration;
    while (remaining > timer_chunk) {
      Timer::fire();
      remaining -= timer_chunk;
      if (!check(
            new_interrupts == 0 && holder == nullptr &&
              Timer::now == start + duration - remaining &&
              Timer::remaining(remaining > timer_chunk ? timer_chunk
                                                       : remaining),
            "a physical checkpoint expired the logical deadline early")) {
        return false;
      }
    }
    Timer::fire();
    if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "the boundary event did not expire exactly once") ||
        !check(Timer::now == start + duration &&
                 (Flag_Handler || new_time == start + duration),
               "the boundary event expired at the wrong time")) {
      return false;
    }
  }
  return check(
    Timer::remaining(0) && callback_context,
    "the boundary event retained a timer or changed callback context");
}

/*!
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000877
*/
template <bool Flag_Handler>
bool
huge_pending_duration() {
  if (!chunk_clock_room()) {
    return false;
  }
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  const long before = Timer::allocations();
  const long start = Timer::now;
  {
    auto current = make_watchdog<Flag_Handler>(LONG_MAX, holder, flag);
    for (int checkpoint = 0; checkpoint != 2; ++checkpoint) {
      if (!check(Timer::remaining(timer_chunk),
                 "the huge duration armed an unbounded physical interval")) {
        return false;
      }
      Timer::clobber_get_errno = true;
      Timer::clobber_set_errno = true;
      errno = EDOM;
      bool allocation_free;
      {
        Fail_Allocation failure(0);
        Timer::fire();
        allocation_free = Timer::no_injected_allocations();
      }
      if (!check(allocation_free && errno == EDOM &&
                   !Timer::clobber_get_errno && !Timer::clobber_set_errno,
                 "a huge-duration checkpoint allocated or changed errno") ||
          !check(new_interrupts == 0 && holder == nullptr &&
                   Timer::now == start + (checkpoint + 1) * timer_chunk,
                 "a checkpoint expired the huge logical deadline")) {
        return false;
      }
    }
  }
  return check(Timer::remaining(0) && Timer::allocation_balance_matches(before) &&
                 new_interrupts == 0 && holder == nullptr,
               "huge-duration cancellation retained its timer or handler") &&
         retry<Flag_Handler>(true) && retry<Flag_Handler>(false);
}

/*! @verifies PPL-SPEC-000874
    @verifies PPL-SPEC-000877 */
bool
chunk_boundary_and_huge_durations_remain_representable() {
  return warm_up() && chunk_boundary<false>(timer_chunk - 1) &&
         chunk_boundary<true>(timer_chunk - 1) &&
         chunk_boundary<false>(timer_chunk) &&
         chunk_boundary<true>(timer_chunk) &&
         chunk_boundary<false>(timer_chunk + 1) &&
         chunk_boundary<true>(timer_chunk + 1) &&
         chunk_boundary<false>(2 * timer_chunk + 1) &&
         chunk_boundary<true>(2 * timer_chunk + 1) &&
         huge_pending_duration<false>() && huge_pending_duration<true>();
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
*/
enum class Chunk_Insertion {
  earlier,
  equal,
  later
};

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
*/
template <bool Flag_Handler>
bool
chunk_insertion(Chunk_Insertion order) {
  if (!chunk_clock_room()) {
    return false;
  }
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  callback_context = true;
  const long start = Timer::now;
  {
    Watchdog first(timer_chunk + 5, existing_interrupt);
    if (!check(Timer::remaining(timer_chunk),
               "the insertion fixture armed an unbounded interval")) {
      return false;
    }
    std::optional<Watchdog> huge;
    huge.emplace(LONG_MAX, existing_interrupt);
    Timer::elapse(timer_chunk - 3);
    const long duration = order == Chunk_Insertion::earlier ? 2
                          : order == Chunk_Insertion::equal ? timer_chunk + 2
                                                            : timer_chunk + 7;
    auto inserted = make_watchdog<Flag_Handler>(duration, holder, flag);
    if (!check(Timer::remaining(
                 order == Chunk_Insertion::earlier ? 2 : timer_chunk - 3),
               "insertion changed the physical checkpoint incorrectly")) {
      return false;
    }
    Timer::fire();
    if (order == Chunk_Insertion::earlier) {
      if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
                 "the earlier event did not expire") ||
          !check(existing_interrupts == 0 && Timer::now == start + 5 &&
                   (Flag_Handler || new_time == start + 5) &&
                   Timer::remaining(timer_chunk),
                 "the earlier event changed the original deadline")) {
        return false;
      }
    } else {
      if (!check(new_interrupts == 0 && holder == nullptr &&
                   existing_interrupts == 0 &&
                   Timer::now == start + timer_chunk && Timer::remaining(5),
                 "a checkpoint expired an equal or later event early")) {
        return false;
      }
    }
    Timer::fire();
    const bool later = order == Chunk_Insertion::later;
    if (!check(existing_interrupts == 1 &&
                 existing_time == start + timer_chunk + 5,
               "the original event missed its logical deadline") ||
        !check(Flag_Handler ? holder == (later ? nullptr : &flag)
                            : new_interrupts == (later ? 0 : 1),
               "equal or later insertion changed callback ordering") ||
        !check(order != Chunk_Insertion::equal || Flag_Handler ||
                 new_time == start + timer_chunk + 5,
               "the equal event missed the original event's deadline") ||
        !check(Timer::remaining(later ? 5 : timer_chunk),
               "the insertion lost its later physical checkpoint")) {
      return false;
    }
    if (later) {
      Timer::fire();
      if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
                 "the later event did not expire") ||
          !check(Timer::now == start + timer_chunk + 10 &&
                   (Flag_Handler || new_time == Timer::now),
                 "the later event missed its logical deadline")) {
        return false;
      }
    }
    huge.reset();
  }
  return check(existing_interrupts == 1 && Timer::remaining(0) &&
                 callback_context,
               "insertion expired the huge sentinel or retained a timer");
}

/*! @verifies PPL-SPEC-000876
    @verifies PPL-SPEC-000877 */
bool
insert_earlier_equal_and_later_chunked_deadlines() {
  return chunk_insertion<false>(Chunk_Insertion::earlier) &&
         chunk_insertion<true>(Chunk_Insertion::earlier) &&
         chunk_insertion<false>(Chunk_Insertion::equal) &&
         chunk_insertion<true>(Chunk_Insertion::equal) &&
         chunk_insertion<false>(Chunk_Insertion::later) &&
         chunk_insertion<true>(Chunk_Insertion::later);
}

/*!
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000890
*/
template <bool Flag_Handler>
bool
retained_chunk(bool fail_read) {
  if (!chunk_clock_room()) {
    return false;
  }
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  const long start = Timer::now;
  {
    std::optional<Watchdog> first;
    make_optional_watchdog<Flag_Handler>(first, timer_chunk + 2, holder,
                                         flag);
    Watchdog later(timer_chunk + 7, existing_interrupt);
    if (!check(Timer::remaining(timer_chunk),
               "the cancellation fixture armed an unbounded interval")) {
      return false;
    }
    Timer::elapse(timer_chunk - 1);
    Timer::fail_get = fail_read;
    Timer::fail_set = !fail_read;
    first.reset();
    if (!check(
          !Timer::fail_get && !Timer::fail_set &&
            Timer::remaining(timer_chunk - 1),
          "failed cancellation did not retain its physical checkpoint")) {
      return false;
    }
    Timer::fire();
    if (!check(new_interrupts == 0 && holder == nullptr &&
                 existing_interrupts == 0 && Timer::remaining(7) &&
                 Timer::now == start + timer_chunk,
               "the retained checkpoint corrupted the successor deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(
    existing_interrupts == 1 && existing_time == start + timer_chunk + 7 &&
      new_interrupts == 0 && holder == nullptr && Timer::remaining(0),
    "checkpoint cancellation lost a successor or invoked a cancelled event");
}

/*!
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000890
*/
template <bool Flag_Handler>
bool
masked_chunk(bool coalesce) {
  if (!chunk_clock_room()) {
    return false;
  }
  Flag flag;
  const Flag* volatile cancelled_holder = nullptr;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  callback_context = true;
  const long start = Timer::now;
  {
    std::optional<Watchdog> first;
    make_optional_watchdog<Flag_Handler>(first, timer_chunk + 2,
                                         cancelled_holder, flag);
    Watchdog later(timer_chunk + 7, existing_interrupt);
    if (!check(Timer::remaining(timer_chunk),
               "the masked fixture armed an unbounded interval")) {
      return false;
    }
    Caller_Mask mask(Timer::signum);
    Timer::expire();
    first.reset();
    if (!check(Timer::remaining(7),
               "masked cancellation did not publish the consumed chunk")) {
      return false;
    }
    auto replacement = make_watchdog<Flag_Handler>(2, holder, flag);
    if (!check(Timer::remaining(2) && Timer::queued_signal,
               "the masked replacement lost its arm or old notification")) {
      return false;
    }
    if (coalesce) {
      Timer::expire();
    }
    Timer::clobber_get_errno = true;
    errno = EDOM;
    bool allocation_free;
    {
      Fail_Allocation failure(0);
      mask.restore();
      allocation_free = Timer::no_injected_allocations();
    }
    if (
      !check(
        allocation_free && errno == EDOM && !Timer::clobber_get_errno &&
          !Timer::queued_signal && cancelled_holder == nullptr &&
          existing_interrupts == 0,
        "masked chunk delivery allocated, changed errno or ran a cancelled event")) {
      return false;
    }
    if (!coalesce) {
      if (!check(
            new_interrupts == 0 && holder == nullptr && Timer::remaining(2),
            "the old chunk notification expired its replacement early")) {
        return false;
      }
      Timer::fire();
    }
    if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "the masked replacement did not expire exactly once") ||
        !check(Timer::now == start + timer_chunk + 2 &&
                 (Flag_Handler || new_time == Timer::now) &&
                 Timer::remaining(5),
               "masked chunk accounting changed a logical deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(
    existing_interrupts == 1 && existing_time == start + timer_chunk + 7 &&
      Timer::remaining(0) && callback_context,
    "masked chunk delivery lost its successor or callback context");
}

/*!
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000885
  @verifies PPL-SPEC-000890
*/
template <bool Flag_Handler>
bool
deferred_chunk() {
  if (!chunk_clock_room()) {
    return false;
  }
  Flag flag;
  const Flag* volatile holder = nullptr;
  new_interrupts = 0;
  existing_interrupts = 0;
  const long start = Timer::now;
  {
    auto first = make_watchdog<Flag_Handler>(timer_chunk + 3, holder, flag);
    Watchdog later(timer_chunk + 8, existing_interrupt);
    if (!check(Timer::remaining(timer_chunk),
               "the deferred fixture armed an unbounded interval")) {
      return false;
    }
    {
      Legacy_Critical_State critical(true);
      Timer::clobber_set_errno = true;
      errno = EDOM;
      bool allocation_free;
      {
        Fail_Allocation failure(0);
        Timer::fire();
        allocation_free = Timer::no_injected_allocations();
      }
      if (!check(allocation_free && errno == EDOM &&
                   !Timer::clobber_set_errno && Timer::remaining(1) &&
                   new_interrupts == 0 && holder == nullptr &&
                   existing_interrupts == 0,
                 "deferred chunk delivery lost its short physical arm")) {
        return false;
      }
    }
    Timer::fire();
    if (!check(Timer::now == start + timer_chunk + 1 && Timer::remaining(2) &&
                 new_interrupts == 0 && holder == nullptr &&
                 existing_interrupts == 0,
               "deferral lost the consumed chunk's elapsed time")) {
      return false;
    }
    Timer::fire();
    if (!check(Flag_Handler ? holder == &flag : new_interrupts == 1,
               "the deferred first event did not expire") ||
        !check(Timer::now == start + timer_chunk + 3 &&
                 (Flag_Handler || new_time == Timer::now) &&
                 existing_interrupts == 0 && Timer::remaining(5),
               "deferral changed the first or later logical deadline")) {
      return false;
    }
    Timer::fire();
  }
  return check(existing_interrupts == 1 &&
                 existing_time == start + timer_chunk + 8 &&
                 Timer::remaining(0),
               "the deferred chunk lost its later event");
}

/*! @verifies PPL-SPEC-000877
    @verifies PPL-SPEC-000884
    @verifies PPL-SPEC-000885
    @verifies PPL-SPEC-000890 */
bool
retained_masked_and_deferred_chunks_preserve_expiration() {
  return retained_chunk<false>(true) && retained_chunk<true>(true) &&
         retained_chunk<false>(false) && retained_chunk<true>(false) &&
         masked_chunk<false>(false) && masked_chunk<true>(false) &&
         masked_chunk<false>(true) && masked_chunk<true>(true) &&
         deferred_chunk<false>() && deferred_chunk<true>();
}

} // namespace

/*!
  \brief Run the watchdog2 contract controls and report their outcome.
  \param argc Number of command-line arguments.
  \param argv Command-line argument strings.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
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
int
main(int argc, char** argv) {
  sigemptyset(&Timer::blocked_signals);
  sigemptyset(&Timer::signal_action.sa_mask);
  Watchdog::initialize();

  struct Test_Entry {
    const char* name;
    bool (*function)();
    bool requires_allocator_replacement = false;
  };

#define WATCHDOG_TEST_ENTRY(name)                                            \
  {                                                                          \
    #name, name                                                              \
  }
#define WATCHDOG_ALLOCATION_TEST_ENTRY(name) {#name, name, true}
  const Test_Entry tests[] = {
    WATCHDOG_ALLOCATION_TEST_ENTRY(
      calibrate_virtual_handler_allocation_accounting),
    WATCHDOG_TEST_ENTRY(reject_zero_watchdog_duration),
    WATCHDOG_TEST_ENTRY(reject_negative_watchdog_durations),
    WATCHDOG_ALLOCATION_TEST_ENTRY(
      first_pending_node_allocation_failure_rolls_back),
    WATCHDOG_ALLOCATION_TEST_ENTRY(handler_allocation_failure_rolls_back),
    WATCHDOG_TEST_ENTRY(initial_timer_set_failure_releases_handler),
    WATCHDOG_TEST_ENTRY(existing_timer_failure_preserves_registered_watchdog),
    WATCHDOG_ALLOCATION_TEST_ENTRY(
      second_pending_node_failure_preserves_registered_watchdog),
    WATCHDOG_TEST_ENTRY(earlier_deadline_timer_set_failure_rolls_back),
    WATCHDOG_TEST_ENTRY(successful_rearm_preserves_pending_order),
    WATCHDOG_TEST_ENTRY(failed_last_timer_stop_has_safe_fallback),
    WATCHDOG_TEST_ENTRY(
      failed_first_cancellation_restores_earlier_expiration),
    WATCHDOG_TEST_ENTRY(failed_first_cancellation_preserves_later_expiration),
    WATCHDOG_TEST_ENTRY(nonleading_cancellation_does_not_rearm_timer),
    WATCHDOG_TEST_ENTRY(chained_cancellation_preserves_pending_deadlines),
    WATCHDOG_TEST_ENTRY(timer_stop_failure_during_unwinding_is_contained),
    WATCHDOG_TEST_ENTRY(queued_expiration_survives_other_cancellation),
    WATCHDOG_ALLOCATION_TEST_ENTRY(
      error_reporting_with_allocation_failure_armed_preserves_ownership),
    WATCHDOG_TEST_ENTRY(watchdog_transactions_preserve_caller_signal_mask),
    WATCHDOG_TEST_ENTRY(stale_notification_does_not_expire_replacement),
    WATCHDOG_TEST_ENTRY(
      delayed_stale_notification_does_not_expire_replacement),
    WATCHDOG_TEST_ENTRY(
      coalesced_stale_and_current_notification_expires_once),
    WATCHDOG_TEST_ENTRY(timer_sample_expiration_is_dispatched_once),
    WATCHDOG_TEST_ENTRY(
      expiration_during_timer_publication_is_dispatched_once),
    WATCHDOG_TEST_ENTRY(constructor_failure_preserves_pending_expiration),
    WATCHDOG_TEST_ENTRY(constructor_signal_block_failure_rolls_back),
    WATCHDOG_TEST_ENTRY(expiration_before_destructor_block_is_safe),
    WATCHDOG_TEST_ENTRY(fatal_destructor_block_failure_calls_terminate),
    WATCHDOG_TEST_ENTRY(
      fatal_destructor_mask_restore_failure_calls_terminate),
    WATCHDOG_TEST_ENTRY(
      fatal_constructor_mask_restore_failure_calls_terminate),
    WATCHDOG_TEST_ENTRY(fatal_unwinding_mask_restore_failure_calls_terminate),
    WATCHDOG_TEST_ENTRY(signal_dispatch_preserves_errno),
    WATCHDOG_TEST_ENTRY(dispatch_rearm_failure_preserves_timer_progress),
    WATCHDOG_TEST_ENTRY(legacy_dispatch_rearm_uses_correct_callback),
    WATCHDOG_TEST_ENTRY(malformed_registration_timeval_is_rejected),
    WATCHDOG_TEST_ENTRY(malformed_cancellation_timeval_is_contained),
    WATCHDOG_TEST_ENTRY(malformed_expiration_snapshots_are_contained),
    WATCHDOG_TEST_ENTRY(
      chunk_boundary_and_huge_durations_remain_representable),
    WATCHDOG_TEST_ENTRY(insert_earlier_equal_and_later_chunked_deadlines),
    WATCHDOG_TEST_ENTRY(
      retained_masked_and_deferred_chunks_preserve_expiration),
  };
#undef WATCHDOG_ALLOCATION_TEST_ENTRY
#undef WATCHDOG_TEST_ENTRY
  const int count = static_cast<int>(sizeof(tests) / sizeof(tests[0]));
  int selected = 0;
  if (argc == 2) {
    selected = std::atoi(argv[1]);
  }
  if (argc > 2 || selected < 0 || selected > count) {
    return 2;
  }
  if (!Timer::observes_allocations) {
    std::cout << "Skipping replacement-allocation assertions under sanitizer "
                 "instrumentation.\n";
  }
  for (int i = 0; i != count; ++i) {
    if (selected != 0 && selected != i + 1) {
      continue;
    }
    if (tests[i].requires_allocator_replacement && !Timer::observes_allocations) {
      std::cout << "Skipping " << tests[i].name << '\n';
      if (selected != 0) {
        Watchdog::finalize();
        return 77;
      }
      continue;
    }
    if (std::getenv("PPL_NOISY_TESTS") != nullptr) {
      std::cout << "=== " << tests[i].name << " ===\n";
    }
    // Stop after a failure: an old implementation can leave an event
    // referring to the failed constructor's already unwound stack.
    if (!tests[i].function()) {
      std::cerr << tests[i].name << " failed\n";
      return 1;
    }
  }
  Watchdog::finalize();
  return 0;
}

#else // !(PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION &&
      // PPL_HAVE_PTHREAD_SIGMASK)

int
main() {
  return 77;
}

#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION &&
       // PPL_HAVE_PTHREAD_SIGMASK
