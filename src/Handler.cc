/* Handler and derived classes' implementation (non-inline functions).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
#include "Handler_defs.hh"
#ifdef PPL_THREAD_SAFE
#include "globals_defs.hh"
#endif // defined(PPL_THREAD_SAFE)

namespace PPL = Parma_Polyhedra_Library;

PPL::Implementation::Watchdog::Handler::~Handler() {
}

void
PPL::Implementation::Watchdog::Handler_Function::act() const {
  (*f)();
}


#ifdef PPL_THREAD_SAFE
namespace Parma_Polyhedra_Library {
namespace Implementation {
namespace Watchdog {
constinit std::atomic<Checkpoint_Hook::Function> Checkpoint_Hook::target(nullptr);
constinit std::atomic<bool> Checkpoint_Hook::timer_pending(false);
PPL_TLS constinit Checkpoint_Hook::Function
Checkpoint_Hook::fallback_check = nullptr;
PPL_TLS constinit Handler_Atomic_Timeout* Handler_Atomic_Timeout::first = nullptr;
volatile std::sig_atomic_t Handler_Atomic_Timeout::fallback_pending = 0;

Checkpoint_Hook& Checkpoint_Hook::operator=(Function f) noexcept {
  function = f;
  // A local snapshot must not change the process checkpoint gate.
  if constexpr (use_fast_path) {
    if (this == &Weightwatch_Traits::check_function)
      refresh();
  }
  return *this;
}

void Checkpoint_Hook::refresh() noexcept {
  if constexpr (use_fast_path) {
    // Acquire the release notification whose dispatch target we overwrite.
    // A later signal retains dispatch; observing pending carries that read
    // through our own release store to the next acquiring refresh.
    target.exchange(Weightwatch_Traits::check_function, std::memory_order_acq_rel);
    if (timer_pending.load(std::memory_order_relaxed))
      target.store(dispatch, std::memory_order_release);
  }
}

void Checkpoint_Hook::dispatch() {
  Handler_Atomic_Timeout::check();
  // The raw threshold hook was installed before draining, or remains
  // live in a nonowner. Never overwrite a later signal with a rearm store.
  if (Function f = Weightwatch_Traits::check_function)
    f();
}

Handler_Atomic_Timeout::Handler_Atomic_Timeout()
  : notification_pending(0), next(first), previous(&first) {
  if (next != nullptr)
    next->previous = &next;
  first = this;
  if constexpr (!Checkpoint_Hook::use_fast_path) {
    if (next == nullptr)
      Checkpoint_Hook::fallback_check = check;
  }
}

Handler_Atomic_Timeout::~Handler_Atomic_Timeout() {
  *previous = next;
  if (next != nullptr)
    next->previous = previous;
  if (first == nullptr) {
    // Watchdog cancellation holds Signal_Mask through handler deletion, so
    // the final removed binding cannot receive another valid notification.
    if constexpr (Checkpoint_Hook::use_fast_path) {
      Checkpoint_Hook::timer_pending.store(false, std::memory_order_relaxed);
      Checkpoint_Hook::refresh();
    }
    else {
      fallback_pending = 0;
      Checkpoint_Hook::fallback_check = nullptr;
    }
  }
}

void Handler_Atomic_Timeout::act() const {
  notification_pending = 1;
  if constexpr (Checkpoint_Hook::use_fast_path) {
    Checkpoint_Hook::timer_pending.store(true, std::memory_order_relaxed);
    Checkpoint_Hook::target.store(Checkpoint_Hook::dispatch,
                                 std::memory_order_release);
  }
  else
    fallback_pending = 1;
}

void Handler_Atomic_Timeout::check() noexcept {
  // Other PPL threads may see the global gate but cannot consume owner work.
  if (first == nullptr)
    return;
  bool scan = true;
  if constexpr (Checkpoint_Hook::use_fast_path) {
    // Acknowledge before scanning. Never overwrite a later signal with a
    // raw-function rearm store, including after a deterministic callback.
    Checkpoint_Hook::target.exchange(Weightwatch_Traits::check_function,
                                     std::memory_order_acq_rel);
    scan = Checkpoint_Hook::timer_pending.exchange(false,
                                                  std::memory_order_relaxed);
  }
  else {
    scan = fallback_pending != 0;
    // Clear before scanning, so a signal after a visited binding retains a
    // wake for the next checkpoint. Unexpired checkpoints do not scan the list.
    if (scan)
      fallback_pending = 0;
  }
  if (scan) {
    for (Handler_Atomic_Timeout* p = first; p != nullptr; p = p->next) {
      if (p->notification_pending != 0) {
        p->notification_pending = 0;
        p->publish();
      }
    }
  }
}
} // namespace Watchdog
} // namespace Implementation
} // namespace Parma_Polyhedra_Library
#endif // defined(PPL_THREAD_SAFE)
