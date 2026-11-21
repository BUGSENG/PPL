/* Threshold_Watcher and associated classes' declaration and inline functions.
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

#ifndef PPL_THRESHOLD_WATCHER_DEFS_HH
#define PPL_THRESHOLD_WATCHER_DEFS_HH 1

#include "Threshold_Watcher_types.hh"
#include "globals_defs.hh"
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
  Watchers using the same Traits and storage scope share their pending queue.
  Construction, destruction and checks on one queue must not overlap or
  reenter its dispatch. In a thread-safe build, traits may opt into a
  per-thread queue with a static constexpr bool thread_local_queue = true;
  their current-value state and checking slot must also be thread-local.
  Weightwatch_Traits uses this policy. Such watchers and their bindings
  must remain in their constructing thread and be destroyed before it exits;
  other threads may independently compute and use their own watchers.
*/
/*!
  @satisfies PPL-SPEC-000851
    @satisfies PPL-SPEC-000855
    @satisfies PPL-SPEC-000861
    @satisfies PPL-SPEC-000862 Defines the trait protocol, shared queue and stable exclusive-use lifetimes. */
template <typename Traits>
class Parma_Polyhedra_Library::Threshold_Watcher {
public:
  /*!
    @satisfies PPL-SPEC-000852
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
      before clearing/releasing the binding. Queue exclusivity and
      owning-thread requirements still apply.

    @satisfies PPL-SPEC-000863
  */
  template <typename Flag_Base, typename Flag>
  Threshold_Watcher(const typename Traits::Delta& delta,
                    std::atomic<const Flag_Base*>& holder,
                    Flag& flag);
#endif // defined(PPL_THREAD_SAFE)

  /*!
    @satisfies PPL-SPEC-000853
      @satisfies PPL-SPEC-000854
      @satisfies PPL-SPEC-000860 Binds a function notification and validates/registers its threshold with handler ownership cleanup. */
  Threshold_Watcher(const typename Traits::Delta& delta,
                    void (*function)());

  /*!
    @satisfies PPL-SPEC-000859 Cancels an unexpired event and deletes the owned handler. */
  ~Threshold_Watcher();

private:
  typedef Implementation::Watchdog::Pending_List<Traits> TW_Pending_List;
  typedef Implementation::Watchdog::Handler TW_Handler;

  bool expired;
  const TW_Handler& handler;
  typename TW_Pending_List::iterator pending_position;

  // Copying a watcher would duplicate its event and handler ownership.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Deletes copying of a watcher whose event registration identity
      must remain unique.
    @satisfies PPL-SPEC-000861
  */
  #endif
  /* @satisfies PPL-SPEC-000861 */
  Threshold_Watcher(const Threshold_Watcher&) = delete;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Deletes copying of a watcher whose event registration identity
      must remain unique.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000861
  */
  #endif
  /* @satisfies PPL-SPEC-000861 */
  Threshold_Watcher& operator=(const Threshold_Watcher&) = delete;

  /*!
    @satisfies PPL-SPEC-000855
    @satisfies PPL-SPEC-000862
  */
  struct Initialize {
    //! The ordered queue of pending thresholds.
    TW_Pending_List pending;
  };
  // Traits may opt into a per-thread queue in thread-safe builds. Their
  // current-value state and checking slot must then also be thread-local.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Selects the per-trait shared or thread-local event queue used by
      the generic threshold-watcher protocol.
    \return Borrowed value or view with the owner lifetime specified by the
      contract.
    @satisfies PPL-SPEC-000851
    @satisfies PPL-SPEC-000855
  */
  #endif
  /* @satisfies PPL-SPEC-000851
     @satisfies PPL-SPEC-000855 */
  static Initialize& state() {
#ifdef PPL_THREAD_SAFE
    if constexpr (requires { Traits::thread_local_queue; }) {
      if constexpr (Traits::thread_local_queue) {
        static thread_local Initialize local;
        return local;
      }
    }
#endif // defined(PPL_THREAD_SAFE)
    static Initialize shared;
    return shared;
  }

  /*! \brief
    Registers a pending threshold before publishing the checking hook.

    Use the trait-selected owner queue and borrow the handler/flag until
    dispatch or cancellation. If insertion fails, leave the existing hook
    unchanged. Access must satisfy the queue's exclusive-use and owning-
    thread protocol.

    @satisfies PPL-SPEC-000856
    @satisfies PPL-SPEC-000860
    @satisfies PPL-SPEC-000855
  */
  // Handle the addition of a new threshold.
  static typename TW_Pending_List::iterator
  add_threshold(typename Traits::Threshold threshold,
                const TW_Handler& event_handler,
                bool& expired_flag);

  /*! \brief
    Cancels one active threshold and clears the hook when the queue becomes
    empty.

    Require a live position in the selected owner queue. Return its next
    active position. Cancellation does not notify the handler or set the
    expired flag; erased node storage remains reusable.

    @satisfies PPL-SPEC-000859
    @satisfies PPL-SPEC-000856
  */
  // Handle the removal of a threshold.
  static typename TW_Pending_List::iterator
  remove_threshold(typename TW_Pending_List::iterator position);

  /*!
    @satisfies PPL-SPEC-000857
      @satisfies PPL-SPEC-000858 Notifies due events before marking/removing them; propagates action failures. */
  //! Check threshold reaching.
  static void check();

}; // class Parma_Polyhedra_Library::Threshold_Watcher

namespace Parma_Polyhedra_Library {

// The built-in weight queue has one core-library owner across client and
// binding modules. Do not depend on weak inline-static coalescing by the
// dynamic loader. Other traits retain their existing queue storage policy.
template <>
Threshold_Watcher<Weightwatch_Traits>::Initialize&
Threshold_Watcher<Weightwatch_Traits>::state();

} // namespace Parma_Polyhedra_Library

#include "Threshold_Watcher_inlines.hh"
#include "Threshold_Watcher_templates.hh"

#endif // !defined(PPL_THRESHOLD_WATCHER_DEFS_HH)

