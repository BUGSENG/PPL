/* Atomic timeout publication and checkpoint dispatch contracts.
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
#include "Handler_defs.hh"
#include <array>
#include <atomic>
#include <csignal>
#include <ctime>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>
#include "make_threadable.hh"

#ifdef PPL_THREAD_SAFE
namespace {

namespace W = Parma_Polyhedra_Library::Implementation::Watchdog;

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
struct Request : Throwable {
  unsigned& calls;

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  explicit Request(unsigned& n) : calls(n) {
  }

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  void
  throw_me() const override {
    ++calls;
  }
};

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
struct Other_Request : Throwable {
  unsigned& calls;

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  explicit Other_Request(unsigned& n) : calls(n) {
  }

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  void
  throw_me() const override {
    ++calls;
  }
};

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
using Binding = W::Handler_Atomic_Timeout_Flag<Throwable>;
/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
using Traits = Weightwatch_Traits;
/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
using Hook = W::Checkpoint_Hook;

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
bool
notification_idle() {
  return Traits::check_function == nullptr && Hook::load() == nullptr;
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
bool
unexpired_poll_matches_configuration() {
  if constexpr (Hook::use_fast_path) {
    return Hook::load() == nullptr;
  } else {
    return Hook::load() != nullptr;
  }
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
bool
worker_notification_state() {
  if constexpr (Hook::use_fast_path) {
    return Hook::load() != nullptr;
  } else {
    return Hook::load() == nullptr;
  }
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
unsigned hook_calls = 0;

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
struct State {
  const Throwable* saved = abandon_expensive_computations;
  Traits::Threshold saved_weight = Traits::weight;
  void (*saved_hook)() = Traits::check_function;
  unsigned saved_hook_calls = hook_calls;

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  State() {
    Traits::weight = 0;
    Traits::check_function = nullptr;
    abandon_expensive_computations = nullptr;
  }

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  ~State() {
    Traits::weight = saved_weight;
    Traits::check_function = saved_hook;
    abandon_expensive_computations = saved;
    hook_calls = saved_hook_calls;
  }

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  State(const State&) = delete;
  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  State&
  operator=(const State&) = delete;
};

/*! @verifies PPL-SPEC-000872 Deferred publication and persistent borrowed
 * requests. */
bool
deferred_notification_publishes_only_at_normal_checkpoint() {
  unsigned calls = 0;
  Request flag(calls);
  State state;
  {
    const std::unique_ptr<Binding> binding(
      new Binding(abandon_expensive_computations, flag));
    binding->act();
    if (abandon_expensive_computations != nullptr || calls) {
      return false;
    }
    maybe_abandon();
    if (abandon_expensive_computations != &flag || calls != 1) {
      return false;
    }
    maybe_abandon();
    if (calls != 2) {
      return false;
    }
  }
  // Cancellation does not withdraw an already installed borrowed request.
  const bool result = abandon_expensive_computations == &flag;
  abandon_expensive_computations = nullptr;
  return result && notification_idle();
}

/*! @verifies PPL-SPEC-000872 Preserves heterogeneous prior requests without
 * querying them. */
bool
heterogeneous_existing_request_wins_without_priority_queries() {
  unsigned first_calls = 0, second_calls = 0;
  Request timeout(first_calls);
  Other_Request existing(second_calls);
  State state;
  {
    const std::unique_ptr<Binding> binding(
      new Binding(abandon_expensive_computations, timeout));
    abandon_expensive_computations = &existing;
    binding->act();
    maybe_abandon();
    if (abandon_expensive_computations != &existing || first_calls ||
        second_calls != 1) {
      return false;
    }
  }
  abandon_expensive_computations = nullptr;
  return notification_idle();
}

/*! @verifies PPL-SPEC-000872 Cancellation discards only unpublished
 * notifications. */
bool
cancellation_discards_unconsumed_notification_and_unlinks_any_order() {
  unsigned a = 0, b = 0;
  Request first(a), second(b);
  State state;
  std::unique_ptr<Binding> older(
    new Binding(abandon_expensive_computations, first));
  std::unique_ptr<Binding> newer(
    new Binding(abandon_expensive_computations, second));
  older->act();
  newer->act();
  older.reset();
  newer.reset();
  if (!notification_idle()) {
    return false;
  }
  maybe_abandon();
  return !abandon_expensive_computations && !a && !b;
}

