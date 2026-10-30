/* Installed public threshold watcher and abandonment interfaces.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_THRESHOLD_MANUAL_INITIALIZATION 1
#endif // defined(PPL_NO_AUTOMATIC_INITIALIZATION)
#include <ppl.hh>
#include <stdexcept>
#include <type_traits>
#include <iostream>
#ifdef PPL_THREAD_SAFE
#include <atomic>
#endif // defined(PPL_THREAD_SAFE)
namespace PPL = Parma_Polyhedra_Library;

namespace {

struct Traits {
  using Threshold = long;

  struct Delta {
    long value;

    explicit Delta(long n) : value(n) {
    }
  };

  static inline Threshold current = 0;
  static inline bool fail_conversion = false;
  static inline void (*check_function)() = nullptr;

  static const Threshold&
  get() {
    return current;
  }

  static bool
  less_than(const Threshold& a, const Threshold& b) noexcept {
    return a < b;
  }

  static void
  from_delta(Threshold& out, const Delta& delta) {
    if (fail_conversion) {
      throw std::runtime_error("conversion");
    }
    out = current + delta.value;
  }
};

unsigned calls = 0;
bool fail_action = false;

void
action() {
  ++calls;
  if (fail_action) {
    throw 17;
  }
}

struct Flag {
  int
  priority() const {
    return 1;
  }
};

struct Request : PPL::Throwable {
  mutable unsigned calls = 0;

  void
  throw_me() const override {
    ++calls;
    throw 29;
  }
};
#ifdef PPL_THREAD_SAFE
/*! @verifies PPL-SPEC-000852 Instantiates the installed atomic-holder
   overload and checks null-only synchronous publication without priority
   queries.
*/
bool
installed_atomic_threshold_interface() {
  const Traits::Threshold saved_current = Traits::current;

  struct Restore_Current {
    Traits::Threshold saved;

    ~Restore_Current() {
      Traits::current = saved;
    }
  } restore{saved_current};

  struct Atomic_Flag {
  } flag, existing;

  std::atomic<const Atomic_Flag*> holder(nullptr);
  for (bool occupied : {false, true}) {
    Traits::current = 0;
    holder.store(occupied ? &existing : nullptr);
    {
      PPL::Threshold_Watcher<Traits> watcher(Traits::Delta(1), holder, flag);
      auto hook = Traits::check_function;
      if (!hook) {
        return false;
      }
      hook();
      if (holder.load() != (occupied ? &existing : nullptr)) {
        return false;
      }
      Traits::current = 1;
      hook();
      if (holder.load() != (occupied ? &existing : &flag) ||
          Traits::check_function != nullptr) {
        return false;
      }
    }
  }
  return Traits::check_function == nullptr;
}
#endif // defined(PPL_THREAD_SAFE)

/*! @verifies PPL-SPEC-000851 Checks traits through the installed header.
    @verifies PPL-SPEC-000852 Checks the flag constructor and borrowed holder.
    @verifies PPL-SPEC-000853 Checks the callback constructor.
    @verifies PPL-SPEC-000854 Checks equal/past deadline rejection.
    @verifies PPL-SPEC-000855 Checks equivalent future events.
    @verifies PPL-SPEC-000856 Checks hook publication and clearing.
    @verifies PPL-SPEC-000857 Checks before/equal/after dispatch.
    @verifies PPL-SPEC-000858 Checks throwing-action effects and retry.
    @verifies PPL-SPEC-000859 Checks cancellation and expired destruction.
    @verifies PPL-SPEC-000860 Checks conversion failure preserving the active
   queue.
    @verifies PPL-SPEC-000861 Checks inaccessible copying/moving.
    @verifies PPL-SPEC-000862 Uses serial stable watcher/notification
   lifetimes.
    @verifies PPL-SPEC-000869 Checks installed Throwable const dispatch and
   request persistence.
*/
bool
installed_threshold_interface() {
  using Watcher = PPL::Threshold_Watcher<Traits>;
  static_assert(!std::is_copy_constructible<Watcher>::value);
  static_assert(!std::is_move_constructible<Watcher>::value);
  Traits::current = 0;
  Flag flag;
  const Flag* volatile holder = nullptr;
  {
    Watcher first(Traits::Delta(1), holder, flag);
    Watcher second(Traits::Delta(2), action),
      duplicate(Traits::Delta(2), action);
    auto hook = Traits::check_function;
    {
      Watcher cancelled(Traits::Delta(3), action);
    }
    if (!hook || holder || calls) {
      return false;
    }
    Traits::fail_conversion = true;
    bool caught = false;
    try {
      Watcher invalid(Traits::Delta(3), action);
    } catch (const std::runtime_error&) {
      caught = true;
    }
    Traits::fail_conversion = false;
    if (!caught || Traits::check_function != hook) {
      return false;
    }
    for (long delta : {0L, -1L}) {
      caught = false;
      try {
        Watcher invalid(Traits::Delta(delta), action);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || Traits::check_function != hook) {
        return false;
      }
    }
    hook();
    if (holder || calls) {
      return false;
    }
    Traits::current = 1;
    hook();
    if (holder != &flag || calls) {
      return false;
    }
    Traits::current = 2;
    fail_action = true;
    caught = false;
    try {
      hook();
    } catch (int n) {
      caught = n == 17;
    }
    if (!caught || calls != 1 || Traits::check_function != hook) {
      return false;
    }
    fail_action = false;
    Traits::current = 3;
    hook();
    if (calls != 3 || Traits::check_function) {
      return false;
    }
  }
  Request request;
  const PPL::Throwable* old = PPL::abandon_expensive_computations;
  PPL::abandon_expensive_computations = &request;
  const PPL::Throwable* observed = PPL::abandon_expensive_computations;
  bool caught = false;
  try {
    observed->throw_me();
  } catch (int n) {
    caught = n == 29;
  }
  const bool preserved = PPL::abandon_expensive_computations == &request;
  PPL::abandon_expensive_computations = old;
  return caught && preserved && request.calls == 1;
}
} // namespace

int
main() {
#ifdef PPL_THRESHOLD_MANUAL_INITIALIZATION
  PPL::initialize();
#endif // defined(PPL_THRESHOLD_MANUAL_INITIALIZATION)
  bool result = installed_threshold_interface();
#ifdef PPL_THREAD_SAFE
  result = installed_atomic_threshold_interface() && result;
#endif // defined(PPL_THREAD_SAFE)
#ifdef PPL_THRESHOLD_MANUAL_INITIALIZATION
  PPL::finalize();
#endif // defined(PPL_THRESHOLD_MANUAL_INITIALIZATION)
  if (!result) {
    std::cerr << "Installed threshold watcher interface failed.\n";
  }
  return result ? 0 : 1;
}
