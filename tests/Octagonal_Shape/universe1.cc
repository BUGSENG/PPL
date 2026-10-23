/* Test Octagonal_Shape::is_universe().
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

namespace {

/*!
    @verifies PPL-SPEC-001155
*/
bool
inconsistent_difference_bounds_are_not_universe() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oc(4);
  oc.add_constraint(-x <= 4);
  oc.add_constraint(y - x <= 0);
  oc.add_constraint(x - y <= -5);

  bool universe = oc.is_universe();

  nout << "*** oc.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return !universe;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
unconstrained_positive_dimension_is_universe() {
  TOctagonal_Shape oc(4);

  bool universe = oc.is_universe();

  nout << "*** oc.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return universe;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
a_bounded_pair_with_a_free_coordinate_is_not_universe() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc(3);
  oc.add_constraint(x >= 1);
  oc.add_constraint(y >= 1);
  oc.add_constraint(x <= 4);
  oc.add_constraint(y <= 4);

  bool universe = oc.is_universe();

  nout << "*** oc.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return !universe;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
unconstrained_zero_dimension_is_universe() {
  TOctagonal_Shape oc(0);

  bool universe = oc.is_universe();

  nout << "*** oc.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return universe;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
explicitly_empty_octagon_is_not_universe() {
  //  Variable x(0);

  TOctagonal_Shape oc(1, EMPTY);

  bool universe = oc.is_universe();

  nout << "*** oc.is_universe() ***" << endl;
  nout << (universe ? "true" : "false") << endl;

  return !universe;
}

} // namespace

BEGIN_MAIN
  DO_TEST(inconsistent_difference_bounds_are_not_universe);
  DO_TEST(unconstrained_positive_dimension_is_universe);
  DO_TEST(a_bounded_pair_with_a_free_coordinate_is_not_universe);
  DO_TEST(unconstrained_zero_dimension_is_universe);
  DO_TEST(explicitly_empty_octagon_is_not_universe);
END_MAIN
