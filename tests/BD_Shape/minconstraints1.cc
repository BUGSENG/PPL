/* Test BD_Shape<T> constraint and congruence minimization.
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
#include <array>
#include <algorithm>
#include <initializer_list>
#include <limits>
#include <type_traits>

namespace {

// Bounded global coefficients use smaller controls, leaving room for the
// exact-polyhedron oracle's intermediate coefficients. GMP coefficients retain
// the full native precision and scale boundaries.
/*!
  @verifies PPL-SPEC-001064
*/
int
fixture_exponent(int exponent, int spare_bits) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::numeric_limits<Coefficient>::digits - spare_bits);
  return exponent;
}

/*! @verifies PPL-SPEC-001064 */
bool
minimization_merges_opposing_bounds_and_derived_endpoint() {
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
  for (const auto& constraint : std::as_const(cs)) {
    nout << constraint << endl;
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

/*! @verifies PPL-SPEC-001064 */
bool
zero_dimensional_universe_has_no_minimized_constraints() {
  TBD_Shape bds(0, UNIVERSE);

  print_constraints(bds, "*** bds ***");

  const Constraint_System cs = bds.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** bds.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (const auto& constraint : std::as_const(cs)) {
    nout << constraint << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  return num_constraints == 0;
}

/*!
  @verifies PPL-SPEC-001064
*/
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

/*! @verifies PPL-SPEC-001064 */
bool
equality_chain_export_avoids_rounded_offset_sum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Coefficient k = 4;
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_exact) {
    k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(
                      std::numeric_limits<TBD_Shape::coefficient_type>::digits,
                      5));
  }

  // Each equality offset is representable. At the floating-point precision
  // boundary their sum needs an extra significand bit: exporting an equality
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

/*! @verifies PPL-SPEC-001064 */
bool
anchored_equality_export_preserves_binary_edge() {
  Variable A(0);
  Variable B(1);

  Coefficient k = 4;
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_exact) {
    k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(
                      std::numeric_limits<TBD_Shape::coefficient_type>::digits,
                      5));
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
/*!
  @verifies PPL-SPEC-001064
*/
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

/*!
  @verifies PPL-SPEC-001064
*/
bool
check_native_reduction(dimension_type dim, const Constraint_System& input) {
  TBD_Shape actual(dim);
  actual.add_constraints(input);
  C_Polyhedron expected(dim);
  expected.add_constraints(input);
  return check_native_reduction(actual, expected);
}

/*!
  @verifies PPL-SPEC-001064
*/
void
native_chain_constants(Coefficient& large, Coefficient& small) {
  typedef TBD_Shape::coefficient_type N;
  large = 4;
  small = 1;
  if (!std::numeric_limits<N>::is_exact) {
    large = 1;
    mul_2exp_assign(large, large,
                    fixture_exponent(std::numeric_limits<N>::digits, 5));
  }
  else if (std::numeric_limits<N>::is_bounded) {
    large = 1;
    mul_2exp_assign(large, large,
                    fixture_exponent(std::numeric_limits<N>::digits - 1, 5));
    small = large;
  }
}

/*! @verifies PPL-SPEC-001064 */
bool
native_equality_reduction_handles_permuted_leaders() {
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

/*! @verifies PPL-SPEC-001064 */
bool
native_reduction_distinguishes_zero_and_negative_cycles() {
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

/*! @verifies PPL-SPEC-001064 */
bool
native_reduction_preserves_tight_fractional_inequalities() {
  typedef TBD_Shape::coefficient_type N;
  const Variable B(0), C(1), D(2);
  Coefficient denominator = 1, numerator = 1;
  if (!std::numeric_limits<N>::is_integer) {
    mul_2exp_assign(denominator, denominator,
                    fixture_exponent(std::numeric_limits<N>::is_exact
                                     ? 53 : std::numeric_limits<N>::digits, 5));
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

/*! @verifies PPL-SPEC-001064 */
bool
projected_tiny_contradiction_invalidates_equality_forest() {
  typedef TBD_Shape::coefficient_type N;
  if (std::numeric_limits<N>::is_exact)
    return true;
  const Variable A(0), B(1), C(2), D(3);
  Coefficient denominator = 1;
  mul_2exp_assign(denominator, denominator,
                  fixture_exponent(std::numeric_limits<N>::digits + 2, 5));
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

/*! @verifies PPL-SPEC-001064 */
bool
mutation_invalidates_cached_native_reduction() {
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


// Construct the mathematical dyadic independently of native rounding.
/*!
  @verifies PPL-SPEC-001064
*/
void
basis_dyadic_scale(int exponent, Coefficient& numerator,
                   Coefficient& denominator) {
  numerator = 1;
  denominator = 1;
  if (exponent < 0)
    mul_2exp_assign(denominator, denominator, fixture_exponent(-exponent, 6));
  else
    mul_2exp_assign(numerator, numerator, fixture_exponent(exponent, 6));
}

/*!
  @verifies PPL-SPEC-001064
*/
template <typename Base>
int
basis_small_exponent() {
  if constexpr (std::is_floating_point<Base>::value
                && std::numeric_limits<Base>::radix == 2) {
    return std::numeric_limits<Base>::has_denorm == std::denorm_present
      ? std::numeric_limits<Base>::min_exponent
          - std::numeric_limits<Base>::digits
      : std::numeric_limits<Base>::min_exponent - 1;
  }
  else if (std::is_floating_point<Base>::value
           || std::numeric_limits<Base>::is_integer)
    return 0;
  else
    return -5;
}

/*!
  @verifies PPL-SPEC-001064
*/
Coefficient
basis_wide_offset(int spare_bits = 5) {
  typedef TBD_Shape::coefficient_type_base Base;
  Coefficient result = 1;
  if constexpr (std::numeric_limits<Base>::is_integer
                && std::numeric_limits<Base>::is_bounded)
    mul_2exp_assign(result, result,
                    fixture_exponent(
                      std::min(std::numeric_limits<Base>::digits - 2, 61),
                      spare_bits));
  else
    mul_2exp_assign(result, result, fixture_exponent(64, spare_bits));
  return result;
}

// In difference coordinates x=B-A and y=C-B, this is the quadrilateral
// [1,3] x [1,2] cut by x+y<=4, scaled by numerator/denominator.
/*!
  @verifies PPL-SPEC-001064
*/
C_Polyhedron
basis_strip_polygon(const Coefficient& numerator,
                    const Coefficient& denominator) {
  const Variable A(0), B(1), C(2);
  C_Polyhedron expected(3, EMPTY);
  expected.add_generator(point(numerator*(B+2*C), denominator));
  expected.add_generator(point(numerator*(3*B+4*C), denominator));
  expected.add_generator(point(numerator*(2*B+4*C), denominator));
  expected.add_generator(point(numerator*(B+3*C), denominator));
  expected.add_generator(line(A+B+C));
  return expected;
}

/*!
  @verifies PPL-SPEC-001064
*/
Constraint_System
basis_strip_constraints(const Coefficient& numerator,
                        const Coefficient& denominator) {
  const Variable A(0), B(1), C(2);
  Constraint_System input;
  input.insert(denominator*(B-A) >= numerator);
  input.insert(denominator*(B-A) <= 3*numerator);
  input.insert(denominator*(C-B) >= numerator);
  input.insert(denominator*(C-B) <= 2*numerator);
  input.insert(denominator*(C-A) <= 4*numerator);
  return input;
}

/*!
  @verifies PPL-SPEC-001064
*/
bool
check_basis_strip(const Coefficient& numerator,
                  const Coefficient& denominator) {
  TBD_Shape actual(3);
  actual.add_constraints(basis_strip_constraints(numerator, denominator));
  return check_native_reduction(actual,
                                basis_strip_polygon(numerator, denominator));
}

/*! @verifies PPL-SPEC-001064 */
bool
smallest_dyadic_strip_preserves_all_vertices() {
  Coefficient numerator, denominator;
  basis_dyadic_scale(
    basis_small_exponent<TBD_Shape::coefficient_type_base>(),
    numerator, denominator);
  // With GMP coefficients, reach the smallest supported positive binary bound.
  // The bounded-coefficient control still checks all four exact vertices.
  // No choice of a minimized basis is prescribed.
  return check_basis_strip(numerator, denominator);
}

/*! @verifies PPL-SPEC-001064 */
bool
dyadic_strip_reduction_crosses_finite_scale_boundary() {
  typedef TBD_Shape::coefficient_type_base Base;
  int exponent;
  if constexpr (std::is_floating_point<Base>::value
                && std::numeric_limits<Base>::radix == 2)
    exponent = std::numeric_limits<Base>::digits
      - std::numeric_limits<Base>::max_exponent;
  else if (std::is_floating_point<Base>::value
           || std::numeric_limits<Base>::is_integer)
    exponent = 2;
  else
    exponent = -5;
  bool ok = true;
  // Both dyadics are representable. With GMP coefficients and binary32/64,
  // straddle the finite scale-factor boundary. Bounded global coefficients
  // exercise the same polygons at smaller scales.
  for (int offset : {0, -2}) {
    Coefficient numerator, denominator;
    basis_dyadic_scale(exponent+offset, numerator, denominator);
    ok = check_basis_strip(numerator, denominator) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
wide_equality_offset_preserves_unbounded_strip_hull() {
  const Variable A(0), B(1), C(2);
  const Coefficient large = basis_wide_offset();
  bool ok = true;
  for (int sign : {-1, 1}) {
    Constraint_System input;
    input.insert(A-B == sign*large);
    input.insert(B-C >= -2);
    input.insert(B-C <= 3);
    TBD_Shape actual(3);
    actual.add_constraints(input);
    // C is free; the two anchors are the endpoints of the B-C strip.
    C_Polyhedron expected(3, EMPTY);
    expected.add_generator(point(sign*large*A-2*(A+B)));
    expected.add_generator(point(sign*large*A+3*(A+B)));
    expected.add_generator(line(A+B+C));
    ok = check_native_reduction(actual, expected) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
mixed_scale_equality_classes_preserve_literal_polygon() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  Coefficient numerator, denominator;
  basis_dyadic_scale(
    basis_small_exponent<TBD_Shape::coefficient_type_base>(),
    numerator, denominator);
  // The five-dimensional oracle needs one extra bit of headroom.
  const Coefficient large = basis_wide_offset(6);
  Constraint_System input;
  input.insert(A-B == large);
  input.insert(denominator*(C-D) == numerator);
  input.insert(denominator*(B-D) >= -2*numerator);
  input.insert(denominator*(B-D) <= 3*numerator);
  input.insert(denominator*(E-D) >= numerator);
  input.insert(denominator*(E-D) <= 4*numerator);
  input.insert(denominator*(B-E) <= numerator);
  TBD_Shape actual(5);
  actual.add_constraints(input);
  // With D=0, write b=(B-D)/delta and e=(E-D)/delta. The independent
  // polygon is [-2,3] x [1,4] cut by b-e<=1; A=B+large and C=D+delta.
  const std::array<std::array<int, 2>, 5> vertices =
    {{{{-2, 1}}, {{2, 1}}, {{3, 2}}, {{3, 4}}, {{-2, 4}}}};
  C_Polyhedron expected(5, EMPTY);
  for (const auto& vertex : vertices)
    expected.add_generator(point(denominator*large*A
                                 + numerator*(vertex[0]*(A+B)
                                              + C+vertex[1]*E), denominator));
  expected.add_generator(line(A+B+C+D+E));
  return check_native_reduction(actual, expected);
}

/*! @verifies PPL-SPEC-001064 */
bool
large_cancelling_cycle_offsets_preserve_triangle() {
  typedef TBD_Shape::coefficient_type_base Base;
  const Variable A(0), B(1), C(2);
  Coefficient first = 1;
  if constexpr (std::numeric_limits<Base>::is_integer
                && std::numeric_limits<Base>::is_bounded)
    mul_2exp_assign(first, first,
                    fixture_exponent(
                      std::min(std::numeric_limits<Base>::digits - 3, 59), 5));
  else
    mul_2exp_assign(first, first, fixture_exponent(59, 5));
  bool ok = true;
  for (int factor : {1, 2}) {
    const Coefficient large = factor*first;
    Constraint_System input;
    input.insert(A-B <= large);
    input.insert(B-C <= -large);
    input.insert(C-A <= 1);
    TBD_Shape actual(3);
    actual.add_constraints(input);
    // Put C=0, s=A-C in [-1,0], and t=large-(A-B). Then
    // 0<=t<=-s and B=s-large+t: three triangle anchors and a common line.
    C_Polyhedron expected(3, EMPTY);
    expected.add_generator(point(-large*B));
    expected.add_generator(point(-A-(large+1)*B));
    expected.add_generator(point(-A-large*B));
    expected.add_generator(line(A+B+C));
    ok = check_native_reduction(actual, expected) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
projection_preserves_dyadic_equality_class_bounds() {
  const Variable A(0), B(1), C(2), D(3);
  Coefficient numerator, denominator;
  basis_dyadic_scale(
    basis_small_exponent<TBD_Shape::coefficient_type_base>(),
    numerator, denominator);
  Constraint_System input;
  input.insert(denominator*(A-B) == numerator);
  input.insert(denominator*(B-C) >= numerator);
  input.insert(denominator*(B-C) <= 3*numerator);
  input.insert(denominator*(C-D) == 2*numerator);
  TBD_Shape actual(4);
  actual.add_constraints(input);
  C_Polyhedron before(4);
  before.add_constraints(input);
  bool ok = check_native_reduction(actual, before);
  actual.remove_space_dimensions(Variables_Set(B));
  // The surviving coordinates are old A,C,D. Elimination gives
  // C-D=2*delta and A-C in [2*delta,4*delta], all representable bounds.
  const Variable new_A(0), new_C(1), new_D(2);
  C_Polyhedron expected(3);
  expected.add_constraint(denominator*(new_C-new_D) == 2*numerator);
  expected.add_constraint(denominator*(new_A-new_C) >= 2*numerator);
  expected.add_constraint(denominator*(new_A-new_C) <= 4*numerator);
  return check_native_reduction(actual, expected) && ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
cut_and_complementary_hull_rebuild_original_strip() {
  const Variable A(0), B(1), C(2);
  Coefficient numerator, denominator;
  basis_dyadic_scale(
    basis_small_exponent<TBD_Shape::coefficient_type_base>(),
    numerator, denominator);
  TBD_Shape actual(3);
  actual.add_constraints(basis_strip_constraints(numerator, denominator));
  const C_Polyhedron whole = basis_strip_polygon(numerator, denominator);
  bool ok = check_native_reduction(actual, whole);
  actual.add_constraint(denominator*(B-A) <= 2*numerator);
  C_Polyhedron cut(3, EMPTY);
  cut.add_generator(point(numerator*(B+2*C), denominator));
  cut.add_generator(point(numerator*(2*B+3*C), denominator));
  cut.add_generator(point(numerator*(2*B+4*C), denominator));
  cut.add_generator(point(numerator*(B+3*C), denominator));
  cut.add_generator(line(A+B+C));
  ok = check_native_reduction(actual, cut) && ok;
  TBD_Shape donor(3);
  donor.add_constraints(basis_strip_constraints(numerator, denominator));
  donor.add_constraint(denominator*(B-A) >= 2*numerator);
  const TBD_Shape donor_snapshot = donor;
  actual.upper_bound_assign(donor);
  // The rectangle and complementary triangle have exactly the original
  // quadrilateral as their convex hull. The distinct donor remains intact.
  return check_native_reduction(actual, whole)
    && donor == donor_snapshot && donor.OK() && ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
tight_dyadic_cycle_becomes_empty_after_edge_tightening() {
  const Variable A(0), B(1), C(2);
  Coefficient numerator, denominator;
  basis_dyadic_scale(
    basis_small_exponent<TBD_Shape::coefficient_type_base>(),
    numerator, denominator);
  Constraint_System input;
  input.insert(denominator*(A-B) <= numerator);
  input.insert(denominator*(B-C) <= numerator);
  input.insert(denominator*(C-A) <= -2*numerator);
  TBD_Shape actual(3);
  actual.add_constraints(input);
  C_Polyhedron expected(3);
  // The cycle sum is zero: all three inequalities must be tight.
  expected.add_constraint(denominator*(A-B) == numerator);
  expected.add_constraint(denominator*(B-C) == numerator);
  bool ok = check_native_reduction(actual, expected);
  // Tightening the final edge makes the cycle sum -delta, hence empty.
  actual.add_constraint(denominator*(C-A) <= -3*numerator);
  return check_native_reduction(actual, C_Polyhedron(3, EMPTY)) && ok;
}

#if PPL_SUPPORTED_DOUBLE \
  && (PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64)
// The binary64 boundary fixture constructs and exports coefficients near
// 2^60. Smaller coefficient profiles still exercise the other groups.
/*! @verifies PPL-SPEC-001064 */
bool
binary64_potential_boundary_preserves_exact_chain_facets() {
  if constexpr (std::numeric_limits<double>::radix != 2
                || std::numeric_limits<double>::digits != 53
                || std::numeric_limits<double>::max_exponent <= 61) {
    nout << "binary64 potential boundary: format not applicable" << endl;
    return true;
  }
  else {
    using Shape = BD_Shape<double>;
    const Variable A(0), B(1), C(2), D(3);
    Coefficient h = 1;
    mul_2exp_assign(h, h, 59);
    const Coefficient delta = 64;
    for (bool at_limit : {false, true}) {
      Coefficient last = 0;
      if (at_limit)
        last = -delta;
      const Coefficient b = -h + delta;
      const Coefficient c = -2*h + delta;
      const Coefficient d = c + last;
      C_Polyhedron literal(4, EMPTY);
      literal.add_generator(point(b*B + c*C + d*D));
      literal.add_generator(ray(-B - C - D));
      literal.add_generator(ray(-C - D));
      literal.add_generator(ray(-D));
      literal.add_generator(line(A + B + C + D));
      // The three independent nonnegative slacks and a common translation
      // describe exactly B-A<=-H+64, C-B<=-H, D-C<=last.
      for (unsigned history = 0; history != 3; ++history) {
        Shape actual(4);
        actual.add_constraint(B - A <= b);
        actual.add_constraint(C - B <= -h);
        actual.add_constraint(D - C <= last);
        if (history == 1)
          (void) actual.constraints();
        else if (history == 2) {
          Shape cached(actual);
          (void) cached.minimized_constraints();
          actual = cached;
        }
        const Shape saved(actual);
        const Constraint_System reduced = actual.minimized_constraints();
        C_Polyhedron exported(4);
        exported.add_constraints(reduced);
        if (exported != literal || actual.affine_dimension() != 4
            || C_Polyhedron(actual.constraints()) != literal
            || C_Polyhedron(saved.constraints()) != literal || !actual.OK()) {
          print_constraints(reduced, "*** potential-boundary reduced rows ***");
          print_constraints(literal, "*** independent chain-and-slack model ***");
          return false;
        }
        for (auto omitted = reduced.begin(); omitted != reduced.end(); ++omitted) {
          C_Polyhedron without(4);
          for (auto i = reduced.begin(); i != reduced.end(); ++i)
            if (i != omitted)
              without.add_constraint(*i);
          if (!without.contains(literal) || without == literal)
            return false;
        }
        Shape rebuilt(4);
        rebuilt.add_constraints(reduced);
        const Constraint_System repeated = rebuilt.minimized_constraints();
        C_Polyhedron reconstructed(4);
        reconstructed.add_constraints(repeated);
        if (reconstructed != literal || !rebuilt.OK())
          return false;
      }
    }
    return true;
  }
}
#endif // PPL_SUPPORTED_DOUBLE


// Minimized native rows must preserve the exact set represented by the
// original equalities and bounds, even when derived unary bounds round.
/*!
  @verifies PPL-SPEC-001064
*/
template <typename Raw>
bool
check_component_representative_export(BD_Shape<Raw>& actual,
                                       const Constraint_System& literal) {
  const C_Polyhedron expected(literal);
  const Constraint_System reduced = actual.minimized_constraints();
  if (C_Polyhedron(reduced) != expected || !actual.OK())
    return false;
  for (auto omitted = reduced.begin(); omitted != reduced.end(); ++omitted) {
    C_Polyhedron without(actual.space_dimension());
    for (auto row = reduced.begin(); row != reduced.end(); ++row)
      if (row != omitted)
        without.add_constraint(*row);
    if (without == expected)
      return false;
  }
  return C_Polyhedron(actual.minimized_constraints()) == expected
    && C_Polyhedron(actual.constraints()) == expected;
}

/*!
  @verifies PPL-SPEC-001064
*/
template <typename Raw>
bool
component_representative_history(unsigned history) {
  const Variable A(0), B(1), C(2), D(3), E(4);
  // Bounded coefficients exercise every history with a small integral
  // offset. GMP retains the native precision boundary and exact-type scale.
  const unsigned exponent = std::numeric_limits<Coefficient>::is_bounded
    ? 1 : (std::numeric_limits<Raw>::is_exact
           ? 4 : std::numeric_limits<Raw>::digits);
  Coefficient h = 1;
  mul_2exp_assign(h, h, exponent);
  Constraint_System input;
  input.set_space_dimension(5);
  const bool upper = history == 1;
  input.insert(A-B == (upper ? -h : h));
  input.insert(B >= (upper ? -4 : 1));
  input.insert(B <= (upper ? -1 : 4));
  if (history == 2 || history == 3) {
    input.insert(C-D == -h);
    input.insert(D >= -4);
    input.insert(D <= -1);
  }
  BD_Shape<Raw> actual(input);
  if (!check_component_representative_export(actual, input))
    return false;
  if (history == 3) {
    Partial_Function reversed;
    Constraint_System renamed;
    renamed.set_space_dimension(5);
    for (dimension_type i = 0; i != 5; ++i)
      reversed.insert(i, 4-i);
    for (auto& value : input) {
      Linear_Expression expression(value.inhomogeneous_term());
      for (dimension_type i = 0; i != 5; ++i)
        expression += value.coefficient(Variable(i))*Variable(4-i);
      renamed.insert(value.is_equality() ? expression == 0 : expression >= 0);
    }
    actual.map_space_dimensions(reversed);
    if (!check_component_representative_export(actual, renamed))
      return false;
  }
  if (history == 4) {
    actual.unconstrain(A);
    actual.affine_image(A, B+h);
    if (!check_component_representative_export(actual, input))
      return false;
  }
  if (history == 5) {
    actual.add_constraint(B >= 2);
    input.insert(B >= 2);
    if (!check_component_representative_export(actual, input))
      return false;
    BD_Shape<Raw> copy(actual);
    actual = BD_Shape<Raw>(5, EMPTY);
    actual = copy;
    if (!check_component_representative_export(actual, input)
        || !check_component_representative_export(copy, input))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001064
*/
bool component_representative_supported_types(unsigned history) {
  bool ok = component_representative_history<mpq_class>(history)
    && component_representative_history<mpz_class>(history);
#if PPL_SUPPORTED_FLOAT
  ok = component_representative_history<float>(history) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = component_representative_history<double>(history) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = component_representative_history<long double>(history) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
rounded_equality_class_export_keeps_the_tighter_later_lower_representative() {
  return component_representative_supported_types(0);
}

/*! @verifies PPL-SPEC-001064 */
bool
reflected_equality_class_export_keeps_the_tighter_later_upper_representative() {
  return component_representative_supported_types(1);
}

/*! @verifies PPL-SPEC-001064 */
bool
disconnected_equality_classes_select_independent_exact_endpoint_representatives() {
  return component_representative_supported_types(2);
}

/*! @verifies PPL-SPEC-001064 */
bool
permuting_rounded_equality_classes_preserves_the_exact_reduced_set() {
  return component_representative_supported_types(3);
}

/*! @verifies PPL-SPEC-001064 */
bool
forgetting_and_restoring_an_equality_class_rebuilds_its_endpoint_representative() {
  return component_representative_supported_types(4);
}

/*! @verifies PPL-SPEC-001064 */
bool
tightening_and_copying_an_equality_class_invalidates_stale_reduction_choices() {
  return component_representative_supported_types(5);
}

// The DBM includes the constant coordinate, so its redundancy mask has
// one more bit than the public dimension.
/*! @verifies PPL-SPEC-001064 Checks reduction across whole and partial GMP limbs. */
bool
chain_reduction_across_redundancy_mask_limbs() {
  const dimension_type limb = GMP_NUMB_BITS;
  for (dimension_type dimension : {limb - 2, limb - 1, limb, limb + 1}) {
    Constraint_System chain;
    chain.insert(Variable(0) <= 1);
    for (dimension_type i = 1; i != dimension; ++i)
      chain.insert(Variable(i) - Variable(i - 1) <= 0);
    TBD_Shape actual(dimension);
    actual.add_constraints(chain);
    // This edge follows by summing the chain, and must not add a facet.
    actual.add_constraint(Variable(dimension - 1) - Variable(0) <= 0);
    const Constraint_System reduced = actual.minimized_constraints();
    dimension_type count = 0;
    for (auto row = reduced.begin(); row != reduced.end(); ++row)
      ++count;
    if (count != dimension || C_Polyhedron(reduced) != C_Polyhedron(chain)
        || !actual.OK())
      return false;
    // Reusing a cached reduction and rebuilding it must preserve the set.
    TBD_Shape rebuilt(reduced);
    if (C_Polyhedron(actual.minimized_constraints()) != C_Polyhedron(chain)
        || C_Polyhedron(rebuilt.minimized_constraints()) != C_Polyhedron(chain))
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(chain_reduction_across_redundancy_mask_limbs);
  DO_TEST(minimization_merges_opposing_bounds_and_derived_endpoint);
  DO_TEST(zero_dimensional_universe_has_no_minimized_constraints);
  DO_TEST(equality_chain_export_avoids_rounded_offset_sum);
  DO_TEST(anchored_equality_export_preserves_binary_edge);
  DO_TEST(native_equality_reduction_handles_permuted_leaders);
  DO_TEST(native_reduction_distinguishes_zero_and_negative_cycles);
  DO_TEST(native_reduction_preserves_tight_fractional_inequalities);
  DO_TEST(projected_tiny_contradiction_invalidates_equality_forest);
  DO_TEST(mutation_invalidates_cached_native_reduction);
  DO_TEST(smallest_dyadic_strip_preserves_all_vertices);
  DO_TEST(dyadic_strip_reduction_crosses_finite_scale_boundary);
  DO_TEST(wide_equality_offset_preserves_unbounded_strip_hull);
  DO_TEST(mixed_scale_equality_classes_preserve_literal_polygon);
  DO_TEST(large_cancelling_cycle_offsets_preserve_triangle);
  DO_TEST(projection_preserves_dyadic_equality_class_bounds);
  DO_TEST(cut_and_complementary_hull_rebuild_original_strip);
  DO_TEST(tight_dyadic_cycle_becomes_empty_after_edge_tightening);
#if PPL_SUPPORTED_DOUBLE \
  && (PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64)
  DO_TEST(binary64_potential_boundary_preserves_exact_chain_facets);
#endif // PPL_SUPPORTED_DOUBLE
  DO_TEST(rounded_equality_class_export_keeps_the_tighter_later_lower_representative);
  DO_TEST(reflected_equality_class_export_keeps_the_tighter_later_upper_representative);
  DO_TEST(disconnected_equality_classes_select_independent_exact_endpoint_representatives);
  DO_TEST(permuting_rounded_equality_classes_preserves_the_exact_reduced_set);
  DO_TEST(forgetting_and_restoring_an_equality_class_rebuilds_its_endpoint_representative);
  DO_TEST(tightening_and_copying_an_equality_class_invalidates_stale_reduction_choices);
END_MAIN
