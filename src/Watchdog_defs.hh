/* Watchdog and associated classes' declaration and inline functions.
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

#ifndef PPL_WATCHDOG_DEFS_HH
#define PPL_WATCHDOG_DEFS_HH 1

#include "Watchdog_types.hh"
#include <memory>
#include "Time_defs.hh"
#include "Handler_types.hh"
#include "Pending_List_defs.hh"
#include <cassert>
#include <csignal>
#include <functional>
#ifdef PPL_THREAD_SAFE
#include <atomic>
#endif // defined(PPL_THREAD_SAFE)

#ifdef PPL_HAVE_SYS_TIME_H
# include <sys/time.h>
#endif

namespace Parma_Polyhedra_Library {

// Set linkage now to declare it friend later.
/*!
  @satisfies PPL-SPEC-000883
    @satisfies PPL-SPEC-000884
    @satisfies PPL-SPEC-000885
    @satisfies PPL-SPEC-000886
    @satisfies PPL-SPEC-000887
    @satisfies PPL-SPEC-000890 Provides the internal signal-entry bridge under the native watchdog protocol. */
extern "C" void PPL_handle_timeout(int signum);

/*!
  @satisfies PPL-SPEC-000876
*/
struct Watchdog_Traits {
  typedef Implementation::Watchdog::Time Threshold;
  /*! \brief
    Orders normalized watchdog times by their nonnegative duration.

    This trait comparison performs no timer operation or event notification.
    The Time value prerequisites apply.
    @satisfies PPL-SPEC-000876
  */
  static bool less_than(const Threshold& a, const Threshold& b) {
    return a < b;
  }
};

/*! \brief
  A watchdog timer.

  When watchdog timers are supported, all constructors require a positive
  number of centiseconds and throw std::invalid_argument if the supplied
  duration is not positive. Otherwise, construction throws std::logic_error.
  Construction can also throw if allocation or a timer system call fails.
  Failed construction releases its handler and does not leave a pending
  watchdog event; existing watchdogs remain usable.

  Each kernel timer request is limited to one day (86400 seconds).
  Longer durations retain their full deadlines and are scheduled through
  intermediate checkpoints; a checkpoint alone does not invoke a handler
  whose deadline has not been reached. This conservative request limit
  avoids extreme platform-specific timer conversions. It does not guarantee
  that every platform accepts such a request, nor remove timer resolution
  and signal-delivery delays.

  A signal left pending by an earlier timer is ignored when the current
  timer can be read and is still armed. A valid remaining interval has
  nonnegative seconds representable by long and nonnegative microseconds,
  with fewer than 1000000 microseconds.
  If that read fails or returns an invalid interval, the signal is processed
  as a timeout; suppression of delayed notifications requires a valid
  timer-state read. This fallback cannot preserve the deadline of a still
  armed replacement timer when the notification is stale.

  Construction throws std::runtime_error if a successful timer-state read
  returns an invalid interval. Cancellation treats such a read like a syscall
  failure, retaining the old timer as a checkpoint for the remaining events.

  The facility reserves its process interval timer and signal: SIGPROF
  (ITIMER_PROF), or SIGALRM (ITIMER_REAL) on Cygwin, GNU Hurd and profiling
  builds. One thread must own all watchdogs and receive this signal; every
  other thread must keep it blocked. This requirement also applies to a
  library configured for thread safety. Callbacks run in signal-handler
  context and must use only async-signal-safe operations. They must not
  throw or construct or destroy watchdogs.

  Construction and cancellation block the selected signal until queue and
  timer updates are complete, restoring the caller's exact signal mask.
  Delivery can be delayed while the operation runs; the relative timer does
  not measure time after a masked one-shot expiration. Exact deadlines
  across arbitrarily prolonged operations are not guaranteed.

  Failure to block the signal throws during construction. Failure to block
  it during cancellation, or to restore the mask, calls std::terminate:
  continuing could access inconsistent state or leave timeouts blocked.

  Failure to rearm the timer from the signal handler calls std::abort:
  pending watchdogs can no longer be reliably scheduled, and reporting the
  error by constructing or throwing a C++ exception is unsafe in this context.
  When timeout dispatch returns, it preserves the interrupted code's errno,
  including when a callback or successful timer call changes it.
*/
/*!
  @satisfies PPL-SPEC-000871
    @satisfies PPL-SPEC-000875
    @satisfies PPL-SPEC-000876
    @satisfies PPL-SPEC-000877
    @satisfies PPL-SPEC-000881 Defines native timer availability, stable event ownership and exclusive signal-context use. */
