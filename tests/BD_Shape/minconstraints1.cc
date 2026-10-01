/* Test BD_Shape<T> constraint and congruence minimization.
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
#include <algorithm>

namespace {

bool
test01() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);
  bds.add_constraint(B >= 0);
  bds.add_constraint(A - B >= -2);
  bds.add_constraint(A >= -3);
  bds.add_constraint(A <= 1);

  print_constraints(bds, "*** bds ***");

  const Constraint_System cs = bds.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** bds.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  C_Polyhedron ph_bds(cs);
  C_Polyhedron known_result(2);
  known_result.add_constraint(A == 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 3);

  bool ok = (num_constraints == 3 && ph_bds == known_result);

  return ok;
}

bool
test02() {
  TBD_Shape bds(0, UNIVERSE);

  print_constraints(bds, "*** bds ***");

  const Constraint_System cs = bds.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** bds.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  return num_constraints == 0;
}

bool
check_chain_exports(const Constraint_System& input) {
  TBD_Shape bds(3);
  bds.add_constraints(input);
  C_Polyhedron known_result(3);
  known_result.add_constraints(input);

  const Constraint_System original = bds.constraints();
  const Congruence_System equalities = bds.minimized_congruences();
  const Constraint_System minimized = bds.minimized_constraints();
  const Constraint_System cached = bds.constraints();

  const bool ok = C_Polyhedron(original) == known_result
    && C_Polyhedron(equalities) == known_result
    && C_Polyhedron(minimized) == known_result
    && C_Polyhedron(cached) == known_result;

  using namespace IO_Operators;
  nout << "*** Input equalities ***" << endl << input << endl
       << "*** Minimized congruences ***" << endl << equalities << endl
       << "*** Minimized constraints ***" << endl << minimized << endl;
  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Coefficient k = 4;
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_exact) {
    k = 1;
    k <<= std::numeric_limits<TBD_Shape::coefficient_type>::digits;
  }

  // Each equality offset is representable. With floating-point bounds,
  // their sum requires an extra significand bit: exporting an equality
  // directly between A and C must not use the rounded sum.
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    Constraint_System input;
    input.insert(A - B == sign*k);
    input.insert(B - C == sign);
    ok = check_chain_exports(input) && ok;
  }
  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  Coefficient k = 4;
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_exact) {
    k = 1;
    k <<= std::numeric_limits<TBD_Shape::coefficient_type>::digits;
  }

  // The predecessor of B is A, whose predecessor is the constant node.
  // Replacing B's binary equality by its rounded unary bound is unsound.
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    Constraint_System input;
    input.insert(A == sign*k);
    input.insert(B - A == sign);
    ok = check_chain_exports(input) && ok;
  }
  return ok;
}

// Use exact polyhedra both for equivalence and for the deletion test: two
// reductions agreeing with each other would not establish irredundancy.
bool
check_native_reduction(TBD_Shape& actual, const C_Polyhedron& expected) {
  const dimension_type dim = actual.space_dimension();
  const Constraint_System before = actual.constraints();
  const Constraint_System minimized = actual.minimized_constraints();
  const Constraint_System cached = actual.constraints();
  const Constraint_System repeated = actual.minimized_constraints();
  C_Polyhedron before_poly(dim), result(dim), cached_poly(dim), repeated_poly(dim);
  before_poly.add_constraints(before);
  result.add_constraints(minimized);
  cached_poly.add_constraints(cached);
  repeated_poly.add_constraints(repeated);
  bool irredundant = true;
  for (auto omitted = minimized.begin(); omitted != minimized.end(); ++omitted) {
    C_Polyhedron without(dim);
    for (auto i = minimized.begin(); i != minimized.end(); ++i)
      if (i != omitted)
        without.add_constraint(*i);
    irredundant = (without != result) && irredundant;
  }
  const bool ok = before_poly == expected && result == expected
    && cached_poly == expected && repeated_poly == expected
    && irredundant && actual.OK();
  using namespace IO_Operators;
  nout << "native reduction: equivalent=" << (result == expected)
       << ", irredundant=" << irredundant << "\n"
       << "*** Minimized native bounds ***\n" << minimized << "\n";
  return ok;
}

bool
check_native_reduction(dimension_type dim, const Constraint_System& input) {
  TBD_Shape actual(dim);
  actual.add_constraints(input);
  C_Polyhedron expected(dim);
  expected.add_constraints(input);
  return check_native_reduction(actual, expected);
}

void
native_chain_constants(Coefficient& large, Coefficient& small) {
  typedef TBD_Shape::coefficient_type N;
  large = 4;
  small = 1;
  if (!std::numeric_limits<N>::is_exact) {
    large = 1;
    large <<= std::numeric_limits<N>::digits;
  }
  else if (std::numeric_limits<N>::is_bounded) {
    large = 1;
    large <<= std::numeric_limits<N>::digits - 1;
    small = large;
  }
}

bool
test05() {
  Coefficient large, small;
  native_chain_constants(large, small);
  std::array<unsigned, 3> order = {{0, 1, 2}};
  bool ok = true;
  do {
    const Variable A(order[0]), B(order[1]), C(order[2]);
    for (int first : {-1, 1})
      for (int second : {-1, 1}) {
        Constraint_System input;
        input.insert(A-B == first*large);
        input.insert(B-C == second*small);
        ok = check_native_reduction(3, input) && ok;
      }
  } while (std::next_permutation(order.begin(), order.end()));
  // Also connect the constant node through a nonleader variable.
  for (int sign : {-1, 1}) {
    const Variable A(0), B(1);
    Constraint_System input;
    input.insert(B == sign*large);
    input.insert(A-B == sign*small);
    ok = check_native_reduction(3, input) && ok;
  }
  return ok;
}

bool
test06() {
  Coefficient large, small;
  native_chain_constants(large, small);
  const std::array<std::array<unsigned, 4>, 2> orders = {{{{0, 1, 2, 3}},
                                                       {{0, 2, 1, 3}}}};
  bool ok = true;
  for (const auto& order : orders) {
    const Variable A(order[0]), B(order[1]), C(order[2]), D(order[3]);
    for (int sign : {-1, 1})
      for (int negative : {0, 1}) {
        Constraint_System input;
        input.insert(sign*(B-A) <= large);
        input.insert(sign*(C-B) <= small);
        input.insert(sign*(D-C) <= -large);
        input.insert(sign*(A-D) <= -small-negative);
        // The four right-hand sides sum to zero or minus one. The exact
        // oracle therefore distinguishes an equality component from empty.
        ok = check_native_reduction(4, input) && ok;
      }
  }
  return ok;
}

bool
test07() {
  typedef TBD_Shape::coefficient_type N;
  const Variable B(0), C(1), D(2);
  Coefficient denominator = 1, numerator = 1;
  if (!std::numeric_limits<N>::is_integer) {
    denominator <<= std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits;
    numerator = (2*denominator)/3;
    if (numerator % 2 == 0)
      ++numerator;
  }
  bool ok = true;
  for (int sign : {-1, 1}) {
    Constraint_System input;
    input.insert(C-D == sign*2);
    input.insert(sign*denominator*(B-D) >= numerator);
    // This bound is exactly representable. Substituting the equality's
    // leader and rounding can weaken it by one ulp.
    ok = check_native_reduction(3, input) && ok;
  }
  const Variable A(3), E(4);
  Constraint_System mixed;
  mixed.insert(A-B == 1);
  mixed.insert(C-D == 2);
  mixed.insert(B-D <= 3);
  mixed.insert(D-B <= 5);
  mixed.insert(E-D <= 4);
  mixed.insert(B-E <= 1);
  return check_native_reduction(5, mixed) && ok;
}

bool
test08() {
  typedef TBD_Shape::coefficient_type N;
  if (std::numeric_limits<N>::is_exact)
    return true;
  const Variable A(0), B(1), C(2), D(3);
  Coefficient denominator = 1;
  denominator <<= std::numeric_limits<N>::digits + 2;
  TBD_Shape actual(4);
  actual.add_constraint(B-A == 1);
  actual.add_constraint(C-A == 1);
  actual.add_constraint(D-A == 1);
  actual.add_constraint(denominator*(B-C) <= -1);
  actual.remove_space_dimensions(Variables_Set(A));
  // The projected equality forest has zero offsets, but a retained tiny
  // bound contradicts it. Reduction must discover the empty exact set.
  return check_native_reduction(actual, C_Polyhedron(3, EMPTY));
}

bool
test09() {
  bool ok = true;
  for (dimension_type dim : {0U, 3U}) {
    TBD_Shape empty(dim, EMPTY), universe(dim);
    ok = check_native_reduction(empty, C_Polyhedron(dim, EMPTY)) && ok;
    ok = check_native_reduction(universe, C_Polyhedron(dim)) && ok;
  }
  const Variable A(0), B(1), C(2);
  Constraint_System input;
  input.insert(A-B == 1);
  input.insert(B >= 0);
  input.insert(B <= 3);
  input.insert(C >= -2);
  input.insert(C <= 2);
  TBD_Shape actual(3);
  actual.add_constraints(input);
  C_Polyhedron expected(3);
  expected.add_constraints(input);
  ok = check_native_reduction(actual, expected) && ok;
  // Both self-translation and replacement consume a previously reduced
  // shape. Their exact affine images provide independent cache checks.
  actual.affine_image(A, A+2);
  expected.affine_image(A, A+2);
  ok = check_native_reduction(actual, expected) && ok;
  actual.affine_image(A, B-1);
  expected.affine_image(A, B-1);
  ok = check_native_reduction(actual, expected) && ok;
  // A previously computed native mask must be invalidated by mutation.
  actual.add_constraint(B-C <= 1);
  expected.add_constraint(B-C <= 1);
  return check_native_reduction(actual, expected) && ok;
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
END_MAIN
