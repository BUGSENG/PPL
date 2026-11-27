/* PPL thread initialization helpers.
   Copyright (C) 2016-2026 BUGSENG srl (http://bugseng.com)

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

#ifndef PPL_MAKE_THREADABLE_HH
#define PPL_MAKE_THREADABLE_HH 1

#ifdef PPL_THREAD_SAFE

#include "Init_defs.hh"
#include "globals_defs.hh"
#include <utility>
#include <type_traits>
#include <thread>

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*! @satisfies PPL-SPEC-000033 */
template <typename Function>
class Threadable {
public:
  /*! @satisfies PPL-SPEC-000033 */
  explicit Threadable(Function f)
    : fun(f) {}

  /*! @satisfies PPL-SPEC-000033 */
  template <typename... Args>
  typename std::invoke_result<Function, Args...>::type
  operator()(Args&&... args) const {
    Thread_Init thread_init;
    return fun(std::forward<Args>(args)...);
  }

private:
  Function fun;
}; // class Threadable

// RAII helper for the Interruptible callable.
/*! @satisfies PPL-SPEC-001733 */
struct Abandon_Init {
  /*! @satisfies PPL-SPEC-001733 */
  Abandon_Init();
  /*! @satisfies PPL-SPEC-001733 */
  ~Abandon_Init();
  // Disable other special methods.
  /*! @satisfies PPL-SPEC-001733 */
  Abandon_Init(const Abandon_Init&) = delete;
  /*! @satisfies PPL-SPEC-001733 */
  Abandon_Init(Abandon_Init&&) = delete;
  /*! @satisfies PPL-SPEC-001733 */
  Abandon_Init& operator=(const Abandon_Init&) = delete;
  /*! @satisfies PPL-SPEC-001733 */
  Abandon_Init& operator=(Abandon_Init&&) = delete;
}; // struct Abandon_Init

// Similar to Threadable, but it also allows for thread interruption.
/*! @satisfies PPL-SPEC-001733 */
template <typename Function>
class Interruptible {
public:
  /*! @satisfies PPL-SPEC-001733 */
  explicit Interruptible(Function f)
    : fun(f) {}

  /*! @satisfies PPL-SPEC-001733 */
  template <typename... Args>
  typename std::invoke_result<Function, Args...>::type
  operator()(Args&&... args) const {
    Thread_Init thread_init;
    Abandon_Init abandon_init;
    return fun(std::forward<Args>(args)...);
  }

private:
  Function fun;
}; // class Interruptible

} // namespace Implementation


//! Wraps function \p f to make it PPL-threadable.
/*!
  The resulting PPL-threadable function automatically performs
  PPL-related thread initialization and finalization steps.
  \example
  Suppose that a new thread (using the PPL) has to be created that
  executes function \c foo on arguments \c arg1 and \c arg2. Then
  the following code can be used:
  <code>std::thread t(make_threadable(foo), arg1, arg2);</code>
*/
//! @satisfies PPL-SPEC-000033
template <typename Function>
inline Implementation::Threadable<Function>
make_threadable(Function f) {
  return Implementation::Threadable<Function>(f);
};


//! Wraps function \p f to make it PPL-interruptible.
/*!
  The resulting PPL-interruptible function automatically performs
  PPL-related thread initialization and finalization steps.
  The corresponding thread is interruptible by calling function
  <code>interrupt_thread</code>, providing as input the thread id
  and the pointer to a Throwable object.
  As an example, see tests/Polyhedron/threadsafe2.cc
*/
/*! @satisfies PPL-SPEC-001733 */
template <typename Function>
inline Implementation::Interruptible<Function>
make_interruptible(Function f) {
  return Implementation::Interruptible<Function>(f);
};

/*!
  \brief
  Tries to abandon the expensive computation in the given thread.

  Calling this function will try to record a request of abandoning
  the expensive computation going on in the given thread.
  The thread is assumed to be executing a callable object obtained
  by <code>make_interruptible</code>.

  If \c false is returned, then the request to interrupt the thread
  failed. Possible reasons are: the thread hasn't started yet; the thread
  already finished; the thread is executing a function which was not
  obtained by the <code>make_interruptible</code> helper.

  If \c true is returned, then the request to interrupt the thread
  was successfully recorded. At an abandonment checkpoint, a non-null
  request takes precedence over a request set directly through
  \c abandon_expensive_computations. Passing a null pointer withdraws the
  registration's request. The request is also removed when the callable
  returns or unwinds. Delivery leaves the registration's request pending.
  If the callable catches the exception and continues, later checkpoints
  still deliver the request until it is withdrawn or replaced. Resetting
  \c abandon_expensive_computations clears only the target's direct request.
  Keep a supplied object alive until the target can no longer refer to it,
  for example by joining the thread before destroying the object.
*/
/*! @satisfies PPL-SPEC-001733 */
bool
interrupt_thread(const std::thread& interruptible_thread,
                 const Throwable* const throwable);

} // namespace Parma_Polyhedra_Library

#endif // defined(PPL_THREAD_SAFE)

#endif // !defined(PPL_MAKE_THREADABLE_HH)
