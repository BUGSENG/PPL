/* Handler and derived classes' declaration.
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

#ifndef PPL_HANDLER_DEFS_HH
#define PPL_HANDLER_DEFS_HH 1

#include "Handler_types.hh"
#ifdef PPL_THREAD_SAFE
#include <atomic>
#include <csignal>
#endif // defined(PPL_THREAD_SAFE)

/*! \brief
  Abstract base class for handlers of the watchdog events.

  @satisfies PPL-SPEC-000815 Provides const action dispatch and virtual destruction.
*/
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler {
public:
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements construction and lifetime restrictions of the
      polymorphic event-action base.
    @satisfies PPL-SPEC-000815
  */
  #endif
  /* @satisfies PPL-SPEC-000815 */
  Handler() = default;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements construction and lifetime restrictions of the
      polymorphic event-action base.
    @satisfies PPL-SPEC-000815
  */
  #endif
  /* @satisfies PPL-SPEC-000815 */
  Handler(const Handler&) = default;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements construction and lifetime restrictions of the
      polymorphic event-action base.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000815
  */
  #endif
  /* @satisfies PPL-SPEC-000815 */
  Handler& operator=(const Handler&) = default;

  /*! \brief
    Does the job.

    @satisfies PPL-SPEC-000815 Dispatches the selected derived event action.
  */
  virtual void act() const = 0;

  /*! \brief
    Virtual destructor.

    @satisfies PPL-SPEC-000815 Destroys an owned action through the abstract base interface.
  */
  virtual ~Handler();
};

/*! \brief
  A kind of Handler that installs a flag onto a flag-holder.

  The template class <CODE>Handler_Flag\<Flag_Base, Flag\></CODE>
  is an handler whose job is to install a flag onto an <EM>holder</EM>
  for the flag.
  The flag is of type \p Flag and the holder is a (volatile) pointer
  to \p Flag_Base.  Installing the flag onto the holder means making
  the holder point to the flag, so that it must be possible to assign
  a value of type <CODE>Flag*</CODE> to an entity of type
  <CODE>Flag_Base*</CODE>.
  The class \p Flag must provide the method

  \code
    int priority() const
  \endcode
  returning an integer priority associated to the flag.

  The handler will install its flag onto the holder only if the holder
  is empty, namely, it is the null pointer, or if the holder holds a
  flag of strictly lower priority.

  @satisfies PPL-SPEC-000816 Borrows a volatile holder reference and compatible flag object.
*/
template <typename Flag_Base, typename Flag>
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler_Flag
  : public Handler {
public:
  /*! \brief
    Constructor with a given function.

    @satisfies PPL-SPEC-000816 Binds the holder and flag without notifying or taking ownership.

    \param holder
    The object retaining ownership of the borrowed storage.
    \param flag
    The property or state flag to set.
  */
  Handler_Flag(const Flag_Base* volatile& holder, Flag& flag);

  /*! \brief
    Does its job: installs the flag onto the holder, if a flag with
    an higher priority has not already been installed.
  */
  /*!
    @satisfies PPL-SPEC-000817 Installs the bound flag only for an empty holder or strictly greater observed priority. */
  void act() const override;

private:
  // Declare holder as reference to volatile pointer to const Flag_Base.
  const Flag_Base* volatile& h;
  Flag& f;
};

#ifdef PPL_THREAD_SAFE
//! Atomic publication happens synchronously, never from a signal handler.
//! Existing requests win; neither their dynamic type nor priority is inspected.
//! @satisfies PPL-SPEC-000872
template <typename Flag_Base>
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler_Atomic_Flag
  : public Handler {
public:
  /*! @satisfies PPL-SPEC-000872 */
  Handler_Atomic_Flag(std::atomic<const Flag_Base*>& holder,
                      const Flag_Base& flag);
  /*! @satisfies PPL-SPEC-000872 */
  void act() const override;
private:
  std::atomic<const Flag_Base*>& h;
  const Flag_Base* const f;
};

//! The watchdog allocates these bindings, so their notification fields do not
//! have thread storage duration. Only act() runs in signal context; the hook,
//! intrusive links and publication are used solely by ordinary owner code.
//! @satisfies PPL-SPEC-000872
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler_Atomic_Timeout
  : public Handler {
public:
  void act() const override;
  static void check() noexcept;
protected:
  Handler_Atomic_Timeout();
  ~Handler_Atomic_Timeout() override;
  /*! @satisfies PPL-SPEC-000872 */
  virtual void publish() const noexcept = 0;
private:
  mutable volatile std::sig_atomic_t notification_pending;
  Handler_Atomic_Timeout* next;
  Handler_Atomic_Timeout** previous;
  static PPL_TLS constinit Handler_Atomic_Timeout* first;
  // Used only by the portable path, with the single signal/ordinary owner.
  // Other threads return on first == nullptr before reading this summary.
  static volatile std::sig_atomic_t fallback_pending;
};

/*! @satisfies PPL-SPEC-000872 */
template <typename Flag_Base>
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler_Atomic_Timeout_Flag
  : public Handler_Atomic_Timeout {
public:
  /*! @satisfies PPL-SPEC-000872 */
  Handler_Atomic_Timeout_Flag(std::atomic<const Flag_Base*>& holder,
                              const Flag_Base& flag);
private:
  /*! @satisfies PPL-SPEC-000872 */
  void publish() const noexcept override;
  std::atomic<const Flag_Base*>& h;
  const Flag_Base* const f;
};
#endif // defined(PPL_THREAD_SAFE)

/*! \brief
  A kind of Handler calling a given function.

  @satisfies PPL-SPEC-000818 Stores a nonowning function target binding.
*/
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler_Function
  : public Handler {
public:
  /*! \brief
    Constructor with a given function.

    @satisfies PPL-SPEC-000818 Captures the callback pointer without invoking it.

    \param function
    The callable applied to the selected operands.
  */
  Handler_Function(void (* const function)());

  /*! \brief
    Does its job: calls the embedded function.

    @satisfies PPL-SPEC-000819 Invokes the stored callback once and propagates its ordinary result or exception.
  */
  void act() const override;

private:
  //! Pointer to the embedded function.
  void (* const f)();
};

#include "Handler_inlines.hh"

#endif // !defined(PPL_HANDLER_DEFS_HH)
