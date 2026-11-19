/* Test operator<<(ostream&, const Box&).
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
#include <sstream>

namespace {

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \param box Box value compared with the independent geometric model.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
check_output(const TBox& box, const char* expected) {
  using IO_Operators::operator<<;
  std::ostringstream out;
  out << box;
  nout << "*** box output ***\n`" << out.str() << "'" << endl;
  if (!out || out.str() != expected) {
    nout << "Expected output:\n`" << expected << "'" << endl;
    return false;
  }
  return true;
}

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
format_finite_and_infinite_coordinate_bounds() {
  Variable x(0);
  Variable y(1);

  TBox box1(3);
  TBox box2(3);

  box1.add_constraint(x <= 3);

  box2.add_constraint(-y <= -2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  return check_output(box1,
                      "A in (-inf, 3], B in (-inf, +inf), C in (-inf, +inf)")
    && check_output(box2,
                    "A in (-inf, +inf), B in [2, +inf), C in (-inf, +inf)");
}

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
format_empty_and_contradictory_boxes() {
  Variable x(0);
  Variable y(1);

  TBox box1(0, EMPTY);
  TBox box2(3);
  TBox box3(3);

  box2.add_constraint(-y <= -2);

  box3.add_constraint(x <= 0);
  box3.add_constraint(-x <= -1);
  box3.add_constraint(y <= 3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");
  print_constraints(box3, "*** box3 ***");

  return check_output(box1, "false")
    && check_output(box2,
                    "A in (-inf, +inf), B in [2, +inf), C in (-inf, +inf)")
    && check_output(box3, "false");
}

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
empty_and_universe_dimensions() {
  for (dimension_type dimension : {0, 1, 3}) {
    if (!check_output(TBox(dimension, EMPTY), "false")
        || !check_output(TBox(dimension, UNIVERSE), "true")) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
singleton_open_and_half_line_coordinates() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(A == 2);
  box.add_constraint(B > -2);
  box.add_constraint(B <= 2);
  box.add_constraint(C >= -1);
  return check_output(box, "A in 2, B in (-2, 2], C in [-1, +inf)");
}

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
output_after_boundary_and_empty_state_changes() {
  const Variable A(0), B(1);
  TBox box(2);
  if (!check_output(box, "true")) return false;
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 3);
  if (!check_output(box, "A in [1, 3], B in (-inf, +inf)")) return false;
  box.add_constraint(A > 1);
  box.add_constraint(A < 3);
  box.add_constraint(B == -2);
  if (!check_output(box, "A in (1, 3), B in -2")) return false;
  box.topological_closure_assign();
  if (!check_output(box, "A in [1, 3], B in -2")) return false;
  box.unconstrain(A);
  if (!check_output(box, "A in (-inf, +inf), B in -2")) return false;
  box.unconstrain(B);
  if (!check_output(box, "true")) return false;
  box.add_constraint(A > 0);
  box.add_constraint(A <= 0);
  return check_output(box, "false");
}

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
output_after_dimension_changes() {
  const Variable A(0), B(1);
  TBox box(2);
  box.add_constraint(A == 1);
  box.add_constraint(B == 2);
  if (!check_output(box, "A in 1, B in 2")) return false;
  box.add_space_dimensions_and_embed(1);
  if (!check_output(box, "A in 1, B in 2, C in (-inf, +inf)")) return false;
  box.remove_space_dimensions(Variables_Set(A));
  if (!check_output(box, "A in 2, B in (-inf, +inf)")) return false;
  box.add_space_dimensions_and_project(1);
  if (!check_output(box, "A in 2, B in (-inf, +inf), C in 0")) return false;
  box.remove_higher_space_dimensions(0);
  return check_output(box, "true");
}

/*!
  \brief Check readable box output against literal endpoint descriptions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000969
*/
bool
stream_failure_and_recovery() {
  using IO_Operators::operator<<;
  TBox box(1);
  box.add_constraint(Variable(0) == 4);
  std::ostringstream out;
  out << "prefix:";
  out.setstate(std::ios::failbit);
  std::ostream& failed = out << box;
  if (&failed != &out || !out.fail() || out.str() != "prefix:") return false;
  out.clear();
  std::ostream& recovered = out << '[' << box << ']';
  nout << "*** recovered box output ***\n`" << out.str() << "'" << endl;
  return &recovered == &out && out.good() && out.str() == "prefix:[A in 4]";
}

} // namespace

BEGIN_MAIN
  DO_TEST(format_finite_and_infinite_coordinate_bounds);
  DO_TEST(format_empty_and_contradictory_boxes);
  DO_TEST(empty_and_universe_dimensions);
  DO_TEST(singleton_open_and_half_line_coordinates);
  DO_TEST(output_after_boundary_and_empty_state_changes);
  DO_TEST(output_after_dimension_changes);
  DO_TEST(stream_failure_and_recovery);
END_MAIN

