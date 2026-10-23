/* Handler and derived classes' declaration.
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

#ifndef PPL_Handler_defs_hh
#define PPL_Handler_defs_hh 1

#include "Handler_types.hh"

//! Abstract base class for handlers of the watchdog events.
/*! @satisfies PPL-SPEC-000815 Provides const action dispatch and virtual destruction.
*/
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler {
public:
  //! Does the job.
  /*! @satisfies PPL-SPEC-000815 Dispatches the selected derived event action.
  */
  virtual void act() const = 0;

  //! Virtual destructor.
  /*! @satisfies PPL-SPEC-000815 Destroys an owned action through the abstract base interface.
  */
  virtual ~Handler();
};

//! A kind of Handler that installs a flag onto a flag-holder.
/*!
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
 */
template <typename Flag_Base, typename Flag>
/*! @satisfies PPL-SPEC-000816 Borrows a volatile holder reference and compatible flag object.
*/
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler_Flag
  : public Handler {
public:
  //! Constructor with a given function.
  /*! @satisfies PPL-SPEC-000816 Binds the holder and flag without notifying or taking ownership.
  */
  Handler_Flag(const Flag_Base* volatile& holder, Flag& flag);

  /*! \brief
    Does its job: installs the flag onto the holder, if a flag with
    an higher priority has not already been installed.
  */
  /*! @satisfies PPL-SPEC-000817 Installs the bound flag only for an empty holder or strictly greater observed priority. */
  virtual void act() const override;

private:
  // Declare holder as reference to volatile pointer to const Flag_Base.
  const Flag_Base* volatile& h;
  Flag& f;
};

//! A kind of Handler calling a given function.
/*! @satisfies PPL-SPEC-000818 Stores a nonowning function target binding.
*/
class Parma_Polyhedra_Library::Implementation::Watchdog::Handler_Function
  : public Handler {
public:
  //! Constructor with a given function.
  /*! @satisfies PPL-SPEC-000818 Captures the callback pointer without invoking it.
  */
  Handler_Function(void (* const function)());

  //! Does its job: calls the embedded function.
  /*! @satisfies PPL-SPEC-000819 Invokes the stored callback once and propagates its ordinary result or exception. */
  virtual void act() const override;

private:
  //! Pointer to the embedded function.
  void (* const f)();
};

#include "Handler_inlines.hh"

#endif // !defined(PPL_Handler_defs_hh)
