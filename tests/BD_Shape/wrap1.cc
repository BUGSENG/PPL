/* Test BD_Shape::wrap_assign().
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
#include "wrap_assign.hh"
#include <cstdint>
#include <limits>

namespace {

/*! @verifies PPL-SPEC-001131 Checks unsigned byte wrap preserves difference enclosure. */
bool
unsigned_byte_wrap_preserves_difference_enclosure() {
  Variable x(0);
  Variable y(1);
  TBD_Shape bd(2);
  bd.refine_with_constraint(x >= 224);
  bd.refine_with_constraint(x <= 260);
  bd.refine_with_constraint(x-y >= 164);
  bd.refine_with_constraint(x-y <= 168);

  print_constraints(bd, "*** bd ***");

  Variables_Set vars(x, y);

  bd.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  TBD_Shape known_result(2);
  typedef TBD_Shape::coefficient_type T;
  if (!std::numeric_limits<T>::is_bounded
      || (std::numeric_limits<T>::max() >= 260
          && (std::numeric_limits<T>::is_iec559
              || std::numeric_limits<T>::min() <= -260))) {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(x <= 255);
    known_result.refine_with_constraint(y >= 56);
    known_result.refine_with_constraint(y <= 96);
    known_result.refine_with_constraint(x-y <= 168);
    known_result.refine_with_constraint(y-x <= 92);
  }
  else {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(y >= 0);
  }

  bool ok = (bd == known_result);

  print_constraints(bd, "*** bd.wrap_assign(...) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*! @verifies PPL-SPEC-001131 Checks wrapped value guard tightens residue difference bounds. */
bool
wrapped_value_guard_tightens_residue_difference_bounds() {
  Variable x(0);
  Variable y(1);
  TBD_Shape bd(2);
  bd.refine_with_constraint(x >= 224);
  bd.refine_with_constraint(x <= 260);
  bd.refine_with_constraint(x-y >= 164);
  bd.refine_with_constraint(x-y <= 168);

  print_constraints(bd, "*** bd ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  bd.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  TBD_Shape known_result(2);
  typedef TBD_Shape::coefficient_type_base T;
  if (!std::numeric_limits<T>::is_bounded
      || (std::numeric_limits<T>::max() >= 260
          && (std::numeric_limits<T>::is_iec559
              || std::numeric_limits<T>::min() <= -260))) {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(x <= 4);
    known_result.refine_with_constraint(y >= 88);
    known_result.refine_with_constraint(y-x >= 88);
    known_result.refine_with_constraint(y-x <= 92);
  }
  else {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(y >= 0);
    known_result.refine_with_constraint(+x-y <= 0);
  }

  bool ok = (bd == known_result);

  print_constraints(bd, "*** bd.wrap_assign(...) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001131
*/
template <typename PSET>
bool
check_collective_wrap(dimension_type dim, unsigned threshold,
                      bool precise, bool guarded) {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron initial(dim);
  initial.add_constraint(A >= 254);
  initial.add_constraint(A <= 258);
  for (dimension_type v = 1; v < dim; ++v)
    initial.add_constraint(Variable(v) == A);
  const PSET source(initial);
  PSET result(source);
  const Variables_Set vars(A, Variable(dim-1));
  const Variables_Set saved_vars(vars);
  Constraint_System guard;
  if (guarded)
    guard.insert(A <= B);
  const Constraint_System saved_guard(guard);

  // Wrapped diagonal points at 254,255,0,1,2 have hull [0,255].
  // A cumulative-limit fallback forgets every coordinate needing wrap.
  C_Polyhedron oracle(dim);
  for (dimension_type v = 0; v < dim; ++v) {
    oracle.add_constraint(Variable(v) >= 0);
    oracle.add_constraint(Variable(v) <= 255);
    if (precise && v != 0)
      oracle.add_constraint(Variable(v) == A);
  }
  if (guarded)
    oracle.add_constraint(A <= B);
  const PSET expected(oracle);
  Generator origin = point();
  origin.set_space_dimension(dim);

  result.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                     guarded ? &guard : nullptr, threshold, false);
  bool ok = result.OK() && result.space_dimension() == dim
    && expected.OK() && expected.space_dimension() == dim
    && result == expected && C_Polyhedron(result) == oracle
    && result.relation_with(origin).implies(Poly_Gen_Relation::subsumes())
    && source.OK() && C_Polyhedron(source) == initial
    && vars == saved_vars && guard == saved_guard;
  print_constraints(result, "*** collective wrapping result ***");
  print_constraints(expected, "*** expected collective wrapping ***");
  return ok;
}

/*! @verifies PPL-SPEC-001131 Checks collective wrap threshold. */
bool
collective_wrap_has_required_native_range() {
  typedef TBD_Shape PSET;
  typedef PSET::coefficient_type_base T;
  // The shared range guard also includes doubled octagonal bounds.
  if (std::numeric_limits<T>::is_bounded
      && (std::numeric_limits<T>::max() < 516
          || (!std::numeric_limits<T>::is_iec559
              && std::numeric_limits<T>::min() > -516))) {
    nout << "Skipping collective wrap: coefficient range is too small."
         << std::endl;
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
collective_wrap_threshold() {
  typedef TBD_Shape PSET;
  bool ok = true;
  ok &= check_collective_wrap<PSET>(2, 3, false, false);
  ok &= check_collective_wrap<PSET>(2, 4, true, false);
  // B crosses the limit; C is a later coordinate. The guard is valid.
  ok &= check_collective_wrap<PSET>(3, 3, false, true);
  ok &= check_collective_wrap<PSET>(3, 8, true, true);
  return ok;
}

// The generic relational wrapper constructs its machine bounds using the
// configured Coefficient. A nonempty BITS_8 request therefore needs 256
// (unsigned) or 128 (signed), even when its native input bounds are small.
// Check that precise outcome with valid fixtures rather than overflowing
// while constructing the original machine-boundary examples.
/*!
  @verifies PPL-SPEC-001131
*/
template <typename Shape>
bool
check_unrepresentable_machine_bounds(
    Bounded_Integer_Type_Representation representation,
    Bounded_Integer_Type_Overflow overflow, bool collective = false,
    bool guarded = false, unsigned threshold = 16) {
  const Variable A(0), B(1);
  Shape source(2);
  source.add_constraint(A == 1);
  source.add_constraint(B == 0);
  const Shape saved(source);
  Variables_Set selected(A);
  if (collective) selected.insert(B);
  Constraint_System guard;
  if (guarded) guard.insert(B <= 1);
  const Constraint_System original_guard(guard);
  Shape empty(2, EMPTY);
  empty.wrap_assign(selected, BITS_8, representation, overflow);
  if (!empty.is_empty() || !empty.OK()) return false;
  for (bool individually : {false, true}) {
    Shape actual(source);
    bool caught = false;
    try {
      actual.wrap_assign(selected, BITS_8, representation, overflow,
                         guarded ? &guard : nullptr, threshold, individually);
    } catch (const std::overflow_error&) {
      caught = true;
    }
    if (!caught || guard != original_guard) return false;
  }
  return source == saved && source.OK();
}

// Keep every finite input, translation and resulting bound representable.
// The 8-bit coefficient instance cannot represent an 8-bit wrapping range.
/*!
  @verifies PPL-SPEC-001131
*/
bool
new_wrap_range_supported() {
  typedef TBD_Shape::coefficient_type_base T;
  if (std::numeric_limits<T>::is_bounded
      && (std::numeric_limits<T>::max() < 512
          || std::numeric_limits<T>::lowest() > -512)) {
    nout << "Skipping wrapping geometry: coefficient range is too small.\n";
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
check_wrap_geometry(const C_Polyhedron& initial,
                    const Variables_Set& vars,
                    Bounded_Integer_Type_Representation representation,
                    Bounded_Integer_Type_Overflow overflow,
                    const C_Polyhedron& expected,
                    const Constraint_System* guard = nullptr,
                    unsigned threshold = 16,
                    bool individually = true) {
  const TBD_Shape source(initial);
  const TBD_Shape saved_source(source);
  const Variables_Set saved_vars(vars);
  const Constraint_System saved_guard(guard == nullptr
                                      ? Constraint_System() : *guard);
  TBD_Shape result(source);
  result.wrap_assign(vars, BITS_8, representation, overflow,
                     guard, threshold, individually);
  print_constraints(result, "*** wrapping geometry ***");
  print_constraints(expected, "*** literal wrapping oracle ***");
  return result.OK() && result.space_dimension() == initial.space_dimension()
    && C_Polyhedron(result) == expected
    && source.OK() && source == saved_source
    && C_Polyhedron(source) == initial && vars == saved_vars
    && (guard == nullptr || *guard == saved_guard);
}

/*! @verifies PPL-SPEC-001131 Checks signed positive translation. */
bool
signed_positive_translation() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= 128);
  input.add_constraint(A <= 130);
  input.add_constraint(B == A - 129);
  C_Polyhedron expected(2);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 1);
  expected.add_constraint(A - B == -127);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), SIGNED_2_COMPLEMENT,
                             OVERFLOW_WRAPS, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks signed negative translation. */
bool
signed_negative_translation() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= -130);
  input.add_constraint(A <= -129);
  input.add_constraint(B == A + 129);
  C_Polyhedron expected(2);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 0);
  expected.add_constraint(A - B == 127);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), SIGNED_2_COMPLEMENT,
                             OVERFLOW_WRAPS, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks signed positive boundary hull. */
bool
signed_positive_boundary_hull() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= 126);
  input.add_constraint(A <= 129);
  input.add_constraint(B == A - 126);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= -128);
  expected.add_constraint(A <= 127);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  expected.add_constraint(A - B >= -130);
  expected.add_constraint(A - B <= 126);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), SIGNED_2_COMPLEMENT,
                             OVERFLOW_WRAPS, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks signed negative boundary hull. */
