/* Test Octagonal_Shape::contains_integer_point().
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
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  Octagonal_Shape<mpz_class> oct(2);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

bool
test02() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  Octagonal_Shape<mpq_class> oct(2);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

bool
test03() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  TOctagonal_Shape oct(3);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  // NOTE: results depends on whether or not the rational constraints
  // on y have been approximated as integral constraints.
  typedef TOctagonal_Shape::coefficient_type_base T;
  return std::numeric_limits<T>::is_integer ? contains : !contains;
}

bool
test04() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y - 3*z <= 2);
  cs.insert(8*z - 8*y >= 7);

  Octagonal_Shape<mpq_class> oct(3);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

bool
test05() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(3*y - 3*x <= 2);
  cs.insert(8*x - 8*y >= 7);

  Octagonal_Shape<mpz_class> oct(2);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  oct.add_constraint(x <= 0);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

bool
test06() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  TOctagonal_Shape oct(3);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(x);
  to_be_removed.insert(y);
  to_be_removed.insert(z);
  oct.remove_space_dimensions(to_be_removed);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

template <typename T>
bool
test07() {
  // Bagnara, Hill and Zaffanella, "An Improved Tight Closure Algorithm
  // for Integer Octagonal Constraints", VMCAI 2008, Theorem 3:
  // rational consistency does not suffice when tight coherence fails.
  // Here 2*x = sum + difference and 2*y = sum - difference, so the
  // unique rational solution is integral exactly when the parities agree.
  const std::array<int, 2> sums_and_differences[] = {
    {-3, -2}, {-3, -1}, {-1, 0}, {0, 0},
    {1, 0}, {1, 1}, {3, 2}, {3, 3}
  };
  // Leave the first dimension unbounded, so the consistency check must
  // also pass over infinite bounds before reaching the decisive pair.
  const Variable x(1);
  const Variable y(2);
  for (const auto& pair : sums_and_differences) {
    const int sum = pair[0];
    const int difference = pair[1];
    Octagonal_Shape<T> oct(3);
    oct.add_constraint(x + y == sum);
    oct.add_constraint(x - y == difference);
    const bool expected = ((sum + difference) % 2 == 0);
    if (oct.is_empty() || oct.contains_integer_point() != expected
        // An integer-feasibility query must not remove rational points.
        || oct.is_empty() || oct.contains_integer_point() != expected) {
      nout << "Wrong parity result: sum=" << sum
           << ", difference=" << difference << endl;
      return false;
    }
    // Invalidate the cached closure with a genuinely inconsistent bound.
    oct.add_constraint(2*x <= sum + difference - 1);
    if (oct.contains_integer_point() || !oct.is_empty())
      return false;
  }
  return true;
}

bool
test08() {
  const Variable x(0);
  const Variable y(1);
  // Each row bounds d*(x+y) and d*(x-y), respectively.  The boxes make
  // the 25 integer points below an exhaustive oracle, not a sample.
  // Include integral and fractional bounds, feasible strips, rational
  // singleton parity conflicts and contradictions exposed by rounding.
  const std::array<int, 5> bounds[] = {
    {-3, 3, -3, 3, 1}, {1, 1, 0, 0, 1}, {1, 1, 1, 1, 1},
    {-3, -3, -1, -1, 1}, {-3, -3, 0, 0, 1},
    {1, 2, 0, 0, 3}, {1, 7, 0, 0, 3},
    {-7, -1, 0, 0, 3}, {-4, -1, -4, 1, 3},
    {0, 0, 1, 2, 3}, {0, 0, 1, 7, 3}
  };
  unsigned row = 0;
  for (const auto& b : bounds) {
    Octagonal_Shape<mpq_class> oct(2);
    oct.add_constraint(x >= -2);
    oct.add_constraint(x <= 2);
    oct.add_constraint(y >= -2);
    oct.add_constraint(y <= 2);
    oct.add_constraint(b[4]*(x + y) >= b[0]);
    oct.add_constraint(b[4]*(x + y) <= b[1]);
    oct.add_constraint(b[4]*(x - y) >= b[2]);
    oct.add_constraint(b[4]*(x - y) <= b[3]);
    bool expected = false;
    for (int vx = -2; vx <= 2; ++vx)
      for (int vy = -2; vy <= 2; ++vy)
        if (b[0] <= b[4]*(vx + vy) && b[4]*(vx + vy) <= b[1]
            && b[2] <= b[4]*(vx - vy) && b[4]*(vx - vy) <= b[3])
          expected = true;

    const Octagonal_Shape<mpq_class> original(oct);
    if (oct.contains_integer_point() != expected || oct != original) {
      nout << "Wrong enumerated feasibility for bounds row " << row << endl;
      return false;
    }
    ++row;
  }
  return true;
}

template <typename T>
bool
test09() {
  if (!Octagonal_Shape<T>(0).contains_integer_point()
      || Octagonal_Shape<T>(0, EMPTY).contains_integer_point()
      || !Octagonal_Shape<T>(3).contains_integer_point()
      || Octagonal_Shape<T>(3, EMPTY).contains_integer_point())
    return false;

  const Variable x(1);
  Octagonal_Shape<T> upper(3);
  upper.add_constraint(2*x <= 1);
  Octagonal_Shape<T> lower(3);
  lower.add_constraint(2*x >= -1);
  Octagonal_Shape<T> bounded(3);
  bounded.add_constraint(2*x >= 1);
  bounded.add_constraint(2*x <= 3);
  // Odd unary bounds do not alone imply inconsistency: the opposite
  // bound can be infinite or leave space for the integer point x = 1.
  return upper.contains_integer_point() && lower.contains_integer_point()
    && bounded.contains_integer_point();
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07<mpz_class>);
  DO_TEST(test07<mpq_class>);
  DO_TEST(test08);
  DO_TEST(test09<mpz_class>);
  DO_TEST(test09<mpq_class>);
END_MAIN
