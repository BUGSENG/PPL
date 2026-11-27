/* Some simple tests for the basic functionality of PPL::Watchdog.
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
#include "test_sanitizers.hh"
#include <chrono>
#include <climits>
#include <csignal>
#include <optional>

#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
#include <sys/time.h>
#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED

namespace {

/* @verifies PPL-SPEC-000873
   @verifies PPL-SPEC-000884 */
volatile std::sig_atomic_t interrupt = 0;

/*!
  \brief Check do interrupt.
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000884
*/
void
do_interrupt() {
  interrupt = 1;
}

/*!
  \brief Check native watchdog interrupts busy loop.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000884
*/
bool
native_watchdog_interrupts_busy_loop() {
  const int csecs = 10;
  try {
    bool ok;
    {
      Watchdog w(csecs, do_interrupt);
      nout << static_cast<double>(csecs)/100.0 << " seconds watchdog" << endl;

      nout << "starting iteration... " << std::flush;
      for (unsigned long i = 0; i < 1000000000; ++i) {
        if (interrupt) {
          nout << "interrupted" << endl;
          ok = true;
          goto done;
        }
      }
      nout << "not interrupted" << endl;
      ok = false;
    done:
      ;
    }
    interrupt = 0;
    return ok;
  }
#if !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  catch (const std::logic_error& e) {
    nout << "std::logic_error caught (" << e.what() << ")" << endl;
    return true;
  }
#endif // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  catch (...) {
    return false;
  }
  // Should never get here.
}

/*!
  \brief Check time comparisons and saturating arithmetic match exact
  microseconds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000821
  @verifies PPL-SPEC-000822
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
bool
time_comparisons_and_saturating_arithmetic_match_exact_microseconds() {
  typedef Parma_Polyhedra_Library::Implementation::Watchdog::Time Time;
  const Time intervals[] = {
    Time(), Time(1), Time(2), Time(0, 999999), Time(1, 0),
    Time(1, 1), Time(0, 1000001), Time(120), Time(2, 0)
  };
  // Independent exact durations in microseconds; include a normalized
  // interval and equal-second intervals with different fractional parts.
  const long durations[] = {
    0, 10000, 20000, 999999, 1000000, 1000001, 1000001, 1200000, 2000000
  };
  const size_t count = sizeof(intervals) / sizeof(intervals[0]);
  bool ok = true;
  for (size_t i = 0; i != count; ++i) {
    for (size_t j = 0; j != count; ++j) {
      const Time& x = intervals[i];
      const Time& y = intervals[j];
      const long a = durations[i];
      const long b = durations[j];
      ok &= (x == y) == (a == b);
      ok &= (x != y) == (a != b);
      ok &= (x < y) == (a < b);
      ok &= (x <= y) == (a <= b);
      ok &= (x > y) == (a > b);
      ok &= (x >= y) == (a >= b);
    }
  }
  const Time maximum(LONG_MAX, 999999);
  const Time whole_maximum(LONG_MAX, 0);
  const Time normalized(LONG_MAX - 1, 1000000);
  ok &= maximum.OK() && normalized == whole_maximum;
  ok &= Time(0, LONG_MAX)
    == Time(LONG_MAX / 1000000, LONG_MAX % 1000000);
  ok &= Time(LONG_MAX - LONG_MAX / 1000000, LONG_MAX)
    == Time(LONG_MAX, LONG_MAX % 1000000);
  const Time centiseconds(LONG_MAX);
  ok &= centiseconds.seconds() == LONG_MAX / 100;
  ok &= centiseconds.microseconds() == (LONG_MAX % 100) * 10000;

  // Compare large intervals without converting them to a scalar duration,
  // which could itself overflow. The ranks include equal normalized values.
  const Time large[] = {
    Time(LONG_MAX - 1, 999999), whole_maximum, normalized, maximum
  };
  const int ranks[] = { 0, 1, 1, 2 };
  for (size_t i = 0; i != 4; ++i) {
    for (size_t j = 0; j != 4; ++j) {
      ok &= (large[i] == large[j]) == (ranks[i] == ranks[j]);
      ok &= (large[i] != large[j]) == (ranks[i] != ranks[j]);
      ok &= (large[i] < large[j]) == (ranks[i] < ranks[j]);
      ok &= (large[i] <= large[j]) == (ranks[i] <= ranks[j]);
      ok &= (large[i] > large[j]) == (ranks[i] > ranks[j]);
      ok &= (large[i] >= large[j]) == (ranks[i] >= ranks[j]);
    }
  }
  ok &= Time(LONG_MAX - 1, 999999) + Time(0, 1) == whole_maximum;
  ok &= whole_maximum + Time(0, 999999) == maximum;
  ok &= maximum + Time() == maximum;
  Time self(LONG_MAX / 2, 500000);
  ok &= &(self += self) == &self && self == whole_maximum;
  ok &= &(self -= self) == &self && self == Time();
  ok &= maximum - Time(0, 999999) == whole_maximum;
  ok &= whole_maximum - Time(0, 999999) == Time(LONG_MAX - 1, 1);
  ok &= Time() - maximum == Time();
  ok &= Time(0, 999999) - whole_maximum == Time();
  ok &= Time(LONG_MAX, 999998) - maximum == Time();
  return ok;
}

#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED

/* @verifies PPL-SPEC-000882
   @verifies PPL-SPEC-000883 */