bool
signed_negative_boundary_hull() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= -130);
  input.add_constraint(A <= -127);
  input.add_constraint(B == A + 130);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= -128);
  expected.add_constraint(A <= 127);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  expected.add_constraint(A - B >= -130);
  expected.add_constraint(A - B <= 126);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), SIGNED_2_COMPLEMENT,
                             OVERFLOW_WRAPS, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks unsigned negative translation. */
bool
unsigned_negative_translation() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_WRAPS, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= -2);
  input.add_constraint(A <= -1);
  input.add_constraint(B == A + 2);
  C_Polyhedron expected(2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 1);
  expected.add_constraint(A - B == 254);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), UNSIGNED,
                             OVERFLOW_WRAPS, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks unbounded lower wrapping. */
bool
unbounded_lower_wrapping() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_WRAPS, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A <= 3);
  input.add_constraint(B == 2);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 255);
  expected.add_constraint(B == 2);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), UNSIGNED,
                             OVERFLOW_WRAPS, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks unbounded upper projection. */
bool
unbounded_upper_projection() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_WRAPS, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= 3);
  input.add_constraint(B == A + 2);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 255);
  expected.add_constraint(B >= 5);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), UNSIGNED,
                             OVERFLOW_WRAPS, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks undefined overflow projection. */
