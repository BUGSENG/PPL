/* Test Grid::wrap_assign().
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

bool
test01() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x + 24 %= 8*y) / 2);
  gr.add_congruence((y %= 1) / 3);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  Grid known_result(2);
  known_result.add_congruence((x + 24 %= 8*y) / 2);
  known_result.add_congruence((y %= 0) / 1);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test02() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence(x + 24 %= 8*y);
  gr.add_congruence((y %= 1) / 2);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(3);
  known_result.add_congruence(x %= 0);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test03() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x + 24 %= 8*y) / 255);
  gr.add_congruence(x %= 0);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);

  Grid known_result(2);
  known_result.add_congruence(x %= 0);
  known_result.add_congruence((32*x + 3 %= y) / 255);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test04() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(4);
  gr.add_congruence((x %= 255) / 0);

  Variables_Set vars(x, w);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  Grid known_result(4);
  known_result.add_congruence((x %= 255) / 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test05() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr1(4);
  gr1.add_congruence((x %= 10) / 255);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_IMPOSSIBLE);

  Grid known_result(4);
  known_result.add_congruence((x %= 10) / 0);

  bool ok = (gr1 == known_result && gr2 == known_result);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

bool
test06() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr1(4);
  gr1.add_congruence((x %= 245) / 255);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_IMPOSSIBLE);

  Grid known_result1(4);
  known_result1.add_congruence((x %= 245) / 0);
  Grid known_result2(4);
  known_result2.add_congruence((x %= -10) / 0);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

bool
test07() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence(x + 24 %= 8*y);
  gr.add_congruence((y %= 1) / 0);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(3);
  known_result.add_congruence(x %= 0);
  known_result.add_congruence((y %= 1) / 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

// Expression with a greater space dimension than the grid.
bool
test08() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(3);
  gr.add_congruence((z == -2) / 0);
  gr.add_congruence((x ==  0) / 0);

  Variables_Set vars(x, w);

  try {
    gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Constraint with a greater space dimension than the grid.
bool
test09() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(3);
  gr.add_congruence((z == -2) / 0);
  gr.add_congruence((x ==  0) / 0);

  Constraint_System pcs;
  pcs.insert(x+y+z+w == 2);

  Variables_Set vars(x, y);

  try {
    gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED, &pcs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

bool
test10() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(4);
  gr.add_congruence((x %= 1) / 2);

  Constraint_System pcs;
  pcs.insert(x+y+z+w == 2);

  Variables_Set vars(x, w);

  // The constraint system pcs will be ignored.
  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &pcs);

  Grid known_result(4);
  known_result.add_congruence((x %= 1) / 2);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test11() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x %= 256) / 0);
  gr.add_congruence(y %= 0);

  Variables_Set vars(x);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(2);
  known_result.add_congruence((x %= 0) / 1);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test12() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x %= 256) / 0);
  gr.add_congruence(y %= 0);

  Variables_Set vars(x);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  Grid known_result(2);
  known_result.add_congruence((x %= 0) / 0);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test13() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x %= 25) / 0);
  gr.add_congruence(y %= 0);

  Variables_Set vars(x);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(2);
  known_result.add_congruence((x %= 25) / 0);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

bool
test14() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 245) / 255);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2);
  known_result1.add_congruence((x %= 0) / 1);
  Grid known_result2(2);
  known_result2.add_congruence((x %= 0) / 1);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

bool
test15() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 245) / 256);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2);
  known_result1.add_congruence((x %= 245) / 0);
  Grid known_result2(2);
  known_result2.add_congruence((x %= -11) / 0);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}


bool
test16() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((2*x %= 245) / 0);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2, EMPTY);
  Grid known_result2(2, EMPTY);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

bool
test17() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((4*x %= 3) / 2);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2, EMPTY);
  Grid known_result2(2, EMPTY);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

bool
test18() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((4*x %= 2) / 1);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2);
  known_result1.add_congruence((x %= 0) / 1);
  Grid known_result2(2);
  known_result2.add_congruence((x %= 0) / 1);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

bool
test19() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((2*x %= 245) / 0);
  Grid gr2(gr1);

  Variables_Set vars(x, y);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_UNDEFINED);

  Grid known_result1(2, EMPTY);
  Grid known_result2(2, EMPTY);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

bool
test20() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(4);
  gr.add_congruence((x %= 1) / 2);

  Constraint_System pcs;
  pcs.insert(x+y == 2);

  Variables_Set vars(x, w);

  // The constraint system pcs will be ignored.
  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &pcs);

  Grid known_result(4);
  known_result.add_congruence((x %= 1) / 2);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}


// These are literal representatives of the signed eight-bit interval.
// Wrapping subtracts a multiple of 256; impossible overflow discards
// out-of-range values, while undefined overflow forgets their value.
bool
test21() {
  const Variable A(0), B(1);
  struct Case {
    int value;
    int wrapped;
    bool in_range;
  };
  const Case cases[] = {{-129, 127, false}, {-128, -128, true},
                        {127, 127, true}, {128, -128, false},
                        {255, -1, false}, {256, 0, false},
                        {-257, -1, false}, {-256, 0, false}};
  bool ok = true;
  for (const auto& c : cases) {
    for (Bounded_Integer_Type_Overflow overflow :
         {OVERFLOW_WRAPS, OVERFLOW_IMPOSSIBLE, OVERFLOW_UNDEFINED}) {
      Grid actual(3);
      actual.add_constraint(A == c.value);
      actual.add_constraint(B == 2);
      const Variables_Set vars(A);
      actual.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, overflow);
      const bool empty = overflow == OVERFLOW_IMPOSSIBLE && !c.in_range;
      Grid expected(3, empty ? EMPTY : UNIVERSE);
      if (!empty) {
        expected.add_constraint(B == 2);
        if (overflow == OVERFLOW_WRAPS)
          expected.add_constraint(A == c.wrapped);
        else if (c.in_range)
          expected.add_constraint(A == c.value);
        else
          expected.add_congruence(A %= 0);
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "signed eight-bit constant " << c.value << ", overflow "
           << static_cast<int>(overflow) << ": " << case_ok << "\n";
      if (!case_ok) {
        print_congruences(actual, "*** actual signed constant wrap ***");
        print_congruences(expected, "*** expected signed constant wrap ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// Wrapping A in (1,2,3)+Z(6,2,0)+R(0,0,1) adds the 256A period.
// Thus B remains even and A-3B remains -5 modulo 256.
bool
test22() {
  const Variable A(0), B(1), C(2);
  Grid post(3, EMPTY);
  post.add_grid_generator(grid_point(A + 2*B + 3*C));
  post.add_grid_generator(parameter(6*A + 2*B));
  post.add_grid_generator(grid_line(C));
  Grid expected(3);
  expected.add_congruence((B %= 0) / 2);
  expected.add_congruence((A - 3*B %= -5) / 256);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(post);
    const Variables_Set vars(A);
    actual.wrap_assign(vars, BITS_8, representation, OVERFLOW_WRAPS);
    const bool case_ok = actual == expected && actual.OK();
    nout << "relational period wrap, representation "
         << static_cast<int>(representation) << ": " << case_ok << "\n";
    if (!case_ok) {
      print_congruences(actual, "*** actual relational wrap ***");
      print_congruences(expected, "*** expected relational wrap ***");
    }
    ok &= case_ok;
  }
  return ok;
}

// Only A is wrapped: B may remain fractional.  Enforcing A's
// integrality selects odd parameter indices; its 256 period then gives
// B=3/2+2Z and 2B-4A=-1 modulo 1024.
bool
test23() {
  const Variable A(0), B(1), C(2);
  Grid actual(3, EMPTY);
  actual.add_grid_generator(grid_point(A + B, 2));
  actual.add_grid_generator(parameter(A + 2*B, 2));
  actual.add_grid_generator(grid_line(C));
  const Variables_Set vars(A);
  actual.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  Grid expected(3);
  expected.add_congruence((2*B %= 3) / 4);
  expected.add_congruence((2*B - 4*A %= -1) / 1024);
  const bool ok = actual == expected && actual.OK();
  print_congruences(actual, "*** actual fractional relational wrap ***");
  print_congruences(expected, "*** expected fractional relational wrap ***");
  return ok;
}


// A period of 256 has exactly one representative in either eight-bit
// range.  The signed midpoint belongs to the negative half of that range.
bool
test24() {
  const Variable A(0), B(1);
  bool ok = true;
  for (int value : {128, 255}) {
    for (Bounded_Integer_Type_Representation representation :
         {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      Grid actual(3);
      actual.add_congruence((A %= value) / 256);
      actual.add_constraint(B == 2);
      const Variables_Set vars(A);
      actual.wrap_assign(vars, BITS_8, representation, OVERFLOW_WRAPS);
      const int expected_value = representation == UNSIGNED ? value
        : (value == 128 ? -128 : -1);
      Grid expected(3);
      expected.add_constraint(A == expected_value);
      expected.add_constraint(B == 2);
      const bool correct = actual == expected && actual.OK();
      nout << "periodic value " << value << ", representation "
           << static_cast<int>(representation) << ", expected "
           << expected_value << ": " << correct << "\n";
      print_congruences(actual, "*** actual periodic representative ***");
      ok &= correct;
    }
  }
  return ok;
}

// Integer input points of A=1/3+(256/3)Z form A=171+256Z.
bool fractional_period_representatives() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3, EMPTY);
    actual.add_grid_generator(grid_point(A + 6*B, 3));
    actual.add_grid_generator(parameter(256*A, 3));
    actual.add_grid_generator(grid_line(C));
    Grid initial(3);
    initial.add_congruence((3*A %= 1) / 256);
    initial.add_constraint(B == 2);
    const bool valid_initial = actual == initial && actual.OK();
    const Variables_Set vars(A);
    actual.wrap_assign(vars, BITS_8, representation, OVERFLOW_WRAPS);
    // Integer members require k=2 mod3 in (1+256*k)/3, giving171 mod256.
    const int expected_value = representation == UNSIGNED ? 171 : -85;
    Grid expected(3);
    expected.add_constraint(A == expected_value);
    expected.add_constraint(B == 2);
    const bool correct = valid_initial && actual == expected && actual.OK();
    nout << "fractional period, representation "
         << static_cast<int>(representation) << ", expected "
         << expected_value << ": " << correct << "\n";
    print_congruences(actual, "*** actual fractional-period representative ***");
    ok &= correct;
  }
  return ok;
}

// Exact integer residues for distinct reduced frequency/value denominators.
bool
fractional_period_controls() {
  const Variable A(0), B(1), C(2);
  struct Case {
    int value_numerator;
    int value_denominator;
    int frequency_denominator;
    int integral_rhs;
    int unsigned_value;
    int signed_value;
  };
  const Case cases[] = {{1, 5, 5, 1, 205, -51},
                        {2, 5, 15, 6, 154, -102},
                        {-1, 3, 3, -1, 85, 85},
                        {2, 1, 3, 6, 2, 2}};
  bool ok = true;
  for (const auto& c : cases) {
    for (Bounded_Integer_Type_Representation representation :
         {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      Grid actual(3, EMPTY);
      actual.add_grid_generator
        (grid_point(c.value_numerator*A + 2*c.value_denominator*B,
                    c.value_denominator));
      actual.add_grid_generator(parameter(256*A, c.frequency_denominator));
      actual.add_grid_generator(grid_line(C));
      Grid initial(3);
      initial.add_congruence
        ((c.frequency_denominator*A %= c.integral_rhs) / 256);
      initial.add_constraint(B == 2);
      const bool valid_initial = actual == initial && actual.OK();
      actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                         OVERFLOW_WRAPS);
      Grid expected(3);
      const int expected_value = representation == UNSIGNED
        ? c.unsigned_value : c.signed_value;
      expected.add_constraint(A == expected_value);
      expected.add_constraint(B == 2);
      const bool correct = valid_initial && actual == expected && actual.OK();
      nout << "fractional denominator " << c.frequency_denominator
           << ", value " << c.value_numerator << "/"
           << c.value_denominator << ", representation "
           << static_cast<int>(representation) << ": " << correct << "\n";
      if (!correct) {
        print_congruences(actual, "*** actual fractional residue ***");
        print_congruences(expected, "*** expected fractional residue ***");
      }
      ok &= correct;
    }
  }
  // A=1/2+(256/3)Z contains no integer: 6A=3 modulo512 is impossible.
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3, EMPTY);
    actual.add_grid_generator(grid_point(A + 4*B, 2));
    actual.add_grid_generator(parameter(256*A, 3));
    actual.add_grid_generator(grid_line(C));
    Grid initial(3);
    initial.add_congruence((6*A %= 3) / 512);
    initial.add_constraint(B == 2);
    const bool valid_initial = actual == initial && actual.OK();
    actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                       OVERFLOW_WRAPS);
    const Grid expected(3, EMPTY);
    const bool correct = valid_initial && actual == expected && actual.OK();
    nout << "fractional period without integer members, representation "
         << static_cast<int>(representation) << ": " << correct << "\n";
    ok &= correct;
  }
  return ok;
}

bool
fractional_impossible_representatives() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3);
    actual.add_congruence((3*A %= 1) / 256);
    actual.add_constraint(B == 2);
    const Grid initial(actual);
    actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                       OVERFLOW_IMPOSSIBLE);
    Grid expected(3);
    const int value = representation == UNSIGNED ? 171 : -85;
    expected.add_constraint(A == value);
    expected.add_constraint(B == 2);
    const bool correct = initial.contains(expected)
      && actual.contains(expected) && actual == expected && actual.OK();
    nout << "fractional impossible, representation "
         << static_cast<int>(representation) << ", expected " << value
         << ": " << correct << "\n";
    print_congruences(actual, "*** actual fractional impossible ***");
    print_congruences(expected, "*** expected fractional impossible ***");
    ok &= correct;
  }
  return ok;
}

bool
half_range_impossible_retains_both_values() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3);
    actual.add_congruence((A %= 0) / 128);
    actual.add_constraint(B == 2);
    const Grid initial(actual);
    Grid first(3);
    first.add_constraint(A == 0);
    first.add_constraint(B == 2);
    Grid second(3);
    const int second_value = representation == UNSIGNED ? 128 : -128;
    second.add_constraint(A == second_value);
    second.add_constraint(B == 2);
    const bool valid_initial = initial.contains(first)
      && initial.contains(second) && initial.OK();
    actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                       OVERFLOW_IMPOSSIBLE);
    // The documented Grid policy leaves a non-singleton projection unchanged.
    const bool correct = valid_initial && actual.contains(first)
      && actual.contains(second) && actual == initial && actual.OK();
    nout << "half-range impossible, representation "
         << static_cast<int>(representation) << ", valid values 0 and "
         << second_value << ": " << correct << "\n";
    print_congruences(actual, "*** actual half-range impossible ***");
    ok &= correct;
  }
  return ok;
}


bool
impossible_scalar_phase_counts() {
  const Variable A(0), B(1), C(2);
  struct Case {
    int numerator;
    int denominator;
    int offset;
    int unsigned_count;
    int signed_count;
    int unsigned_value;
    int signed_value;
  };
  // Counts and singleton values are literal solutions of q*A = n modulo p.
  // A count of two asks only that the documented non-singleton grid remains.
  const Case cases[] = {
    {200, 1, 1, 2, 1, 0, 1},
    {200, 1, 100, 1, 2, 100, 0},
    {512, 1, 300, 0, 0, 0, 0},
    {512, 3, 1, 1, 0, 171, 0},
    {512, 3, -1, 0, 0, 0, 0},
    {64, 3, 1, 4, 4, 0, 0}
  };
  bool ok = true;
  for (const Case& current : cases) {
    for (Bounded_Integer_Type_Representation representation :
         {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      Grid actual(3);
      actual.add_congruence((current.denominator*A %= current.offset)
                            / current.numerator);
      actual.add_constraint(B == 2);
      const Grid initial(actual);
      Grid expected(initial);
      const int count = representation == UNSIGNED
        ? current.unsigned_count : current.signed_count;
      const int value = representation == UNSIGNED
        ? current.unsigned_value : current.signed_value;
      if (count == 0)
        expected = Grid(3, EMPTY);
      else if (count == 1) {
        expected = Grid(3);
        expected.add_constraint(A == value);
        expected.add_constraint(B == 2);
      }
      else
        expected.add_congruence((A %= 0) / 1);
      actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                         OVERFLOW_IMPOSSIBLE);
      const bool correct = actual.OK() && expected.OK()
        && actual.space_dimension() == 3
        && initial.contains(expected) && actual == expected;
      nout << "impossible phase p=" << current.numerator
           << ", q=" << current.denominator << ", n=" << current.offset
           << ", representation=" << static_cast<int>(representation)
           << ", count=" << count << ": " << correct << "\n";
      print_congruences(actual, "*** actual scalar phase count ***");
      print_congruences(expected, "*** expected scalar phase count ***");
      ok &= correct;
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST_F8(test01);
  DO_TEST_F8(test02);
  DO_TEST_F8(test03);
  DO_TEST_F8(test04);
  DO_TEST_F8(test05);
  DO_TEST_F8(test06);
  DO_TEST_F8(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST_F8(test10);
  DO_TEST_F8(test11);
  DO_TEST_F8(test12);
  DO_TEST_F8(test13);
  DO_TEST_F16(test14);
  DO_TEST_F8(test15);
  DO_TEST_F8(test16);
  DO_TEST_F8(test17);
  DO_TEST_F8(test18);
  DO_TEST_F8(test19);
  DO_TEST_F8(test20);
  DO_TEST(test21);
  DO_TEST(test22);
  DO_TEST(test23);
  DO_TEST(test24);
  DO_TEST(fractional_period_representatives);
  DO_TEST(fractional_period_controls);
  DO_TEST(fractional_impossible_representatives);
  DO_TEST(half_range_impossible_retains_both_values);
  DO_TEST(impossible_scalar_phase_counts);
END_MAIN
