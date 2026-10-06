/* Test Octagonal_Shape<T>::minimized_constraints().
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
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 1);
  oct.add_constraint(B >= 0);
  oct.add_constraint(A - B >= -2);
  oct.add_constraint(A >= -3);
  oct.add_constraint(A <= 1);

  print_constraints(oct, "*** oct ***");

  const Constraint_System cs = oct.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** oct.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  C_Polyhedron ph_oct(cs);
  C_Polyhedron known_result(2);
  known_result.add_constraint(A == 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 3);

  bool ok = (num_constraints == 3 && known_result == ph_oct);

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 2);
  oct.add_constraint(B == 3);
  oct.add_constraint(A - B == -1);
  oct.add_constraint(A + B == 5);

  print_constraints(oct, "*** oct ***");

  const Constraint_System cs = oct.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** oct.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  C_Polyhedron ph_oct(cs);
  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(A - B <= -1);
  known_result.add_constraint(B <= 3);

  bool ok = (known_result == ph_oct);
  // A point can have several irredundant bases: do not freeze one basis's
  // arbitrary cardinality. Removing any returned constraint must enlarge it.
  for (auto omitted = cs.begin(); omitted != cs.end(); ++omitted) {
    C_Polyhedron without(2);
    for (auto i = cs.begin(); i != cs.end(); ++i) {
      if (i != omitted) {
        without.add_constraint(*i);
      }
    }
    ok = (without != ph_oct) && ok;
  }

  return ok;
}

bool
test03() {
  TOctagonal_Shape oc(0, UNIVERSE);

  print_constraints(oc, "*** oc ***");

  const Constraint_System cs = oc.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** oc.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  return num_constraints == 0;
}


// An exact polyhedron reconstructed from the raw matrix export is an
// independent oracle for the represented set, including rounded insertion.
template <typename T>
bool
check_equalities(Octagonal_Shape<T>& actual, const C_Polyhedron& expected) {
  const dimension_type dim = actual.space_dimension();
  const Congruence_System cgs = actual.minimized_congruences();
  C_Polyhedron hull(dim);
  dimension_type count = 0;
  bool equalities = true;
  for (auto i = cgs.begin(); i != cgs.end(); ++i) {
    equalities = i->is_equality() && equalities;
    if (i->is_equality()) {
      hull.add_constraint(Constraint(*i));
    }
    ++count;
  }
  const bool ok = equalities && hull.contains(expected)
    && actual.affine_dimension() == expected.affine_dimension()
    && hull.affine_dimension() == expected.affine_dimension()
    && (expected.is_empty() ? hull.is_empty()
        : count == dim - expected.affine_dimension());
  if (!ok) {
    print_congruences(cgs, "*** Inexact affine-hull export ***");
    print_constraints(expected, "*** Expected represented set ***");
  }
  return ok;
}

template <typename T>
bool
check_reduction(Octagonal_Shape<T>& actual, const C_Polyhedron& expected) {
  const dimension_type dim = actual.space_dimension();
  const Constraint_System minimized = actual.minimized_constraints();
  C_Polyhedron result(dim);
  result.add_constraints(minimized);
  bool irredundant = true;
  for (auto omitted = minimized.begin(); omitted != minimized.end(); ++omitted) {
    C_Polyhedron without(dim);
    for (auto i = minimized.begin(); i != minimized.end(); ++i) {
      if (i != omitted) {
        without.add_constraint(*i);
      }
    }
    irredundant = (without != result) && irredundant;
  }
  const bool ok = result == expected && irredundant
    && C_Polyhedron(actual.constraints()) == expected;
  if (!ok) {
    print_constraints(minimized, "*** Inexact or redundant minimized export ***");
    print_constraints(expected, "*** Expected represented set ***");
  }
  return ok;
}

template <typename T>
bool
check_exports(Octagonal_Shape<T>& original, const C_Polyhedron& expected) {
  Octagonal_Shape<T> congruences_first(original), reduction_first(original);
  bool ok = C_Polyhedron(original.constraints()) == expected;
  ok = check_equalities(congruences_first, expected) && ok;
  ok = C_Polyhedron(congruences_first.constraints()) == expected && ok;
  ok = check_reduction(congruences_first, expected) && ok;
  ok = check_equalities(congruences_first, expected) && ok;
  ok = check_reduction(congruences_first, expected) && ok;
  ok = check_reduction(reduction_first, expected) && ok;
  ok = check_equalities(reduction_first, expected) && ok;
  ok = check_reduction(reduction_first, expected) && ok;
  ok = congruences_first.OK() && reduction_first.OK() && ok;
  return C_Polyhedron(congruences_first.constraints()) == expected
    && C_Polyhedron(reduction_first.constraints()) == expected && ok;
}

template <typename T>
bool
check_exports(dimension_type dim, const Constraint_System& input) {
  Octagonal_Shape<T> actual(dim);
  actual.add_constraints(input);
  C_Polyhedron expected(dim);
  expected.add_constraints(input);
  return check_exports<T>(actual, expected);
}

template <typename T>
void
chain_offsets(Coefficient& large, Coefficient& small) {
  typedef typename Octagonal_Shape<T>::coefficient_type N;
  large = 4;
  small = 1;
  if (!std::numeric_limits<N>::is_exact) {
    large = 1;
    large <<= std::numeric_limits<N>::digits;
  }
  else if (std::numeric_limits<N>::is_bounded) {
    // The initial binary and doubled unary bounds remain finite. Longer
    // paths may still exceed the native range and must not invent equalities.
    large = 1;
    large <<= std::numeric_limits<N>::digits - 2;
    small = large;
  }
}

template <typename T>
bool
run_test04() {
  Coefficient large, small;
  chain_offsets<T>(large, small);
  std::array<unsigned, 3> order = {{0, 1, 2}};
  bool ok = true;
  do {
    const Variable A(order[0]), B(order[1]), C(order[2]);
    for (int sign : {-1, 1}) {
      for (int b_sign : {-1, 1}) {
        for (int c_sign : {-1, 1}) {
          Constraint_System input;
          input.insert(A - b_sign*B == sign*large);
          input.insert(b_sign*B - c_sign*C == sign*small);
          // The equality offsets are exactly representable individually;
          // the leader-star offset can require another significand bit.
          ok = check_exports<T>(3, input) && ok;
        }
      }
    }
  } while (std::next_permutation(order.begin(), order.end()));
  return ok;
}

template <typename T>
bool
run_test05() {
  Coefficient large, small;
  chain_offsets<T>(large, small);
  bool ok = true;
  for (unsigned anchor : {0U, 1U}) {
    const Variable A(anchor), B(1-anchor);
    for (int sign : {-1, 1}) {
      for (int b_sign : {-1, 1}) {
        Constraint_System input;
        input.insert(A == sign*large);
        input.insert(b_sign*B - A == sign*small);
        // A fixed variable connects the positive and negative classes;
        // replacing this binary equality by a rounded unary one is unsound.
        ok = check_exports<T>(3, input) && ok;
      }
    }
  }
  // Two fixed coordinates can occupy separate tight signed components
  // when every connecting sum and difference rounds at the larger value.
  typedef typename Octagonal_Shape<T>::coefficient_type N;
  Coefficient denominator = 1;
  if (!std::numeric_limits<N>::is_integer) {
    denominator <<= std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits;
  }
  const Variable A(0), B(1);
  Constraint_System fixed;
  fixed.insert(A == large);
  fixed.insert(denominator*B == 1);
  ok = check_exports<T>(3, fixed) && ok;
  // Integer bounds still describe rational coordinates. Odd doubled unary
  // bounds can leave distinct singular classes even with unbounded integers.
  for (int numerator : {1, 3}) {
    Constraint_System halves;
    halves.insert(A == 4);
    halves.insert(2*B == numerator);
    ok = check_exports<T>(2, halves) && ok;
    ok = check_exports<T>(3, halves) && ok;
  }
  // Separately rounded unary halves can be too loose for integer storage;
  // the combined half-sum must still recognize this proper rational box.
  Constraint_System odd_box;
  odd_box.insert(A >= 0);
  odd_box.insert(2*A <= 1);
  odd_box.insert(B >= 0);
  odd_box.insert(2*B <= 1);
  return check_exports<T>(2, odd_box) && ok;
}

template <typename T>
bool
run_test06() {
  Coefficient large, small;
  chain_offsets<T>(large, small);
  const std::array<std::array<unsigned, 4>, 2> orders = {{{{0, 1, 2, 3}},
                                                       {{0, 2, 1, 3}}}};
  bool ok = true;
  for (const auto& order : orders) {
    const Variable A(order[0]), B(order[1]), C(order[2]), D(order[3]);
    for (int sign : {-1, 1}) {
      for (int b_sign : {-1, 1}) {
        for (int negative : {0, 1}) {
          Constraint_System input;
          input.insert(sign*(b_sign*B - A) <= large);
          input.insert(sign*(C - b_sign*B) <= small);
          input.insert(sign*(D - C) <= -large);
          input.insert(sign*(A - D) <= -small-negative);
          // The exact sum is zero or minus one. Floating closure need not
          // store every equality offset exactly; its native basis must do so.
          ok = check_exports<T>(4, input) && ok;
        }
      }
    }
  }
  // A floating half-step zero cycle can have no native opposite-bound
  // pair. The raw set remains the oracle when integer insertion rounds.
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System halves;
  halves.insert(B-A <= large);
  halves.insert(2*(C-B) <= 1);
  halves.insert(D-C <= -large);
  halves.insert(2*(A-D) <= -1);
  Octagonal_Shape<T> hidden(halves);
  const C_Polyhedron represented(hidden.constraints());
  return check_exports<T>(hidden, represented) && ok;
}

template <typename T>
bool
run_test07() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  Constraint_System mixed;
  mixed.insert(A+B == 1);
  mixed.insert(C-D == 2);
  mixed.insert(B-D <= 3);
  mixed.insert(D-B <= 5);
  mixed.insert(E+D <= 4);
  mixed.insert(B-E <= 1);
  bool ok = check_exports<T>(5, mixed);

  // Substituting an equality into an inequality must not lose a bound.
  typedef typename Octagonal_Shape<T>::coefficient_type N;
  if (!std::numeric_limits<N>::is_exact) {
    // The three-edge sum is exactly -1, but both rounded two-edge splits
    // are 0. The direct bound must still be recognized as redundant.
    Coefficient large, small;
    chain_offsets<T>(large, small);
    Constraint_System acyclic;
    acyclic.insert(B-A <= large);
    acyclic.insert(C-B <= 1);
    acyclic.insert(D-C <= -large-2);
    acyclic.insert(D-A <= -1);
    ok = check_exports<T>(4, acyclic) && ok;
  }
  Coefficient denominator = 1, numerator = 1;
  if (!std::numeric_limits<N>::is_integer) {
    denominator <<= std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits;
    numerator = (2*denominator)/3;
    if (numerator % 2 == 0) {
      ++numerator;
    }
  }
  for (int sign : {-1, 1}) {
    Constraint_System input;
    input.insert(C-D == sign*2);
    input.insert(sign*denominator*(B+D) >= numerator);
    ok = check_exports<T>(4, input) && ok;
  }
  // Dense fractional systems exercise both an origin-interior shape and a
  // translated shape with negative bounds. Rounded insertion uses a raw oracle.
  for (bool translated : {false, true}) {
    Constraint_System dense_input;
    for (dimension_type i = 0; i < 4; ++i) {
      const int center_i = translated ? int(i % 3) : 0;
      dense_input.insert(Variable(i) >= center_i-3);
      dense_input.insert(Variable(i) <= center_i+3);
      for (dimension_type j = 0; j < i; ++j) {
        const int center_j = translated ? int(j % 3) : 0;
        const int offset = center_i-center_j;
        const int slack = 1 + int((i + 2*j) % 5);
        dense_input.insert(3*(Variable(i)-Variable(j)) <= 3*offset+slack);
        dense_input.insert(3*(Variable(j)-Variable(i)) <= -3*offset+slack);
        dense_input.insert(3*(Variable(i)+Variable(j))
                           <= 3*(center_i+center_j)+slack);
      }
    }
    Octagonal_Shape<T> dense(dense_input);
    const C_Polyhedron dense_represented(dense.constraints());
    C_Polyhedron dense_original(4);
    dense_original.add_constraints(dense_input);
    ok = dense_represented.contains(dense_original)
      && check_exports<T>(dense, dense_represented) && ok;
  }

  // When insertion rounds a rational bound, its raw export determines the
  // represented set; the original rational halfspace is only a soundness check.
  Octagonal_Shape<T> rounded(3);
  rounded.add_constraint(3*(A+B) <= 1);
  rounded.add_constraint(B-C == 1);
  const C_Polyhedron represented(rounded.constraints());
  C_Polyhedron input(3);
  input.add_constraint(3*(A+B) <= 1);
  input.add_constraint(B-C == 1);
  return represented.contains(input)
    && check_exports<T>(rounded, represented) && ok;
}

template <typename T>
bool
run_test08() {
  bool ok = true;
  for (dimension_type dim : {0U, 3U}) {
    Octagonal_Shape<T> empty(dim, EMPTY), universe(dim);
    ok = check_exports<T>(empty, C_Polyhedron(dim, EMPTY)) && ok;
    ok = check_exports<T>(universe, C_Polyhedron(dim)) && ok;
  }
  const Variable A(0), B(1), C(2);
  Constraint_System input;
  input.insert(A+B == 1);
  input.insert(B >= 0);
  input.insert(B <= 3);
  input.insert(C >= -2);
  input.insert(C <= 2);
  Octagonal_Shape<T> actual(3);
  actual.add_constraints(input);
  C_Polyhedron expected(3);
  expected.add_constraints(input);
  ok = check_exports<T>(actual, expected) && ok;
  actual.minimized_constraints();
  actual.affine_image(A, A+2);
  expected.affine_image(A, A+2);
  ok = check_exports<T>(actual, expected) && ok;
  actual.minimized_constraints();
  actual.add_constraint(B-C <= 1);
  expected.add_constraint(B-C <= 1);
  return check_exports<T>(actual, expected) && ok;
}


// Reduction also supplies native bounds to these core consumers. Compare
// represented sets directly, without invoking another octagon query as oracle.
template <typename T>
bool
check_context_export_consumer(Octagonal_Shape<T> x,
                              const Octagonal_Shape<T>& context) {
  const C_Polyhedron before(x.constraints()), saved_context(context.constraints());
  C_Polyhedron expected(before);
  expected.intersection_assign(saved_context);
  const bool result = x.simplify_using_context_assign(context);
  const C_Polyhedron simplified(x.constraints());
  C_Polyhedron actual(simplified);
  actual.intersection_assign(saved_context);
  return simplified.contains(before) && actual == expected
    && C_Polyhedron(context.constraints()) == saved_context
    && (result || expected.is_empty());
}

template <typename T>
bool
check_widening_export_consumer(Octagonal_Shape<T> x,
                               const Octagonal_Shape<T>& previous) {
  const C_Polyhedron before(x.constraints()), old(previous.constraints());
  if (!before.contains(old)) {
    return false;
  }
  x.BHMZ05_widening_assign(previous);
  const C_Polyhedron result(x.constraints());
  return result.contains(before) && result.contains(old)
    && C_Polyhedron(previous.constraints()) == old;
}

template <typename T>
bool
run_test09() {
  const Variable A(0), B(1), C(2), D(3);
  Coefficient large, small;
  chain_offsets<T>(large, small);
  Octagonal_Shape<T> chain(3);
  chain.add_constraint(A-B == large);
  chain.add_constraint(B-C == small);
  Octagonal_Shape<T> context(3);
  context.add_constraint(C >= 0);
  bool ok = check_context_export_consumer(chain, context);
  Octagonal_Shape<T> disjoint(chain), negative(3);
  disjoint.add_constraint(C >= 0);
  negative.add_constraint(C <= -1);
  ok = check_context_export_consumer(disjoint, negative) && ok;

  Octagonal_Shape<T> larger(chain), smaller(chain);
  larger.add_constraint(C >= -1);
  larger.add_constraint(C <= 3);
  smaller.add_constraint(C >= 0);
  smaller.add_constraint(C <= 2);
  ok = check_widening_export_consumer(larger, smaller) && ok;

  typedef typename Octagonal_Shape<T>::coefficient_type N;
  Coefficient denominator = 1, numerator = 1;
  if (!std::numeric_limits<N>::is_integer) {
    denominator <<= std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits;
    numerator = (2*denominator)/3;
    if (numerator % 2 == 0) {
      ++numerator;
    }
  }
  Octagonal_Shape<T> nonleader(4), dyadic_context(4);
  nonleader.add_constraint(C-D == -2);
  nonleader.add_constraint(-denominator*(B+D) >= numerator);
  dyadic_context.add_constraint(B >= 0);
  dyadic_context.add_constraint(D <= 3);
  return check_context_export_consumer(nonleader, dyadic_context) && ok;
}


template <typename T>
bool
run_test10() {
  const Variable A(0), B(1);
  // Missing unary bounds must not turn a proper, unbounded set into an
  // affine equality. The third coordinate is completely unconstrained.
  Constraint_System partial;
  partial.insert(A >= 1);
  partial.insert(A <= 2);
  partial.insert(A-B <= 1);
  bool ok = check_exports<T>(3, partial);

  // A finite interval combined with an equality has dimension one, even
  // though each coordinate separately has distinct finite endpoints.
  Constraint_System line;
  line.insert(A >= 0);
  line.insert(A <= 1);
  line.insert(A-B == 1);
  ok = check_exports<T>(2, line) && ok;

  // Integer bounds also represent fractional interior points.
  Constraint_System unit_box;
  unit_box.insert(A >= 0);
  unit_box.insert(A <= 1);
  unit_box.insert(B >= -2);
  unit_box.insert(B <= -1);
  ok = check_exports<T>(2, unit_box) && ok;

  typedef typename Octagonal_Shape<T>::coefficient_type N;
  if (!std::numeric_limits<N>::is_integer) {
    // These exactly representable dyadic intervals remain full dimensional
    // although neither contains an integer or a quarter-integer point.
    Constraint_System narrow;
    narrow.insert(64*A >= 1);
    narrow.insert(64*A <= 2);
    narrow.insert(64*B >= -6);
    narrow.insert(64*B <= -4);
    ok = check_exports<T>(2, narrow) && ok;
  }
  if (std::numeric_limits<N>::digits >= 53
      || (std::numeric_limits<N>::is_exact
          && !std::numeric_limits<N>::is_bounded)) {
    // Large opposite coordinates require accurate sums and differences.
    // Translating their centers by one must preserve their dimension and
    // the exact represented intervals on either side of the large value.
    Coefficient large = 1;
    large <<= 50;
    for (int offset : {-1, 0, 1}) {
      const Coefficient center = large + offset;
      Constraint_System translated;
      translated.insert(A >= center-1);
      translated.insert(A <= center+1);
      translated.insert(B >= -center-1);
      translated.insert(B <= -center+1);
      ok = check_exports<T>(2, translated) && ok;
    }
  }
  return ok;
}


template <typename T>
bool
run_test11() {
  const Variable A(0), B(1);
  Constraint_System trapezoid;
  trapezoid.insert(A >= 0);
  trapezoid.insert(2*A <= 1);
  trapezoid.insert(A <= B);
  trapezoid.insert(B <= 1);
  trapezoid.insert(B >= 0);
  Octagonal_Shape<T> actual(2);
  actual.add_constraints(trapezoid);

  // B >= 0 is implied by A >= 0 and A <= B. The half-integer upper bound
  // on A can round cached binary bounds outward with integer storage;
  // minimized exports must still describe these four exact vertices.
  Generator_System vertices;
  vertices.insert(point(0*A + 0*B));
  vertices.insert(point(A+B, 2));
  vertices.insert(point(A+2*B, 2));
  vertices.insert(point(B));
  const C_Polyhedron expected(vertices);
  return check_exports<T>(actual, expected);
}


template <typename T>
bool
run_numeric_group(unsigned group) {
  switch (group) {
  case 4:
    return run_test04<T>();
  case 5:
    return run_test05<T>();
  case 6:
    return run_test06<T>();
  case 7:
    return run_test07<T>();
  case 8:
    return run_test08<T>();
  case 9:
    return run_test09<T>();
  case 10:
    return run_test10<T>();
  case 11:
    return run_test11<T>();
  default:
    return false;
  }
}

// A normal invocation exercises every repaired arithmetic path. Each group
// runs all types even when an earlier type reports a failed oracle check.
bool
run_all_numeric_types(unsigned group) {
  bool ok = run_numeric_group<mpq_class>(group);
  ok = run_numeric_group<float>(group) && ok;
  ok = run_numeric_group<double>(group) && ok;
  ok = run_numeric_group<long_double>(group) && ok;
  ok = run_numeric_group<mpz_class>(group) && ok;
  ok = run_numeric_group<int8_t>(group) && ok;
  ok = run_numeric_group<int16_t>(group) && ok;
  ok = run_numeric_group<int32_t>(group) && ok;
  ok = run_numeric_group<int64_t>(group) && ok;
  return ok;
}

bool
test04() {
  return run_all_numeric_types(4);
}

bool
test05() {
  return run_all_numeric_types(5);
}

bool
test06() {
  return run_all_numeric_types(6);
}

bool
test07() {
  return run_all_numeric_types(7);
}

bool
test08() {
  return run_all_numeric_types(8);
}

bool
test09() {
  return run_all_numeric_types(9);
}

bool
test10() {
  return run_all_numeric_types(10);
}

bool
test11() {
  return run_all_numeric_types(11);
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
END_MAIN