bool
undefined_overflow_projection() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_UNDEFINED, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= 254);
  input.add_constraint(A <= 258);
  input.add_constraint(B == A - 254);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 255);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 4);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), UNSIGNED,
                             OVERFLOW_UNDEFINED, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks impossible overflow refinement. */
bool
impossible_overflow_refinement() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_IMPOSSIBLE, false,
    false, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= -2);
  input.add_constraint(A <= 258);
  input.add_constraint(B == A - 10);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 255);
  expected.add_constraint(A - B == 10);
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), UNSIGNED,
                             OVERFLOW_IMPOSSIBLE, expected, nullptr, 16,
                             individually))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-001131 Checks individual guarded diagonal hull. */
bool
individual_guarded_diagonal_hull() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_WRAPS, true,
    true, 16);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= 254);
  input.add_constraint(A <= 258);
  input.add_constraint(B == A);
  Constraint_System guard;
  guard.insert(A <= B);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B <= 255);
  expected.add_constraint(A <= B);
  // Independent per-coordinate hulls lose the diagonal. Applying the
  // guard during each translation retains precisely this triangle.
  return check_wrap_geometry(input, Variables_Set(A, B), UNSIGNED,
                             OVERFLOW_WRAPS, expected, &guard, 16, true);
}

/*! @verifies PPL-SPEC-001131 Checks collective guarded offset hull. */
bool
collective_guarded_offset_hull() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_WRAPS, true,
    true, 4);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1);
  C_Polyhedron input(2);
  input.add_constraint(A >= 254);
  input.add_constraint(A <= 258);
  input.add_constraint(B == A + 1);
  Constraint_System guard;
  guard.insert(A <= B);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 254);
  expected.add_constraint(B - A == 1);
  // The guard discards only the wrap pair (255,0); the remaining
  // translated points lie on B=A+1 and attain A=0 and A=254.
  return check_wrap_geometry(input, Variables_Set(A, B), UNSIGNED,
                             OVERFLOW_WRAPS, expected, &guard, 4, false);
}