class Watchdog {
public:
/*!
  @satisfies PPL-SPEC-000872
    @satisfies PPL-SPEC-000874
    @satisfies PPL-SPEC-000878 Registers a borrowed flag binding with duration validation and failed-construction cleanup. */
  template <typename Flag_Base, typename Flag>
  Watchdog(long csecs, const Flag_Base* volatile& holder, Flag& flag);

#ifdef PPL_THREAD_SAFE
  /*! \brief Borrows an atomic holder and compatible flag, without owning either.

    Expiration records a notification in non-TLS handler storage. The next
    ordinary maybe_abandon() checkpoint in the constructing thread attempts
    to install the flag only if the holder is null. No existing request is
    dereferenced, replaced or compared by priority. Among multiple eligible
    atomic watchdogs at one checkpoint, the most recently constructed binding
    is tried first. A checkpoint drains these before deterministic thresholds.

    The holder and flag must remain alive through destruction. Once published,
    the flag must additionally outlive every reader that might use its pointer.
    Construction, ordinary checkpoints and destruction must all run in the
    single thread that owns every watchdog and receives the selected timer
    signal. Every other thread must keep that signal blocked and must not
    own or drain atomic watchdog bindings. Cancellation unregisters the binding
    and can discard an unconsumed notification; it does not clear a published
    request. Cancel first, then clear the holder before releasing its flag.
    No TLS object or borrowed holder is accessed by the signal action. Where
    bool and function-pointer atomics are always lock-free, a shared atomic
    dispatch gate avoids an extra poll at unexpired checkpoints. Otherwise
    an ordinary per-thread hook checks an aggregate pending bit at every
    checkpoint and scans bindings only after notification. Its signal action
    writes only the non-TLS sig_atomic_t bits.
    Both lock-free and non-lock-free borrowed holders are supported because
    publication is ordinary code.

    @satisfies PPL-SPEC-000872
  */
  template <typename Flag_Base, typename Flag>
  Watchdog(long csecs, std::atomic<const Flag_Base*>& holder, Flag& flag);
#endif // defined(PPL_THREAD_SAFE)

  /*! \brief
    Constructor: if not reset, the watchdog will trigger after \p csecs
    centiseconds, invoking handler \p function.

    \param csecs
    The timeout duration in centiseconds.
    \param function
    The callable applied to the selected operands.
  */
/*!
  @satisfies PPL-SPEC-000873
    @satisfies PPL-SPEC-000874
    @satisfies PPL-SPEC-000878 Registers a function binding with duration validation and failed-construction cleanup. */
  Watchdog(long csecs, void (* const function)());

  /*! \brief
    Cancels this watchdog's pending event and releases its handler.

    Cancellation does not throw if a timer system call fails. In that case,
    the previously armed timer is retained as a checkpoint for any remaining
    watchdogs; their handlers are invoked only when their deadlines are due.
  */
/*!
  @satisfies PPL-SPEC-000879
    @satisfies PPL-SPEC-000880
    @satisfies PPL-SPEC-000882 Cancels the owned event and releases its handler under the nonthrowing timer/mask protocol. */
  ~Watchdog() noexcept;

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK

  /*! \brief
    Installs the one-shot watchdog signal action and saves the preceding
    action.

    Require balanced library initialization, no live watchdogs before setup,
    and ownership of the selected signal/timer protocol. Installation
    failure reports its system-call error.
    @satisfies PPL-SPEC-000888
  */
  static void initialize();
  //! Static class finalization.
/*!
  @satisfies PPL-SPEC-000889
    @satisfies PPL-SPEC-000890 Disposes of owned pending signals and restores prior action, mask and errno. */
  static void finalize();

private:
  //! Blocks the timer signal for one queue/timer transaction.
/*!
  @satisfies PPL-SPEC-000882
    @satisfies PPL-SPEC-000890 Protects timer transactions and restores the exact previous signal mask. */
  class Signal_Mask {
  public:
    Signal_Mask();
    ~Signal_Mask() noexcept;

  private:
    sigset_t previous_mask;
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Makes the signal-mask transaction guard uniquely owned through
        its full lifetime.
      @satisfies PPL-SPEC-000882
    */
    #endif
    /* @satisfies PPL-SPEC-000882 */
    Signal_Mask(const Signal_Mask&) = delete;
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Rejects assignment that would duplicate a signal-mask
        transaction guard.
      \return Reference to the updated left operand.
      @satisfies PPL-SPEC-000882
    */
    #endif
    /* @satisfies PPL-SPEC-000882 */
    Signal_Mask& operator=(const Signal_Mask&) = delete;
  };

  //! Whether or not this watchdog has expired.
  bool expired;

  typedef Implementation::Watchdog::Pending_List<Watchdog_Traits>
  WD_Pending_List;

  typedef Implementation::Watchdog::Handler
  WD_Handler;