/*! @verifies PPL-SPEC-000872 Newest due binding wins the null-only
 * publication attempt. */
bool
newest_due_binding_is_tried_first_and_other_requests_remain_borrowed() {
  unsigned a = 0, b = 0;
  Request first(a), second(b);
  State state;
  {
    const std::unique_ptr<Binding> older(
      new Binding(abandon_expensive_computations, first));
    const std::unique_ptr<Binding> newer(
      new Binding(abandon_expensive_computations, second));
    older->act();
    newer->act();
    maybe_abandon();
    if (abandon_expensive_computations != &second || a || b != 1) {
      return false;
    }
  }
  abandon_expensive_computations = nullptr;
  return notification_idle();
}

/*! @verifies PPL-SPEC-000852 Atomic deterministic publication preserves prior
 * requests. */
bool
atomic_threshold_expiry_is_synchronous_and_preserves_other_dynamic_types() {
  unsigned a = 0, b = 0;
  Request flag(a);
  Other_Request existing(b);
  State state;
  for (bool occupied : {false, true}) {
    Traits::weight = 0;
    abandon_expensive_computations =
      occupied ? static_cast<const Throwable*>(&existing) : nullptr;
    {
      Threshold_Watcher<Traits> watcher(1, abandon_expensive_computations,
                                        flag);
      Traits::weight = 2;
      maybe_abandon();
      const Throwable* expected =
        occupied ? static_cast<const Throwable*>(&existing) : &flag;
      if (abandon_expensive_computations != expected) {
        return false;
      }
    }
    abandon_expensive_computations = nullptr;
  }
  return a == 1 && b == 1 && Traits::check_function == nullptr;
}

/*! @verifies PPL-SPEC-000872 Failed construction restores the checkpoint
 * state.
 */
bool
failed_wall_constructor_restores_notification_hook() {
  unsigned calls = 0;
  Request flag(calls);
  State state;
  bool caught = false;
  try {
    Watchdog invalid(0, abandon_expensive_computations, flag);
  }
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  catch (const std::invalid_argument&) {
    caught = true;
  }
#else  // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  catch (const std::logic_error&) {
    caught = true;
  }
#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  return caught && !abandon_expensive_computations && !calls &&
         notification_idle();
}

