/* Test Box::is_universe().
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
  @verifies PPL-SPEC-000959
*/
bool
constrained_shape_is_not_universe() {
  Variable x(0);
  Variable y(1);

  TBox box(4);
  box.add_constraint(-x <= 4);

  bool universe = box.is_universe();

  nout << "*** box.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return !universe;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
unconstrained_positive_dimension_is_universe() {
  TBox box(4);

  bool universe = box.is_universe();

  nout << "*** box.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return universe;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
unconstrained_zero_dimension_is_universe() {
  TBox box(0);

  bool universe = box.is_universe();

  nout << "*** box.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return universe;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
empty_shape_is_not_universe() {
  TBox box(20, EMPTY);

  bool universe = box.is_universe();

  nout << "*** box.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return !universe;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constrained_shape_is_not_universe);
  DO_TEST(unconstrained_positive_dimension_is_universe);
  DO_TEST(unconstrained_zero_dimension_is_universe);
  DO_TEST(empty_shape_is_not_universe);
END_MAIN
