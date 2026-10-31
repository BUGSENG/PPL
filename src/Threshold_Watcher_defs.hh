/* Threshold_Watcher and associated classes' declaration and inline functions.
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

#ifndef PPL_THRESHOLD_WATCHER_DEFS_HH
#define PPL_THRESHOLD_WATCHER_DEFS_HH 1

#include "Threshold_Watcher_types.hh"
#include "Handler_types.hh"
#include "Pending_List_defs.hh"
#include <cassert>
#ifdef PPL_THREAD_SAFE
#include <atomic>
#endif // defined(PPL_THREAD_SAFE)

/*! \brief
  A class of watchdogs controlling the exceeding of a threshold.

  \tparam Traits
  A class to set data types and functions for the threshold handling.
  See \c Parma_Polyhedra_Library::Weightwatch_Traits for an example.
  The Threshold type must have nonthrowing copy construction, assignment
  and destruction, and Traits::less_than must not throw.

  If construction throws, the handler is released and existing pending
  watchers and their checking function are unchanged.

  \note
  Watchers using the same Traits share their pending threshold queue.
  Construction, destruction and threshold checks must not run
  concurrently. When using Weightwatch_Traits, while any watcher exists,
  all PPL computations and watcher operations must take place in the
  thread that constructed it; other threads must not use the PPL during
  this interval.
*/
/*! @satisfies PPL-SPEC-000851
    @satisfies PPL-SPEC-000855
    @satisfies PPL-SPEC-000861
    @satisfies PPL-SPEC-000862 Defines the trait protocol, shared queue and stable exclusive-use lifetimes. */
template <typename Traits>
class Parma_Polyhedra_Library::Threshold_Watcher {
public:
  /*! @satisfies PPL-SPEC-000852
      @satisfies PPL-SPEC-000854
      @satisfies PPL-SPEC-000860 Binds a flag notification and validates/registers its threshold with handler ownership cleanup. */
  template <typename Flag_Base, typename Flag>
  Threshold_Watcher(const typename Traits::Delta& delta,
                    const Flag_Base* volatile& holder,
                    Flag& flag);

#ifdef PPL_THREAD_SAFE
  /*! Borrows a compatible flag and atomic holder. On expiry, synchronous
      publication fills only a null holder; existing requests win without
      priority or dynamic-type inspection. Holder and flag lifetimes must
      cover the watcher and any later reader of a published flag. Cancel
      before clearing/releasing the binding. Shared-queue exclusivity and
      owning-thread requirements are unchanged. */
  template <typename Flag_Base, typename Flag>
  Threshold_Watcher(const typename Traits::Delta& delta,
                    std::atomic<const Flag_Base*>& holder,
                    Flag& flag);
#endif // defined(PPL_THREAD_SAFE)

  /*! @satisfies PPL-SPEC-000853
      @satisfies PPL-SPEC-000854
      @satisfies PPL-SPEC-000860 Binds a function notification and validates/registers its threshold with handler ownership cleanup. */
  Threshold_Watcher(const typename Traits::Delta& delta,
                    void (*function)());

  /*! @satisfies PPL-SPEC-000859 Cancels an unexpired event and deletes the owned handler. */
  ~Threshold_Watcher();

private:
  typedef Implementation::Watchdog::Pending_List<Traits> TW_Pending_List;
  typedef Implementation::Watchdog::Handler TW_Handler;

  bool expired;
  const TW_Handler& handler;
  typename TW_Pending_List::iterator pending_position;

  // Just to prevent their use.
  Threshold_Watcher(const Threshold_Watcher&);
  Threshold_Watcher& operator=(const Threshold_Watcher&);

  struct Initialize {
    //! The ordered queue of pending thresholds.
    TW_Pending_List pending;
  };
  static Initialize init;

  /*! @satisfies PPL-SPEC-000855
    @satisfies PPL-SPEC-000856
    @satisfies PPL-SPEC-000860 Registers the event before publishing the checking hook. */
  // Handle the addition of a new threshold.
  static typename TW_Pending_List::iterator
  add_threshold(typename Traits::Threshold threshold,
                const TW_Handler& handler,
                bool& expired_flag);

  /*! @satisfies PPL-SPEC-000856
    @satisfies PPL-SPEC-000859 Clears the checking hook exactly when the final event is removed. */
  // Handle the removal of a threshold.
  static typename TW_Pending_List::iterator
  remove_threshold(typename TW_Pending_List::iterator position);

  /*! @satisfies PPL-SPEC-000857
      @satisfies PPL-SPEC-000858 Notifies due events before marking/removing them; propagates action failures. */
  //! Check threshold reaching.
  static void check();

}; // class Parma_Polyhedra_Library::Threshold_Watcher


// Templatic initialization of static data member.
template <typename Traits>
typename
Parma_Polyhedra_Library::Threshold_Watcher<Traits>::Initialize
Parma_Polyhedra_Library::Threshold_Watcher<Traits>::init;

#include "Threshold_Watcher_inlines.hh"
#include "Threshold_Watcher_templates.hh"

#endif // !defined(PPL_THRESHOLD_WATCHER_DEFS_HH)