#if defined(SIGUSR1)
/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
volatile std::sig_atomic_t signal_calls = 0;
/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
W::Handler* signal_target = nullptr;

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
void
notification_signal(int) {
  signal_target->act();
  signal_calls = 1;
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
struct Signal_State {
  using Function = void (*)(int);
  Function previous;
  W::Handler* saved_target = signal_target;
  std::sig_atomic_t saved_calls = signal_calls;

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  explicit Signal_State(W::Handler* target)
    : previous(std::signal(SIGUSR1, notification_signal)) {
    signal_target = target;
    signal_calls = 0;
  }

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  ~Signal_State() {
    if (previous != SIG_ERR) {
      std::signal(SIGUSR1, previous);
    }
    signal_target = saved_target;
    signal_calls = saved_calls;
  }

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  bool
  valid() const {
    return previous != SIG_ERR;
  }
};

/*! @verifies PPL-SPEC-000881 Signal action records notification without
 * accessing TLS. */
bool
signal_action_notifies_without_touching_tls_holder_or_flag() {
  unsigned calls = 0;
  Request flag(calls);
  State state;
  {
    const std::unique_ptr<Binding> binding(
      new Binding(abandon_expensive_computations, flag));
    Signal_State signal(binding.get());
    if (!signal.valid()) {
      return false;
    }
    const int result = std::raise(SIGUSR1);
    if (result || signal_calls != 1 || abandon_expensive_computations ||
        calls) {
      return false;
    }
    maybe_abandon();
    if (abandon_expensive_computations != &flag || calls != 1) {
      return false;
    }
  }
  abandon_expensive_computations = nullptr;
  return notification_idle();
}

#else  // !defined(SIGUSR1)
bool
signal_action_notifies_without_touching_tls_holder_or_flag() {
  nout << "SIGUSR1 is unavailable: signal-action control skipped.\n";
  return true;
}
#endif // defined(SIGUSR1)

/*! @verifies PPL-SPEC-000881 Only the watchdog owner consumes its
 * notifications. */
bool
pending_owner_notifications_do_not_cross_into_another_thread() {
  unsigned owner_calls = 0;
  Request flag(owner_calls);
  State state;
  bool worker_ok = false;
  {
    const std::unique_ptr<Binding> binding(
      new Binding(abandon_expensive_computations, flag));
    binding->act();
    std::thread worker(make_threadable([&] {
      worker_ok = worker_notification_state() &&
                  abandon_expensive_computations == nullptr;
      maybe_abandon();
      worker_ok = worker_ok && abandon_expensive_computations == nullptr &&
                  worker_notification_state();
    }));
    worker.join();
    if (!worker_ok || owner_calls || abandon_expensive_computations) {
      return false;
    }
    maybe_abandon();
    if (owner_calls != 1 || abandon_expensive_computations != &flag) {
      return false;
    }
  }
  abandon_expensive_computations = nullptr;
  return notification_idle();
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
struct Hook_Failure {};

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
void
ordinary_hook() {
  ++hook_calls;
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
void
throwing_hook() {
  ++hook_calls;
  throw Hook_Failure{};
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
void
self_clearing_hook() {
  ++hook_calls;
  Traits::check_function = nullptr;
}

/*! @verifies PPL-SPEC-000863 Local hook snapshots and owner restore preserve
 * dispatch. */
bool
proxy_snapshots_and_live_hooks_are_owner_local() {
  State state;
  hook_calls = 0;
  if (!notification_idle()) {
    return false;
  }
  auto null_snapshot = Traits::check_function;
  null_snapshot = ordinary_hook;
  if (!notification_idle() || Traits::check_function != nullptr) {
    return false;
  }
  Traits::check_function = ordinary_hook;
  auto saved = Traits::check_function;
  saved = nullptr;
  if (notification_idle() || Traits::check_function != ordinary_hook) {
    return false;
  }
  saved = ordinary_hook;
  Traits::check_function = nullptr;
  if (!notification_idle()) {
    return false;
  }
  auto restore = saved;
  Traits::check_function = restore;
  if (notification_idle() || Traits::check_function != ordinary_hook) {
    return false;
  }
  maybe_abandon();
  if (hook_calls != 1 || notification_idle()) {
    return false;
  }
  Traits::check_function = nullptr;
  return notification_idle();
}

/*! @verifies PPL-SPEC-000863 Throwing callbacks remain installed for
 * subsequent checkpoints. */
bool
throwing_hook_remains_ready_until_explicitly_removed() {
  State state;
  hook_calls = 0;
  Traits::check_function = throwing_hook;
  for (unsigned i = 0; i != 2; ++i) {
    bool caught = false;
    try {
      maybe_abandon();
    } catch (const Hook_Failure&) {
      caught = true;
    }
    if (!caught || hook_calls != i + 1 || notification_idle() ||
        Traits::check_function != throwing_hook) {
      return false;
    }
  }
  Traits::check_function = nullptr;
  return notification_idle();
}

/*! @verifies PPL-SPEC-000863 Callback self-removal is observed by the next
 * checkpoint. */
bool
self_clearing_hook_resets_gate_after_one_call() {
  State state;
  hook_calls = 0;
  Traits::check_function = self_clearing_hook;
  if (notification_idle()) {
    return false;
  }
  maybe_abandon();
  if (hook_calls != 1 || Traits::check_function != nullptr ||
      !notification_idle()) {
    return false;
  }
  maybe_abandon();
  return hook_calls == 1 && notification_idle();
}

/*! @verifies PPL-SPEC-000863 Hook replacement and nonowner callbacks preserve
 * pending timeouts. */
bool
null_hook_refresh_and_worker_preserve_pending_owner_notification() {
  unsigned calls = 0;
  Request flag(calls);
  State state;
  bool worker_ok = false;
  hook_calls = 0;
  {
    const std::unique_ptr<Binding> binding(
      new Binding(abandon_expensive_computations, flag));
    if (!unexpired_poll_matches_configuration()) {
      return false;
    }
    binding->act();
    if (notification_idle()) {
      return false;
    }
    Traits::check_function = nullptr;
    if (notification_idle()) {
      return false;
    }
    Traits::check_function = ordinary_hook;
    std::thread worker(make_threadable([&] {
      worker_ok = worker_notification_state() &&
                  abandon_expensive_computations == nullptr;
      maybe_abandon();
      worker_ok = worker_ok && hook_calls == 0 && worker_notification_state();
      // The worker changes only its own deterministic hook. It must not
      // clear the owner's hook or its pending wall notification.
      Traits::check_function = nullptr;
      maybe_abandon();
      worker_ok = worker_ok && worker_notification_state() &&
                  abandon_expensive_computations == nullptr;
    }));
    worker.join();
    if (!worker_ok || calls || hook_calls || abandon_expensive_computations ||
        notification_idle() || Traits::check_function != ordinary_hook) {
      return false;
    }
    maybe_abandon();
    if (calls != 1 || hook_calls != 1
        || abandon_expensive_computations != &flag ||
        !unexpired_poll_matches_configuration()) {
      return false;
    }
  }
  abandon_expensive_computations = nullptr;
  Traits::check_function = nullptr;
  return notification_idle();
}

#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
volatile std::sig_atomic_t real_wall_seen = 0;

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
void
observe_wall_signal() {
  real_wall_seen = 1;
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000872 */
struct Wall_Observation {
  std::sig_atomic_t saved = real_wall_seen;

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  Wall_Observation() {
    real_wall_seen = 0;
  }

  /*! @verifies PPL-SPEC-000863
      @verifies PPL-SPEC-000872 */
  ~Wall_Observation() {
    real_wall_seen = saved;
  }
};
#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED

/*! @verifies PPL-SPEC-000872 Wall notifications publish before due
 * deterministic thresholds. */
bool
wall_notification_precedes_real_threshold_on_the_same_holder() {
  unsigned wall_calls = 0, threshold_calls = 0;
  Request wall_flag(wall_calls), threshold_flag(threshold_calls);
  State state;
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  {
    Wall_Observation observation;
    Watchdog wall(1, abandon_expensive_computations, wall_flag);
    // The later/equal observer cannot finish dispatch before the earlier wall
    // binding has also been notified. Neither callback accesses a TLS holder.
    Watchdog observer(1, observe_wall_signal);
    Threshold_Watcher<Traits> threshold(1, abandon_expensive_computations,
                                        threshold_flag);
    const std::clock_t started = std::clock();
    if (started == std::clock_t(-1)) {
      return false;
    }
    while (!real_wall_seen) {
      const std::clock_t now = std::clock();
      if (now == std::clock_t(-1) || now - started > 2 * CLOCKS_PER_SEC) {
        return false;
      }
    }
    if (abandon_expensive_computations || wall_calls || threshold_calls) {
      return false;
    }
    Traits::weight = 2;
    maybe_abandon();
    if (abandon_expensive_computations != &wall_flag || wall_calls != 1 ||
        threshold_calls || Traits::check_function != nullptr ||
        !unexpired_poll_matches_configuration()) {
      return false;
    }
  }
  abandon_expensive_computations = nullptr;
#else  // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  nout << "Watchdog timers are unavailable: wall/threshold order skipped.\n";
#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  return notification_idle() && Traits::check_function == nullptr;
}

/*! @verifies PPL-SPEC-000872 Interior unlink preserves other notifications;
 * final unlink cleans up. */
bool
interior_and_last_cancellation_preserve_then_clear_readiness() {
  unsigned a = 0, b = 0, c = 0;
  Request first(a), middle(b), last(c);
  State state;
  std::unique_ptr<Binding> oldest(
    new Binding(abandon_expensive_computations, first));
  std::unique_ptr<Binding> interior(
    new Binding(abandon_expensive_computations, middle));
  std::unique_ptr<Binding> newest(
    new Binding(abandon_expensive_computations, last));
  if (!unexpired_poll_matches_configuration()) {
    return false;
  }
  oldest->act();
  interior->act();
  newest->act();
  interior.reset();
  if (notification_idle()) {
    return false;
  }
  maybe_abandon();
  if (abandon_expensive_computations != &last || a || b || c != 1 ||
      !unexpired_poll_matches_configuration()) {
    return false;
  }
  abandon_expensive_computations = nullptr;
  oldest->act();
  newest.reset();
  if (notification_idle()) {
    return false;
  }
  oldest.reset();
  if (!notification_idle()) {
    return false;
  }
  maybe_abandon();
  return !abandon_expensive_computations && !a && !b && c == 1 &&
         notification_idle();
}

/*! @verifies PPL-SPEC-000872 Unexpired watchdogs retain the selected
 * checkpoint protocol. */
bool
unexpired_watchdogs_select_configured_checkpoint_path() {
  unsigned calls = 0;
  Request flag(calls);
  State state;
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  for (unsigned count : {1U, 8U}) {
    {
      std::array<std::optional<Watchdog>, 8> timers;
      for (unsigned i = 0; i != count; ++i) {
        timers[i].emplace(6000000, abandon_expensive_computations, flag);
      }
      if (!unexpired_poll_matches_configuration()) {
        return false;
      }
      for (unsigned i = 0; i != 8; ++i) {
        maybe_abandon();
        if (!unexpired_poll_matches_configuration() ||
            abandon_expensive_computations || calls) {
          return false;
        }
      }
      for (unsigned i = 0; i != count; ++i) {
        timers[i].reset();
      }
      if (!notification_idle()) {
        return false;
      }
    }
    if (!notification_idle()) {
      return false;
    }
  }
#else  // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  nout
    << "Watchdog timers are unavailable: unexpired-timer polling skipped.\n";
#endif // PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  return !calls && !abandon_expensive_computations && notification_idle();
}
} // namespace
#endif // defined(PPL_THREAD_SAFE)

#ifndef PPL_THREAD_SAFE
/*!
  @satisfies PPL-SPEC-001726
*/
int
main() {
  std::cout << "Atomic timeout checkpoints require a thread-safe build.\n";
  return 77;
}
#else  // defined(PPL_THREAD_SAFE)
BEGIN_MAIN
nout << "Atomic timeout checkpoint path: "
     << (Hook::use_fast_path ? "function pointer" : "portable fallback")
     << '\n';
DO_TEST(deferred_notification_publishes_only_at_normal_checkpoint);
DO_TEST(heterogeneous_existing_request_wins_without_priority_queries);
DO_TEST(cancellation_discards_unconsumed_notification_and_unlinks_any_order);
DO_TEST(newest_due_binding_is_tried_first_and_other_requests_remain_borrowed);
DO_TEST(
  atomic_threshold_expiry_is_synchronous_and_preserves_other_dynamic_types);
DO_TEST(failed_wall_constructor_restores_notification_hook);
DO_TEST(signal_action_notifies_without_touching_tls_holder_or_flag);
DO_TEST(pending_owner_notifications_do_not_cross_into_another_thread);
DO_TEST(proxy_snapshots_and_live_hooks_are_owner_local);
DO_TEST(throwing_hook_remains_ready_until_explicitly_removed);
DO_TEST(self_clearing_hook_resets_gate_after_one_call);
DO_TEST(null_hook_refresh_and_worker_preserve_pending_owner_notification);
if (PPL_TEST_THREAD_SANITIZER && PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED) {
  std::cout << "Skipping the real wall timer ordering check under "
               "ThreadSanitizer.\n";
}
else {
  DO_TEST(wall_notification_precedes_real_threshold_on_the_same_holder);
}
DO_TEST(interior_and_last_cancellation_preserve_then_clear_readiness);
DO_TEST(unexpired_watchdogs_select_configured_checkpoint_path);
END_MAIN
#endif // defined(PPL_THREAD_SAFE)
