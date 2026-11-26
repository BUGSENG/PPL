/* Test BD_Shape::simplify_using_context_assign().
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
#include <algorithm>

namespace {

// Bounded global coefficients use representable controls, with headroom for
// the exact-polyhedron oracle. Keep combined scales small in wider bounded
// builds too; GMP retains the native precision/overflow cases.
/*!
  @verifies PPL-SPEC-001101
*/
int
fixture_exponent(int exponent, int spare_bits = 5) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::min(3, std::numeric_limits<Coefficient>::digits
                                - spare_bits));
  return exponent;
}

// Compare exact intersections, independently of the simplification algorithm.
// When self is true, the saved context is the original value of x.
/*! @verifies PPL-SPEC-001101 */
bool
check_context_simplification(TBD_Shape x, const TBD_Shape& y,
                             bool self = false) {
  const NNC_Polyhedron before(x);
  const NNC_Polyhedron context(y);
  NNC_Polyhedron expected(before);
  expected.intersection_assign(context);

  const bool result = self ? x.simplify_using_context_assign(x)
                           : x.simplify_using_context_assign(y);
  const NNC_Polyhedron simplified(x);
  NNC_Polyhedron actual(simplified);
  actual.intersection_assign(context);
  nout << "context simplification: self=" << self
       << ", result=" << result << "\n";
  // The documented implication is false => empty intersection.
  return x.OK() && (self || NNC_Polyhedron(y) == context)
    && simplified.contains(before) && actual == expected
    && (result || expected.is_empty());
}

