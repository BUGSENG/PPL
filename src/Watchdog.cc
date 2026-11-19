/* Watchdog and associated classes' implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Init_internal.hh"
#include "Watchdog_defs.hh"

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK

#include <csignal>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <cerrno>
#include <string>
#include <cstring>
#include <chrono>

#ifdef PPL_TIME_WITH_SYS_TIME
# include <sys/time.h>
# include <ctime>
#else
# ifdef PPL_HAVE_SYS_TIME_H
#  include <sys/time.h>
# else
#  include <ctime>
# endif
#endif

// Cygwin only supports ITIMER_REAL.
// Apparently GNU Hurd also only supports ITIMER_REAL
// (see http://www.cs.unipr.it/pipermail/ppl-devel/2010-March/016072.html).
// Profiling does not work on programs that use the ITIMER_PROF timer.
#if defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
#define THE_TIMER  ITIMER_REAL
#define THE_SIGNAL SIGALRM
#else
#define THE_TIMER  ITIMER_PROF
#define THE_SIGNAL SIGPROF
#endif

using std::cerr;
using std::endl;

namespace PPL = Parma_Polyhedra_Library;

// Pass this to getitimer().
itimerval PPL::Watchdog::current_timer_status;

// Pass this to setitimer().
itimerval PPL::Watchdog::signal_once;

// Elapsed time from time_so_far to the currently armed timeout.
PPL::Implementation::Watchdog::Time PPL::Watchdog::last_time_requested;

// Records the time elapsed since last fresh start.
PPL::Implementation::Watchdog::Time PPL::Watchdog::time_so_far;

// The ordered queue of pending watchdog events.
PPL::Watchdog::WD_Pending_List PPL::Watchdog::pending;

// Whether the alarm clock is running.
volatile bool PPL::Watchdog::alarm_clock_running = false;

// Whether we are changing data which are also changed by the signal handler.
volatile bool PPL::Watchdog::in_critical_section = false;

namespace {

/*!
  \brief Retains the preceding signal action across watchdog class
    initialization and finalization.
  @satisfies PPL-SPEC-000888
  @satisfies PPL-SPEC-000889
*/
struct sigaction previous_signal_action;

// Avoid extreme kernel timer conversions by using bounded checkpoints.
/*!
  \brief Defines the native timer range and exact microsecond scale used to
    split logical deadlines into bounded physical checkpoints.
  @satisfies PPL-SPEC-000874
  @satisfies PPL-SPEC-000877
*/
constexpr long maximum_timer_seconds = static_cast<long>(
  std::chrono::duration_cast<std::chrono::seconds>(std::chrono::days{1}).count());

// timeval stores its subsecond part in microseconds.
//! Microseconds in one second of timeval's fractional part.
/* @satisfies PPL-SPEC-000874
   @satisfies PPL-SPEC-000877 */
constexpr long microseconds_per_second = static_cast<long>(
  std::chrono::duration_cast<std::chrono::microseconds>(
    std::chrono::seconds{1}).count());

/*!
  @satisfies PPL-SPEC-000887
    @satisfies PPL-SPEC-000888 */
void
throw_syscall_error(const char* syscall_name, int error = errno) {
  throw std::runtime_error(std::string(syscall_name) + ": " + strerror(error));
}

/*!
  @satisfies PPL-SPEC-000887 */
template <typename Interval>
bool
valid_timer_interval(const Interval& interval) noexcept {
  if ((interval.tv_sec < 0)
      || (interval.tv_usec < 0) || (interval.tv_usec >= microseconds_per_second)) {
    return false;
  }
  if constexpr (std::numeric_limits<decltype(interval.tv_sec)>::digits
                > std::numeric_limits<long>::digits) {
    return interval.tv_sec <= std::numeric_limits<long>::max();
  }
  return true;
}

/*!
  @satisfies PPL-SPEC-000887 */
void
my_getitimer(int which, struct itimerval* value) {
  if (getitimer(which, value) != 0) {
    throw_syscall_error("getitimer");
  }
  if (!valid_timer_interval(value->it_value)) {
    throw std::runtime_error("getitimer returned an invalid timer interval");
  }
}

/*!
  @satisfies PPL-SPEC-000878
    @satisfies PPL-SPEC-000880 */
void
my_setitimer(int which,
             const struct itimerval* value, struct itimerval* old_value) {
  if (setitimer(which, value, old_value) != 0) {
    throw_syscall_error("setitimer");
  }
}

/*! \brief
  Attempts to arm a bounded physical checkpoint without throwing.

  Require a normalized nonnegative Time under the surrounding timer
  protocol. Cap the requested span at maximum_timer_seconds. On success
  write the actual span to armed_time; on failure return false without
  publishing new bookkeeping.

  @satisfies PPL-SPEC-000880
  @satisfies PPL-SPEC-000886
  @satisfies PPL-SPEC-000877
*/
bool
try_setitimer(const PPL::Implementation::Watchdog::Time& time,
              PPL::Implementation::Watchdog::Time& armed_time) noexcept {
  using PPL::Implementation::Watchdog::Time;
  const bool capped = time.seconds() >= maximum_timer_seconds;
  itimerval timer = {};
  timer.it_value.tv_sec = capped ? maximum_timer_seconds : time.seconds();
  // Time keeps the microsecond component in [0, 1000000).
  assert(time.microseconds() >= 0 && time.microseconds() < 1000000);
  timer.it_value.tv_usec
    = capped ? 0
      : static_cast<decltype(timer.it_value.tv_usec)>(time.microseconds());
  if (setitimer(THE_TIMER, &timer, nullptr) != 0) {
    return false;
  }
  if (capped) {
    armed_time = Time(maximum_timer_seconds, 0L);
  }
  else {
    armed_time = time;
  }
  return true;
}