/*! @verifies PPL-SPEC-001131 Checks single range fallback projection. */
bool
single_range_fallback_projection() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<TBD_Shape>(
    UNSIGNED, OVERFLOW_WRAPS, false,
    false, 1);
#endif
  if (!new_wrap_range_supported())
    return true;
  const Variable A(0), B(1), C(2);
  C_Polyhedron input(3);
  input.add_constraint(A >= 254);
  input.add_constraint(A <= 258);
  input.add_constraint(B == A + 1);
  input.add_constraint(C == A + 2);
  C_Polyhedron expected(3);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 255);
  expected.add_constraint(B >= 255);
  expected.add_constraint(B <= 259);
  expected.add_constraint(C - B == 1);
  // A crosses two quadrants, exceeding the per-coordinate threshold1.
  // Forgetting A must preserve the complete projection on B and C.
  for (const bool individually : {false, true})
    if (!check_wrap_geometry(input, Variables_Set(A), UNSIGNED,
                             OVERFLOW_WRAPS, expected, nullptr, 1,
                             individually))
      return false;
  return true;
}

/*!
  @verifies PPL-SPEC-001131
*/
template <typename Shape>
bool
sparse_wrap_guards_wait_for_their_nonzero_coordinates(bool individually) {
  const Variable A(0), B(1), C(2), D(3);
  for (bool signed_result : {false, true}) {
    Shape source(4), expected(4);
    for (const Variable x : {A, C, D}) {
      source.add_constraint(x >= 257);
      source.add_constraint(x <= 259);
      expected.add_constraint(x >= 1);
      expected.add_constraint(x <= 2);
    }
    source.add_constraint(B == 11);
    expected.add_constraint(B == 11);
    Constraint_System guard;
    Constraint padded(A <= 2);
    padded.set_space_dimension(3);
    guard.insert(padded);
    guard.insert(C <= 2);
    guard.insert(D <= 2);
    const Constraint_System original_guard(guard);
    Variables_Set variables;
    for (const Variable x : {A, C, D})
      variables.insert(x);
    const Variables_Set original_variables(variables);
    Shape actual(source);
    // Each input coordinate has one translation, x -> x-256. Applying a
    // guard involving C or D before that translation would falsely empty
    // the state. Zero coefficients, including padded ones, permit early use.
    actual.wrap_assign(variables, BITS_8,
                       signed_result ? SIGNED_2_COMPLEMENT : UNSIGNED,
                       OVERFLOW_WRAPS, &guard, 16, individually);
    if (!actual.OK() || actual != expected || source.is_empty()
        || variables != original_variables || guard != original_guard)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
individual_wrap_respects_sparse_and_padded_guard_dependencies() {
  return sparse_wrap_guards_wait_for_their_nonzero_coordinates<
    BD_Shape<mpq_class>>(true)
    && sparse_wrap_guards_wait_for_their_nonzero_coordinates<
    Octagonal_Shape<mpq_class>>(true)
    && sparse_wrap_guards_wait_for_their_nonzero_coordinates<
    C_Polyhedron>(true);
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
collective_wrap_respects_the_same_sparse_guard_dependencies() {
  return sparse_wrap_guards_wait_for_their_nonzero_coordinates<
    BD_Shape<mpq_class>>(false)
    && sparse_wrap_guards_wait_for_their_nonzero_coordinates<
    Octagonal_Shape<mpq_class>>(false)
    && sparse_wrap_guards_wait_for_their_nonzero_coordinates<
    C_Polyhedron>(false);
}

// Forward every numerical operation to a real domain. Count only the joins
// performed by the generic collective helper's leaves, without timing limits
// or instrumentation in the library.
/* @verifies PPL-SPEC-001131 */
template <typename Base>
class Counting_Wrap_Pointset : public Base {
public:
  using Base::Base;
  static std::uint64_t joins;

  /* @verifies PPL-SPEC-001131 */
  void upper_bound_assign(const Counting_Wrap_Pointset& other) {
    ++joins;
    Base::upper_bound_assign(other);
  }
};

template <typename Base>
std::uint64_t Counting_Wrap_Pointset<Base>::joins = 0;

/* @verifies PPL-SPEC-001131 */
template <typename Base>
bool
check_bounded_collective_fallback(const char* name) {
  bool ok = true;
  for (const unsigned queued : {1U, 2U, 3U}) {
    const dimension_type dimension = queued + 2;
    const unsigned threshold = (1U << (queued + 1)) - 1;
    Counting_Wrap_Pointset<Base> actual(dimension);
    Base initial(dimension), expected(dimension);
    Variables_Set variables;
    for (dimension_type i = 0; i < dimension; ++i) {
      const Variable x(i);
      actual.add_constraint(x >= 0);
      actual.add_constraint(x <= 256);
      initial.add_constraint(x >= 0);
      initial.add_constraint(x <= 256);
      expected.add_constraint(x >= 0);
      expected.add_constraint(x <= 255);
      variables.insert(x);
    }
    const Counting_Wrap_Pointset<Base> source(actual);
    const Variables_Set saved_variables(variables);
    Counting_Wrap_Pointset<Base>::joins = 0;
    Implementation::wrap_assign(actual, variables, BITS_8, UNSIGNED,
                                OVERFLOW_WRAPS, nullptr, threshold, false,
                                name);
    const std::uint64_t joins = Counting_Wrap_Pointset<Base>::joins;
    nout << name << ": queued=" << queued << ", joins=" << joins
         << ", obsolete product=" << (1U << queued) << '\n';

    // Each coordinate spans quadrants 0 and 1. The next coordinate exceeds
    // thresholds 3, 7 or 15, leaving 2, 4 or 8 obsolete leaves in the old code.
    // After projection they all represent the same cylinder: keep one leaf.
    const bool valid = actual.OK() && actual == expected
      && source.OK() && source == initial && variables == saved_variables;
    ok = valid && joins == 1 && ok;
  }
  return ok;
}

/*!
  \brief Check fallback work is bounded on real numerical domains.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001131
*/
bool
fallback_work_is_bounded_on_real_numerical_domains() {
  // Invoke every domain control even when an earlier domain fails.
  bool ok = check_bounded_collective_fallback<Rational_Box>("Rational_Box");
  ok = check_bounded_collective_fallback<BD_Shape<mpq_class>>("BD_Shape")
    && ok;
  ok = check_bounded_collective_fallback<Octagonal_Shape<mpq_class>>(
    "Octagonal_Shape") && ok;
  ok = check_bounded_collective_fallback<C_Polyhedron>("C_Polyhedron") && ok;
  ok = check_bounded_collective_fallback<NNC_Polyhedron>("NNC_Polyhedron")
    && ok;
  return ok;
}

/* @verifies PPL-SPEC-001131 */
template <typename Base>
bool
check_retained_collective_enumeration(const char* name) {
  const dimension_type dimension = 3;
  Counting_Wrap_Pointset<Base> actual(dimension);
  Base initial(dimension), expected(dimension);
  Variables_Set variables;
  for (dimension_type i = 0; i < dimension; ++i) {
    const Variable x(i);
    actual.add_constraint(x >= 0);
    actual.add_constraint(x <= 256);
    initial.add_constraint(x >= 0);
    initial.add_constraint(x <= 256);
    expected.add_constraint(x >= 0);
    expected.add_constraint(x <= 255);
    variables.insert(x);
  }
  const Counting_Wrap_Pointset<Base> source(actual);
  const Variables_Set saved_variables(variables);
  Counting_Wrap_Pointset<Base>::joins = 0;
  Implementation::wrap_assign(actual, variables, BITS_8, UNSIGNED,
                              OVERFLOW_WRAPS, nullptr, 8, false, name);
  const std::uint64_t joins = Counting_Wrap_Pointset<Base>::joins;
  nout << name << ": below-threshold joins=" << joins << '\n';

  // Three independent two-quadrant ranges require exactly eight leaves.
  // Reaching the threshold is permitted: only exceeding it causes fallback.
  return joins == 8 && actual.OK() && actual == expected
    && source.OK() && source == initial && variables == saved_variables;
}

/*!
  \brief Check below threshold retains all necessary collective leaves.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001131
*/
bool
below_threshold_retains_all_necessary_collective_leaves() {
  bool ok = check_retained_collective_enumeration<Rational_Box>("Rational_Box");
  ok = check_retained_collective_enumeration<BD_Shape<mpq_class>>("BD_Shape")
    && ok;
  ok = check_retained_collective_enumeration<Octagonal_Shape<mpq_class>>(
    "Octagonal_Shape") && ok;
  ok = check_retained_collective_enumeration<C_Polyhedron>("C_Polyhedron")
    && ok;
  ok = check_retained_collective_enumeration<NNC_Polyhedron>("NNC_Polyhedron")
    && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001131
*/
template <typename Shape>
bool
check_empty_wrapping_histories(bool empty_variables) {
  const Variable x(0), y(1);
  for (const auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (const auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                                OVERFLOW_IMPOSSIBLE}) {
      Shape actual(2, empty_variables ? UNIVERSE : EMPTY);
      if (empty_variables)
        actual.add_constraint(x - y == 3);
      const Shape before(actual);
      const Variables_Set variables = empty_variables
        ? Variables_Set() : Variables_Set(x, y);
      for (const bool individually : {false, true}) {
        actual.wrap_assign(variables, BITS_8, representation, overflow,
                           nullptr, 0, individually);
        if (!actual.OK() || actual != before)
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
empty_variable_wrapping_without_a_guard_preserves_each_domain() {
  bool ok = check_empty_wrapping_histories<BD_Shape<mpq_class>>(true);
  ok = check_empty_wrapping_histories<Octagonal_Shape<mpq_class>>(true) && ok;
  ok = check_empty_wrapping_histories<C_Polyhedron>(true) && ok;
  return check_empty_wrapping_histories<NNC_Polyhedron>(true) && ok;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
empty_pointsets_remain_empty_under_each_overflow_policy() {
  bool ok = check_empty_wrapping_histories<BD_Shape<mpq_class>>(false);
  ok = check_empty_wrapping_histories<Octagonal_Shape<mpq_class>>(false) && ok;
  ok = check_empty_wrapping_histories<C_Polyhedron>(false) && ok;
  return check_empty_wrapping_histories<NNC_Polyhedron>(false) && ok;
}

/*!
  @verifies PPL-SPEC-001131
*/
template <typename Shape>
bool
check_impossible_overflow_cuts_only_crossed_machine_bounds() {
  const Variable x(0), untouched(1);
  // Relative to the machine minimum, intersect these integer intervals with
  // [0,255]. The single-sided cases cross exactly one machine endpoint.
  const int lower[] = {-4, 10, -4, 256, -4};
  const int upper[] = {42, 259, 259, 259, -1};
  const int expected_lower[] = {0, 10, 0};
  const int expected_upper[] = {42, 255, 255};
  for (const auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    const int minimum = representation == UNSIGNED ? 0 : -128;
    for (unsigned scenario = 0; scenario < 5; ++scenario) {
      Shape source(2);
      source.add_constraint(x >= minimum + lower[scenario]);
      source.add_constraint(x <= minimum + upper[scenario]);
      source.add_constraint(untouched == 11);
      Shape expected(2, scenario < 3 ? UNIVERSE : EMPTY);
      if (scenario < 3) {
        expected.add_constraint(x >= minimum + expected_lower[scenario]);
        expected.add_constraint(x <= minimum + expected_upper[scenario]);
        expected.add_constraint(untouched == 11);
      }
      for (const bool individually : {false, true}) {
        Shape actual(source);
        actual.wrap_assign(Variables_Set(x), BITS_8, representation,
                           OVERFLOW_IMPOSSIBLE, nullptr, 0, individually);
        if (!actual.OK() || actual != expected || !source.OK())
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
impossible_overflow_intersects_exactly_the_crossed_machine_bounds() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return check_unrepresentable_machine_bounds<BD_Shape<mpq_class>>(
           UNSIGNED, OVERFLOW_IMPOSSIBLE)
    && check_unrepresentable_machine_bounds<Octagonal_Shape<mpq_class>>(
           UNSIGNED, OVERFLOW_IMPOSSIBLE)
    && check_unrepresentable_machine_bounds<C_Polyhedron>(
           UNSIGNED, OVERFLOW_IMPOSSIBLE)
    && check_unrepresentable_machine_bounds<NNC_Polyhedron>(
           UNSIGNED, OVERFLOW_IMPOSSIBLE);
#endif
  bool ok = check_impossible_overflow_cuts_only_crossed_machine_bounds<
    BD_Shape<mpq_class>>();
  ok = check_impossible_overflow_cuts_only_crossed_machine_bounds<
    Octagonal_Shape<mpq_class>>() && ok;
  ok = check_impossible_overflow_cuts_only_crossed_machine_bounds<
    C_Polyhedron>() && ok;
  return check_impossible_overflow_cuts_only_crossed_machine_bounds<
    NNC_Polyhedron>() && ok;
}

#ifdef PPL_GMP_INTEGERS
/*!
  @verifies PPL-SPEC-001131
*/
template <typename Shape>
bool
check_wrapping_count_overflow_falls_back_to_machine_ranges(bool collective) {
  const Variable x(0), y(1), untouched(2);
  Coefficient count = 1;
  // Each count fits unsigned in the collective case, but count*count does
  // not. In the single-range case, the count itself does not fit unsigned.
  mul_2exp_assign(count, count, collective
    ? std::numeric_limits<unsigned>::digits / 2 + 1
    : std::numeric_limits<unsigned>::digits);
  Coefficient upper;
  mul_2exp_assign(upper, count, 8);
  --upper;
  if (!collective)
    ++upper;
  Shape source(3), expected(3);
  Variables_Set variables(x);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= upper);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 255);
  if (collective) {
    variables.insert(y);
    source.add_constraint(y >= 0);
    source.add_constraint(y <= upper);
    expected.add_constraint(y >= 0);
    expected.add_constraint(y <= 255);
  }
  else {
    // The inclusive endpoint gives 2^digits+1 quadrants, too many for
    // unsigned even before multiplying collective counts.
    source.add_constraint(y == 7);
    expected.add_constraint(y == 7);
  }
  source.add_constraint(untouched == 11);
  expected.add_constraint(untouched == 11);
  const Shape before(source);
  for (const bool individually : {false, true}) {
    if (collective && individually)
      continue;
    Shape actual(source);
    actual.wrap_assign(variables, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                       nullptr, std::numeric_limits<unsigned>::max(),
                       individually);
    if (!actual.OK() || actual != expected || source != before)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
unrepresentable_quadrant_count_uses_full_machine_range() {
  bool ok = check_wrapping_count_overflow_falls_back_to_machine_ranges<
    BD_Shape<mpq_class>>(false);
  ok = check_wrapping_count_overflow_falls_back_to_machine_ranges<
    Octagonal_Shape<mpq_class>>(false) && ok;
  ok = check_wrapping_count_overflow_falls_back_to_machine_ranges<
    C_Polyhedron>(false) && ok;
  return check_wrapping_count_overflow_falls_back_to_machine_ranges<
    NNC_Polyhedron>(false) && ok;
}

/*!
  @verifies PPL-SPEC-001131
*/
bool
collective_quadrant_product_overflow_uses_full_machine_ranges() {
  bool ok = check_wrapping_count_overflow_falls_back_to_machine_ranges<
    BD_Shape<mpq_class>>(true);
  ok = check_wrapping_count_overflow_falls_back_to_machine_ranges<
    Octagonal_Shape<mpq_class>>(true) && ok;
  ok = check_wrapping_count_overflow_falls_back_to_machine_ranges<
    C_Polyhedron>(true) && ok;
  return check_wrapping_count_overflow_falls_back_to_machine_ranges<
    NNC_Polyhedron>(true) && ok;
}
#endif // defined(PPL_GMP_INTEGERS)

} // namespace

BEGIN_MAIN
  DO_TEST(empty_variable_wrapping_without_a_guard_preserves_each_domain);
  DO_TEST(empty_pointsets_remain_empty_under_each_overflow_policy);
  // All nonempty byte wraps construct a machine endpoint in the global
  // Coefficient before processing the coordinates: 128 signed or 256 unsigned.
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  const bool test_machine_ranges = false;
#else
  const bool test_machine_ranges = true;
#endif
  if (test_machine_ranges) {
    DO_TEST_F8(unsigned_byte_wrap_preserves_difference_enclosure);
    DO_TEST_F8(wrapped_value_guard_tightens_residue_difference_bounds);
    if (collective_wrap_has_required_native_range()) {
      DO_TEST_F8(collective_wrap_threshold);
    }
    DO_TEST(signed_positive_translation);
    DO_TEST(signed_negative_translation);
    DO_TEST(signed_positive_boundary_hull);
    DO_TEST(signed_negative_boundary_hull);
    DO_TEST(unsigned_negative_translation);
    DO_TEST(unbounded_lower_wrapping);
    DO_TEST(unbounded_upper_projection);
    DO_TEST(undefined_overflow_projection);
    DO_TEST(impossible_overflow_refinement);
    DO_TEST(individual_guarded_diagonal_hull);
    DO_TEST(collective_guarded_offset_hull);
    DO_TEST(single_range_fallback_projection);
    DO_TEST_F8(individual_wrap_respects_sparse_and_padded_guard_dependencies);
    DO_TEST_F8(collective_wrap_respects_the_same_sparse_guard_dependencies);
    DO_TEST_F8(fallback_work_is_bounded_on_real_numerical_domains);
    DO_TEST_F8(below_threshold_retains_all_necessary_collective_leaves);
    DO_TEST(impossible_overflow_intersects_exactly_the_crossed_machine_bounds);
#ifdef PPL_GMP_INTEGERS
    DO_TEST(unrepresentable_quadrant_count_uses_full_machine_range);
    DO_TEST(collective_quadrant_product_overflow_uses_full_machine_ranges);
#endif // defined(PPL_GMP_INTEGERS)
  }
END_MAIN