class Timer_Signal_Mask {
public:
  /* @verifies PPL-SPEC-000882
     @verifies PPL-SPEC-000883 */
  explicit Timer_Signal_Mask(int timer_kind)
    : previous(), timer(timer_kind), active(false) {
  }

  /* @verifies PPL-SPEC-000882
     @verifies PPL-SPEC-000883 */
  ~Timer_Signal_Mask() {
    // Even the old faulty handler can mark a still-armed replacement
    // expired, so its destructor alone need not stop the physical timer.
    itimerval stopped = {};
    setitimer(timer, &stopped, nullptr);
    restore();
  }

  /* @verifies PPL-SPEC-000882
     @verifies PPL-SPEC-000883 */
  bool block(int signal_number) {
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, signal_number);
    active = sigprocmask(SIG_BLOCK, &mask, &previous) == 0;
    return active;
  }

  /* @verifies PPL-SPEC-000882
     @verifies PPL-SPEC-000883 */
  bool restore() {
    if (active) {
      if (sigprocmask(SIG_SETMASK, &previous, nullptr) != 0)
        return false;
      active = false;
    }
    return true;
  }

private:
  sigset_t previous;
  int timer;
  bool active;
};

#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED

/*!
  \brief Check canceled pending signal does not expire replacement.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
*/
bool
canceled_pending_signal_does_not_expire_replacement() {
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
#if defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
  const int timer = ITIMER_REAL;
  const int timer_signal = SIGALRM;
#else // !defined(__CYGWIN__) && !defined(__gnu_hurd__) && !defined(PPL_PROFILING)
  const int timer = ITIMER_PROF;
  const int timer_signal = SIGPROF;
#endif // defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
  interrupt = 0;
  // Code review identified stale timer notifications after cancellation.
  // Blocking delivery makes the old signal genuinely pending in the kernel.
  // Before delivery is enabled, failure cleanup destroys the watchdogs
  // and disarms the physical timer before restoring the original mask.
  Timer_Signal_Mask mask(timer);
  if (!mask.block(timer_signal))
    return false;
  std::optional<Watchdog> old;
  std::optional<Watchdog> replacement;
  old.emplace(1, do_interrupt);
  const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(5);
  bool notification_pending = false;
  do {
    sigset_t pending;
    if (sigpending(&pending) != 0)
      return false;
    if (sigismember(&pending, timer_signal) == 1) {
      notification_pending = true;
      break;
    }
  } while (std::chrono::steady_clock::now() < limit);
  if (!notification_pending) {
    nout << "watchdog signal did not become pending" << endl;
    return false;
  }
  old.reset();
  replacement.emplace(6000, do_interrupt);
  if (!mask.restore())
    return false;
  sigset_t pending;
  if (sigpending(&pending) != 0 || sigismember(&pending, timer_signal) != 0) {
    nout << "old watchdog notification was not delivered" << endl;
    return false;
  }
  itimerval status = {};
  if (getitimer(timer, &status) != 0)
    return false;
  const bool still_armed
    = status.it_value.tv_sec != 0 || status.it_value.tv_usec != 0;
  const bool ok = still_armed && interrupt == 0;
  if (!ok)
    nout << "old notification interrupted an armed replacement" << endl;
  return ok;
#else // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  return true;
#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
}