  std::unique_ptr<const WD_Handler> handler;
  WD_Pending_List::iterator pending_position;

  // Copy construction is not allowed.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Rejects copying of a watchdog whose timer-event registration must
      retain one stable owner.
    @satisfies PPL-SPEC-000875
  */
  #endif
  /* @satisfies PPL-SPEC-000875 */
  Watchdog(const Watchdog&) = delete;
  // Copy assignment is not allowed.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Deletes watchdog assignment so a registered event retains one
      stable timer owner.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000875
  */
  #endif
  /* @satisfies PPL-SPEC-000875 */
  Watchdog& operator=(const Watchdog&) = delete;

  // Pass this to getitimer().
  static itimerval current_timer_status;

  /*! \brief
    Reads and validates the currently armed relative timer duration.

    Report a failed or out-of-range read synchronously; callers choose
    registration rollback or cancellation recovery. The selected
    timer/signal must belong to the active watchdog protocol.
    @satisfies PPL-SPEC-000887
  */
  static void get_timer(Implementation::Watchdog::Time& time);

  // Pass this to setitimer().
  static itimerval signal_once;

  // Elapsed time from time_so_far to the currently armed timeout.
  // Includes earlier timeouts deferred while in a critical section.
  static Implementation::Watchdog::Time last_time_requested;

  /*! \brief
    Arms a nonzero physical interval capped at one day.

    Retain the full logical deadline separately. Publish the actual armed
    span only after successful setitimer; zero requests and system-call
    failures throw synchronously.

    @satisfies PPL-SPEC-000878
    @satisfies PPL-SPEC-000880
    @satisfies PPL-SPEC-000877
  */
  static void set_timer(const Implementation::Watchdog::Time& time);

  //! Attempts to arm a nonzero timer, publishing its span only on success.
/*!
  @satisfies PPL-SPEC-000877
    @satisfies PPL-SPEC-000886 Attempts a bounded arm without constructing an exception. */
  static bool
  try_set_timer(const Implementation::Watchdog::Time& time) noexcept;

  /*! \brief
    Disarms the owned timer through the synchronous cancellation path.

    Set the one-shot value to zero and report system-call failure. The
    caller retains or updates logical bookkeeping according to cancellation
    recovery.

    @satisfies PPL-SPEC-000880
    @satisfies PPL-SPEC-000879
  */
  static void stop_timer();

  //! Quick reschedule to avoid race conditions.
/*!
  @satisfies PPL-SPEC-000885
    @satisfies PPL-SPEC-000886 Defers a timeout without losing the consumed span. */
  static void reschedule();

  // Used by the above.
  static Implementation::Watchdog::Time reschedule_time;

  // Records the time elapsed since last fresh start.
  static Implementation::Watchdog::Time time_so_far;

  //! The ordered queue of pending watchdog events.
  static WD_Pending_List pending;

  //! The actual signal handler.
/*!
  @satisfies PPL-SPEC-000883
    @satisfies PPL-SPEC-000884
    @satisfies PPL-SPEC-000885
    @satisfies PPL-SPEC-000886
    @satisfies PPL-SPEC-000887
    @satisfies PPL-SPEC-000890 Processes stale, due and deferred notifications while preserving errno on return. */
  static void handle_timeout(int);

  /*! \brief
    Registers a logical deadline and arms an earlier physical checkpoint if
    needed.

    Require a positive centisecond duration and the enclosing protected
    timer transaction. Account for elapsed time against the last actual
    armed span. If arming fails, erase the newly inserted event while
    preserving earlier events; publish the time base only after success.

    @satisfies PPL-SPEC-000877
    @satisfies PPL-SPEC-000878
    @satisfies PPL-SPEC-000876
  */
  static WD_Pending_List::iterator
  new_watchdog_event(long csecs,
                     const WD_Handler& event_handler,
                     bool& expired_flag);

  /*! \brief
    Cancels the selected event without throwing or notifying it.

    Reschedule the next deadline or stop an empty queue when possible. If a
    timer read/change fails, erase only this event and retain the previous
    timer/bookkeeping as a checkpoint for remaining events.

    @satisfies PPL-SPEC-000880
    @satisfies PPL-SPEC-000879
  */
  void remove_watchdog_event(WD_Pending_List::iterator position) noexcept;

  //! Whether the alarm clock is running.
  static volatile bool alarm_clock_running;

  //! Whether we are changing data that is also changed by the signal handler.
  static volatile bool in_critical_section;

  friend void PPL_handle_timeout(int signum);

#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
};

} // namespace Parma_Polyhedra_Library

#include "Watchdog_inlines.hh"

#endif // !defined(PPL_WATCHDOG_DEFS_HH)