/*! @verifies PPL-SPEC-001101 */
bool
disjoint_translated_square_needs_one_separating_halfspace() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(x <= 2);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(bds1);
  bds2.affine_image(x, x + 6);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(2);
  known_result.add_constraint(x <= 2);

  bool ok = !bds1.simplify_using_context_assign(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.simplify_using_context_assign(bds2) ***");
  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
disjoint_diagonal_translation_retains_heuristic_upper_bounds() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(x <= 2);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(bds1);
  bds2.affine_image(x, x + 1);
  bds2.affine_image(y, y + 6);

  print_constraints(bds2, "*** bds2 ***");

  // NOTE: this is the result computed when using the current heuristics.
  // It turns out that the current heuristics is not smart enough to see
  // that constraint y <= 2 is not really needed.
  TBD_Shape known_result(2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y <= 2);

  bool ok = !bds1.simplify_using_context_assign(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.simplify_using_context_assign(bds2) ***");
  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
stronger_interval_context_removes_all_input_bounds() {
  Variable x(0);

  TBD_Shape bds1(1);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(x <= 6);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(1);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(x <= 5);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape computed_result = bds1;

  computed_result.simplify_using_context_assign(bds2);

  TBD_Shape known_result(1);

  bool ok = (computed_result == known_result);

  print_constraints(computed_result,
                    "*** bds1.simplify_using_context_assign ***");

  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
context_removes_implied_rectangle_and_fixed_axis_bounds() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBD_Shape bds1 = TBD_Shape(3, UNIVERSE);
  bds1.add_constraint(i >= 1);
  bds1.add_constraint(i <= 10);
  bds1.add_constraint(j >= 1);
  bds1.add_constraint(j <= 10);
  bds1.add_constraint(k == 0);

  TBD_Shape bds2 = TBD_Shape(3, UNIVERSE);
  bds2.add_constraint(i >= 0);
  bds2.add_constraint(i <= 2);
  bds2.add_constraint(j >= 2);
  bds2.add_constraint(j <= 9);
  bds2.add_constraint(k == 0);

  print_constraints(bds1, "=== bds1 ===");
  print_constraints(bds2, "=== bds2 ===");

  TBD_Shape known_result = TBD_Shape(3, UNIVERSE);
  known_result.add_constraint(i >= 1);

  bds1.simplify_using_context_assign(bds2);

  bool ok = (bds1 == known_result);

  print_constraints(bds1, "=== bds1.simplify_using_context_assign(bds2) ===");

  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
context_keeps_only_missing_direction_of_fixed_coordinate() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBD_Shape bds1(3, UNIVERSE);
  bds1.add_constraint(i == 1);
  bds1.add_constraint(j + 1 == 0);
  bds1.add_constraint(k == 3);

  TBD_Shape bds2(3, UNIVERSE);
  bds2.add_constraint(i == 1);
  bds2.add_constraint(k >= 0);
  bds2.add_constraint(k <= 3);

  TBD_Shape known_result(3, UNIVERSE);
  known_result.add_constraint(k >= 3);
  known_result.add_constraint(j + 1 == 0);

  bds1.simplify_using_context_assign(bds2);

  bool ok = (bds1 == known_result);

  print_constraints(bds1.minimized_constraints(),
                    "=== bds1.simplify_using_context_assign(bds2) ===");
  print_constraints(known_result.minimized_constraints(),
                    "=== known_result ===");

  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
context_supplies_fixed_axis_and_implied_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3, UNIVERSE);
  bds1.add_constraint(A == 0);
  bds1.add_constraint(B == C);
  bds1.add_constraint(B >= 2);
  print_constraints(bds1, "\n=== bds1 ===");

  TBD_Shape bds2(3, UNIVERSE);
  bds2.add_constraint(A == 0);
  bds2.add_constraint(C >= 2);
  print_constraints(bds2, "\n=== bds2 ===");

  bds1.simplify_using_context_assign(bds2);

  TBD_Shape known_result(3, UNIVERSE);
  known_result.add_constraint(B == C);

  bool ok = (bds1 == known_result);

  print_constraints(bds1, "\n=== bds1.simplify_using_context_assign(bds2) ===");

  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
empty_zero_dimensional_input_stays_empty_against_universe() {
  TBD_Shape bds1(0, EMPTY);
  TBD_Shape bds2;

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result = bds1;

  bds1.simplify_using_context_assign(bds2);

  bool ok = (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.simplify_using_context_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
universe_input_needs_no_context_constraints() {
  Variable A(0);

  TBD_Shape bds1(1);
  TBD_Shape bds2(1);

  bds2.add_constraint(A == 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result = bds1;

  bds1.simplify_using_context_assign(bds2);

  bool ok = (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.simplify_using_context_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001101 */
bool
weaker_context_removes_only_shared_fixed_coordinate() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBD_Shape bds1(3, UNIVERSE);
  bds1.add_constraint(i >= 1);
  bds1.add_constraint(i <= 10);
  bds1.add_constraint(j >= 1);
  bds1.add_constraint(j <= 10);
  bds1.add_constraint(k == 0);

  TBD_Shape bds2(3, UNIVERSE);
  bds2.add_constraint(i <= 25);
  bds2.add_constraint(j <= 25);
  bds2.add_constraint(k == 0);

  TBD_Shape known_result(3, UNIVERSE);
  known_result.add_constraint(i >= 1);
  known_result.add_constraint(i <= 10);
  known_result.add_constraint(j >= 1);
  known_result.add_constraint(j <= 10);

  bds1.simplify_using_context_assign(bds2);

  bool ok = (bds1 == known_result);

  print_constraints(bds1);

  return ok;
}

/*!
  @verifies PPL-SPEC-001101
*/
bool
context_simplification_handles_containment_and_empty_pairs() {
  const Variable A(0);
  TBD_Shape universe(1);
  TBD_Shape interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 6);
  TBD_Shape smaller(1);
  smaller.add_constraint(A >= 0);
  smaller.add_constraint(A <= 5);
  TBD_Shape singleton(1);
  singleton.add_constraint(A == 0);
  const TBD_Shape empty(1, EMPTY);
  return check_context_simplification(universe, singleton)
    && check_context_simplification(interval, smaller)
    && check_context_simplification(interval, interval)
    && check_context_simplification(interval, empty)
    && check_context_simplification(empty, empty);
}

/*!
  @verifies PPL-SPEC-001101
*/
bool
self_alias_and_zero_dimensional_contexts_preserve_meet() {
  for (dimension_type dim = 0; dim != 2; ++dim) {
    const TBD_Shape empty(dim, EMPTY);
    const TBD_Shape universe(dim, UNIVERSE);
    if (!check_context_simplification(empty, empty, true)
        || !check_context_simplification(universe, universe, true))
      return false;
  }
  const TBD_Shape empty(0, EMPTY);
  const TBD_Shape universe(0, UNIVERSE);
  return check_context_simplification(empty, empty)
    && check_context_simplification(empty, universe)
    && check_context_simplification(universe, empty)
    && check_context_simplification(universe, universe);
}

/*!
  @verifies PPL-SPEC-001101
*/
bool
empty_input_finds_unary_or_difference_separator() {
  const Variable A(0);
  const Variable B(1);
  // Both unary directions, then binary-only contexts, exercise the search
  // for a constraint contradicting an empty input.
  for (int sign : {-1, 1}) {
    TBD_Shape unary(1);
    unary.add_constraint(sign*A <= 2);
    if (!check_context_simplification(TBD_Shape(1, EMPTY), unary))
      return false;
    TBD_Shape binary(2);
    binary.add_constraint(sign*(A - B) <= 2);
    if (!check_context_simplification(TBD_Shape(2, EMPTY), binary))
      return false;
  }
  return check_context_simplification(TBD_Shape(2, EMPTY), TBD_Shape(2));
}

/*! @verifies PPL-SPEC-001101 */
bool
finite_extrema_limit_representable_empty_input_separators() {
  const Variable A(0);
  const Variable B(1);
  typedef TBD_Shape::coefficient_type N;
  // GMP types have no finite maximum: a large finite bound is the control.
  mpq_class limit = 1024;
  if (std::numeric_limits<N>::is_bounded)
    assign_r(limit, std::numeric_limits<N>::max(), ROUND_NOT_NEEDED);
  if (std::numeric_limits<Coefficient>::is_bounded
      && limit > std::numeric_limits<Coefficient>::max()) {
    nout << "context boundary unavailable in bounded Coefficient type\n";
    return true;
  }
  Coefficient bound;
  assign_r(bound, limit, ROUND_NOT_NEEDED);
  for (int sign : {-1, 1}) {
    TBD_Shape context(1);
    context.add_constraint(sign*A <= bound);
    TBD_Shape x(1, EMPTY);
    const TBD_Shape saved_context(context);
    if (context.is_empty() || !context.OK())
      return false;
    const bool result = x.simplify_using_context_assign(context);
    nout << "context maximum: sign=" << sign << "\n";
    if (result || !x.OK() || context != saved_context
        || (std::numeric_limits<N>::is_bounded && !x.is_empty()))
      return false;
    NNC_Polyhedron intersection(x);
    intersection.intersection_assign(NNC_Polyhedron(context));
    if (!intersection.is_empty())
      return false;

    // Negative finite extrema still allow the opposite bound, as do
    // finite values halfway to the positive maximum.
    TBD_Shape negative(1);
    negative.add_constraint(sign*A <= -bound);
    if (!check_context_simplification(TBD_Shape(1, EMPTY), negative))
      return false;
    TBD_Shape below(2);
    below.add_constraint(sign*(A - B) <= bound/2);
    if (!check_context_simplification(TBD_Shape(2, EMPTY), below))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001101
*/
template <typename Raw>
bool
bd_precision_boundary_empty_input_separators_preserve_exact_meet_for() {
  if constexpr (!std::is_floating_point<Raw>::value) {
    // These native-width boundaries complement the exact-type controls above.
    return true;
  }
  else {
    mpq_class scale = 1;
    for (int bit = 0; bit < std::numeric_limits<Raw>::digits; ++bit)
      scale *= 2;
    // Compare through GMP: a bounded Coefficient converts to int64_t, which
    // is long long on some platforms, and GMP's C++ operators do not take it.
    mpz_class coefficient_max;
    assign_r(coefficient_max, std::numeric_limits<Coefficient>::max(),
             ROUND_NOT_NEEDED);
    if (std::numeric_limits<Coefficient>::is_bounded
        && scale + 1 > coefficient_max) {
      nout << "precision boundary unavailable in bounded Coefficient type\n";
      return true;
    }
    const Variable A(0);
    const Variable B(1);
    // Just below, at, and above the point where adding one can require
    // native rounding. Check both bound signs and both constraint directions.
    for (int offset : {-1, 0, 1}) {
      for (int sign : {-1, 1}) {
        const mpq_class exact_bound = sign*(scale + offset);
        Coefficient bound;
        assign_r(bound, exact_bound, ROUND_NOT_NEEDED);
        for (int direction : {-1, 1}) {
          for (unsigned form = 0; form < 2; ++form) {
            const dimension_type dim = form == 0 ? 1 : 2;
            TBD_Shape context(dim);
            if (form == 0)
              context.add_constraint(direction*A <= bound);
            else if (form == 1)
              context.add_constraint(direction*(A - B) <= bound);
            nout << "precision separator: offset=" << offset
                 << ", sign=" << sign << ", direction=" << direction
                 << ", form=" << form << "\n";
            if (context.is_empty() || !context.OK()
                || !check_context_simplification(TBD_Shape(dim, EMPTY),
                                                 context))
              return false;
          }
        }
      }
    }
    return true;
  }
}

/*! @verifies PPL-SPEC-001101 */
bool
bd_precision_boundary_empty_input_separators_preserve_exact_meet() {
  return bd_precision_boundary_empty_input_separators_preserve_exact_meet_for<TBD_Shape::coefficient_type_base>();
}

/*! @verifies PPL-SPEC-001101 */
bool
unsigned_bounds_cannot_represent_negative_separator() {
  // A finite positive unsigned bound has no finite negative opposite.
  const Variable A(0);
  BD_Shape<uint8_t> context(1);
  context.add_constraint(A <= 2);
  const BD_Shape<uint8_t> saved_context(context);
  BD_Shape<uint8_t> x(1, EMPTY);
  if (context.is_empty() || !context.OK())
    return false;
  const bool result = x.simplify_using_context_assign(context);
  nout << "context unsigned opposite bound\n";
  return !result && x.is_empty() && x.OK() && context == saved_context;
}

/*!
  @verifies PPL-SPEC-001101
*/
bool
universe_context_retains_both_equality_directions() {
  // With the universe as context, the exact intersection is the input:
  // all directions of a single equality must remain necessary.
  const Variable A(0);
  const Variable B(1);
  const TBD_Shape context(4);
  TBD_Shape unary(4);
  unary.add_constraint(A == 1);
  TBD_Shape binary(4);
  binary.add_constraint(A - B == 1);
  if (!check_context_simplification(unary, context)
      || !check_context_simplification(binary, context))
    return false;
  TBD_Shape inequality(4);
  inequality.add_constraint(A >= 1);
  if (!check_context_simplification(inequality, context))
    return false;
  return true;
}

/*!
  @verifies PPL-SPEC-001101
*/
bool
independent_equality_classes_process_implied_directions() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  const Variable D(3);
  // Two independent equality classes and a proper bound force the
  // simplifier to finish one class before processing another and its bound.
  // The context implies both directions, or only one direction, of the
  // first equality. Its dependent variable is not an inequality leader.
  for (int direction : {-1, 0, 1}) {
    TBD_Shape x(4);
    x.add_constraint(A - B == 1);
    x.add_constraint(C - D == 2);
    x.add_constraint(D >= 0);
    TBD_Shape context(4);
    if (direction == 0)
      context.add_constraint(A - B == 1);
    else
      context.add_constraint(direction*(A - B - 1) >= 0);
    if (!check_context_simplification(x, context))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001101 */
bool
dimension_mismatch_preserves_both_operands() {
  const Variable A(0);
  for (dimension_type dim : {1U, 2U}) {
    TBD_Shape x(dim);
    x.add_constraint(A >= 0);
    TBD_Shape context(3 - dim);
    context.add_constraint(A <= 1);
    const TBD_Shape saved_x(x);
    const TBD_Shape saved_context(context);
    bool rejected = false;
    try {
      x.simplify_using_context_assign(context);
    }
    catch (const std::invalid_argument&) {
      rejected = true;
    }
    nout << "context dimension mismatch: " << dim << "\n";
    if (!rejected || x != saved_x || context != saved_context)
      return false;
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001101
*/
bool
large_equality_chains_preserve_exact_context_intersection() {
  typedef TBD_Shape::coefficient_type N;
  Coefficient large = 4, small = 1;
  if (!std::numeric_limits<N>::is_exact) {
    large = 1;
    mul_2exp_assign(large, large,
                    fixture_exponent(std::numeric_limits<N>::digits));
  }
  else if (std::numeric_limits<N>::is_bounded) {
    large = 1;
    mul_2exp_assign(large, large,
                    fixture_exponent(std::numeric_limits<N>::digits - 1));
    small = large;
  }
  const Variable A(0), B(1), C(2);
  for (int sign : {-1, 1}) {
    TBD_Shape x(3);
    x.add_constraint(A-C == sign*large);
    x.add_constraint(C-B == sign*small);
    for (int mode : {0, 1, 2}) {
      TBD_Shape context(3);
      if (mode == 1)
        context.add_constraint(C-B == sign*small);
      else if (mode == 2)
        context.add_constraint(sign*(C-B) <= 0);
      // The universe needs every equality edge; the other contexts imply
      // one equality or contradict it. Compare the exact intersections.
      if (!check_context_simplification(x, context))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001101
*/
bool
nonleader_fractional_bound_survives_context_equality() {
  typedef TBD_Shape::coefficient_type N;
  if (std::numeric_limits<N>::is_integer)
    return true;
  const Variable B(0), C(1), D(2);
  Coefficient denominator = 1;
  mul_2exp_assign(denominator, denominator,
                  fixture_exponent(std::numeric_limits<N>::is_exact
    ? 53 : std::numeric_limits<N>::digits));
  Coefficient numerator = (2*denominator)/3;
  if (numerator % 2 == 0)
    ++numerator;
  for (int sign : {-1, 1}) {
    TBD_Shape x(3);
    x.add_constraint(C-D == sign*2);
    x.add_constraint(sign*denominator*(B-D) >= numerator);
    TBD_Shape context(3);
    context.add_constraint(C-D == sign*2);
    // The essential proper bound uses a nonleader. The context supplies
    // only its equality, so the exact lower bound must still be present.
    if (!check_context_simplification(x, context))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001101
*/
bool
projected_hidden_empty_input_is_detected_in_both_operand_orders() {
  typedef TBD_Shape::coefficient_type N;
  if (std::numeric_limits<N>::is_exact)
    return true;
  const Variable A(0), B(1), C(2), D(3);
  Coefficient denominator = 1;
  mul_2exp_assign(denominator, denominator,
                  fixture_exponent(std::numeric_limits<N>::digits + 2));
  TBD_Shape x(4);
  x.add_constraint(B-A == 1);
  x.add_constraint(C-A == 1);
  x.add_constraint(D-A == 1);
  x.add_constraint(denominator*(B-C) <= -1);
  x.remove_space_dimensions(Variables_Set(A));
  const C_Polyhedron original(x);
  if (!original.is_empty())
    return false;
  TBD_Shape context(3);
  context.add_constraint(Variable(0) <= 0);
  return check_context_simplification(x, context)
    && check_context_simplification(context, x);
}

// Keep these operands unqueried until simplify_using_context_assign(): the
// target uses full closure, whereas selected constraints enter the context
// through incremental closure. Their rounded histories may differ.
/* @verifies PPL-SPEC-001101 */
template <typename T>
bool
rounded_context_constants(Coefficient& large) {
  if constexpr (std::numeric_limits<T>::radix != 2
                || std::numeric_limits<T>::max_exponent
                   <= std::numeric_limits<T>::digits + 2) {
    nout << "rounded context needs a binary format with adequate exponent range\n";
    return false;
  }
  else {
    if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
      if (std::numeric_limits<Coefficient>::digits
          <= std::numeric_limits<T>::digits + 1) {
        nout << "rounded context constant exceeds bounded Coefficient range\n";
        return false;
      }
    }
    large = 1;
    mul_2exp_assign(large, large,
                    fixture_exponent(std::numeric_limits<T>::digits + 1));
    return true;
  }
}

/*! @verifies PPL-SPEC-001101 */
template <typename T>
bool
rounded_context_literal(const Constraint_System& input,
                        const Constraint_System& context,
                        const Constraint_System& intersection,
                        dimension_type dimension, bool empty) {
  BD_Shape<T> actual(dimension), rhs(dimension);
  actual.add_constraints(input);
  rhs.add_constraints(context);
  C_Polyhedron before(dimension), frame(dimension);
  C_Polyhedron expected(dimension, empty ? EMPTY : UNIVERSE);
  before.add_constraints(input);
  frame.add_constraints(context);
  expected.add_constraints(intersection);
  C_Polyhedron independent(before);
  independent.intersection_assign(frame);
  if (independent != expected)
    return false;
  const bool result = actual.simplify_using_context_assign(rhs);
  const C_Polyhedron simplified(actual);
  C_Polyhedron computed(simplified);
  computed.intersection_assign(frame);
  nout << "rounded context: digits=" << std::numeric_limits<T>::digits
       << ", dimension=" << dimension << ", empty=" << empty
       << ", result=" << result << "\n";
  // The public contract permits different simplifications. Check enlargement,
  // the exact literal intersection, context preservation, and false => empty.
  return actual.OK() && rhs.OK() && C_Polyhedron(rhs) == frame
    && simplified.contains(before) && computed == expected
    && (result || empty);
}

/* @verifies PPL-SPEC-001101 */
template <typename T>
bool
rounded_context_cycle_certification() {
  Coefficient large;
  if (!rounded_context_constants<T>(large))
    return true;
  const Variable A(0), B(1), C(2), D(3);
  for (int deficit : {0, 1}) {
    Constraint_System input, context, expected;
    input.insert(A-D <= 0);
    context.insert(B-A <= large);
    context.insert(C-B <= -deficit);
    context.insert(D-C <= -large);
    // The four bounds sum to 0<=-deficit. At deficit zero all four
    // nonnegative slacks vanish; otherwise the intersection is empty.
    if (deficit == 0) {
      expected.insert(B-A == large);
      expected.insert(C-B == 0);
      expected.insert(D-A == 0);
    }
    if (!rounded_context_literal<T>(input, context, expected, 4,
                                    deficit != 0))
      return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001101 */
template <typename T>
bool
rounded_context_selected_chain(bool common_axis) {
  Coefficient large;
  if (!rounded_context_constants<T>(large))
    return true;
  const Variable A(0), B(1), C(2), D(3), E(4);
  Constraint_System input, context, expected;
  input.insert(B-A <= large);
  input.insert(C-B <= -large);
  context.insert(D-C <= 1);
  expected.insert(B-A <= large);
  expected.insert(C-B <= -large);
  expected.insert(D-C <= 1);
  if (common_axis) {
    input.insert(E <= 0);
    context.insert(E <= 0);
    expected.insert(E <= 0);
  }
  // The intersection is exactly this chain (and optional independent bound).
  // Its tight implied D-A upper bound is 1, attained at (0,large,0,1).
  // Rounding 1-large upward before adding large instead gives 2.
  return rounded_context_literal<T>(input, context, expected,
                                    common_axis ? 5 : 4, false);
}

/* @verifies PPL-SPEC-001101 */
template <typename T>
bool
rounded_context_all_selected_chain() {
  return rounded_context_selected_chain<T>(false);
}

/* @verifies PPL-SPEC-001101 */
template <typename T>
bool
rounded_context_common_axis_is_implied() {
  return rounded_context_selected_chain<T>(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(disjoint_translated_square_needs_one_separating_halfspace);
  DO_TEST(disjoint_diagonal_translation_retains_heuristic_upper_bounds);
  DO_TEST(stronger_interval_context_removes_all_input_bounds);
  DO_TEST(context_removes_implied_rectangle_and_fixed_axis_bounds);
  DO_TEST(context_keeps_only_missing_direction_of_fixed_coordinate);
  DO_TEST(context_supplies_fixed_axis_and_implied_lower_bound);
  DO_TEST(empty_zero_dimensional_input_stays_empty_against_universe);
  DO_TEST(universe_input_needs_no_context_constraints);
  DO_TEST(weaker_context_removes_only_shared_fixed_coordinate);
  DO_TEST(context_simplification_handles_containment_and_empty_pairs);
  DO_TEST(self_alias_and_zero_dimensional_contexts_preserve_meet);
  DO_TEST(empty_input_finds_unary_or_difference_separator);
  DO_TEST(finite_extrema_limit_representable_empty_input_separators);
  DO_TEST(bd_precision_boundary_empty_input_separators_preserve_exact_meet);
  DO_TEST(unsigned_bounds_cannot_represent_negative_separator);
  DO_TEST(universe_context_retains_both_equality_directions);
  DO_TEST(independent_equality_classes_process_implied_directions);
  DO_TEST(dimension_mismatch_preserves_both_operands);
  DO_TEST(large_equality_chains_preserve_exact_context_intersection);
  DO_TEST(nonleader_fractional_bound_survives_context_equality);
  DO_TEST(projected_hidden_empty_input_is_detected_in_both_operand_orders);
#if PPL_SUPPORTED_FLOAT
  DO_TEST(rounded_context_cycle_certification<float>);
  DO_TEST(rounded_context_all_selected_chain<float>);
  DO_TEST(rounded_context_common_axis_is_implied<float>);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(rounded_context_cycle_certification<double>);
  DO_TEST(rounded_context_all_selected_chain<double>);
  DO_TEST(rounded_context_common_axis_is_implied<double>);
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(rounded_context_cycle_certification<long double>);
  DO_TEST(rounded_context_all_selected_chain<long double>);
  DO_TEST(rounded_context_common_axis_is_implied<long double>);
#endif // PPL_SUPPORTED_LONG_DOUBLE
END_MAIN
