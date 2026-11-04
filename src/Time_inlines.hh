/* Time class implementation: inline functions.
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

#ifndef PPL_TIME_INLINES_HH
#define PPL_TIME_INLINES_HH 1

#include <cassert>
#include <climits>
#include <cstdlib>

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Watchdog {

inline
Time::Time()
  : secs(0), microsecs(0) {
  assert(OK());
}

inline
Time::Time(long centisecs)
  : secs(centisecs / CSECS_PER_SEC),
    microsecs((centisecs % CSECS_PER_SEC) * (USECS_PER_SEC/CSECS_PER_SEC)) {
  assert(OK());
}

inline
Time::Time(long s, long m)
  : secs(s),
    microsecs(m) {
  if (microsecs >= USECS_PER_SEC) {
    const long whole_seconds = microsecs / USECS_PER_SEC;
    if (secs > (LONG_MAX - whole_seconds)) {
      std::abort();
    }
    secs += whole_seconds;
    microsecs %= USECS_PER_SEC;
  }
  assert(OK());
}

inline long
Time::seconds() const {
  return secs;
}

inline long
Time::microseconds() const {
  return microsecs;
}

inline Time&
Time::operator+=(const Time& y) & {
  // Normalize the microsecond sum with a carry into seconds, checking
  // the seconds range before committing the result.
  long r_microsecs = microsecs + y.microsecs;
  const long carry = (r_microsecs >= USECS_PER_SEC) ? 1L : 0L;
  if (secs > (LONG_MAX - y.secs - carry)) {
    std::abort();
  }
  const long r_secs = secs + y.secs + carry;
  if (carry != 0) {
    r_microsecs -= USECS_PER_SEC;
  }
  secs = r_secs;
  microsecs = r_microsecs;
  assert(OK());
  return *this;
}

inline Time&
Time::operator-=(const Time& y) & {
  // Clamp a negative mathematical difference to zero; otherwise borrow
  // one second when the microsecond difference is negative.
  if ((secs < y.secs) || ((secs == y.secs) && (microsecs < y.microsecs))) {
    secs = 0;
    microsecs = 0;
    return *this;
  }
  long r_secs = secs - y.secs;
  long r_microsecs = microsecs - y.microsecs;
  if (r_microsecs < 0) {
    --r_secs;
    r_microsecs += USECS_PER_SEC;
  }
  secs = r_secs;
  microsecs = r_microsecs;
  assert(OK());
  return *this;
}

inline Time
operator+(const Time& x, const Time& y) {
  Time z = x;
  z += y;
  return z;
}

inline Time
operator-(const Time& x, const Time& y) {
  Time z = x;
  z -= y;
  return z;
}

inline bool
operator==(const Time& x, const Time& y) {
  assert(x.OK() && y.OK());
  return (x.seconds() == y.seconds()) && (x.microseconds() == y.microseconds());
}

inline bool
operator!=(const Time& x, const Time& y) {
  assert(x.OK() && y.OK());
  return !(x == y);
}

inline bool
operator<(const Time& x, const Time& y) {
  assert(x.OK() && y.OK());
  return (x.seconds() < y.seconds())
    || ((x.seconds() == y.seconds()) && (x.microseconds() < y.microseconds()));
}

inline bool
operator<=(const Time& x, const Time& y) {
  return (x < y) || (x == y);
}

inline bool
operator>(const Time& x, const Time& y) {
  return y < x;
}

inline bool
operator>=(const Time& x, const Time& y) {
  return y <= x;
}

} // namespace Watchdog

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_TIME_INLINES_HH)