#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED

/* @verifies PPL-SPEC-000877 */
struct Timeout_Flag {
  /* @verifies PPL-SPEC-000877 */
  int priority() const {
    return 0;
  }
};

/* @verifies PPL-SPEC-000877 */
bool
bounded_native_timer(int timer, long maximum_seconds) {
  itimerval status = {};
  if (getitimer(timer, &status) != 0)
    return false;
  return status.it_value.tv_sec >= 0
    && status.it_value.tv_sec <= maximum_seconds
    && status.it_value.tv_usec >= 0 && status.it_value.tv_usec < 1000000
    && (status.it_value.tv_sec != 0 || status.it_value.tv_usec != 0);
}

/* @verifies PPL-SPEC-000877 */
template <bool Flag_Handler>
bool
native_huge_timeout(int timer) {
  // Kernel timer resolution can round an arm upward. This checks a small
  // allowance around the one-day policy; the model checks exact intervals.
  Timer_Signal_Mask cleanup(timer);
  Timeout_Flag flag;
  const Timeout_Flag* volatile holder = nullptr;
  const Timeout_Flag* volatile short_holder = nullptr;
  interrupt = 0;
  {
    std::optional<Watchdog> huge;
    if constexpr (Flag_Handler)
      huge.emplace(LONG_MAX, holder, flag);
    else
      huge.emplace(LONG_MAX, do_interrupt);
    if (!bounded_native_timer(timer, 86401)) {
      nout << "huge timeout did not arm a bounded canonical timer" << endl;
      return false;
    }
    {
      std::optional<Watchdog> shorter;
      if constexpr (Flag_Handler)
        shorter.emplace(6000, short_holder, flag);
      else
        shorter.emplace(6000, do_interrupt);
      if (!bounded_native_timer(timer, 61)) {
        nout << "short timeout did not replace the huge timeout's arm" << endl;
        return false;
      }
    }
    if (!bounded_native_timer(timer, 86401)) {
      nout << "short cancellation lost the huge timeout's bounded arm" << endl;
      return false;
    }
  }
  itimerval status = {};
  return getitimer(timer, &status) == 0
    && status.it_value.tv_sec == 0 && status.it_value.tv_usec == 0
    && interrupt == 0 && holder == nullptr && short_holder == nullptr;
}

#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED

/*!
  \brief Check native huge timeout is split without kernel wrap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000877
*/
bool
native_huge_timeout_is_split_without_kernel_wrap() {
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
#if defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
  const int timer = ITIMER_REAL;
#else // !defined(__CYGWIN__) && !defined(__gnu_hurd__) && !defined(PPL_PROFILING)
  const int timer = ITIMER_PROF;
#endif // defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
  return native_huge_timeout<false>(timer) && native_huge_timeout<true>(timer);
#else // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  return true;
#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
}

} // namespace

BEGIN_MAIN
  constexpr bool defer_signal_checks =
    PPL_TEST_THREAD_SANITIZER && PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED;
  if (defer_signal_checks) {
    std::cout << "Skipping the two real watchdog signal-delivery checks under "
                 "ThreadSanitizer.\n";
  }
  else {
    DO_TEST(native_watchdog_interrupts_busy_loop);
  }
  DO_TEST(time_comparisons_and_saturating_arithmetic_match_exact_microseconds);
  if (!defer_signal_checks) {
    DO_TEST(canceled_pending_signal_does_not_expire_replacement);
  }
  DO_TEST(native_huge_timeout_is_split_without_kernel_wrap);
END_MAIN
