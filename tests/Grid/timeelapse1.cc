/* Test Grid::time_elapse_assign().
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

// Zero dimension.
bool
test01() {
  Grid gr1(0);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(0);
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Zero dimension, second grid empty.
bool
test02() {
  Grid gr1(0);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(0, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(0, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// First grid empty.
bool
test03() {
  Variable A(0);

  Grid gr1(4, EMPTY);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(4);
  gr2.add_congruence(A %= 3);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(4, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Second grid empty.
bool
test04() {
  Variable A(0);

  Grid gr1(4);
  gr1.add_congruence(A %= 3);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(4, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(4, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Second grid a single point at the origin.
bool
test05() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A + 2*B %= 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2, EMPTY);
  gr2.add_grid_generator(grid_point());
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr(gr1);

  gr1.time_elapse_assign(gr2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}


// One dimension grids of equalities.
bool
test06() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 2);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_constraint(A == 1);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(1);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// One dimension grids with congruences.
bool
test07() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 2);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 0) / 3);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 2) / 3);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Multi-dimension grids.
bool
test08() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A - B %= 1) / 6);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((A %= 0) / 2);
  gr2.add_constraint(B == 0);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 1) / 2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Multi-dimension grids with denominators, in timeelapse2.

// Multi-dimension grids from generators in sub-optimal form.
bool
test09() {
  Variable A(0);
  Variable D(3);

  Grid gr1(4, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_point(2*A));
  gr1.add_grid_generator(grid_point(4*A));
  gr1.add_grid_generator(grid_point(D));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(4, EMPTY);
  gr2.add_grid_generator(grid_point(A));
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(4, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(D));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// A grid of a single point, where the position of the second grid
// causes the result to be more dense than the second grid.
bool
test10() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 2);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 1) / 3);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(1);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Space dimension exception.
bool
test11() {
  Grid gr1(1, EMPTY);
  gr1.add_grid_generator(grid_point());
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(19, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  try {
    gr1.time_elapse_assign(gr2);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Multi-dimension grids with denominators.
bool
test12() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_point(A + 2*B - 3*C, 3));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point(3*A - B + 4*C, 7));
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A + 2*B - 3*C, 3));
  known_gr.add_grid_generator(grid_point(3*A - B + 4*C, 7));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

bool
lazy_time_elapse_operands() {
  const Variable A(0), B(1);
  const Grid empty(2, EMPTY);
  bool ok = true;
  for (unsigned int operand = 0; operand != 2; ++operand) {
    Grid pending(2);
    pending.add_congruence((A %= 0) / 2);
    pending.add_congruence((A %= 1) / 2);
    Grid point_grid(2, EMPTY);
    point_grid.add_grid_generator(grid_point(A + B));
    Grid receiver(operand == 0 ? pending : point_grid);
    const Grid donor(operand == 0 ? point_grid : pending);
    const Grid saved_donor(donor);
    // Keep the contradiction pending until the operation under test.
    receiver.time_elapse_assign(donor);
    const Grid expected_donor(operand == 0 ? point_grid : empty);
    const bool geometry = receiver == empty;
    const bool preserved = donor == expected_donor && donor == saved_donor;
    const bool invariants = receiver.space_dimension() == 2 && receiver.OK()
      && donor.space_dimension() == 2 && donor.OK();
    nout << "lazy grid time elapse: empty-operand=" << operand
         << " geometry=" << geometry << " preserved=" << preserved
         << " invariants=" << invariants << '\n';
    ok = geometry && preserved && invariants && ok;
  }

  Grid receiver(2);
  receiver.add_constraint(2*A == 1);
  receiver.add_constraint(3*B == 1);
  const Grid input(receiver);
  Grid pending_donor(2);
  pending_donor.add_constraint(3*A == 1);
  pending_donor.add_constraint(2*B == -1);
  const Grid donor(pending_donor);
  const Grid saved_donor(donor);
  // For singleton grids p and q, the exact result is p+Z*q.
  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(3*A + 2*B, 6));
  expected.add_grid_generator(parameter(2*A - 3*B, 6));
  receiver.time_elapse_assign(donor);
  Grid expected_input(2, EMPTY);
  expected_input.add_grid_generator(grid_point(3*A + 2*B, 6));
  Grid expected_donor(2, EMPTY);
  expected_donor.add_grid_generator(grid_point(2*A - 3*B, 6));
  const bool geometry = receiver == expected;
  const bool preserved = input == expected_input
    && donor == expected_donor && donor == saved_donor;
  const bool invariants = receiver.space_dimension() == 2 && receiver.OK()
    && donor.space_dimension() == 2 && donor.OK();
  nout << "lazy grid time elapse: fractional-points geometry=" << geometry
       << " preserved=" << preserved << " invariants=" << invariants << '\n';
  return geometry && preserved && invariants && ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST_F8(test12);
  DO_TEST(lazy_time_elapse_operands);
END_MAIN
