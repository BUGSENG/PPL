/* Test Octagonal_Shape<T>::minimized_constraints().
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
#include <utility>
#include "rationalreference.hh"
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <vector>
#include <array>

namespace {

/*!
    @verifies PPL-SPEC-001154
*/
bool
minimized_export_keeps_one_equality_and_two_essential_interval_bounds() {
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
  for (const auto& constraint : std::as_const(cs)) {
    nout << constraint << endl;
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

/*!
    @verifies PPL-SPEC-001154
*/
bool
minimized_singleton_export_is_irredundant_without_requiring_a_particular_basis() {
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
  for (const auto& constraint : std::as_const(cs)) {
    nout << constraint << endl;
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

/*!
    @verifies PPL-SPEC-001154
*/
bool
zero_dimensional_universe_has_no_minimized_constraints() {
  TOctagonal_Shape oc(0, UNIVERSE);

  print_constraints(oc, "*** oc ***");

  const Constraint_System cs = oc.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** oc.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (const auto& constraint : std::as_const(cs)) {
    nout << constraint << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  return num_constraints == 0;
}


#ifdef PPL_GMP_INTEGERS
/*!
  @verifies PPL-SPEC-001154
*/
using Export_Reference = C_Polyhedron;
#else
using Export_Reference = Rational_Reference::Polyhedron;
#endif

// An exact polyhedron reconstructed from the raw matrix export is an
// independent oracle for the represented set, including rounded insertion.
/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
check_equalities(Octagonal_Shape<T>& actual, const C_Polyhedron& expected_native) {
  const Export_Reference expected(expected_native);
  const dimension_type dim = actual.space_dimension();
  const Congruence_System cgs = actual.minimized_congruences();
  Export_Reference hull(dim);
  dimension_type count = 0;
  bool equalities = true;
  for (auto& element : cgs) {
    equalities = element.is_equality() && equalities;
    if (element.is_equality()) {
      hull.add_constraint(Constraint(element));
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

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
check_reduction(Octagonal_Shape<T>& actual, const C_Polyhedron& expected_native) {
  const Export_Reference expected(expected_native);
  const dimension_type dim = actual.space_dimension();
  const Constraint_System minimized = actual.minimized_constraints();
  Export_Reference result(dim);
  result.add_constraints(minimized);
  bool irredundant = true;
  for (auto omitted = minimized.begin(); omitted != minimized.end(); ++omitted) {
    Export_Reference without(dim);
    for (auto i = minimized.begin(); i != minimized.end(); ++i) {
      if (i != omitted) {
        without.add_constraint(*i);
      }
    }
    irredundant = (without != result) && irredundant;
  }
  const bool ok = result == expected && irredundant
    && Export_Reference(actual.constraints()) == expected;
  if (!ok) {
    print_constraints(minimized, "*** Inexact or redundant minimized export ***");
    print_constraints(expected, "*** Expected represented set ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
check_exports(Octagonal_Shape<T>& original, const C_Polyhedron& expected_native) {
  const Export_Reference expected(expected_native);
  Octagonal_Shape<T> congruences_first(original), reduction_first(original);
  bool ok = Export_Reference(original.constraints()) == expected;
  ok = check_equalities(congruences_first, expected_native) && ok;
  ok = Export_Reference(congruences_first.constraints()) == expected && ok;
  ok = check_reduction(congruences_first, expected_native) && ok;
  ok = check_equalities(congruences_first, expected_native) && ok;
  ok = check_reduction(congruences_first, expected_native) && ok;
  ok = check_reduction(reduction_first, expected_native) && ok;
  ok = check_equalities(reduction_first, expected_native) && ok;
  ok = check_reduction(reduction_first, expected_native) && ok;
  ok = congruences_first.OK() && reduction_first.OK() && ok;
  return Export_Reference(congruences_first.constraints()) == expected
    && Export_Reference(reduction_first.constraints()) == expected && ok;
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
check_exports(dimension_type dim, const Constraint_System& input) {
  Octagonal_Shape<T> actual(dim);
  actual.add_constraints(input);
  C_Polyhedron expected(dim);
  expected.add_constraints(input);
  return check_exports<T>(actual, expected);
}

// A configured bounded Coefficient must hold the literal oracle and its
// elementary construction intermediates. This only selects test fixtures;
// it does not change the numerical abstraction being tested.
/*!
  @verifies PPL-SPEC-001154
*/
bool coefficient_fixture_fits(unsigned required_power) {
#if PPL_COEFFICIENT_BITS == 0
  (void) required_power;
  return true;
#else
  return required_power < PPL_COEFFICIENT_BITS - 1;
#endif // PPL_COEFFICIENT_BITS == 0
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
void
chain_offsets(Coefficient& large, Coefficient& small) {
  typedef typename Octagonal_Shape<T>::coefficient_type N;
  large = 4;
  small = 1;
  if (!std::numeric_limits<N>::is_exact) {
    large = 1;
    mul_2exp_assign(large, large, std::numeric_limits<N>::digits);
  }
  else if (std::numeric_limits<N>::is_bounded) {
    // The initial binary and doubled unary bounds remain finite. Longer
    // paths may still exceed the native range and must not invent equalities.
    large = 1;
    mul_2exp_assign(large, large, std::numeric_limits<N>::digits - 2);
    small = large;
  }
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_signed_equality_chains_export_an_exact_native_basis_for_every_order() {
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

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_fixed_coordinates_and_half_bounds_export_without_rounding_away_equalities() {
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
    mul_2exp_assign(denominator, denominator, std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits);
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

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_zero_and_negative_cycles_export_the_exact_represented_set() {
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

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_mixed_equalities_and_rounded_inequalities_export_an_irredundant_basis() {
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
    mul_2exp_assign(denominator, denominator, std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits);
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

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_export_caches_remain_correct_after_translation_and_refinement() {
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
/*!
  @verifies PPL-SPEC-001154
*/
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

/*!
  @verifies PPL-SPEC-001154
*/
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

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_native_reduced_bounds_preserve_context_simplification_and_widening_soundness() {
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
    mul_2exp_assign(denominator, denominator, std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits);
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


/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_finite_intervals_and_free_coordinates_do_not_invent_equalities() {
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
  if ((std::numeric_limits<N>::digits >= 53
       || (std::numeric_limits<N>::is_exact
           && !std::numeric_limits<N>::is_bounded))
      && coefficient_fixture_fits(104)) {
    // Large opposite coordinates require accurate sums and differences.
    // Translating their centers by one must preserve their dimension and
    // the exact represented intervals on either side of the large value.
    Coefficient large = 1;
    mul_2exp_assign(large, large, 50);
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


/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_half_integer_trapezoid_export_removes_only_implied_bounds() {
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


/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
run_numeric_group(unsigned group) {
  typedef typename Octagonal_Shape<T>::coefficient_type N;
  const unsigned offset_power = !std::numeric_limits<N>::is_exact
    ? std::numeric_limits<N>::digits
    : std::numeric_limits<N>::is_bounded
      ? std::numeric_limits<N>::digits - 2 : 2;
  const unsigned denominator_power = std::numeric_limits<N>::is_integer
    ? 0 : std::numeric_limits<N>::is_exact
      ? 53 : std::numeric_limits<N>::digits;
  // Groups 5 and 9 combine the large translation with a fine denominator.
  // Groups 4 and 6 only combine integral offsets; group 7 uses its large
  // offset and denominator in separate objects. Small integer cases remain.
  const unsigned required_power = group == 5 || group == 9
    ? 2*(offset_power + denominator_power) + 4
    : group == 7 ? 2*std::max(offset_power, denominator_power) + 4
      : 2*offset_power + 4;
  if ((group >= 4 && group <= 7) || group == 9)
    if (!coefficient_fixture_fits(required_power))
      return true;
  switch (group) {
  case 4:
    return run_signed_equality_chains_export_an_exact_native_basis_for_every_order<T>();
  case 5:
    return run_fixed_coordinates_and_half_bounds_export_without_rounding_away_equalities<T>();
  case 6:
    return run_zero_and_negative_cycles_export_the_exact_represented_set<T>();
  case 7:
    return run_mixed_equalities_and_rounded_inequalities_export_an_irredundant_basis<T>();
  case 8:
    return run_export_caches_remain_correct_after_translation_and_refinement<T>();
  case 9:
    return run_native_reduced_bounds_preserve_context_simplification_and_widening_soundness<T>();
  case 10:
    return run_finite_intervals_and_free_coordinates_do_not_invent_equalities<T>();
  case 11:
    return run_half_integer_trapezoid_export_removes_only_implied_bounds<T>();
  default:
    return false;
  }
}

// A normal invocation exercises every repaired arithmetic path. Each group
// runs all types even when an earlier type reports a failed oracle check.
/*!
  @verifies PPL-SPEC-001154
*/
bool
run_all_numeric_types(unsigned group) {
  bool ok = run_numeric_group<mpq_class>(group);
#if PPL_SUPPORTED_FLOAT
  ok = run_numeric_group<float>(group) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = run_numeric_group<double>(group) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = run_numeric_group<long_double>(group) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  ok = run_numeric_group<mpz_class>(group) && ok;
  ok = run_numeric_group<int8_t>(group) && ok;
  ok = run_numeric_group<int16_t>(group) && ok;
  ok = run_numeric_group<int32_t>(group) && ok;
  ok = run_numeric_group<int64_t>(group) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
signed_equality_chains_export_an_exact_native_basis_for_every_order() {
  return run_all_numeric_types(4);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
fixed_coordinates_and_half_bounds_export_without_rounding_away_equalities() {
  return run_all_numeric_types(5);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
zero_and_negative_cycles_export_the_exact_represented_set() {
  return run_all_numeric_types(6);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
mixed_equalities_and_rounded_inequalities_export_an_irredundant_basis() {
  return run_all_numeric_types(7);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
export_caches_remain_correct_after_translation_and_refinement() {
  return run_all_numeric_types(8);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
native_reduced_bounds_preserve_context_simplification_and_widening_soundness() {
  return run_all_numeric_types(9);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
finite_intervals_and_free_coordinates_do_not_invent_equalities() {
  return run_all_numeric_types(10);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
half_integer_trapezoid_export_removes_only_implied_bounds() {
  return run_all_numeric_types(11);
}

// Type-dependent choices belong to templates: numerical selectors must not
// give one non-template profiling name incompatible MC/DC decision layouts.
/*!
  @verifies PPL-SPEC-001154
*/
template <typename Shape>
Coefficient reconstruction_dyadic_denominator(unsigned power) {
  typedef typename Shape::coefficient_type N;
  Coefficient q = 1;
  if (!std::numeric_limits<N>::is_integer
      && (!std::numeric_limits<N>::is_bounded
          || std::numeric_limits<N>::radix == 2))
    mul_2exp_assign(q, q, power);
  return q;
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename Shape>
bool
reconstruction_check(Shape actual, const C_Polyhedron& literal,
                      bool insertion_exact) {
  const dimension_type dim = actual.space_dimension();
  const C_Polyhedron before(actual.constraints());
  if (literal.is_empty() || !before.contains(literal)
      || (insertion_exact && before != literal))
    return false;
  const Shape saved(actual);
  const Constraint_System minimized = actual.minimized_constraints();
  C_Polyhedron exported(dim);
  exported.add_constraints(minimized);
  bool ok = exported == before && C_Polyhedron(actual.constraints()) == before
    && C_Polyhedron(saved.constraints()) == before && actual.OK();
  for (auto omitted = minimized.begin(); omitted != minimized.end(); ++omitted) {
    C_Polyhedron without(dim);
    for (auto i = minimized.begin(); i != minimized.end(); ++i) {
      if (i != omitted)
        without.add_constraint(*i);
    }
    ok = without.contains(exported) && without != exported && ok;
  }
  Shape reconstructed(dim);
  reconstructed.add_constraints(minimized);
  ok = C_Polyhedron(reconstructed.constraints()) == before && reconstructed.OK()
    && ok;
  const Constraint_System second = reconstructed.minimized_constraints();
  C_Polyhedron repeated(dim);
  repeated.add_constraints(second);
  ok = repeated == before && ok;
  if (!ok) {
    print_constraints(minimized, "*** reconstructed reduced system ***");
    print_constraints(before, "*** original represented shape ***");
    print_constraints(literal, "*** independent literal geometry ***");
  }
  return ok;
}

// U=q*sign_a*A-center_a and V=q*sign_b*B-center_b describe a
// clipped square. Its five vertices are (0,0),(2s,0),(2s,s),
// (s,2s),(0,2s), independently of any octagonal closure/reduction.
/*!
  @verifies PPL-SPEC-001154
*/
void
reconstruction_pentagon(Constraint_System& input, Generator_System& vertices,
                         Variable A, Variable B, Variable C,
                         const Coefficient& q, const Coefficient& scale,
                         const Coefficient& center_a,
                         const Coefficient& center_b,
                         int sign_a = 1, int sign_b = 1) {
  const Linear_Expression u = sign_a*q*A-center_a;
  const Linear_Expression v = sign_b*q*B-center_b;
  input.insert(u >= 0);
  input.insert(u <= 2*scale);
  input.insert(v >= 0);
  input.insert(v <= 2*scale);
  input.insert(u+v <= 3*scale);
  input.insert(q*C >= -scale);
  input.insert(q*C <= scale);
  const std::array<std::array<int, 2>, 5> corners
    = {{{{0, 0}}, {{2, 0}}, {{2, 1}}, {{1, 2}}, {{0, 2}}}};
  for (const auto& corner : corners) {
    for (int endpoint : {-1, 1}) {
      const Linear_Expression numerator
        = sign_a*(center_a+corner[0]*scale)*A
          + sign_b*(center_b+corner[1]*scale)*B + endpoint*scale*C;
      vertices.insert(point(numerator, q));
    }
  }
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename Shape>
bool
reconstruction_pentagon_case(unsigned family, int offset = 1) {
  typedef typename Shape::coefficient_type N;
  const Variable A(family == 6 ? 2 : 0), B(family == 6 ? 0 : 1);
  const Variable C(family == 6 ? 1 : 2), D(3), E(4);
  const bool fractional = !std::numeric_limits<N>::is_integer;
  const bool large_center = (!std::numeric_limits<N>::is_bounded
                            && std::numeric_limits<N>::is_exact)
    || (fractional && std::numeric_limits<N>::digits >= (family == 3 ? 64 : 53));
  unsigned denominator_power = fractional ? 3 : 0;
  unsigned center_power = 3;
  if (family == 2) {
    denominator_power = fractional ? 12 : 0;
    center_power = large_center ? 51 : 3;
  }
  else if (family == 3) {
    denominator_power = fractional ? 64 : 0;
    center_power = large_center ? 63 : 3;
  }
  else if (family == 4) {
    denominator_power = fractional
      ? !std::numeric_limits<N>::is_bounded ? 80 : std::numeric_limits<N>::digits
      : 0;
    if (fractional && std::numeric_limits<N>::is_bounded)
      center_power = std::numeric_limits<N>::digits - 2;
  }
  else if (family == 7) {
    denominator_power = 0;
    if (fractional && std::numeric_limits<N>::is_bounded)
      center_power = std::numeric_limits<N>::digits > 53 ? 125 : 61;
  }
  else if (family == 8) {
    denominator_power = 0;
    if (fractional && std::numeric_limits<N>::is_bounded)
      denominator_power = std::numeric_limits<N>::digits;
  }
  // Spare bits cover products of the literal row and vertex coefficients.
  if (!coefficient_fixture_fits(2*(denominator_power + center_power) + 8))
    return true;
  Coefficient q = reconstruction_dyadic_denominator<Shape>(3);
  Coefficient scale = 1, center_a = 0, center_b = 0;
  bool exact = family == 1 || family == 5 || family == 6
    || family == 9 || family == 10;
  if (family == 2) {
    q = reconstruction_dyadic_denominator<Shape>(12);
    if ((!std::numeric_limits<N>::is_bounded
         && std::numeric_limits<N>::is_exact)
        || (!std::numeric_limits<N>::is_integer
            && std::numeric_limits<N>::digits >= 53)) {
      center_a = 1;
      mul_2exp_assign(center_a, center_a, 51);
      center_a = (center_a+offset)*q;
      center_b = -(center_a-2*q);
    }
    else {
      center_a = 4*q;
      center_b = -3*q;
    }
  }
  else if (family == 3) {
    q = reconstruction_dyadic_denominator<Shape>(64);
    if ((!std::numeric_limits<N>::is_bounded
         && std::numeric_limits<N>::is_exact)
        || (!std::numeric_limits<N>::is_integer
            && std::numeric_limits<N>::digits >= 64)) {
      center_a = 1;
      mul_2exp_assign(center_a, center_a, 63);
      center_a = (center_a+offset)*q;
      center_b = -(center_a+2*q);
    }
    else {
      center_a = -3*q;
      center_b = 4*q;
    }
  }
  else if (family == 4) {
    const unsigned power = !std::numeric_limits<N>::is_bounded ? 80U
      : !std::numeric_limits<N>::is_integer
        ? unsigned(std::numeric_limits<N>::digits) : 0U;
    q = reconstruction_dyadic_denominator<Shape>(power);
  }
  else if (family == 6) {
    center_a = 3*q;
    center_b = -2*q;
  }
  else if (family == 7) {
    q = 1;
    const bool native_float = !std::numeric_limits<N>::is_integer
      && std::numeric_limits<N>::is_bounded
      && std::numeric_limits<N>::radix == 2;
    scale = 1;
    if (native_float) {
      mul_2exp_assign(scale, scale, std::numeric_limits<N>::digits > 53 ? 122 : 58);
      center_a = 8*scale;
      center_b = -8*scale;
    }
    else {
      center_a = 4;
      center_b = -4;
    }
  }
  else if (family == 8) {
    q = 3;
  }
  Constraint_System input;
  Generator_System vertices;
  reconstruction_pentagon(input, vertices, A, B, C, q, scale,
                           center_a, center_b, family == 6 ? -1 : 1,
                           family == 6 ? -1 : 1);
  const C_Polyhedron vertex_hull(vertices);
  C_Polyhedron literal(3);
  literal.add_constraints(input);
  if (literal != vertex_hull || literal.is_empty())
    return false;
  if (family == 4) {
    // A disconnected strip has a large integral center and a proper width;
    // its native common scale differs substantially from the small pentagon.
    Coefficient large = 4;
    if (!std::numeric_limits<N>::is_integer
        && std::numeric_limits<N>::is_bounded) {
      large = 1;
      mul_2exp_assign(large, large, std::numeric_limits<N>::digits - 2);
    }
    literal.add_space_dimensions_and_embed(2);
    literal.add_constraint(D-E >= large);
    literal.add_constraint(D-E <= large+1);
    literal.add_constraint(E >= -1);
    literal.add_constraint(E <= 1);
    input.insert(D-E >= large);
    input.insert(D-E <= large+1);
    input.insert(E >= -1);
    input.insert(E <= 1);
    Generator_System product_vertices;
    for (const Generator& g : vertices) {
      for (int endpoint : {-1, 1}) {
        for (int corner_offset : {0, 1}) {
          Linear_Expression numerator(0);
          for (dimension_type i = 0; i != 3; ++i)
            numerator += g.coefficient(Variable(i))*Variable(i);
          numerator += q*(endpoint+large+corner_offset)*D + q*endpoint*E;
          product_vertices.insert(point(numerator, q));
        }
      }
    }
    if (C_Polyhedron(product_vertices) != literal)
      return false;
  }
  else if (family == 5) {
    // This proper cross-component facet clips the prism rather than fixing
    // a coordinate or equating a pair of vertices.
    input.insert(q*(A-C) <= 1);
    literal.add_constraint(q*(A-C) <= 1);
    const std::array<std::array<int, 3>, 8> corners
      = {{{{0, 0, -1}}, {{0, 0, 1}}, {{0, 2, -1}}, {{0, 2, 1}},
           {{1, 2, 0}}, {{1, 2, 1}}, {{2, 0, 1}}, {{2, 1, 1}}}};
    Generator_System clipped_vertices;
    for (const auto& c : corners)
      clipped_vertices.insert(point(c[0]*A+c[1]*B+c[2]*C, q));
    if (C_Polyhedron(clipped_vertices) != literal)
      return false;
  }
  else if (family == 10) {
    // Duplicate scaling and reverse insertion must not change the set or
    // require a prescribed choice of an irredundant basis.
    input.insert(2*q*(A+B) <= 6);
    input.insert(3*q*A >= 0);
  }
  const dimension_type dim = family == 4 ? 5 : 3;
  std::vector<Constraint> rows;
  for (const Constraint& c : input)
    rows.push_back(c);
  bool ok = true;
  for (bool reverse : {false, true}) {
    Shape shape(dim);
    for (unsigned i = 0; i != rows.size(); ++i)
      shape.add_constraint(rows[reverse ? rows.size()-1-i : i]);
    ok = reconstruction_check<Shape>(shape, literal, exact) && ok;
    if (family == 9) {
      shape.minimized_constraints();
      shape.add_constraint(q*(A+B) <= 2);
      C_Polyhedron clipped(literal);
      clipped.add_constraint(q*(A+B) <= 2);
      Generator_System clipped_vertices;
      for (const auto& corner : {std::array<int, 2>{{0, 0}},
                                 std::array<int, 2>{{2, 0}},
                                 std::array<int, 2>{{0, 2}}}) {
        for (int endpoint : {-1, 1})
          clipped_vertices.insert(point(corner[0]*A+corner[1]*B+endpoint*C, q));
      }
      if (C_Polyhedron(clipped_vertices) != clipped)
        return false;
      ok = reconstruction_check<Shape>(shape, clipped, true) && ok;
    }
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_dyadic_clipped_prism() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(1);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_word64_scale_transition() {
  bool ok = true;
  for (int offset : {-1, 1})
    ok = reconstruction_pentagon_case<TOctagonal_Shape>(2, offset) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_word128_scale_transition() {
  bool ok = true;
  for (int offset : {-1, 1})
    ok = reconstruction_pentagon_case<TOctagonal_Shape>(3, offset) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_disconnected_mixed_scale_strips() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(4);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_active_cross_coordinate_facet() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(5);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_reflected_permuted_pentagon() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(6);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_hot_range_signed_prism() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(7);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_nondyadic_facet_reconstruction() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(8);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_reduced_then_clipped_history() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(9);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_scaled_duplicate_reverse_insertion() {
  return reconstruction_pentagon_case<TOctagonal_Shape>(10);
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
reduction_large_dyadic_triangle() {
  if constexpr (PPL_COEFFICIENT_BITS != 0
                || std::numeric_limits<T>::radix != 2
                || std::numeric_limits<T>::digits != 53
                || std::numeric_limits<T>::max_exponent <= 129) {
    return true;
  }
  else {
    typedef Octagonal_Shape<T> Shape;
    const Variable A(0), B(1);
    Coefficient h = 1;
    mul_2exp_assign(h, h, 128);
    const Coefficient half = h/2;
    const std::array<Constraint, 3> facets
      = {{A >= 0, B >= 0, A+B <= h}};
    const std::array<Generator, 3> witnesses
      = {{point(-h*A), point(-h*B), point(h*A+h*B)}};

    // H and 2H are finite, exact doubles, but their integer numerators
    // exceed the native reduction certificate's 64-bit word. The exact
    // represented triangle is the hull of these three literal vertices.
    Generator_System vertices;
    vertices.insert(point(0*A+0*B));
    vertices.insert(point(h*A));
    vertices.insert(point(h*B));
    const C_Polyhedron expected(vertices);
    bool ok = true;
    for (unsigned omitted = 0; omitted != facets.size(); ++omitted) {
      C_Polyhedron without(2);
      for (unsigned i = 0; i != facets.size(); ++i) {
        if (i != omitted)
          without.add_constraint(facets[i]);
      }
      // Each witness violates just its omitted facet, proving that all
      // three geometric facets are necessary independently of reduction.
      ok = without.contains(expected)
        && without.relation_with(witnesses[omitted])
             .implies(Poly_Gen_Relation::subsumes())
        && !expected.relation_with(witnesses[omitted])
              .implies(Poly_Gen_Relation::subsumes()) && ok;
    }

    Shape actual(2);
    for (const Constraint& facet : facets)
      actual.add_constraint(facet);
    const Shape saved(actual);
    const Constraint_System first = actual.minimized_constraints();
    ok = C_Polyhedron(first) == expected
      && reconstruction_check<Shape>(actual, expected, true) && ok;

    // A later owned refinement cuts off the right corner. Its four
    // vertices provide an independent oracle for recovery after reduction.
    Shape refined(actual);
    refined.add_constraint(2*A <= h);
    Generator_System clipped_vertices;
    clipped_vertices.insert(point(0*A+0*B));
    clipped_vertices.insert(point(half*A));
    clipped_vertices.insert(point(half*A+half*B));
    clipped_vertices.insert(point(h*B));
    const C_Polyhedron clipped(clipped_vertices);
    ok = reconstruction_check<Shape>(refined, clipped, true)
      && reconstruction_check<Shape>(saved, expected, true) && ok;
    const Constraint_System repeated = actual.minimized_constraints();
    return C_Polyhedron(repeated) == expected
      && C_Polyhedron(actual.constraints()) == expected && actual.OK() && ok;
  }
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reconstruction_double_large_dyadic_triangle() {
#if PPL_SUPPORTED_DOUBLE
  return reduction_large_dyadic_triangle<double>();
#else
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
check_native_boundary_exports(Octagonal_Shape<T>& actual,
                              const C_Polyhedron& expected,
                              dimension_type dimension) {
  const Octagonal_Shape<T> saved(actual);
  const dimension_type actual_dimension = actual.affine_dimension();
  const bool exports_ok = check_exports<T>(actual, expected);
  return actual_dimension == dimension && exports_ok
    && actual == saved && C_Polyhedron(saved.constraints()) == expected
    && actual.OK() && saved.OK();
}

// All unary bounds are finite, although the midpoint numerator need not be.
// This exercises only public histories. The independent hull uses literal
// vertices, not an octagon conversion or a second affine-dimension algorithm.
/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool large_midpoint(bool negative) {
#if PPL_COEFFICIENT_BITS == 0
  if constexpr (std::numeric_limits<T>::radix == 2
                && std::numeric_limits<T>::digits >= 3
                && std::numeric_limits<T>::max_exponent > 4) {
    const Variable A(0);
    Coefficient h = 1;
    mul_2exp_assign(h, h, std::numeric_limits<T>::max_exponent - 3);
    const int sign = negative ? -1 : 1;
    Octagonal_Shape<T> actual(1);
    actual.add_constraint(sign*A >= h);
    actual.add_constraint(sign*A <= 3*h);
    Generator_System vertices;
    vertices.insert(point(sign*h*A));
    vertices.insert(point(sign*3*h*A));
    const C_Polyhedron expected(vertices);
    bool ok = check_native_boundary_exports(actual, expected, 1);
    const Grid affine(actual.minimized_congruences());
    ok = affine == Grid(1, UNIVERSE) && affine.OK() && ok;

    // A later refinement uses a different, representable midpoint numerator.
    // The original owner must retain both endpoints independently.
    Octagonal_Shape<T> clipped(actual);
    clipped.refine_with_constraint(sign*A <= 2*h);
    Generator_System clipped_vertices;
    clipped_vertices.insert(point(sign*h*A));
    clipped_vertices.insert(point(sign*2*h*A));
    ok = check_native_boundary_exports(clipped, C_Polyhedron(clipped_vertices), 1) && ok;
    Octagonal_Shape<T> fixed(actual);
    fixed.refine_with_constraint(A == sign*2*h);
    Generator_System singleton;
    singleton.insert(point(sign*2*h*A));
    ok = check_native_boundary_exports(fixed, C_Polyhedron(singleton), 0) && ok;
    return C_Polyhedron(actual.constraints()) == expected && actual.OK() && ok;
  }
#else
  (void) negative;
#endif // PPL_COEFFICIENT_BITS == 0
  return true;
}

// A 64-bit native reduction certificate must decline a finite sum which
// exceeds its word, even though the true octagon and all original bounds fit
// binary64. Closure retains a tighter direct edge, so no stored bound exceeds
// the word before this sum is attempted.
/*!
  @verifies PPL-SPEC-001154
*/
bool large_positive_path(bool reversed) {
#if PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  if constexpr (std::numeric_limits<double>::radix == 2
                && std::numeric_limits<double>::digits == 53
                && std::numeric_limits<double>::max_exponent > 64) {
    const Variable A(reversed ? 2 : 0), B(1), C(reversed ? 0 : 2);
    Coefficient h = 1;
    mul_2exp_assign(h, h, 61);
    Octagonal_Shape<double> actual(3);
    actual.add_constraint(B-A <= 3*h);
    actual.add_constraint(C-B <= 3*h);
    actual.add_constraint(C-A <= h);
    // In u=B-A, v=C-B the set is u<=3H, v<=3H, u+v<=H.
    // Its two vertices are (3H,-2H),(-2H,3H); its recession
    // cone is generated by (-1,0),(0,-1). A supplies one free line.
    Generator_System generators;
    generators.insert(point(3*h*B+h*C));
    generators.insert(point(-2*h*B+h*C));
    generators.insert(ray(-B-C));
    generators.insert(ray(-C));
    generators.insert(line(A+B+C));
    const C_Polyhedron expected(generators);
    bool ok = check_native_boundary_exports(actual, expected, 3);
    Octagonal_Shape<double> clipped(actual);
    clipped.add_constraint(C-A <= 0);
    Generator_System clipped_generators;
    clipped_generators.insert(point(3*h*B));
    clipped_generators.insert(point(-3*h*B));
    clipped_generators.insert(ray(-B-C));
    clipped_generators.insert(ray(-C));
    clipped_generators.insert(line(A+B+C));
    ok = check_native_boundary_exports(clipped, C_Polyhedron(clipped_generators), 3) && ok;
    return C_Polyhedron(actual.constraints()) == expected && actual.OK() && ok;
  }
#else
  (void) reversed;
#endif // PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  return true;
}

/*!
  @verifies PPL-SPEC-001154
*/
bool large_doubled_bound(bool reversed) {
#if PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  if constexpr (std::numeric_limits<double>::radix == 2
                && std::numeric_limits<double>::digits == 53
                && std::numeric_limits<double>::max_exponent > 64) {
    const Variable A(reversed ? 1 : 0), B(reversed ? 0 : 1);
    Coefficient h = 1;
    mul_2exp_assign(h, h, 61);
    Octagonal_Shape<double> actual(2);
    actual.add_constraint(A-B <= 3*h);
    Generator_System generators;
    generators.insert(point(3*h*A));
    generators.insert(ray(-A));
    generators.insert(line(A+B));
    const C_Polyhedron expected(generators);
    bool ok = check_native_boundary_exports(actual, expected, 2);
    Octagonal_Shape<double> clipped(actual);
    clipped.add_constraint(A-B >= h);
    Generator_System clipped_generators;
    clipped_generators.insert(point(h*A));
    clipped_generators.insert(point(3*h*A));
    clipped_generators.insert(line(A+B));
    ok = check_native_boundary_exports(clipped, C_Polyhedron(clipped_generators), 2) && ok;
    return C_Polyhedron(actual.constraints()) == expected && actual.OK() && ok;
  }
#else
  (void) reversed;
#endif // PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  return true;
}

/*!
  @verifies PPL-SPEC-001154
*/
bool large_unary_half_sum(bool reversed) {
#if PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  if constexpr (std::numeric_limits<double>::radix == 2
                && std::numeric_limits<double>::digits == 53
                && std::numeric_limits<double>::max_exponent > 64) {
    const Variable A(reversed ? 1 : 0), B(reversed ? 0 : 1);
    Coefficient h = 1;
    mul_2exp_assign(h, h, 61);
    Octagonal_Shape<double> actual(2);
    actual.add_constraint(2*A >= -h);
    actual.add_constraint(A <= h);
    actual.add_constraint(B >= 0);
    actual.add_constraint(2*B <= 3*h);
    actual.add_constraint(B-A <= h);
    // A rectangle loses its upper-left corner. In coordinates (A,B),
    // the literal vertices are (-H/2,0), (H,0), (H,3H/2),
    // (H/2,3H/2), (-H/2,H/2). Both native unary extrema remain.
    Generator_System generators;
    generators.insert(point(-h*A, 2));
    generators.insert(point(h*A));
    generators.insert(point(2*h*A+3*h*B, 2));
    generators.insert(point(h*A+3*h*B, 2));
    generators.insert(point(-h*A+h*B, 2));
    const C_Polyhedron expected(generators);
    bool ok = check_native_boundary_exports(actual, expected, 2);
    Octagonal_Shape<double> clipped(actual);
    clipped.add_constraint(B-A <= 0);
    Generator_System clipped_generators;
    clipped_generators.insert(point(0*A+0*B));
    clipped_generators.insert(point(h*A));
    clipped_generators.insert(point(h*A+h*B));
    ok = check_native_boundary_exports(clipped, C_Polyhedron(clipped_generators), 2) && ok;
    return C_Polyhedron(actual.constraints()) == expected && actual.OK() && ok;
  }
#else
  (void) reversed;
#endif // PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  return true;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool float_midpoint_overflow() {
#if PPL_SUPPORTED_FLOAT
  return large_midpoint<float>(false);
#else
  return true;
#endif // PPL_SUPPORTED_FLOAT
}
/*!
    @verifies PPL-SPEC-001154
*/
bool double_midpoint_overflow() {
#if PPL_SUPPORTED_DOUBLE
  return large_midpoint<double>(false);
#else
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}
/*!
    @verifies PPL-SPEC-001154
*/
bool long_double_midpoint_overflow() {
#if PPL_SUPPORTED_LONG_DOUBLE
  return large_midpoint<long_double>(false);
#else
  return true;
#endif // PPL_SUPPORTED_LONG_DOUBLE
}
/*!
    @verifies PPL-SPEC-001154
*/
bool double_negative_midpoint_control() {
#if PPL_SUPPORTED_DOUBLE
  return large_midpoint<double>(true);
#else
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}

// The exact long path is 2H-1, but either native grouping rounds it to 2H.
// Its doubled exact distance fits int64_t; doubling the stored bound does not.
/*!
    @verifies PPL-SPEC-001154
*/
bool
reduction_cancellation_before_original_bound_doubling() {
#if PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  if constexpr (std::numeric_limits<std::int64_t>::digits == 63
                && std::numeric_limits<double>::radix == 2
                && std::numeric_limits<double>::digits == 53
                && std::numeric_limits<double>::max_exponent > 64) {
    const Variable A(0), B(1), C(2), D(3);
    Coefficient h = 1;
    mul_2exp_assign(h, h, std::numeric_limits<std::int64_t>::digits - 2);
    Octagonal_Shape<double> actual(4);
    actual.add_constraint(B-A <= h);
    actual.add_constraint(C-B <= -1);
    actual.add_constraint(D-C <= h);

    // Write B-A=H-u, C-B=-1-v, D-C=H-w, where u,v,w>=0.
    // A is free, giving this exact anchor, three rays and one line.
    Generator_System generators;
    generators.insert(point(h*B+(h-1)*C+(2*h-1)*D));
    generators.insert(ray(-B-C-D));
    generators.insert(ray(-C-D));
    generators.insert(ray(-D));
    generators.insert(line(A+B+C+D));
    const C_Polyhedron expected(generators);
    return check_native_boundary_exports(actual, expected, 4);
  }
#endif // PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  return true;
}


// Ordinary distances and their doubles fit, but a redundant doubled path does not.
/*!
    @verifies PPL-SPEC-001154
*/
bool
reduction_redundant_path_overflows_only_after_distance_doubling() {
#if PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  if constexpr (std::numeric_limits<std::int64_t>::digits == 63
                && std::numeric_limits<double>::radix == 2
                && std::numeric_limits<double>::digits == 53
                && std::numeric_limits<double>::max_exponent > 64) {
    const Variable A(0), B(1), C(2);
    Coefficient h = 1;
    mul_2exp_assign(h, h, std::numeric_limits<std::int64_t>::digits - 2);
    Octagonal_Shape<double> actual(3);
    actual.add_constraint(B-A <= h);
    actual.add_constraint(C-B <= h);
    actual.add_constraint(C-A <= 1);

    // In u=B-A, v=C-B: u<=H, v<=H, u+v<=1. The two anchors
    // lie on u+v=1; the negative coordinate rays and a free A span the set.
    Generator_System generators;
    generators.insert(point(h*B+C));
    generators.insert(point((1-h)*B+C));
    generators.insert(ray(-B-C));
    generators.insert(ray(-C));
    generators.insert(line(A+B+C));
    const C_Polyhedron expected(generators);
    return check_native_boundary_exports(actual, expected, 3);
  }
#endif // PPL_COEFFICIENT_BITS == 0 && PPL_SUPPORTED_DOUBLE
  return true;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool positive_path_forward() { return large_positive_path(false); }
/*!
    @verifies PPL-SPEC-001154
*/
bool positive_path_reverse() { return large_positive_path(true); }
/*!
    @verifies PPL-SPEC-001154
*/
bool doubled_bound_forward() { return large_doubled_bound(false); }
/*!
    @verifies PPL-SPEC-001154
*/
bool doubled_bound_reverse() { return large_doubled_bound(true); }
/*!
    @verifies PPL-SPEC-001154
*/
bool unary_half_sum_forward() { return large_unary_half_sum(false); }
/*!
    @verifies PPL-SPEC-001154
*/
bool unary_half_sum_reverse() { return large_unary_half_sum(true); }

// A tight cross-coordinate edge is visited before the large later unary
// bound. Their half-sum can exceed the certificate word even though the
// direct edge and the earlier unary bound can both be doubled safely.
/*!
    @verifies PPL-SPEC-001154
*/
template <typename T>
bool
reduction_large_later_unary_half_sum() {
#if PPL_COEFFICIENT_BITS == 0
#if defined(__SIZEOF_INT128__)
  constexpr bool wide_word = std::numeric_limits<T>::digits > 53
    && std::numeric_limits<__int128_t>::is_specialized
    && std::numeric_limits<__uint128_t>::is_specialized;
  constexpr unsigned word_bits = wide_word
    ? std::numeric_limits<__uint128_t>::digits
    : std::numeric_limits<std::uint64_t>::digits;
#else
  constexpr unsigned word_bits = std::numeric_limits<std::uint64_t>::digits;
#endif // defined(__SIZEOF_INT128__)
  if constexpr (std::numeric_limits<T>::radix != 2
                || std::numeric_limits<T>::digits < 3
                || std::numeric_limits<T>::max_exponent <= int(word_bits)) {
    return true;
  }
  else {
    const Variable A(0), B(1);
    Coefficient h = 1;
    mul_2exp_assign(h, h, word_bits - 4);
    Octagonal_Shape<T> actual(2);
    actual.add_constraint(2*A >= -3*h);
    actual.add_constraint(B <= 3*h);
    actual.add_constraint(B-A <= h);
    // This unbounded wedge has two finite vertices and two recession rays.
    Generator_System vertices;
    vertices.insert(point(-3*h*A-h*B, 2));
    vertices.insert(point(2*h*A+3*h*B));
    vertices.insert(ray(A));
    vertices.insert(ray(-B));
    const C_Polyhedron expected(vertices);
    C_Polyhedron literal(2);
    literal.add_constraint(2*A >= -3*h);
    literal.add_constraint(B <= 3*h);
    literal.add_constraint(B-A <= h);
    if (literal != expected)
      return false;
    bool ok = check_native_boundary_exports(actual, expected, 2);
    Octagonal_Shape<T> clipped(actual);
    clipped.add_constraint(B-A <= 0);
    Generator_System clipped_vertices;
    clipped_vertices.insert(point(-3*h*(A+B), 2));
    clipped_vertices.insert(point(3*h*(A+B)));
    clipped_vertices.insert(ray(A));
    clipped_vertices.insert(ray(-B));
    ok = check_native_boundary_exports(clipped, C_Polyhedron(clipped_vertices), 2)
      && ok;
    return C_Polyhedron(actual.constraints()) == expected && actual.OK() && ok;
  }
#else
  return true;
#endif // PPL_COEFFICIENT_BITS == 0
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
reduction_unsigned_finite_bound_matches_word_infinity_sentinel() {
#if PPL_COEFFICIENT_BITS == 0
  if constexpr (std::numeric_limits<std::uint64_t>::digits == 64
                && std::numeric_limits<unsigned long long>::digits >= 64) {
    const Variable A(0), B(1);
    Coefficient bound;
    assign_r(bound, std::numeric_limits<std::int64_t>::max(), ROUND_NOT_NEEDED);
    Octagonal_Shape<unsigned long long> actual(2);
    actual.add_constraint(A-B <= bound);
    Generator_System generators;
    generators.insert(point(bound*A));
    generators.insert(ray(-A));
    generators.insert(line(A+B));
    // The native unsigned boundary is finite here. The signed reduction
    // certificate reserves exactly this value as its infinity sentinel.
    return check_native_boundary_exports(actual, C_Polyhedron(generators), 2);
  }
#endif // PPL_COEFFICIENT_BITS == 0
  return true;
}

// A redundant finite unary bound can hide a native strong-coherence overflow.
// In u=sign*A, v=sign*B, w=sign*C the exact set is w<=u<=H, v<=3H.
// The stored upper bounds 2H and 6H are finite, but their sum 8H overflows.
// The earlier small unary self-sum 4H remains finite.
// The non-box facet w-u<=0 does not connect the A and B components.
/*!
  @verifies PPL-SPEC-001154
*/
template <typename T>
bool
unbounded_wedge_with_overflowing_unary_half_sum() {
#if PPL_COEFFICIENT_BITS == 0
  if constexpr (std::numeric_limits<T>::radix == 2
                && std::numeric_limits<T>::max_exponent > 4) {
    Coefficient h = 1;
    mul_2exp_assign(h, h, std::numeric_limits<T>::max_exponent - 3);
    bool ok = true;
    for (bool reversed : {false, true}) {
      const Variable A(reversed ? 1 : 0), B(reversed ? 0 : 1), C(2);
      for (int sign : {-1, 1}) {
        Octagonal_Shape<T> actual(3);
        actual.add_constraint(sign*A <= h);
        actual.add_constraint(sign*B <= 3*h);
        actual.add_constraint(sign*(C-A) <= 0);
        // The three rays generate the nonnegative slacks H-u, u-w and 3H-v.
        Generator_System generators;
        generators.insert(point(sign*h*(A+3*B+C)));
        generators.insert(ray(-sign*(A+C)));
        generators.insert(ray(-sign*C));
        generators.insert(ray(-sign*B));
        const C_Polyhedron expected(generators);
        ok = check_native_boundary_exports(actual, expected, 3) && ok;
        // A later dyadic cut keeps the same three-ray geometry and leaves
        // the original independently owned wedge unchanged.
        Octagonal_Shape<T> clipped(actual);
        clipped.add_constraint(sign*B <= h/2);
        Generator_System clipped_generators;
        clipped_generators.insert(point(sign*h*(A+C) + sign*(h/2)*B));
        clipped_generators.insert(ray(-sign*(A+C)));
        clipped_generators.insert(ray(-sign*C));
        clipped_generators.insert(ray(-sign*B));
        ok = check_native_boundary_exports(clipped,
               C_Polyhedron(clipped_generators), 3) && ok;
        ok = C_Polyhedron(actual.constraints()) == expected
          && actual.OK() && ok;
      }
    }
    return ok;
  }
#endif // PPL_COEFFICIENT_BITS == 0
  return true;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool float_unbounded_wedge_unary_half_sum_overflow() {
#if PPL_SUPPORTED_FLOAT
  return unbounded_wedge_with_overflowing_unary_half_sum<float>();
#else
  return true;
#endif // PPL_SUPPORTED_FLOAT
}
/*!
    @verifies PPL-SPEC-001154
*/
bool double_unbounded_wedge_unary_half_sum_overflow() {
#if PPL_SUPPORTED_DOUBLE
  return unbounded_wedge_with_overflowing_unary_half_sum<double>();
#else
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}
/*!
    @verifies PPL-SPEC-001154
*/
bool long_double_unbounded_wedge_unary_half_sum_overflow() {
#if PPL_SUPPORTED_LONG_DOUBLE
  return unbounded_wedge_with_overflowing_unary_half_sum<long_double>();
#else
  return true;
#endif // PPL_SUPPORTED_LONG_DOUBLE
}

} // namespace

BEGIN_MAIN
  DO_TEST(minimized_export_keeps_one_equality_and_two_essential_interval_bounds);
  DO_TEST(minimized_singleton_export_is_irredundant_without_requiring_a_particular_basis);
  DO_TEST(zero_dimensional_universe_has_no_minimized_constraints);
  DO_TEST(signed_equality_chains_export_an_exact_native_basis_for_every_order);
  DO_TEST(fixed_coordinates_and_half_bounds_export_without_rounding_away_equalities);
  DO_TEST(zero_and_negative_cycles_export_the_exact_represented_set);
  DO_TEST(mixed_equalities_and_rounded_inequalities_export_an_irredundant_basis);
  DO_TEST(export_caches_remain_correct_after_translation_and_refinement);
  DO_TEST(native_reduced_bounds_preserve_context_simplification_and_widening_soundness);
  DO_TEST(finite_intervals_and_free_coordinates_do_not_invent_equalities);
  DO_TEST(half_integer_trapezoid_export_removes_only_implied_bounds);
  DO_TEST(reconstruction_dyadic_clipped_prism);
  DO_TEST(reconstruction_word64_scale_transition);
  DO_TEST(reconstruction_word128_scale_transition);
  DO_TEST(reconstruction_disconnected_mixed_scale_strips);
  DO_TEST(reconstruction_active_cross_coordinate_facet);
  DO_TEST(reconstruction_reflected_permuted_pentagon);
  DO_TEST(reconstruction_hot_range_signed_prism);
  DO_TEST(reconstruction_nondyadic_facet_reconstruction);
  DO_TEST(reconstruction_reduced_then_clipped_history);
  DO_TEST(reconstruction_scaled_duplicate_reverse_insertion);
  DO_TEST(reconstruction_double_large_dyadic_triangle);
  DO_TEST(float_midpoint_overflow);
  DO_TEST(double_midpoint_overflow);
  DO_TEST(long_double_midpoint_overflow);
  DO_TEST(double_negative_midpoint_control);
  DO_TEST(positive_path_forward);
  DO_TEST(positive_path_reverse);
  DO_TEST(doubled_bound_forward);
  DO_TEST(doubled_bound_reverse);
  DO_TEST(unary_half_sum_forward);
  DO_TEST(unary_half_sum_reverse);
  DO_TEST(reduction_cancellation_before_original_bound_doubling);
  DO_TEST(reduction_redundant_path_overflows_only_after_distance_doubling);
#if PPL_SUPPORTED_FLOAT
  DO_TEST(reduction_large_later_unary_half_sum<float>);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(reduction_large_later_unary_half_sum<double>);
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(reduction_large_later_unary_half_sum<long double>);
#endif // PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(reduction_unsigned_finite_bound_matches_word_infinity_sentinel);
  DO_TEST(float_unbounded_wedge_unary_half_sum_overflow);
  DO_TEST(double_unbounded_wedge_unary_half_sum_overflow);
  DO_TEST(long_double_unbounded_wedge_unary_half_sum_overflow);
END_MAIN
