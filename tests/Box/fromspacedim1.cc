/* Test Box::Box(dimension_type, Degenerate_Element).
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
  \brief Check dimensioned box construction and supported dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-001644
*/
bool
construct_zero_dimensional_empty_shape() {
  TBox box(0, EMPTY);

  bool ok = (box.OK() && box.is_empty() && box.space_dimension() == 0);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief Check dimensioned box construction and supported dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-001644
*/
bool
construct_zero_dimensional_universe() {
  TBox box(0, UNIVERSE);

  bool ok = (box.OK() && box.is_universe() && box.space_dimension() == 0);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief Check dimensioned box construction and supported dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-001644
*/
bool
construct_positive_dimensional_empty_shape() {
  TBox box(4, EMPTY);

  bool ok = (box.OK() && box.is_empty() && box.space_dimension() == 4);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief Check dimensioned box construction and supported dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-001644
*/
bool
construct_positive_dimensional_universe() {
  TBox box(4, UNIVERSE);

  bool ok = (box.OK() && box.is_universe() && box.space_dimension() == 4);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief Check dimensioned box construction and supported dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-001644
*/
bool
reject_oversized_empty_box_dimension() {
  try {
    TBox box(not_a_dimension(), EMPTY);
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  \brief Check dimensioned box construction and supported dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-001644
*/
bool
reject_oversized_universe_dimension() {
  try {
    TBox box(not_a_dimension(), UNIVERSE);
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(construct_zero_dimensional_empty_shape);
  DO_TEST(construct_zero_dimensional_universe);
  DO_TEST(construct_positive_dimensional_empty_shape);
  DO_TEST(construct_positive_dimensional_universe);
  DO_TEST(reject_oversized_empty_box_dimension);
  DO_TEST(reject_oversized_universe_dimension);
END_MAIN
