/* Test Octagonal_Shape::simplify_using_context_assign().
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

namespace {

// Compare exact intersections, independently of the simplification algorithm.
// When self is true, the saved context is the original value of x.
/*!
  @verifies PPL-SPEC-001176
*/
bool
check_context_simplification(TOctagonal_Shape x, const TOctagonal_Shape& y,
                             bool self = false) {
  const TOctagonal_Shape saved_context(y);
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
  return x.OK() && (self || y == saved_context)
    && simplified.contains(before) && actual == expected
    && (result || expected.is_empty());
}

/*!
  @verifies PPL-SPEC-001176 Checks an exact intersection whose closure
  needs a bound implied by constraints from both operands.
*/
bool
exact_context_simplification_preserves_implied_bound() {
  const Variable A(0), B(1), C(2);
  Constraint_System input;
  input.insert(C <= 3);
  input.insert(3*A - 3*B >= 5);
  input.insert(C >= -4);
  input.insert(A <= 2);
  input.insert(2*B - 2*C >= -5);
  Octagonal_Shape<mpq_class> shape(input);
  Octagonal_Shape<mpq_class> context(3);
  context.add_constraint(C >= 1);
  const Octagonal_Shape<mpq_class> saved_context(context);

  C_Polyhedron expected(input);
  expected.add_constraint(C >= 1);
  const bool intersects = shape.simplify_using_context_assign(context);
  C_Polyhedron actual(shape);
  actual.add_constraint(C >= 1);
  return intersects && shape.OK() && context == saved_context
    && actual == expected;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
disjoint_translated_square_needs_one_separating_halfspace() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(x <= 2);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(oct1);
  oct2.affine_image(x, x + 6);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(2);
  known_result.add_constraint(x <= 2);

  bool ok = !oct1.simplify_using_context_assign(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.simplify_using_context_assign(oct2) ***");
  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
disjoint_diagonal_translation_retains_heuristic_upper_bounds() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(x <= 2);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(oct1);
  oct2.affine_image(x, x + 1);
  oct2.affine_image(y, y + 6);

  print_constraints(oct2, "*** oct2 ***");

  // NOTE: this is the result computed when using the current heuristics.
  // It turns out that the current heuristics is not smart enough to see
  // that constraint y <= 2 is not really needed.
  TOctagonal_Shape known_result(2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y <= 2);

  bool ok = !oct1.simplify_using_context_assign(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.simplify_using_context_assign(oct2) ***");
  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
stronger_interval_context_removes_all_input_bounds() {
  Variable x(0);

  TOctagonal_Shape oct1(1);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(x <= 6);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(1);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(x <= 5);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape computed_result = oct1;

  computed_result.simplify_using_context_assign(oct2);

  TOctagonal_Shape known_result(1);

  bool ok = (computed_result == known_result);

  print_constraints(computed_result,
                    "*** oct1.simplify_using_context_assign ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
context_removes_implied_rectangle_and_fixed_axis_bounds() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TOctagonal_Shape oct1 = TOctagonal_Shape(3, UNIVERSE);
  oct1.add_constraint(i >= 1);
  oct1.add_constraint(i <= 10);
  oct1.add_constraint(j >= 1);
  oct1.add_constraint(j <= 10);
  oct1.add_constraint(k == 0);

  TOctagonal_Shape oct2 = TOctagonal_Shape(3, UNIVERSE);
  oct2.add_constraint(i >= 0);
  oct2.add_constraint(i <= 2);
  oct2.add_constraint(j >= 2);
  oct2.add_constraint(j <= 9);
  oct2.add_constraint(k == 0);

  print_constraints(oct1, "=== oct1 ===");
  print_constraints(oct2, "=== oct2 ===");

  TOctagonal_Shape known_result = TOctagonal_Shape(3, UNIVERSE);
  known_result.add_constraint(i >= 1);

  oct1.simplify_using_context_assign(oct2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "=== oct1.simplify_using_context_assign(oct2) ===");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
sum_equality_context_needs_only_one_missing_halfspace() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TOctagonal_Shape oct1(3, UNIVERSE);
  oct1.add_constraint(i == 1);
  oct1.add_constraint(j + 1 == 0);
  oct1.add_constraint(k == 3);

  TOctagonal_Shape oct2(3, UNIVERSE);
  oct2.add_constraint(i == 1);
  oct2.add_constraint(j + k == 2);
  oct2.add_constraint(k >= 0);
  oct2.add_constraint(k <= 3);

  TOctagonal_Shape known_result(3, UNIVERSE);
  known_result.add_constraint(j + 1 <= 0);
  // PolyLib 5.22.3 returns { j + 1 == 0, k == 3 };
  // Using PPL::Polyhedron we get { k == 3 }.

  oct1.simplify_using_context_assign(oct2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1.minimized_constraints(),
                    "=== oct1.simplify_using_context_assign(oct2) ===");
  print_constraints(known_result.minimized_constraints(),
                    "=== known_result ===");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
context_supplies_fixed_axis_and_implied_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(3, UNIVERSE);
  oct1.add_constraint(A == 0);
  oct1.add_constraint(B == C);
  oct1.add_constraint(B >= 2);
  print_constraints(oct1, "\n=== oct1 ===");

  TOctagonal_Shape oct2(3, UNIVERSE);
  oct2.add_constraint(A == 0);
  oct2.add_constraint(C >= 2);
  print_constraints(oct2, "\n=== oct2 ===");

  oct1.simplify_using_context_assign(oct2);

  TOctagonal_Shape known_result(3, UNIVERSE);
  known_result.add_constraint(B == C);

  bool ok = (oct1 == known_result);

  print_constraints(oct1, "\n=== oct1.simplify_using_context_assign(oct2) ===");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
empty_zero_dimensional_input_stays_empty_against_universe() {
  TOctagonal_Shape oct1(0, EMPTY);
  TOctagonal_Shape oct2;

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result = oct1;

  oct1.simplify_using_context_assign(oct2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.simplify_using_context_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
universe_input_needs_no_context_constraints() {
  Variable A(0);

  TOctagonal_Shape oct1(1);
  TOctagonal_Shape oct2(1);

  oct2.add_constraint(A == 0);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result = oct1;

  oct1.simplify_using_context_assign(oct2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1.minimized_constraints(),
                    "*** oct1.simplify_using_context_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
sum_separating_context_removes_redundant_coordinate_bound() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TOctagonal_Shape oct1(3, UNIVERSE);
  oct1.add_constraint(i >= 1);
  oct1.add_constraint(i <= 10);
  oct1.add_constraint(j >= 1);
  oct1.add_constraint(j <= 10);
  oct1.add_constraint(k == 0);

  TOctagonal_Shape oct2(3, UNIVERSE);
  oct2.add_constraint(i <= 25);
  oct2.add_constraint(j <= 25);
  oct2.add_constraint(i + j >= 25);
  oct2.add_constraint(k == 0);

  TOctagonal_Shape known_result(3, UNIVERSE);
  known_result.add_constraint(i >= 1);
  known_result.add_constraint(i <= 10);
  known_result.add_constraint(j <= 10);

  oct1.simplify_using_context_assign(oct2);

  bool ok = (oct1 == known_result);

  print_constraints(oct1.minimized_constraints(),
                    "*** oct1.simplify_using_context_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
nonnegative_context_reduces_origin_to_upper_halfspaces() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A == 0);
  oct1.add_constraint(B == 0);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A >= 0);
  oct2.add_constraint(B >= 0);

  TOctagonal_Shape known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B <= 0);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  bool ok = oct1.simplify_using_context_assign(oct2);

  ok = ok && (oct1 == known_result);

  print_constraints(oct1.minimized_constraints(),
                    "*** oct1.simplify_using_context_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
context_simplification_handles_containment_and_empty_pairs() {
  const Variable A(0);
  TOctagonal_Shape universe(1);
  TOctagonal_Shape interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 6);
  TOctagonal_Shape smaller(1);
  smaller.add_constraint(A >= 0);
  smaller.add_constraint(A <= 5);
  TOctagonal_Shape singleton(1);
  singleton.add_constraint(A == 0);
  const TOctagonal_Shape empty(1, EMPTY);
  return check_context_simplification(universe, singleton)
    && check_context_simplification(interval, smaller)
    && check_context_simplification(interval, interval)
    && check_context_simplification(interval, empty)
    && check_context_simplification(empty, empty);
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
degenerate_self_alias_contexts_preserve_meet() {
  for (dimension_type dim = 0; dim != 2; ++dim) {
    const TOctagonal_Shape empty(dim, EMPTY);
    const TOctagonal_Shape universe(dim, UNIVERSE);
    if (!check_context_simplification(empty, empty, true)
        || !check_context_simplification(universe, universe, true))
      return false;
  }
  const TOctagonal_Shape empty(0, EMPTY);
  const TOctagonal_Shape universe(0, UNIVERSE);
  return check_context_simplification(empty, empty)
    && check_context_simplification(empty, universe)
    && check_context_simplification(universe, empty)
    && check_context_simplification(universe, universe);
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
empty_input_finds_unary_difference_or_sum_separator() {
  const Variable A(0);
  const Variable B(1);
  // Both unary directions, then binary-only contexts, exercise the search
  // for a constraint contradicting an empty input.
  for (int sign : {-1, 1}) {
    TOctagonal_Shape unary(1);
    unary.add_constraint(sign*A <= 2);
    if (!check_context_simplification(TOctagonal_Shape(1, EMPTY), unary))
      return false;
    TOctagonal_Shape binary(2);
    binary.add_constraint(sign*(A - B) <= 2);
    if (!check_context_simplification(TOctagonal_Shape(2, EMPTY), binary))
      return false;
    TOctagonal_Shape sum(2);
    sum.add_constraint(sign*(A + B) <= 2);
    if (!check_context_simplification(TOctagonal_Shape(2, EMPTY), sum))
      return false;
  }
  return check_context_simplification(TOctagonal_Shape(2, EMPTY), TOctagonal_Shape(2));
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
finite_extrema_limit_representable_empty_input_separators() {
  const Variable A(0);
  const Variable B(1);
  typedef TOctagonal_Shape::coefficient_type N;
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
    // Octagonal unary entries encode twice the bound, hence 2*A here.
    TOctagonal_Shape context(1);
    context.add_constraint(2*sign*A <= bound);
    TOctagonal_Shape x(1, EMPTY);
    const TOctagonal_Shape saved_context(context);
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
    TOctagonal_Shape negative(1);
    negative.add_constraint(2*sign*A <= -bound);
    if (!check_context_simplification(TOctagonal_Shape(1, EMPTY), negative))
      return false;
    TOctagonal_Shape below(2);
    below.add_constraint(sign*(A - B) <= bound/2);
    if (!check_context_simplification(TOctagonal_Shape(2, EMPTY), below))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001176
*/
template <typename Raw>
bool
octagonal_precision_boundary_empty_input_separators_preserve_exact_meet_for() {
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
          for (unsigned form = 0; form < 3; ++form) {
            const dimension_type dim = form == 0 ? 1 : 2;
            TOctagonal_Shape context(dim);
            if (form == 0)
              context.add_constraint(2*direction*A <= bound);
            else if (form == 1)
              context.add_constraint(direction*(A - B) <= bound);
            else
              context.add_constraint(direction*(A + B) <= bound);
            nout << "precision separator: offset=" << offset
                 << ", sign=" << sign << ", direction=" << direction
                 << ", form=" << form << "\n";
            if (context.is_empty() || !context.OK()
                || !check_context_simplification(TOctagonal_Shape(dim, EMPTY),
                                                 context))
              return false;
          }
        }
      }
    }
    return true;
  }
}

/*! @verifies PPL-SPEC-001176 */
bool
octagonal_precision_boundary_empty_input_separators_preserve_exact_meet() {
  return octagonal_precision_boundary_empty_input_separators_preserve_exact_meet_for<TOctagonal_Shape::coefficient_type_base>();
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
unsigned_bounds_cannot_represent_negative_separator() {
  // A finite positive unsigned bound has no finite negative opposite.
  const Variable A(0);
  Octagonal_Shape<uint8_t> context(1);
  context.add_constraint(A <= 2);
  const Octagonal_Shape<uint8_t> saved_context(context);
  Octagonal_Shape<uint8_t> x(1, EMPTY);
  if (context.is_empty() || !context.OK())
    return false;
  const bool result = x.simplify_using_context_assign(context);
  nout << "context unsigned opposite bound\n";
  return !result && x.is_empty() && x.OK() && context == saved_context;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
universe_context_retains_signed_coherent_facets() {
  // Both signs of unary and binary bounds exercise the stored matrix
  // entries and their coherent mirrors. An unused middle dimension keeps
  // this independent of accidental redundancy marks in one dimension.
  const Variable A(0);
  const Variable B(2);
  const TOctagonal_Shape context(3);
  for (dimension_type variable : {0U, 2U}) {
    for (int sign : {-1, 1}) {
      TOctagonal_Shape x(3);
      x.add_constraint(sign*Variable(variable) <= 1);
      if (!check_context_simplification(x, context))
        return false;
    }
  }
  for (int sign_a : {-1, 1}) {
    for (int sign_b : {-1, 1}) {
      TOctagonal_Shape x(3);
      x.add_constraint(sign_a*A + sign_b*B <= 1);
      if (!check_context_simplification(x, context))
        return false;
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
universe_context_retains_both_equality_directions() {
  // With the universe as context, the exact intersection is the input:
  // all directions of a single equality must remain necessary.
  const Variable A(0);
  const Variable B(1);
  const TOctagonal_Shape context(4);
  TOctagonal_Shape unary(4);
  unary.add_constraint(A == 1);
  TOctagonal_Shape binary(4);
  binary.add_constraint(A - B == 1);
  if (!check_context_simplification(unary, context)
      || !check_context_simplification(binary, context))
    return false;
  return true;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
independent_signed_equality_classes_process_implied_directions() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  const Variable D(3);
  // Two independent equality classes and a proper bound force the
  // simplifier to finish one class before processing another and its bound.
  // The context implies both directions, or only one direction, of the
  // first equality. Its dependent variable is not an inequality leader.
  for (int sign : {-1, 1}) {
    for (int direction : {-1, 0, 1}) {
      TOctagonal_Shape x(4);
      x.add_constraint(A - sign*B == 1);
      x.add_constraint(C - D == 2);
      x.add_constraint(D >= 0);
      TOctagonal_Shape context(4);
      if (direction == 0)
        context.add_constraint(A - sign*B == 1);
      else
        context.add_constraint(direction*(A - sign*B - 1) >= 0);
      if (!check_context_simplification(x, context))
        return false;
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001176
*/
bool
dimension_mismatch_preserves_both_operands() {
  const Variable A(0);
  for (dimension_type dim : {1U, 2U}) {
    TOctagonal_Shape x(dim);
    x.add_constraint(A >= 0);
    TOctagonal_Shape context(3 - dim);
    context.add_constraint(A <= 1);
    const TOctagonal_Shape saved_x(x);
    const TOctagonal_Shape saved_context(context);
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
    @verifies PPL-SPEC-001176
*/
bool
half_integer_trapezoid_context() {
  const Variable A(0);
  const Variable B(1);
  // The native unary entry for A <= 1/2 is integral, while derived
  // binary bounds can round outward with integer storage. Use literal
  // rational generators to check the represented sets independently.
  Generator_System vertices;
  vertices.insert(point(0*A + 0*B));
  vertices.insert(point(A + B, 2));
  vertices.insert(point(A + 2*B, 2));
  vertices.insert(point(B));
  const C_Polyhedron original(vertices);

  for (unsigned case_id = 0; case_id != 4; ++case_id) {
    TOctagonal_Shape x(2);
    x.add_constraint(A >= 0);
    x.add_constraint(2*A <= 1);
    x.add_constraint(A <= B);
    x.add_constraint(B <= 1);

    Constraint_System context_constraints;
    Generator_System intersection_vertices;
    if (case_id == 0) {
      context_constraints.insert(A >= 0);
      intersection_vertices = vertices;
    }
    else if (case_id == 1) {
      context_constraints.insert(B >= 1);
      intersection_vertices.insert(point(B));
      intersection_vertices.insert(point(A + 2*B, 2));
    }
    else if (case_id == 2) {
      context_constraints.insert(B <= 0);
      intersection_vertices.insert(point(0*A + 0*B));
    }
    else {
      context_constraints.insert(B <= -1);
    }
    TOctagonal_Shape native_context(2);
    native_context.add_constraints(context_constraints);
    const TOctagonal_Shape context(native_context);
    const TOctagonal_Shape saved_context(context);
    C_Polyhedron literal_context(2);
    literal_context.add_constraints(context_constraints);
    C_Polyhedron expected(2, EMPTY);
    if (case_id != 3)
      expected.add_generators(intersection_vertices);
    if (C_Polyhedron(x) != original
        || C_Polyhedron(context) != literal_context)
      return false;

    const bool result = x.simplify_using_context_assign(context);
    nout << "octagonal half-integer context: case=" << case_id
         << ", result=" << result << "\n";
    if (x.space_dimension() != 2 || !x.OK()
        || context.space_dimension() != 2 || !context.OK())
      return false;
    const C_Polyhedron simplified(x);
    C_Polyhedron actual(simplified);
    actual.intersection_assign(literal_context);
    if (!simplified.contains(original) || actual != expected
        || context != saved_context
        || C_Polyhedron(context) != literal_context
        || (!result && !expected.is_empty()))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001176 Checks an empty positive-dimensional receiver
    when no unary or binary context bound can provide a separator. */
bool
empty_positive_dimension_with_universe_context() {
  for (dimension_type dim : {1U, 2U, 4U}) {
    TOctagonal_Shape value(dim, EMPTY);
    const TOctagonal_Shape context(dim, UNIVERSE);
    if (value.simplify_using_context_assign(context) || !value.is_empty()
        || value.space_dimension() != dim || !value.OK()
        || !context.is_universe() || context.space_dimension() != dim) {
      return false;
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001176 Checks retained facets and equality cycles
    when the last signed coordinates cross packed-word boundaries. */
bool
context_simplification_preserves_high_coordinate_intersections() {
  for (dimension_type dim : {33U, 65U}) {
    const Variable last(dim - 1), previous(dim - 2);
    for (bool tied : {false, true}) {
      TOctagonal_Shape frame(dim, UNIVERSE);
      for (dimension_type i = 0; i < dim; ++i) {
        frame.add_constraint(Variable(i) >= 0);
        frame.add_constraint(Variable(i) <= 2);
      }
      if (tied) {
        frame.add_constraint(previous == last);
      }
      TOctagonal_Shape value(frame), context(frame), expected(frame);
      value.add_constraint(last <= 1);
      context.add_constraint(last >= 1);
      expected.add_constraint(last == 1);
      const TOctagonal_Shape original(value), saved_context(context);
      if (!value.simplify_using_context_assign(context)
          || !value.contains(original) || value == original
          || context != saved_context || !value.OK() || !context.OK()) {
        return false;
      }
      value.intersection_assign(context);
      if (value != expected || !value.OK()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(exact_context_simplification_preserves_implied_bound);
  DO_TEST(context_simplification_preserves_high_coordinate_intersections);
  DO_TEST(empty_positive_dimension_with_universe_context);
  DO_TEST(disjoint_translated_square_needs_one_separating_halfspace);
  DO_TEST(disjoint_diagonal_translation_retains_heuristic_upper_bounds);
  DO_TEST(stronger_interval_context_removes_all_input_bounds);
  DO_TEST(context_removes_implied_rectangle_and_fixed_axis_bounds);
  DO_TEST(sum_equality_context_needs_only_one_missing_halfspace);
  DO_TEST(context_supplies_fixed_axis_and_implied_lower_bound);
  DO_TEST(empty_zero_dimensional_input_stays_empty_against_universe);
  DO_TEST(universe_input_needs_no_context_constraints);
  DO_TEST(sum_separating_context_removes_redundant_coordinate_bound);
  DO_TEST(nonnegative_context_reduces_origin_to_upper_halfspaces);
  DO_TEST(context_simplification_handles_containment_and_empty_pairs);
  DO_TEST(degenerate_self_alias_contexts_preserve_meet);
  DO_TEST(empty_input_finds_unary_difference_or_sum_separator);
  DO_TEST(finite_extrema_limit_representable_empty_input_separators);
  DO_TEST(octagonal_precision_boundary_empty_input_separators_preserve_exact_meet);
  DO_TEST(unsigned_bounds_cannot_represent_negative_separator);
  DO_TEST(universe_context_retains_signed_coherent_facets);
  DO_TEST(universe_context_retains_both_equality_directions);
  DO_TEST(independent_signed_equality_classes_process_implied_directions);
  DO_TEST(dimension_mismatch_preserves_both_operands);
  DO_TEST(half_integer_trapezoid_context);
END_MAIN
