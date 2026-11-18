/* Time class declaration.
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

#ifndef PPL_TIME_DEFS_HH
#define PPL_TIME_DEFS_HH 1

#include "Time_types.hh"

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Watchdog {

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equal.

  @satisfies PPL-SPEC-000826 Compares exact normalized interval values.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are equal.
*/
bool operator==(const Time& x, const Time& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x is shorter than \p y.

  @satisfies PPL-SPEC-000826 Compares exact normalized interval values.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x is shorter than \p y.
*/
bool operator<(const Time& x, const Time& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x is shorter than
  or equal to \p y.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x is shorter than or equal to \p y.
*/
/*!
  @satisfies PPL-SPEC-000826 Compares exact normalized interval values.
*/
bool operator<=(const Time& x, const Time& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x is longer than \p y.

  @satisfies PPL-SPEC-000826 Compares exact normalized interval values.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x is longer than \p y.
*/
bool operator>(const Time& x, const Time& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x is longer than
  or equal to \p y.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x is longer than or equal to \p y.
*/
/*!
  @satisfies PPL-SPEC-000826 Compares exact normalized interval values.
*/
bool operator>=(const Time& x, const Time& y);

/*! \brief
  Returns the sum of \p x and \p y.

  @satisfies PPL-SPEC-000827 Returns the normalized sum without changing its inputs.
  @satisfies PPL-SPEC-000829

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The sum of \p x and \p y.
*/
Time operator+(const Time& x, const Time& y);

/*! \brief
  Returns the difference of \p x and \p y or the null interval,
  if \p x is shorter than \p y.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The difference of \p x and \p y or the null interval, if \p x is shorter
  than \p y.
*/
/*!
  @satisfies PPL-SPEC-000828 Returns the saturated nonnegative difference without changing its inputs.
    @satisfies PPL-SPEC-000829
*/
Time operator-(const Time& x, const Time& y);

} // namespace Watchdog

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

/*! \brief
  A class for representing and manipulating nonnegative time intervals.

  The largest representable interval has LONG_MAX seconds and 999999
  microseconds. Normalization or addition that would exceed this interval
  calls std::abort, without constructing an exception: these operations
  can be used from the watchdog signal handler.
*/
/*!
  @satisfies PPL-SPEC-000821 Represents normalized exact nonnegative microseconds with independent scalar value ownership.
    @satisfies PPL-SPEC-000824
    @satisfies PPL-SPEC-000829
*/
class Parma_Polyhedra_Library::Implementation::Watchdog::Time {
public:
  /*! \brief
    Zero seconds.

    @satisfies PPL-SPEC-000822 Constructs the zero interval without allocating.
    @satisfies PPL-SPEC-000829
  */
  Time();

  /*! \brief
    Constructor taking a nonnegative number of centiseconds.

    @satisfies PPL-SPEC-000822 Converts nonnegative centiseconds exactly to the normalized value.
    @satisfies PPL-SPEC-000829

    \param centisecs
    The elapsed time in centiseconds.
  */
  explicit Time(long centisecs);

  /*! \brief
    Constructor with nonnegative seconds and microseconds.

    Normalizes microseconds into seconds. Calls std::abort if the resulting
    interval is not representable.
  */
  /*!
    @satisfies PPL-SPEC-000823 Normalizes nonnegative components and applies the fatal excessive-result policy.
      @satisfies PPL-SPEC-000829

    \param s
    The nonnegative seconds component.
    \param m
    The nonnegative microseconds component.
  */
  Time(long s, long m);

  /*! \brief
    Returns the number of whole seconds contained in the represented
    time interval.

    \return
    The number of whole seconds contained in the represented time interval.
  */
  /*!
    @satisfies PPL-SPEC-000825 Reports the normalized whole-second component.
  */
  long seconds() const;

  /*! \brief
    Returns the number of microseconds that, when added to the number
    of seconds returned by seconds(), give the represented time interval.

    \return
    The number of microseconds that, when added to the number of seconds
    returned by seconds(), give the represented time interval.
  */
  /*!
    @satisfies PPL-SPEC-000825 Reports the normalized residual microseconds.
  */
  long microseconds() const;

  /*! \brief
    Adds \p y to \p *this; calls std::abort if the sum is not representable.

    @satisfies PPL-SPEC-000827 Adds exact normalized values with supported self-aliasing and the stated fatal range policy.
    @satisfies PPL-SPEC-000829

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Time& operator+=(const Time& y) &;

  /*! \brief
    Subtracts \p y from \p *this; if \p *this is shorter than \p y,
    \p *this is set to the null interval.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  /*!
    @satisfies PPL-SPEC-000828 Subtracts exact interval values with saturation at zero.
      @satisfies PPL-SPEC-000829
  */
  Time& operator-=(const Time& y) &;

  /*! \brief
    Checks if all the invariants are satisfied.

    @satisfies PPL-SPEC-000825 Checks the nonnegative normalized component invariant.

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

private:
  //! Number of microseconds in a second.
  static constexpr long USECS_PER_SEC = 1000000L;

  //! Number of centiseconds in a second.
  static constexpr long CSECS_PER_SEC = 100L;

  //! Number of seconds.
  long secs;

  //! Number of microseconds.
  long microsecs;
};

#include "Time_inlines.hh"

#endif // !defined(PPL_TIME_DEFS_HH)
