/* Test Octagonal_Shape::integer_upper_bound_assign_if_exact().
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
#include <array>

namespace {

bool
test01() {
  Octagonal_Shape<mpz_class> oct_empty(0, EMPTY);
  Octagonal_Shape<mpz_class> oct_universe(0, UNIVERSE);

  // Testing all combinations for 0-dim polyhedra.
  bool ok = true;
  Octagonal_Shape<mpz_class> oct;

  // empty, empty
  oct = oct_empty;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_empty);
  ok &= (oct == oct_empty);
  print_constraints(oct, "*** empty union empty ***");

  // empty, universe
  oct = oct_empty;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_universe);
  ok &= (oct == oct_universe);
  print_constraints(oct, "*** empty union universe ***");

  // universe, empty
  oct = oct_universe;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_empty);
  ok &= (oct == oct_universe);
  print_constraints(oct, "*** universe union empty ***");

  // universe, universe
  oct = oct_universe;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_universe);
  ok &= (oct == oct_universe);
  print_constraints(oct, "*** universe union universe ***");

  return ok;
}

bool
test02() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= -2);
  oct1.add_constraint(x <= -1);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 1);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test03() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= -2);
  oct1.add_constraint(x <= 0);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test04() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x == 0);
  oct1.add_constraint(y == 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= -2);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct2);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test05() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(y == 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(y >= 2);
  oct2.add_constraint(y <= 4);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test06() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x == y);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x == 0);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test07() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= y);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test08() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= y);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x <= y);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test09() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Octagonal_Shape<mpz_class> oct(3, UNIVERSE);
  oct.add_constraint(x >= 0);
  oct.add_constraint(x <= 2);
  oct.add_constraint(y >= 0);
  oct.add_constraint(y <= 4);
  oct.add_constraint(z >= 0);
  oct.add_constraint(z <= 4);
  oct.add_constraint(x - y <= 2);
  oct.add_constraint(z - y <= 2);

  Octagonal_Shape<mpz_class> oct1(oct);
  oct1.add_constraint(z <= 3);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(oct);
  oct2.add_constraint(x - y <= 1);

  Octagonal_Shape<mpz_class> known_result(oct);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);

  ok &= (oct1 == oct);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test10() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Octagonal_Shape<mpz_class> oct(4, UNIVERSE);
  oct.add_constraint(x - y <= 4);
  oct.add_constraint(z - w <= 4);
  oct.add_constraint(x - w <= 5);
  oct.add_constraint(z <= 0);
  oct.add_constraint(z - y <= 1);
  oct.add_constraint(y + w >= -1);

  Octagonal_Shape<mpz_class> oct1(oct);
  oct1.add_constraint(x - y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(oct);
  oct2.add_constraint(z - w <= 2);

  Octagonal_Shape<mpz_class> known_result(oct);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == oct);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test11() {
  //  const dimension_type dim = 200;
  const dimension_type dim = 50;
  Constraint_System cs;
  for (dimension_type i = 1; i < dim; ++i) {
    Variable x(i);
    cs.insert(x >= 0);
    cs.insert(x <= 4);
  }

  Variable x(0);

  Octagonal_Shape<mpz_class> hypercube1(cs);
  hypercube1.add_constraint(x >= 0);
  hypercube1.add_constraint(x <= 4);

  Octagonal_Shape<mpz_class> hypercube2(cs);
  hypercube2.add_constraint(x >= 2);
  hypercube2.add_constraint(x <= 6);

  Octagonal_Shape<mpz_class> known_result(cs);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);

  bool ok = hypercube1.integer_upper_bound_assign_if_exact(hypercube2);

  ok &= (hypercube1 == known_result);

  print_constraints(hypercube1, "*** hyp1 ***");
  print_constraints(hypercube2, "*** hyp2 ***");

  return ok;
}

bool
test12() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(x <= 3);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);
  oct1.add_constraint(x - y <= 2);

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 3);
  oct2.add_constraint(x <= 6);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2)
    && (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*
  The following test shows that method
  Octagonal_Shape<T>::integer_upper_bound_assign_if_exact
  is not an upper bound operator (on the domain of rational shapes).
*/
bool
test13() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x + y <= 2);
  oct1.add_constraint(x - y <= 2);
  oct1.add_constraint(x + y >= 1);
  oct1.add_constraint(x - y >= 1);

  Octagonal_Shape<mpz_class> oct2(oct1);
  oct2.affine_image(x, x + 2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= 1);
  known_result.add_constraint(x <= 4);
  known_result.add_constraint(y == 0);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2)
    && (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

bool
test14() {
  const Variable x(0);
  const Variable y(1);
  const std::array<Linear_Expression, 4> directions = {{x, y, x + y, x - y}};
  const std::array<int, 4> bounds[] = {
    {0, 1, 0, 1}, {1, 2, 1, 2}, {-2, -1, -2, -1},
    {1, 1, 0, 0}, {0, 0, 1, 1}, {-2, 2, -1, 1},
    {-3, -1, 0, 2}, {-1, 3, -2, 0}
  };
  const Octagonal_Shape<mpz_class> empty(2, EMPTY);
  unsigned row = 0;
  for (const auto& b : bounds) {
    Octagonal_Shape<mpz_class> original(2);
    original.add_constraint(x >= -2);
    original.add_constraint(x <= 2);
    original.add_constraint(y >= -2);
    original.add_constraint(y <= 2);
    original.add_constraint(x + y >= b[0]);
    original.add_constraint(x + y <= b[1]);
    original.add_constraint(x - y >= b[2]);
    original.add_constraint(x - y <= b[3]);

    // Bagnara, Hill and Zaffanella, "An Improved Tight Closure Algorithm
    // for Integer Octagonal Constraints", VMCAI 2008, Theorems 2 and 3.
    // Tight closure gives the best octagonal bounds of the integer
    // solutions.  Compute these independently by exhaustive enumeration,
    // rather than by reproducing the graph algorithm or its rounding.
    bool has_point = false;
    std::array<int, 4> minima = {{0, 0, 0, 0}};
    std::array<int, 4> maxima = {{0, 0, 0, 0}};
    for (int vx = -2; vx <= 2; ++vx) {
      for (int vy = -2; vy <= 2; ++vy) {
        if (vx + vy < b[0] || vx + vy > b[1]
            || vx - vy < b[2] || vx - vy > b[3])
          continue;
        const std::array<int, 4> values = {{vx, vy, vx + vy, vx - vy}};
        for (unsigned j = 0; j < 4; ++j) {
          if (!has_point || values[j] < minima[j])
            minima[j] = values[j];
          if (!has_point || values[j] > maxima[j])
            maxima[j] = values[j];
        }
        has_point = true;
      }
    }
    Octagonal_Shape<mpz_class> expected(2, has_point ? UNIVERSE : EMPTY);
    if (has_point) {
      for (unsigned j = 0; j < 4; ++j) {
        expected.add_constraint(directions[j] >= minima[j]);
        expected.add_constraint(directions[j] <= maxima[j]);
      }
    }

    // Joining with empty invokes tight closure, in either operand order.
    Octagonal_Shape<mpz_class> forward(original);
    Octagonal_Shape<mpz_class> reverse(empty);
    if (!forward.integer_upper_bound_assign_if_exact(empty)
        || forward != expected
        || !reverse.integer_upper_bound_assign_if_exact(original)
        || reverse != expected
        // Tight closure must also be idempotent.
        || !forward.integer_upper_bound_assign_if_exact(empty)
        || forward != expected) {
      nout << "Wrong enumerated integer hull for bounds row " << row << endl;
      return false;
    }
    ++row;
  }
  return true;
}

bool
test15() {
  const Variable x(0);
  const Variable y(1);
  Octagonal_Shape<mpz_class> target(2);
  target.add_constraint(x + y >= 1);
  target.add_constraint(x + y <= 2);
  target.add_constraint(x - y >= 1);
  target.add_constraint(x - y <= 2);
  Octagonal_Shape<mpz_class> expected(2);
  expected.add_constraint(x >= 1);
  expected.add_constraint(x <= 2);
  expected.add_constraint(y == 0);

  for (unsigned i = 0; i < 2; ++i) {
    Octagonal_Shape<mpz_class> no_integer_points(2);
    if (i == 0) {
      // Rationally nonempty, but x = y = 1/2 is not integral.
      no_integer_points.add_constraint(x + y == 1);
      no_integer_points.add_constraint(x - y == 0);
    }
    else {
      // Rationally empty, but not yet closed: detect the contradiction
      // during the join rather than passing an already marked empty.
      no_integer_points.add_constraint(x + y <= 0);
      no_integer_points.add_constraint(x + y >= 1);
    }
    Octagonal_Shape<mpz_class> forward(target);
    Octagonal_Shape<mpz_class> reverse(no_integer_points);
    if (!forward.integer_upper_bound_assign_if_exact(no_integer_points)
        || forward != expected
        || !reverse.integer_upper_bound_assign_if_exact(target)
        || reverse != expected) {
      nout << "Wrong join with integer-infeasible operand " << i << endl;
      return false;
    }
  }
  return true;
}

bool
test16() {
  const Variable x(0);
  const Variable y(1);
  Octagonal_Shape<mpz_class> original(3);
  original.add_constraint(2*x <= 1);
  original.add_constraint(2*y >= 3);
  Octagonal_Shape<mpz_class> expected(3);
  expected.add_constraint(x <= 0);
  expected.add_constraint(y >= 2);
  const Octagonal_Shape<mpz_class> empty(3, EMPTY);
  // Positive and negative odd unary bounds tighten in opposite
  // directions.  The opposite bounds and the third variable stay free.
  return original.integer_upper_bound_assign_if_exact(empty)
    && original == expected;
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
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
END_MAIN
