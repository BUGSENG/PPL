/* Test Pointset_Powerset<Box>::geometrically_covers().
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

#include "ppl_test.hh"

namespace {

/*!
  \brief Check geometric powerset coverage across adjacent interval
    disjuncts.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001403
*/
bool
adjacent_intervals_cover_crossing_interval() {
  Variable x(0);

  Constraint_System cs1, cs2, cs3, cs4;
  cs1.insert(x >= 0);
  cs1.insert(x <= 4);
  cs2.insert(x >= 4);
  cs2.insert(x <= 6);
  cs3.insert(x >= 1);
  cs3.insert(x <= 5);
  TBox box1(cs1);
  TBox box2(cs2);
  TBox box3(cs3);

  Pointset_Powerset<TBox> ps12(1, EMPTY);
  ps12.add_disjunct(box1);
  ps12.add_disjunct(box2);

  Pointset_Powerset<TBox> ps3(1, EMPTY);
  ps3.add_disjunct(box3);

  using namespace IO_Operators;
  nout << "ps12 = " << ps12 << endl
       << " ps3 = " << ps3 << endl;

  if (ps12.geometrically_covers(ps3)) {

    nout << "ps12 covers ps3." << endl;

    return true;
  }
  else {

    nout << "ps12 does not cover ps3." << endl;

    return false;
  }
}

} // namespace

BEGIN_MAIN
  DO_TEST(adjacent_intervals_cover_crossing_interval);
END_MAIN
