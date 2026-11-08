/* Watchdog and associated classes' implementation: inline functions.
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

#ifndef PPL_WATCHDOG_INLINES_HH
#define PPL_WATCHDOG_INLINES_HH 1

#include "Handler_defs.hh"
#include <cstdlib>
#include <memory>
#include <stdexcept>

namespace Parma_Polyhedra_Library {

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK

template <typename Flag_Base, typename Flag>
Watchdog::Watchdog(long csecs,
                   const Flag_Base* volatile& holder,
                   Flag& flag)
  : expired(false),
    handler(*new
            Implementation::Watchdog::Handler_Flag<Flag_Base, Flag>(holder,
                                                                    flag)) {
  std::unique_ptr<const WD_Handler> handler_owner(&handler);
  if (csecs <= 0) {
    throw std::invalid_argument("Watchdog constructor called with a"
                                " non-positive number of centiseconds");
  }
  Signal_Mask mask;
  const bool was_in_critical_section = in_critical_section;
  in_critical_section = true;
  try {
    pending_position = new_watchdog_event(csecs, handler, expired);
  }
  catch (...) {
    in_critical_section = was_in_critical_section;
    throw;
  }
  handler_owner.release();
  in_critical_section = was_in_critical_section;
}

#ifdef PPL_THREAD_SAFE
template <typename Flag_Base, typename Flag>
Watchdog::Watchdog(long csecs,
                   std::atomic<const Flag_Base*>& holder,
                   Flag& flag)
  : expired(false),
    handler(*new
            Implementation::Watchdog::Handler_Atomic_Timeout_Flag<Flag_Base>(holder,
                                                                    flag)) {
  std::unique_ptr<const WD_Handler> handler_owner(&handler);
  if (csecs <= 0) {
    throw std::invalid_argument("Watchdog constructor called with a"
                                " non-positive number of centiseconds");
  }
  Signal_Mask mask;
  const bool was_in_critical_section = in_critical_section;
  in_critical_section = true;
  try {
    pending_position = new_watchdog_event(csecs, handler, expired);
  }
  catch (...) {
    in_critical_section = was_in_critical_section;
    throw;
  }
  handler_owner.release();
  in_critical_section = was_in_critical_section;
}

#endif // defined(PPL_THREAD_SAFE)

inline
Watchdog::Watchdog(long csecs, void (* const function)())
  : expired(false),
    handler(*new Implementation::Watchdog::Handler_Function(function)) {
  std::unique_ptr<const WD_Handler> handler_owner(&handler);
  if (csecs <= 0) {
    throw std::invalid_argument("Watchdog constructor called with a"
                                " non-positive number of centiseconds");
  }
  const Signal_Mask mask;
  const bool was_in_critical_section = in_critical_section;
  in_critical_section = true;
  try {
    pending_position = new_watchdog_event(csecs, handler, expired);
  }
  catch (...) {
    in_critical_section = was_in_critical_section;
    throw;
  }
  (void) handler_owner.release();
  in_critical_section = was_in_critical_section;
}

inline
Watchdog::~Watchdog() noexcept {
  const Signal_Mask mask;
  if (!expired) {
    const bool was_in_critical_section = in_critical_section;
    in_critical_section = true;
    remove_watchdog_event(pending_position);
    in_critical_section = was_in_critical_section;
  }
  delete &handler;
}

/*! @satisfies PPL-SPEC-000885
    @satisfies PPL-SPEC-000886 Retains the consumed timeout span when a short checkpoint is installed. */
inline void
Watchdog::reschedule() {
  const Implementation::Watchdog::Time elapsed(last_time_requested);
  if (!try_set_timer(reschedule_time)) {
    std::abort();
  }
  // The interrupted timeout still contributes to elapsed time when the
  // deferred signal can finally process the pending events.
  last_time_requested += elapsed;
}

#else // !(PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK)

template <typename Flag_Base, typename Flag>
Watchdog::Watchdog(long /* csecs */,
                   const Flag_Base* volatile& /* holder */,
                   Flag& /* flag */) {
  throw std::logic_error("PPL::Watchdog::Watchdog objects not supported:"
                         " system lacks the required timer/signal operations");
}

#ifdef PPL_THREAD_SAFE
template <typename Flag_Base, typename Flag>
Watchdog::Watchdog(long /* csecs */,
                   std::atomic<const Flag_Base*>& /* holder */,
                   Flag& /* flag */) {
  throw std::logic_error("PPL::Watchdog::Watchdog objects not supported:"
                         " system lacks the required timer/signal operations");
}
#endif // defined(PPL_THREAD_SAFE)

inline
Watchdog::Watchdog(long /* csecs */, void (* /* function */)()) {
  throw std::logic_error("PPL::Watchdog::Watchdog objects not supported:"
                         " system lacks the required timer/signal operations");
}

inline
Watchdog::~Watchdog() noexcept {
}

#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_WATCHDOG_INLINES_HH)