/*!
  @satisfies PPL-SPEC-000888
    @satisfies PPL-SPEC-000889 */
void
my_sigaction(int signum,
             const struct sigaction* act, struct sigaction* old_action) {
  if (sigaction(signum, act, old_action) != 0) {
    throw_syscall_error("sigaction");
  }
}

/*!
  @satisfies PPL-SPEC-000888
    @satisfies PPL-SPEC-000889
    @satisfies PPL-SPEC-000890 Restores the preceding signal action without changing errno. */
void
restore_previous_signal_action() noexcept {
  const int saved_errno = errno;
  if (sigaction(THE_SIGNAL, &previous_signal_action, nullptr) != 0) {
    std::terminate();
  }
  errno = saved_errno;
}

} // namespace

/*!
  @satisfies PPL-SPEC-000882
    @satisfies PPL-SPEC-000890 Blocks the selected signal and saves the caller mask. */
PPL::Watchdog::Signal_Mask::Signal_Mask()
  : previous_mask{} {
  const int saved_errno = errno;
  sigset_t mask{};
  sigemptyset(&mask);
  sigaddset(&mask, THE_SIGNAL);
  const int error = pthread_sigmask(SIG_BLOCK, &mask, &previous_mask);
  errno = saved_errno;
  if (error != 0) {
    throw_syscall_error("pthread_sigmask", error);
  }
}

/*!
  @satisfies PPL-SPEC-000882
    @satisfies PPL-SPEC-000890 Restores the exact saved mask or terminates. */
PPL::Watchdog::Signal_Mask::~Signal_Mask() noexcept {
  const int saved_errno = errno;
  const int error = pthread_sigmask(SIG_SETMASK, &previous_mask, nullptr);
  errno = saved_errno;
  if (error != 0) {
    std::terminate();
  }
}

void
PPL::Watchdog::get_timer(Implementation::Watchdog::Time& time) {
  // Convert the operating-system timer's remaining interval to the
  // watchdog's normalized time representation.
  using namespace Implementation::Watchdog;
  my_getitimer(THE_TIMER, &current_timer_status);
  time = Time(current_timer_status.it_value.tv_sec,
              static_cast<long>(current_timer_status.it_value.tv_usec));
}

void
PPL::Watchdog::set_timer(const Implementation::Watchdog::Time& time) {
  if ((time.seconds() == 0) && (time.microseconds() == 0)) {
    throw std::runtime_error("PPL internal error");
  }
  if (!try_setitimer(time, last_time_requested)) {
    throw_syscall_error("setitimer");
  }
}

bool
PPL::Watchdog::try_set_timer(const Implementation::Watchdog::Time& time) noexcept {
  return try_setitimer(time, last_time_requested);
}

void
PPL::Watchdog::stop_timer() {
  signal_once.it_value.tv_sec = 0;
  signal_once.it_value.tv_usec = 0;
  my_setitimer(THE_TIMER, &signal_once, nullptr);
}

/*!
  @satisfies PPL-SPEC-000883
    @satisfies PPL-SPEC-000884
    @satisfies PPL-SPEC-000885
    @satisfies PPL-SPEC-000886
    @satisfies PPL-SPEC-000887
    @satisfies PPL-SPEC-000890 Separates stale notifications, protected deferral and due-event dispatch. */
void
PPL::Watchdog::handle_timeout(int) {
  // Replacing a timer does not retract a signal that is already pending.
  // An old notification must not advance a newly armed timer's time base.
  itimerval timer_status;
  const int saved_errno = errno;
  const int result = getitimer(THE_TIMER, &timer_status);
  errno = saved_errno;
  if ((result == 0) && valid_timer_interval(timer_status.it_value)
      && ((timer_status.it_value.tv_sec != 0)
          || (timer_status.it_value.tv_usec != 0))) {
    return;
  }
  if (in_critical_section) {
    reschedule();
  }
  else {
    time_so_far += last_time_requested;
    if (!pending.empty()) {
      WD_Pending_List::iterator i = pending.begin();
      while ((i != pending.end()) && (i->deadline() <= time_so_far)) {
        i->handler().act();
        i->expired_flag() = true;
        i = pending.erase(i);
      }
      if (pending.empty()) {
        alarm_clock_running = false;
      }
      else {
        if (!try_set_timer((*pending.begin()).deadline() - time_so_far)) {
          // Pending watchdogs can no longer be reliably scheduled. Do
          // not construct or throw an exception from the signal handler.
          std::abort();
        }
      }
    }
    else {
      alarm_clock_running = false;
    }
  }
  errno = saved_errno;
}

