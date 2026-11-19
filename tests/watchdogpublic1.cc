/* Installed public watchdog construction and cancellation.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_WATCHDOG_MANUAL_INITIALIZATION 1
#endif // defined(PPL_NO_AUTOMATIC_INITIALIZATION)
#include <ppl.hh>
#include <iostream>
#include <csignal>
#include <stdexcept>
#include <type_traits>
#ifdef PPL_THREAD_SAFE
#include <atomic>
#endif // defined(PPL_THREAD_SAFE)
namespace PPL = Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000871
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000875
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
*/
volatile std::sig_atomic_t callbacks = 0;

/*!
  @verifies PPL-SPEC-000871
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000875
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
*/
void
callback() {
  callbacks = 1;
}

/* @verifies PPL-SPEC-000871
   @verifies PPL-SPEC-000872
   @verifies PPL-SPEC-000873
   @verifies PPL-SPEC-000874
   @verifies PPL-SPEC-000875
   @verifies PPL-SPEC-000879
   @verifies PPL-SPEC-000881 */
struct Flag {
  /* @verifies PPL-SPEC-000872
     @verifies PPL-SPEC-000875 */
  int
  priority() const noexcept {
    return 1;
  }
};

/*! @verifies PPL-SPEC-000871 Uses the installed platform-conditional watchdog
   interface.
    @verifies PPL-SPEC-000872 Constructs/cancels public volatile and atomic
   flag forms without notification.
    @verifies PPL-SPEC-000873 Constructs/cancels the public function form
   without notification.
    @verifies PPL-SPEC-000874 Checks public duration failure channels.
    @verifies PPL-SPEC-000875 Checks unavailable copy/move operations in the
   timer-capable interface.
    @verifies PPL-SPEC-000879 Exercises supported positive-lifetime
   cancellation.
    @verifies PPL-SPEC-000881 Uses a signal-safe function and serial owner
   lifetimes.
*/
bool
installed_watchdog_interface() {
  Flag flag;
  const Flag* volatile holder = nullptr;
#ifdef PPL_THREAD_SAFE
  struct Atomic_Flag {
  } atomic_flag;

  std::atomic<const Atomic_Flag*> atomic_holder(nullptr);
#endif // defined(PPL_THREAD_SAFE)
#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION &&                    \
  PPL_HAVE_PTHREAD_SIGMASK
  static_assert(!std::is_copy_constructible<PPL::Watchdog>::value);
  static_assert(!std::is_move_constructible<PPL::Watchdog>::value);
  static_assert(!std::is_copy_assignable<PPL::Watchdog>::value);
  static_assert(!std::is_move_assignable<PPL::Watchdog>::value);
  static_assert(std::is_nothrow_destructible<PPL::Watchdog>::value);
  for (long duration : {0L, -1L}) {
    bool caught = false;
    try {
      PPL::Watchdog invalid(duration, callback);
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    if (!caught || callbacks || holder) {
      return false;
    }
    caught = false;
    try {
      PPL::Watchdog invalid(duration, holder, flag);
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    if (!caught || callbacks || holder) {
      return false;
    }
#ifdef PPL_THREAD_SAFE
    caught = false;
    try {
      PPL::Watchdog invalid(duration, atomic_holder, atomic_flag);
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    if (!caught || atomic_holder.load() != nullptr) {
      return false;
    }
#endif // defined(PPL_THREAD_SAFE)
  }
#ifdef PPL_THREAD_SAFE
  {
    PPL::Watchdog atomic(60000, atomic_holder, atomic_flag);
  }
  if (atomic_holder.load() != nullptr) {
    return false;
  }
#endif // defined(PPL_THREAD_SAFE)
  {
    PPL::Watchdog first(60000, callback);
    PPL::Watchdog second(60001, holder, flag);
  }
  return !callbacks && !holder;
#else
  bool function = false, flag_form = false;
  try {
    PPL::Watchdog invalid(1, callback);
  } catch (const std::logic_error&) {
    function = true;
  }
  try {
    PPL::Watchdog invalid(1, holder, flag);
  } catch (const std::logic_error&) {
    flag_form = true;
  }
#ifdef PPL_THREAD_SAFE
  bool atomic_form = false;
  try {
    PPL::Watchdog invalid(1, atomic_holder, atomic_flag);
  } catch (const std::logic_error&) {
    atomic_form = true;
  }
  if (!atomic_form || atomic_holder.load() != nullptr) {
    return false;
  }
#endif // defined(PPL_THREAD_SAFE)
  return function && flag_form && !callbacks && !holder;
#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION &&
       // PPL_HAVE_PTHREAD_SIGMASK
}
} // namespace

/*!
  \brief Run the watchdogpublic1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000871
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000874
  @verifies PPL-SPEC-000875
  @verifies PPL-SPEC-000879
  @verifies PPL-SPEC-000881
*/
int
main() {
#ifdef PPL_WATCHDOG_MANUAL_INITIALIZATION
  PPL::initialize();
#endif // defined(PPL_WATCHDOG_MANUAL_INITIALIZATION)
  const bool result = installed_watchdog_interface();
#ifdef PPL_WATCHDOG_MANUAL_INITIALIZATION
  PPL::finalize();
#endif // defined(PPL_WATCHDOG_MANUAL_INITIALIZATION)
  if (!result) {
    std::cerr << "Installed watchdog interface failed.\n";
  }
  return result ? 0 : 1;
}
