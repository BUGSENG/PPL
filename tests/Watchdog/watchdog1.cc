/* Some simple tests for the basic functionality of PPL::Watchdog.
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

#include "ppl_test.hh"
#include <csignal>

namespace {

volatile std::sig_atomic_t interrupt = 0;

void
do_interrupt() {
  interrupt = 1;
}

bool
test01() {
  const int csecs = 10;
  try {
    bool ok;
    {
      Watchdog w(csecs, do_interrupt);
      nout << static_cast<double>(csecs)/100.0 << " seconds watchdog" << endl;

      nout << "starting iteration... " << std::flush;
      for (unsigned long i = 0; i < 1000000000; ++i) {
        if (interrupt) {
          nout << "interrupted" << endl;
          ok = true;
          goto done;
        }
      }
      nout << "not interrupted" << endl;
      ok = false;
    done:
      ;
    }
    interrupt = 0;
    return ok;
  }
#if !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  catch (const std::logic_error& e) {
    nout << "std::logic_error caught (" << e.what() << ")" << endl;
    return true;
  }
#endif // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  catch (...) {
    return false;
  }
  // Should never get here.
}

bool
test02() {
  typedef Parma_Polyhedra_Library::Implementation::Watchdog::Time Time;
  const Time intervals[] = {
    Time(), Time(1), Time(2), Time(0, 999999), Time(1, 0),
    Time(1, 1), Time(0, 1000001), Time(120), Time(2, 0)
  };
  // Independent exact durations in microseconds; include a normalized
  // interval and equal-second intervals with different fractional parts.
  const long durations[] = {
    0, 10000, 20000, 999999, 1000000, 1000001, 1000001, 1200000, 2000000
  };
  const size_t count = sizeof(intervals) / sizeof(intervals[0]);
  bool ok = true;
  for (size_t i = 0; i != count; ++i) {
    for (size_t j = 0; j != count; ++j) {
      const Time& x = intervals[i];
      const Time& y = intervals[j];
      const long a = durations[i];
      const long b = durations[j];
      ok &= (x == y) == (a == b);
      ok &= (x != y) == (a != b);
      ok &= (x < y) == (a < b);
      ok &= (x <= y) == (a <= b);
      ok &= (x > y) == (a > b);
      ok &= (x >= y) == (a >= b);
    }
  }
  return ok;
}


} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
END_MAIN