void
PPL::PPL_handle_timeout(int signum) {
  PPL::Watchdog::handle_timeout(signum);
}

/*!
  @satisfies PPL-SPEC-000876
    @satisfies PPL-SPEC-000877
    @satisfies PPL-SPEC-000878 Maintains logical event deadlines across bounded physical timer changes. */
PPL::Watchdog::WD_Pending_List::iterator
PPL::Watchdog::new_watchdog_event(long csecs,
                                  const WD_Handler& event_handler,
                                  bool& expired_flag) {
  // Store absolute deadlines relative to accumulated elapsed time, while
  // programming the operating-system timer with a relative interval.
  // If reprogramming fails, unlink the newly inserted event before rethrowing.
  using namespace Implementation::Watchdog;
  assert(csecs > 0);
  WD_Pending_List::iterator position;
  const Time deadline(csecs);
  if (!alarm_clock_running) {
    position = pending.insert(deadline, event_handler, expired_flag);
    try {
      set_timer(deadline);
    }
    catch (...) {
      (void) pending.erase(position);
      throw;
    }
    time_so_far = Time(0L);
    alarm_clock_running = true;
  }
  else {
    Time time_to_shoot;
    get_timer(time_to_shoot);
    Time elapsed_time(last_time_requested);
    elapsed_time -= time_to_shoot;
    Time current_time(time_so_far);
    current_time += elapsed_time;
    Time real_deadline(deadline);
    real_deadline += current_time;
    position = pending.insert(real_deadline, event_handler, expired_flag);
    if (deadline < time_to_shoot) {
      try {
        set_timer(deadline);
      }
      catch (...) {
        (void) pending.erase(position);
        throw;
      }
      time_so_far = current_time;
    }
  }
  return position;
}

/*!
  @satisfies PPL-SPEC-000879
    @satisfies PPL-SPEC-000880 Retains prior timer bookkeeping when cancellation cannot change the timer. */
void
PPL::Watchdog::remove_watchdog_event(WD_Pending_List::iterator position) noexcept {
  using namespace Implementation::Watchdog;
  assert(!pending.empty());
  try {
    if (position == pending.begin()) {
      WD_Pending_List::iterator next = position;
      ++next;
      if (next != pending.end()) {
        if (position->deadline() != next->deadline()) {
          Time time_to_shoot;
          get_timer(time_to_shoot);
          Time current_time(time_so_far);
          current_time += last_time_requested - time_to_shoot;
          // An earlier failed cancellation may have retained a timer
          // whose deadline differs from the first pending event.
          Time next_interval(next->deadline() - current_time);
          if (next_interval == Time(0L)) {
            next_interval = reschedule_time;
          }
          set_timer(next_interval);
          time_so_far = current_time;
        }
      }
      else {
        stop_timer();
        alarm_clock_running = false;
      }
    }
  }
  catch (...) {
    // Retain the old timer and its bookkeeping. Its timeout is a
    // checkpoint which will process only events that are actually due.
  }
  (void) pending.erase(position);
}

PPL::Implementation::Watchdog::Time PPL::Watchdog::reschedule_time(1L);

/*!
  @satisfies PPL-SPEC-000888 Installs the one-shot watchdog signal action. */
void
PPL::Watchdog::initialize() {
  // Install the watchdog signal handler and set a zero repeat interval,
  // so each programmed timer fires once rather than periodically.
  signal_once.it_interval.tv_sec = 0;
  signal_once.it_interval.tv_usec = 0;

  sigset_t mask{};
  sigemptyset(&mask);

  struct sigaction s;
  s.sa_handler = &PPL_handle_timeout;
  s.sa_mask = mask;
  s.sa_flags = 0;  // Was SA_ONESHOT: why?

  my_sigaction(THE_SIGNAL, &s, &previous_signal_action);
}

/*!
  @satisfies PPL-SPEC-000889
    @satisfies PPL-SPEC-000890 Stops and disposes of owned notifications before restoring the caller action. */
void
PPL::Watchdog::finalize() {
  const int saved_errno = errno;
  try {
    const Signal_Mask mask;
    assert(pending.empty());
    const itimerval stopped_timer = {};
    if (setitimer(THE_TIMER, &stopped_timer, nullptr) != 0) {
      std::terminate();
    }
    alarm_clock_running = false;

    // Discard an owned notification left pending by a cancelled timer
    // before returning the signal to its preceding handler.
    struct sigaction ignore = {};
    ignore.sa_handler = SIG_IGN;
    sigemptyset(&ignore.sa_mask);
    if (sigaction(THE_SIGNAL, &ignore, nullptr) != 0) {
      std::terminate();
    }
    restore_previous_signal_action();
  }
  catch (...) {
    std::terminate();
  }
  errno = saved_errno;
}

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*!
  @satisfies PPL-SPEC-000888 Restores only the acquired signal action during pre-event initialization rollback. */
void
rollback_watchdog_initialization() noexcept {
  // Failed library setup has not acquired or armed the interval timer.
  restore_previous_signal_action();
}

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
