/* Init class declaration.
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

#ifndef PPL_INIT_DEFS_HH
#define PPL_INIT_DEFS_HH 1

#include "Init_types.hh"
#include "fpu_types.hh"
#include "thread_safe.hh"

#ifdef PPL_THREAD_SAFE
#include <atomic>
#endif

namespace Parma_Polyhedra_Library {

/*! \brief
  Sets the FPU rounding mode so that the PPL abstractions based on
  floating point numbers work correctly.

  This is performed automatically at initialization-time.  Calling
  this function is needed only if restore_pre_PPL_rounding() has been
  previously called.

  @satisfies PPL-SPEC-000034 Reestablishes the configured PPL rounding direction.
*/
void set_rounding_for_PPL();

/*! \brief
  Sets the FPU rounding mode as it was before initialization of the PPL.

  This is important if the application uses floating-point computations
  outside the PPL.  It is crucial when the application uses functions
  from a mathematical library that are not guaranteed to work correctly
  under all rounding modes.

  After calling this function it is absolutely necessary to call
  set_rounding_for_PPL() before using any PPL abstractions based on
  floating point numbers.
  This is performed automatically at finalization-time.

  @satisfies PPL-SPEC-000034 Restores the direction saved for the active thread lifetime.
*/
void restore_pre_PPL_rounding();

namespace Implementation {

void initialize_aux();
void finalize_aux();
void thread_initialize_aux();
void thread_finalize_aux();

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Class for library initialization and finalization.
/*! \ingroup PPL_CXX_interface
  <EM>Nifty Counter</EM> initialization class,
  ensuring that the library is initialized only once
  and before its first use.
  A count of the number of translation units using the library
  is maintained. A static object of Init type will be declared
  by each translation unit using the library.  As a result,
  only one of them will initialize and properly finalize
  the library.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000031 */
class Parma_Polyhedra_Library::Init {
public:
  /*! \brief Acquires a library initialization owner.

    First-owner construction and last-owner destruction require caller
    serialization and the same owning thread. Guards must not be copied,
    moved or assigned.

    @satisfies PPL-SPEC-000031 Acquires shared facilities on the first owner.
  */
  Init();

  /*! \brief Releases a library initialization owner.

    The last owner requires all dependent object cleanup and other threads'
    PPL use and thread finalization to have completed.

    @satisfies PPL-SPEC-000031 Retains shared facilities until the last owner exits.
  */
  ~Init();

private:
#ifdef PPL_THREAD_SAFE
  typedef std::atomic<unsigned int> counter_type;
#else
  typedef unsigned int counter_type;
#endif
  //! Count the number of objects created.
  static counter_type count;
}; // class Init

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Class for thread initialization and finalization.
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000033 */
class Parma_Polyhedra_Library::Thread_Init {
public:
  /*! \brief Establishes a PPL thread lifetime and its default state.

    A library owner must remain alive. A direct guard requires that this
    thread has no active PPL thread lifetime; guards must not be copied,
    moved or assigned. Use guards only with a library configured with
    <CODE>--enable-thread-safe</CODE>: otherwise the thread state is
    process-wide and owned by the library initialization.

    @satisfies PPL-SPEC-000033 Establishes thread constants, precision and formatter.
    @satisfies PPL-SPEC-000034 Saves and establishes the configured rounding direction.
  */
  Thread_Init();

  /*! \brief Ends the PPL thread lifetime on its owning thread.

    All dependent PPL use and required owned-object cleanup must finish first.

    @satisfies PPL-SPEC-000033 Releases thread-owned initialization resources.
    @satisfies PPL-SPEC-000034 Restores the saved rounding direction.
  */
  ~Thread_Init();

private:
  /*! \brief
    Default precision parameter used for irrational calculations.

    The default is chosen to have a precision greater than most
    precise IEC 559 floating point (112 bits of mantissa).
  */
  static constexpr unsigned DEFAULT_IRRATIONAL_PRECISION = 128U;

  static PPL_TLS fpu_rounding_direction_type old_rounding_direction;

  friend void set_rounding_for_PPL();
  friend void restore_pre_PPL_rounding();
}; // class Thread_Init

#include "Init_inlines.hh"


#endif // !defined(PPL_INIT_DEFS_HH)
