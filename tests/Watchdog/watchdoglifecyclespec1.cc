/* Controlled watchdog lifecycle and finalization contracts.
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
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
volatile std::sig_atomic_t previous_calls = 0;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
volatile std::sig_atomic_t watchdog_calls = 0;
/* @verifies PPL-SPEC-000876
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000881
   @verifies PPL-SPEC-000883
   @verifies PPL-SPEC-000884
   @verifies PPL-SPEC-000888
   @verifies PPL-SPEC-000889
   @verifies PPL-SPEC-000890 */
volatile std::sig_atomic_t replacement_calls = 0;

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
  @verifies PPL-SPEC-000890
*/
void
preceding_handler(int) {
  previous_calls = 1;
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000889
  @verifies PPL-SPEC-000890
*/
void
watchdog_handler() {
  watchdog_calls = 1;
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000890
*/
void
replacement_handler() {
  replacement_calls = 1;
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
  @verifies PPL-SPEC-000890
*/
bool
check(bool value, const char* description) {
  if (!value) {
    std::cerr << description << '\n';
  }
  return value;
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
  @verifies PPL-SPEC-000890
*/
void
prepare(bool blocked) {
  Timer::before_restore_mask = nullptr;
  Timer::value = {};
  Timer::signal_action = {};
  Timer::signal_action.sa_handler = preceding_handler;
  Timer::signal_action.sa_flags = SA_RESTART;
  sigemptyset(&Timer::signal_action.sa_mask);
  sigaddset(&Timer::signal_action.sa_mask, SIGUSR2);
  Timer::handler = preceding_handler;
  Timer::signum = THE_SIGNAL;
  Timer::fail_get = Timer::fail_set = Timer::queued_signal =
    Timer::in_handler = false;
  Timer::clobber_get_errno = Timer::clobber_set_errno =
    Timer::clobber_action_errno = false;
  Timer::expire_after_set = Timer::deliver_after_get =
    Timer::deliver_before_block = false;
  Timer::fail_block = Timer::fail_restore = false;
  Timer::malformed_get = Timer::Malformed_Get::none;
  Timer::fail_action_at = 0;
  Timer::now = 0;
  sigemptyset(&Timer::blocked_signals);
  sigaddset(&Timer::blocked_signals, SIGUSR1);
  if (blocked) {
    sigaddset(&Timer::blocked_signals, THE_SIGNAL);
  }
  previous_calls = 0;
  watchdog_calls = 0;
  replacement_calls = 0;
}

/*!
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
  @verifies PPL-SPEC-000890
*/
bool
previous_action() {
  return Timer::handler == preceding_handler &&
         Timer::signal_action.sa_handler == preceding_handler &&
         Timer::signal_action.sa_flags == SA_RESTART &&
         sigismember(&Timer::signal_action.sa_mask, SIGUSR2) == 1;
}

/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000882
*/
long expected_handler_release_allocations = 0;
/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000882
*/
unsigned release_observations = 0;
/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000882
*/
bool handler_released_under_mask = false;

/*!
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000882
*/
void
observe_handler_release() {
  ++release_observations;
  handler_released_under_mask = Timer::blocked(THE_SIGNAL) &&
    Timer::allocation_balance_matches(expected_handler_release_allocations);
}

/*! @verifies PPL-SPEC-000879
    @verifies PPL-SPEC-000882 Checks that handler deletion precedes restoring
   the caller's signal mask for both canceled and expired owners.
*/
bool
handler_cleanup_precedes_signal_mask_restoration() {
  for (bool initially_blocked : {false, true}) {
    for (bool expire : {false, true}) {
      prepare(initially_blocked);
      Watchdog::initialize();
      std::optional<Watchdog> owner;
      owner.emplace(10, watchdog_handler);
      if (expire) {
        // Dispatch even for an initially blocked caller, then restore its mask.
        sigdelset(&Timer::blocked_signals, THE_SIGNAL);
        Timer::fire();
        if (initially_blocked) {
          sigaddset(&Timer::blocked_signals, THE_SIGNAL);
        }
      }
      expected_handler_release_allocations = Timer::allocations() - 1;
      release_observations = 0;
      handler_released_under_mask = false;
      Timer::before_restore_mask = observe_handler_release;
      owner.reset();
      Timer::before_restore_mask = nullptr;
      const bool released = release_observations == 1 &&
        handler_released_under_mask &&
        Timer::blocked(THE_SIGNAL) == initially_blocked &&
        Timer::blocked(SIGUSR1) && watchdog_calls == (expire ? 1 : 0);
      Watchdog::finalize();
      if (!check(released, "handler destruction escaped the cancellation mask")) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000888 Checks one-shot setup, saved preceding action
 * and recoverable action-installation failure with a successful retry.
 */
bool
initialization_failure_preserves_preceding_resources() {
  prepare(true);
  Timer::value.it_value.tv_sec = 3600;
  Timer::queued_signal = true;
  const unsigned actions = Timer::action_calls;
  Timer::fail_action_at = actions + 1;
  bool caught = false;
  try {
    Watchdog::initialize();
  } catch (const std::runtime_error&) {
    caught = true;
  }
  if (!check(caught && previous_action() && Timer::queued_signal &&
               Timer::remaining(360000) && Timer::blocked(THE_SIGNAL) &&
               Timer::blocked(SIGUSR1),
             "failed action installation changed preceding state")) {
    return false;
  }
  Timer::fail_action_at = 0;
  Watchdog::initialize();
  if (!check(Timer::handler == &Watchdog_Test_Library::PPL_handle_timeout &&
               Timer::signal_action.sa_flags == 0 &&
               sigismember(&Timer::signal_action.sa_mask, SIGUSR1) == 0 &&
               sigismember(&Timer::signal_action.sa_mask, SIGUSR2) == 0,
             "initialization did not install one-shot signal action")) {
    return false;
  }
  // Rollback applies before acquiring an event or altering the existing
  // timer.
  Watchdog_Test_Library::Implementation::rollback_watchdog_initialization();
  return check(
    previous_action() && Timer::queued_signal && Timer::remaining(360000),
    "retry/rollback lost the preceding timer or queued notification");
}

/*! @verifies PPL-SPEC-000888
    @verifies PPL-SPEC-000890 Checks pre-event initialization rollback
   preserves the prior timer, pending signal, mask and errno.
*/
bool
pre_event_rollback_restores_only_acquired_signal_action() {
  for (bool blocked : {false, true}) {
    prepare(blocked);
    Timer::value.it_value.tv_sec = 3600;
    Timer::queued_signal = true;
    Watchdog::initialize();
    Timer::clobber_action_errno = true;
    errno = EDOM;
    Watchdog_Test_Library::Implementation::rollback_watchdog_initialization();
    if (!check(errno == EDOM && previous_action() && Timer::queued_signal &&
                 Timer::remaining(360000) &&
                 Timer::blocked(THE_SIGNAL) == blocked &&
                 Timer::blocked(SIGUSR1),
               "rollback changed an unacquired resource")) {
      return false;
    }
    Timer::clobber_action_errno = false;
    sigdelset(&Timer::blocked_signals, THE_SIGNAL);
    Timer::deliver();
    if (!check(previous_calls == 1 && !watchdog_calls &&
                 !Timer::queued_signal,
               "rollback consumed a caller-owned queued signal")) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000879
    @verifies PPL-SPEC-000881
    @verifies PPL-SPEC-000889
    @verifies PPL-SPEC-000890 Checks finalization stops the owned timer,
   discards a canceled notification, restores prior action/mask and preserves
   errno.
*/
bool
finalization_discards_only_the_owned_pending_notification() {
  for (bool originally_blocked : {false, true}) {
    prepare(originally_blocked);
    Watchdog::initialize();
    sigaddset(&Timer::blocked_signals, THE_SIGNAL);
    {
      Watchdog timer(10, watchdog_handler);
      Timer::expire();
      if (!check(Timer::queued_signal && !watchdog_calls,
                 "blocked timer signal was not retained")) {
        return false;
      }
    }
    if (!check(Timer::queued_signal && Timer::remaining(0),
               "cancellation lost the pending-signal control")) {
      return false;
    }
    if (!originally_blocked) {
      sigdelset(&Timer::blocked_signals, THE_SIGNAL);
    }
    Timer::clobber_set_errno = Timer::clobber_action_errno = true;
    errno = EDOM;
    Watchdog::finalize();
    if (
      !check(
        errno == EDOM && previous_action() && !Timer::queued_signal &&
          Timer::remaining(0) && Timer::value.it_interval.tv_sec == 0 &&
          Timer::value.it_interval.tv_usec == 0 &&
          Timer::blocked(THE_SIGNAL) == originally_blocked &&
          Timer::blocked(SIGUSR1) && !watchdog_calls && !previous_calls,
        "finalization changed the mask/action/errno or leaked notification")) {
      return false;
    }
    Timer::clobber_action_errno = false;
    sigdelset(&Timer::blocked_signals, THE_SIGNAL);
    Timer::deliver();
    if (watchdog_calls || previous_calls) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000876
    @verifies PPL-SPEC-000877
    @verifies PPL-SPEC-000879
    @verifies PPL-SPEC-000883
    @verifies PPL-SPEC-000884
    @verifies PPL-SPEC-000890 Checks one-shot physical intervals, a
   whole-second stale notification and destruction of an expired owner after
   its pending node has been reused.
*/
bool
expired_owner_preserves_reused_node_and_whole_second_timer() {
  prepare(false);
  Watchdog::initialize();
  std::optional<Watchdog> expired;
  expired.emplace(100, watchdog_handler);
  if (!check(Timer::remaining(100) && Timer::value.it_interval.tv_sec == 0 &&
               Timer::value.it_interval.tv_usec == 0,
             "first armed timer was not one-shot")) {
    return false;
  }
  Timer::fire();
  if (!check(watchdog_calls == 1 && Timer::remaining(0),
             "first event did not expire")) {
    return false;
  }
  {
    Watchdog replacement(200, replacement_handler);
    if (!check(Timer::remaining(200) &&
                 Timer::value.it_interval.tv_sec == 0 &&
                 Timer::value.it_interval.tv_usec == 0,
               "replacement timer was not one-shot")) {
      return false;
    }
    // A notification from a preceding generation can remain queued at rearm.
    Timer::queued_signal = true;
    Timer::clobber_get_errno = true;
    errno = EDOM;
    Timer::deliver();
    if (
      !check(
        errno == EDOM && !Timer::clobber_get_errno && !Timer::queued_signal &&
          Timer::remaining(200) && replacement_calls == 0,
        "whole-second stale delivery changed the replacement timer or errno")) {
      return false;
    }
    expired.reset();
    if (!check(Timer::remaining(200) && replacement_calls == 0,
               "expired owner cancellation changed a reused pending node")) {
      return false;
    }
    Timer::fire();
    if (!check(replacement_calls == 1 && watchdog_calls == 1 &&
                 Timer::remaining(0),
               "expired owner destruction lost the replacement event")) {
      return false;
    }
  }
  Watchdog::finalize();
  return check(previous_action() && !Timer::queued_signal,
               "reused-node lifecycle did not restore the preceding action");
}

/*!
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000889
*/
enum class Fatal {
  block,
  stop,
  discard_action,
  previous_action,
  restore_mask
};

/*!
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000889
*/
bool
fatal_finalization(Fatal kind) {
  std::cout.flush();
  std::cerr.flush();
  const pid_t child = fork();
  if (child < 0) {
    return false;
  }
  if (child == 0) {
    std::set_terminate([]() {
      _exit(77);
    });
    prepare(false);
    Watchdog::initialize();
    if (kind == Fatal::block) {
      Timer::fail_block = true;
    } else if (kind == Fatal::stop) {
      Timer::fail_set = true;
    } else if (kind == Fatal::discard_action) {
      Timer::fail_action_at = Timer::action_calls + 1;
    } else if (kind == Fatal::previous_action) {
      Timer::fail_action_at = Timer::action_calls + 2;
    } else {
      Timer::fail_restore = true;
    }
    try {
      Watchdog::finalize();
    } catch (...) {
      _exit(89);
    }
    _exit(90);
  }
  int status = 0;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited < 0 && errno == EINTR);
  return waited == child && WIFEXITED(status) && WEXITSTATUS(status) == 77;
}

/*! @verifies PPL-SPEC-000882
    @verifies PPL-SPEC-000889 Checks each fatal finalization step in an
   isolated process and distinguishes terminate from exceptions or silent
   return.
*/
bool
finalization_failures_invoke_terminate() {
  for (Fatal kind : {Fatal::block, Fatal::stop, Fatal::discard_action,
                     Fatal::previous_action, Fatal::restore_mask}) {
    if (!check(fatal_finalization(kind),
               "failed finalization did not invoke terminate")) {
      return false;
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the watchdoglifecyclespec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000876
  @verifies PPL-SPEC-000877
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
  @verifies PPL-SPEC-000882
  @verifies PPL-SPEC-000883
  @verifies PPL-SPEC-000884
  @verifies PPL-SPEC-000888
  @verifies PPL-SPEC-000889
  @verifies PPL-SPEC-000890
*/
int
main() {
  if (!Timer::observes_allocations) {
    std::cout << "Skipping the handler allocation balance check under "
                 "sanitizer instrumentation.\n";
  }
  struct Test {
    const char* name;
    bool (*run)();
  };

  const Test tests[] = {
    {"handler_cleanup_precedes_signal_mask_restoration",
     handler_cleanup_precedes_signal_mask_restoration},
    {"initialization_failure_preserves_preceding_resources",
     initialization_failure_preserves_preceding_resources},
    {"pre_event_rollback_restores_only_acquired_signal_action",
     pre_event_rollback_restores_only_acquired_signal_action},
    {"finalization_discards_only_the_owned_pending_notification",
     finalization_discards_only_the_owned_pending_notification},
    {"finalization_failures_invoke_terminate",
     finalization_failures_invoke_terminate},
    {"expired_owner_preserves_reused_node_and_whole_second_timer",
     expired_owner_preserves_reused_node_and_whole_second_timer}};
  for (const Test& t : tests) {
    if (!t.run()) {
      std::cerr << t.name << " failed\n";
      return 1;
    }
  }
  return 0;
}
#else
int
main() {
  return 77;
}
#endif
