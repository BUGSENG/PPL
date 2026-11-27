/* Test Polyhedron::wrap_assign().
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
#include <initializer_list>
#include <stdexcept>

namespace {

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_bounded_unsigned_relation() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 255);
  known_result.add_constraint(x + 24*y >= 3072);
  known_result.add_constraint(193*x + 504*y <= 129792);
  known_result.add_constraint(x - 8*y >= -1280);
  known_result.add_constraint(x - 8*y <= -768);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_bounded_unsigned_relation_under_guard() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= y);
  known_result.add_constraint(x - 8*y >= -1280);
  known_result.add_constraint(x - 8*y <= -1024);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
undefined_overflow_forgets_bounded_unsigned_relation() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 255);
  known_result.add_constraint(y >= 120);
  known_result.add_constraint(y <= 184);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
undefined_overflow_retains_guarded_unsigned_bounds() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED, &cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y >= 120);
  known_result.add_constraint(y <= 184);
  known_result.add_constraint(x <= y);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
impossible_overflow_preserves_bounded_unsigned_equality() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 255);
  known_result.add_constraint(x + 1024 == 8*y);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
impossible_overflow_with_guard_tightens_bounds() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE, &cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(7*x <= 1024);
  known_result.add_constraint(x + 1024 == 8*y);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_unbounded_relation_to_unsigned_box() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 255);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 255);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_unbounded_relation_under_order_guard() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y <= 255);
  known_result.add_constraint(x <= y);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
relational_wrap_with_explicit_precision() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, nullptr, 32, false);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 255);
  known_result.add_constraint(x + 24*y >= 3072);
  known_result.add_constraint(193*x + 504*y <= 129792);
  known_result.add_constraint(x - 8*y >= -1280);
  known_result.add_constraint(x - 8*y <= -768);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
relational_wrap_guard_with_explicit_precision() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);
  ph.add_constraint(-64 <= x);
  ph.add_constraint(x <= 448);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 32, false);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= y);
  known_result.add_constraint(x - 8*y >= -1280);
  known_result.add_constraint(x - 8*y <= -1024);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
unbounded_wrap_with_explicit_precision() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, nullptr, 32, false);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 255);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 255);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
guarded_unbounded_wrap_with_explicit_precision() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x + 1024 == 8*y);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 32, false);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y <= 255);
  known_result.add_constraint(x <= y);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_sloping_unsigned_triangle() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x >= 224);
  ph.add_constraint(x-y <= 160);
  ph.add_constraint(x+y <= 416);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 255);
  known_result.add_constraint(+x-y <= 160);
  known_result.add_constraint(+x+y <= 416);
  known_result.add_constraint(x + 7*y >= 672);
  known_result.add_constraint(x - 7*y >= -1120);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_sloping_triangle_under_order_guard() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x >= 224);
  ph.add_constraint(x-y <= 160);
  ph.add_constraint(x+y <= 416);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y >= 96);
  known_result.add_constraint(-x+y >= 96);
  known_result.add_constraint(+x+y <= 160);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
reject_wrap_guard_with_empty_variable_set() {
  C_Polyhedron ph(1);
  print_constraints(ph, "*** ph ***");

  Variables_Set vars;

  Variable x(0);
  Constraint_System cs;
  cs.insert(x == 10);

  try {
    // This is an invalid use of wrap_assign(): since `vars' is empty,
    // `cs' can only contain 0-dimensional constraints.
    ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
empty_wrap_variable_set_applies_scalar_contradiction() {
  C_Polyhedron ph(1);
  print_constraints(ph, "*** ph ***");

  Variables_Set vars;

  Variable x(0);
  Constraint_System cs;
  cs.insert(Linear_Expression(0) == 1);
  cs.insert(Linear_Expression(0) == 0);

  try {
    // This is a valid use of wrap_assign(): `vars' is empty,
    // but `cs' only contains 0-dimensional constraints.
    ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);
  }
  catch (std::invalid_argument& e) {
    nout << "unexpected exception thrown: " << e.what() << endl << endl;
    return false;
  }
  catch (...) {
    return false;
  }

  return ph.is_empty();
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
empty_wrap_variable_set_preserves_scalar_tautology() {
  C_Polyhedron ph(1);
  print_constraints(ph, "*** ph ***");

  Variables_Set vars;

  Variable x(0);
  Constraint_System cs;
  cs.insert(Linear_Expression(0) == 0);

  try {
    // This is a valid use of wrap_assign(): `vars' is empty,
    // but `cs' only contains 0-dimensional constraints.
    ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);
  }
  catch (std::invalid_argument& e) {
    nout << "unexpected exception thrown: " << e.what() << endl << endl;
    return false;
  }
  catch (...) {
    return false;
  }

  return ph.is_universe();
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
reject_wrap_variable_set_beyond_dimension() {
  C_Polyhedron ph(1);
  print_constraints(ph, "*** ph ***");

  Variable x(0);
  Variable y(1);
  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x == 10);

  try {
    // This is an invalid use of wrap_assign(): the space dimension
    // of `vars' is higher than the space dimension of `ph'.
    ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_distinct_large_coordinates_to_guarded_adjacent_values() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(x == 256);
  ph.add_constraint(y == 256 + 256 + 1);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x + 1 == y);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x == 0);
  known_result.add_constraint(y == 1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
wrap_preserves_fractional_unwrapped_coordinate() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*x >= 1);
  ph.add_constraint(3*x <= 2);
  ph.add_constraint(y >= 255);
  ph.add_constraint(y <= 257);

  print_constraints(ph, "*** ph ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x + y <= 100);

  ph.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 16, false);

  C_Polyhedron known_result(2);
  known_result.add_constraint(2*x >= 1);
  known_result.add_constraint(3*x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph.wrap_assign(...) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001363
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

/* @verifies PPL-SPEC-001363 */
template <typename PSET>
bool
collective_wrap_threshold_for() {
  bool ok = true;
  ok &= check_collective_wrap<PSET>(2, 3, false, false);
  ok &= check_collective_wrap<PSET>(2, 4, true, false);
  // B crosses the limit; C is a later coordinate. The guard is valid.
  ok &= check_collective_wrap<PSET>(3, 3, false, true);
  ok &= check_collective_wrap<PSET>(3, 8, true, true);
  return ok;
}

/*!
  \brief Check collective wrap threshold.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
collective_wrap_threshold() {
  bool ok = collective_wrap_threshold_for<C_Polyhedron>();
  ok &= collective_wrap_threshold_for<NNC_Polyhedron>();
  return ok;
}

// Every literal point below is an accepted integer residue of an original
// point. Wrapping may lose correlations: equality with their hull is only
// diagnostic; hull containment and the range/guard/frame are mandatory.
/*!
  \brief Check guarded wrap strict topology.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
guarded_wrap_strict_topology() {
#ifdef DERIVED_TEST
  return true;
#else
  return false;
#endif // defined(DERIVED_TEST)
}

/*!
  @verifies PPL-SPEC-001363
*/
C_Polyhedron
guarded_wrap_frame(bool sparse = false) {
  const Variable B(1);
  const Variable C(2);
  C_Polyhedron frame(sparse ? 4 : 3);
  if (sparse) {
    const Variable D(3);
    frame.add_constraint(3*B == -1);
    frame.add_constraint(2*D == 5);
  }
  else
    frame.add_constraint(2*C == 1);
  return frame;
}

/* @verifies PPL-SPEC-001363 */
Variables_Set
guarded_wrap_variables(bool sparse = false) {
  Variables_Set vars;
  vars.insert(Variable(0));
  vars.insert(Variable(sparse ? 2 : 1));
  return vars;
}

/* @verifies PPL-SPEC-001363 */
C_Polyhedron
guarded_wrap_rectangle(int first_lower, int first_upper,
                        int second_lower, int second_upper,
                        bool sparse = false) {
  const Variable first(0);
  const Variable second(sparse ? 2 : 1);
  C_Polyhedron source = guarded_wrap_frame(sparse);
  source.add_constraint(first >= first_lower);
  source.add_constraint(first <= first_upper);
  source.add_constraint(second >= second_lower);
  source.add_constraint(second <= second_upper);
  return source;
}

/* @verifies PPL-SPEC-001363 */
C_Polyhedron
guarded_wrap_literal_hull(std::initializer_list<std::array<int, 2>> pairs,
                           bool sparse = false) {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  C_Polyhedron expected(sparse ? 4 : 3, EMPTY);
  for (const std::array<int, 2>& pair : pairs) {
    if (sparse) {
      const Variable D(3);
      expected.add_generator(point(6*pair[0]*A - 2*B
                                    + 6*pair[1]*C + 15*D, 6));
    }
    else
      expected.add_generator(point(2*pair[0]*A + 2*pair[1]*B + C, 2));
  }
  return expected;
}

/*!
 * @verifies PPL-SPEC-001363
 */
bool
check_guarded_modular_wrap(const C_Polyhedron& source,
                           const Variables_Set& vars,
                           const Constraint_System& guard,
                           const C_Polyhedron& expected,
                           bool signed_representation, bool sparse = false,
                           C_Polyhedron* tested_result = nullptr) {
  const C_Polyhedron saved_source(source);
  const Variables_Set saved_vars(vars);
  const Constraint_System saved_guard(guard);
  C_Polyhedron result(source);
  // First operation on this copy: no source minimization or observer is used
  // to prepare the state of the operation being tested.
  result.wrap_assign(vars, BITS_8,
                     signed_representation ? SIGNED_2_COMPLEMENT : UNSIGNED,
                     OVERFLOW_WRAPS, &guard, 16, true);
  C_Polyhedron envelope = guarded_wrap_frame(sparse);
  for (const auto& dimension : std::as_const(vars)) {
    const Variable axis(dimension);
    envelope.add_constraint(axis >= (signed_representation ? -128 : 0));
    envelope.add_constraint(axis <= (signed_representation ? 127 : 255));
  }
  for (const auto& constraint : std::as_const(guard))
    envelope.add_constraint(constraint);
  bool ok = result.OK() && expected.OK() && envelope.OK()
    && result.space_dimension() == source.space_dimension()
    && expected.space_dimension() == source.space_dimension()
    && result.contains(expected) && envelope.contains(result)
    && source == saved_source && vars == saved_vars && guard == saved_guard;
  // The hull is a literal reference of accepted integer points; the API
  // permits a sound larger result, particularly after individual wrapping.
  nout << "guarded modular wrap: sound=" << result.contains(expected)
       << ", within_frame=" << envelope.contains(result)
       << ", literal_hull_equal=" << (result == expected) << endl;
  if (!ok) {
    print_constraints(result, "*** guarded modular result ***");
    print_constraints(expected, "*** literal modular hull ***");
    print_constraints(envelope, "*** range, guard and unaffected frame ***");
  }
  if (tested_result != nullptr)
    *tested_result = result;
  return ok;
}

/*!
  \brief Check unsigned staged unary modular guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
unsigned_staged_unary_modular_guard() {
  const Variable A(0);
  const C_Polyhedron source = guarded_wrap_rectangle(254, 258, 256, 257);
  Constraint_System guard;
  guard.insert(guarded_wrap_strict_topology() ? A < 2 : A <= 1);
  const C_Polyhedron expected = guarded_wrap_literal_hull({
    {{0, 0}}, {{0, 1}}, {{1, 0}}, {{1, 1}}
  });
  return check_guarded_modular_wrap(source, guarded_wrap_variables(), guard,
                                    expected, false);
}

/*!
  \brief Check unsigned coupled order modular guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
unsigned_coupled_order_modular_guard() {
  const Variable A(0);
  const Variable B(1);
  const C_Polyhedron source = guarded_wrap_rectangle(254, 258, 256, 258);
  Constraint_System guard;
  guard.insert(guarded_wrap_strict_topology() ? A < B : A <= B);
  const C_Polyhedron expected = guarded_wrap_strict_topology()
    ? guarded_wrap_literal_hull({{{0, 1}}, {{0, 2}}, {{1, 2}}})
    : guarded_wrap_literal_hull({{{0, 0}}, {{0, 1}}, {{0, 2}},
                                 {{1, 1}}, {{1, 2}}, {{2, 2}}});
  return check_guarded_modular_wrap(source, guarded_wrap_variables(), guard,
                                    expected, false);
}

/*!
  \brief Check signed staged lower modular guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
signed_staged_lower_modular_guard() {
  const Variable A(0);
  const C_Polyhedron source = guarded_wrap_rectangle(126, 129, 128, 130);
  Constraint_System guard;
  guard.insert(guarded_wrap_strict_topology() ? A < -126 : A <= -127);
  const C_Polyhedron expected = guarded_wrap_literal_hull({
    {{-128, -128}}, {{-128, -127}}, {{-128, -126}},
    {{-127, -128}}, {{-127, -127}}, {{-127, -126}}
  });
  return check_guarded_modular_wrap(source, guarded_wrap_variables(), guard,
                                    expected, true);
}

/*!
  \brief Check signed negative quadrant modular guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
signed_negative_quadrant_modular_guard() {
  const Variable A(0);
  const C_Polyhedron source = guarded_wrap_rectangle(-130, -126, -257, -255);
  Constraint_System guard;
  guard.insert(A >= 0);
  const C_Polyhedron expected = guarded_wrap_literal_hull({
    {{126, -1}}, {{126, 0}}, {{126, 1}},
    {{127, -1}}, {{127, 0}}, {{127, 1}}
  });
  return check_guarded_modular_wrap(source, guarded_wrap_variables(), guard,
                                    expected, true);
}

/*!
  \brief Check sparse sum modular guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
sparse_sum_modular_guard() {
  const Variable A(0);
  const Variable C(2);
  const C_Polyhedron source
    = guarded_wrap_rectangle(-258, -254, 510, 514, true);
  Constraint_System guard;
  guard.insert(guarded_wrap_strict_topology() ? A + C < 2 : A + C <= 2);
  const C_Polyhedron expected = guarded_wrap_strict_topology()
    ? guarded_wrap_literal_hull({{{0, 0}}, {{0, 1}}, {{1, 0}}}, true)
    : guarded_wrap_literal_hull({{{0, 0}}, {{0, 1}}, {{0, 2}},
                                 {{1, 0}}, {{1, 1}}, {{2, 0}}}, true);
  return check_guarded_modular_wrap(source, guarded_wrap_variables(true),
                                    guard, expected, false, true);
}

/*!
  \brief Check translated diagonal modular guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
translated_diagonal_modular_guard() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron source = guarded_wrap_rectangle(512, 514, 256, 258);
  source.add_constraint(A - B == 256);
  Constraint_System guard;
  guard.insert(guarded_wrap_strict_topology() ? A < 2 : A <= 1);
  const C_Polyhedron expected
    = guarded_wrap_literal_hull({{{0, 0}}, {{1, 1}}});
  return check_guarded_modular_wrap(source, guarded_wrap_variables(), guard,
                                    expected, false);
}

/*!
  \brief Check crossing antidiagonal modular guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
crossing_antidiagonal_modular_guard() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron source = guarded_wrap_rectangle(254, 258, 254, 258);
  source.add_constraint(A + B == 512);
  Constraint_System guard;
  guard.insert(guarded_wrap_strict_topology() ? A + B < 3 : A + B <= 2);
  // Other residue pairs are (254,2),(255,1),(1,255),(2,254).
  // They all violate the guard, while the (256,256) source point maps to0.
  const C_Polyhedron expected = guarded_wrap_literal_hull({{{0, 0}}});
  return check_guarded_modular_wrap(source, guarded_wrap_variables(), guard,
                                    expected, false);
}

/*!
  \brief Check guarded modular rewrap and empty history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
guarded_modular_rewrap_and_empty_history() {
  const Variable A(0);
  const Variable B(1);
  const C_Polyhedron source = guarded_wrap_rectangle(256, 258, 256, 258);
  const Variables_Set vars = guarded_wrap_variables();
  Constraint_System first_guard;
  first_guard.insert(guarded_wrap_strict_topology() ? A < 2 : A <= 1);
  const C_Polyhedron first_expected = guarded_wrap_literal_hull({
    {{0, 0}}, {{0, 1}}, {{0, 2}}, {{1, 0}}, {{1, 1}}, {{1, 2}}
  });
  C_Polyhedron first_result(3, EMPTY);
  bool ok = check_guarded_modular_wrap(source, vars, first_guard,
                                       first_expected, false, false,
                                       &first_result);
  first_result.affine_image(A, A + 256);
  Constraint_System second_guard;
  second_guard.insert(B <= 1);
  const C_Polyhedron second_expected = guarded_wrap_literal_hull({
    {{0, 0}}, {{0, 1}}, {{1, 0}}, {{1, 1}}
  });
  C_Polyhedron second_result(3, EMPTY);
  ok &= check_guarded_modular_wrap(first_result, vars, second_guard,
                                   second_expected, false, false,
                                   &second_result);
  Constraint_System impossible_guard;
  // The strict NNC guard and weak closed guard are both impossible
  // in the unsigned machine range.
  impossible_guard.insert(guarded_wrap_strict_topology() ? A < 0 : A <= -1);
  const C_Polyhedron empty(3, EMPTY);
  ok &= check_guarded_modular_wrap(second_result, vars, impossible_guard,
                                   empty, false);
  return ok;
}

} // namespace


namespace {

/* @verifies PPL-SPEC-001363 */
template <typename Run>
bool
wrap_boundary_fixture_with_bounded_coefficients(const Run& run) {
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS > 0 \
  && PPL_COEFFICIENT_BITS <= 16
  // The valid geometry can require larger intermediate coefficients. Native
  // arithmetic cannot report their overflow, so avoid entering this fixture.
  (void) run;
  nout << "small native coefficients cannot safely execute this wrapping fixture"
       << '\n';
  return true;
#else
  try {
    return run();
  }
  catch (const std::overflow_error& error) {
    if (std::numeric_limits<Coefficient>::is_bounded
        && std::numeric_limits<Coefficient>::digits <= 16) {
      nout << "bounded coefficients overflowed this wrapping fixture: "
           << error.what() << '\n';
      return true;
    }
    throw;
  }
#endif // defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS > 0 && PPL_COEFFICIENT_BITS <= 16
}

/*!
 * @verifies PPL-SPEC-001363
 */
template <typename Polyhedron>
bool
wrap_no_variables_is_identity_without_a_guard_for() {
  const Variable A(0);
  for (dimension_type dim : {0U, 1U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (const auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT})
        for (const auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                                   OVERFLOW_IMPOSSIBLE}) {
          Polyhedron actual(dim, kind);
          if (dim != 0) actual.add_constraint(A >= -2);
          const Polyhedron expected(actual);
          const Variables_Set vars;
          actual.wrap_assign(vars, BITS_8, representation, overflow);
          if (!actual.OK() || actual != expected || !vars.empty()) return false;
        }
  return true;
}

/*!
  \brief Check wrapping no variables without a guard preserves every
  geometry.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
wrapping_no_variables_without_a_guard_preserves_every_geometry() {
  return wrap_no_variables_is_identity_without_a_guard_for<C_Polyhedron>()
    && wrap_no_variables_is_identity_without_a_guard_for<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001363
 */
template <typename Polyhedron>
bool
wrap_empty_receiver_is_identity_for() {
  const Variable A(0);
  for (dimension_type dim : {1U, 3U})
    for (const auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT})
      for (const auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                                 OVERFLOW_IMPOSSIBLE})
        for (bool guarded : {false, true}) {
          Polyhedron actual(dim, EMPTY);
          const Polyhedron expected(dim, EMPTY);
          const Variables_Set vars(A, Variable(dim-1));
          const Variables_Set saved_vars(vars);
          Constraint_System guard;
          guard.insert(A >= 0);
          const Constraint_System saved_guard(guard);
          actual.wrap_assign(vars, BITS_8, representation, overflow,
                             guarded ? &guard : nullptr);
          if (!actual.OK() || actual != expected || vars != saved_vars
              || guard != saved_guard) return false;
        }
  return true;
}

/*!
  \brief Check wrapping an empty receiver preserves bottom dimension and
  inputs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
wrapping_an_empty_receiver_preserves_bottom_dimension_and_inputs() {
  return wrap_empty_receiver_is_identity_for<C_Polyhedron>()
    && wrap_empty_receiver_is_identity_for<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001363
 */
template <typename Polyhedron>
bool
impossible_overflow_clips_only_the_crossed_endpoint_for(bool lower) {
  const Variable A(0), B(1);
  for (const auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT})
    for (bool individually : {false, true}) {
      const int minimum = representation == UNSIGNED ? 0 : -128;
      const int maximum = representation == UNSIGNED ? 255 : 127;
      const int endpoint = lower ? minimum : maximum;
      Polyhedron actual(2);
      actual.add_constraint(A >= endpoint-2);
      actual.add_constraint(A <= endpoint+2);
      actual.add_constraint(B == 7);
      const Polyhedron source(actual);
      Polyhedron expected(2);
      expected.add_constraint(A >= (lower ? minimum : maximum-2));
      expected.add_constraint(A <= (lower ? minimum+2 : maximum));
      expected.add_constraint(B == 7);
      const Variables_Set vars(A);
      actual.wrap_assign(vars, BITS_8, representation, OVERFLOW_IMPOSSIBLE,
                         nullptr, 16, individually);
      if (!actual.OK() || actual != expected || !source.contains(actual)
          || vars != Variables_Set(A)) return false;
    }
  return true;
}

/*!
  \brief Check impossible overflow keeps the unaffected upper endpoint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
impossible_overflow_keeps_the_unaffected_upper_endpoint() {
  return wrap_boundary_fixture_with_bounded_coefficients([] {
    return impossible_overflow_clips_only_the_crossed_endpoint_for<C_Polyhedron>(true)
      && impossible_overflow_clips_only_the_crossed_endpoint_for<NNC_Polyhedron>(true);
  });
}

/*!
  \brief Check impossible overflow keeps the unaffected lower endpoint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
impossible_overflow_keeps_the_unaffected_lower_endpoint() {
  return wrap_boundary_fixture_with_bounded_coefficients([] {
    return impossible_overflow_clips_only_the_crossed_endpoint_for<C_Polyhedron>(false)
      && impossible_overflow_clips_only_the_crossed_endpoint_for<NNC_Polyhedron>(false);
  });
}

/*!
 * @verifies PPL-SPEC-001363
 */
template <typename Polyhedron>
bool
unrepresentable_quadrant_count_uses_a_bounded_fallback_for(bool guarded) {
  // 2^(unsigned_digits+1)+1 quadrants cannot fit in unsigned. Keep this
  // fixture bounded even when the coefficient type is configured smaller.
  const unsigned exponent = std::numeric_limits<unsigned>::digits + 9;
  if (std::numeric_limits<Coefficient>::is_bounded
      && std::numeric_limits<Coefficient>::digits <= exponent+1)
    return true;
  const Variable A(0), B(1);
  Coefficient limit(1);
  mul_2exp_assign(limit, limit, exponent);
  for (bool individually : {false, true}) {
    Polyhedron actual(2);
    actual.add_constraint(A >= 0);
    actual.add_constraint(A <= limit);
    actual.add_constraint(B == 7);
    Polyhedron expected(2);
    expected.add_constraint(A >= 0);
    expected.add_constraint(A <= (guarded ? 17 : 255));
    expected.add_constraint(B == 7);
    Constraint_System guard;
    guard.insert(A <= 17);
    const Constraint_System saved_guard(guard);
    const Variables_Set vars(A);
    actual.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                       guarded ? &guard : nullptr, 16, individually);
    if (!actual.OK() || actual != expected || guard != saved_guard
        || vars != Variables_Set(A)) return false;
  }
  return true;
}

/*!
  \brief Check unrepresentable quadrant counts fall back without translation
  enumeration.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
unrepresentable_quadrant_counts_fall_back_without_translation_enumeration() {
  return unrepresentable_quadrant_count_uses_a_bounded_fallback_for<C_Polyhedron>(false)
    && unrepresentable_quadrant_count_uses_a_bounded_fallback_for<NNC_Polyhedron>(false);
}

/*!
  \brief Check unrepresentable quadrant counts retain the guard and unwrapped
  frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
unrepresentable_quadrant_counts_retain_the_guard_and_unwrapped_frame() {
  return unrepresentable_quadrant_count_uses_a_bounded_fallback_for<C_Polyhedron>(true)
    && unrepresentable_quadrant_count_uses_a_bounded_fallback_for<NNC_Polyhedron>(true);
}

} // namespace


namespace {

/*!
 * @verifies PPL-SPEC-001363
 */
template <typename Polyhedron>
bool
collective_translation_product_overflow_keeps_a_bounded_leaf_for(bool guarded) {
  // Each factor fits unsigned, while their product exceeds its maximum.
  // Thus the operation must fall back before enumerating the translations.
  const unsigned exponent = std::numeric_limits<unsigned>::digits/2 + 9;
  if (std::numeric_limits<Coefficient>::is_bounded
      && std::numeric_limits<Coefficient>::digits <= exponent+1)
    return true;
  const Variable A(0), B(1), frame(2);
  Coefficient limit(1);
  mul_2exp_assign(limit, limit, exponent);
  Polyhedron actual(3);
  actual.add_constraint(A >= 0); actual.add_constraint(A <= limit);
  actual.add_constraint(B >= 0); actual.add_constraint(B <= limit);
  actual.add_constraint(frame == 7);
  Constraint_System guard;
  guard.insert(A <= 17); guard.insert(B <= 19);
  const Constraint_System saved_guard(guard);
  const Variables_Set vars(A, B), saved_vars(vars);
  Polyhedron expected(3);
  expected.add_constraint(A >= 0); expected.add_constraint(A <= (guarded ? 17 : 255));
  expected.add_constraint(B >= 0); expected.add_constraint(B <= (guarded ? 19 : 255));
  expected.add_constraint(frame == 7);
  actual.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                     guarded ? &guard : nullptr,
                     std::numeric_limits<unsigned>::max(), false);
  return actual.OK() && actual == expected && vars == saved_vars
    && guard == saved_guard;
}

/*!
  \brief Check collective translation product overflow preserves the
  unwrapped frame.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
collective_translation_product_overflow_preserves_the_unwrapped_frame() {
  return collective_translation_product_overflow_keeps_a_bounded_leaf_for<C_Polyhedron>(false)
    && collective_translation_product_overflow_keeps_a_bounded_leaf_for<NNC_Polyhedron>(false);
}

/*!
  \brief Check collective translation product overflow applies the guard to
  its leaf.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
collective_translation_product_overflow_applies_the_guard_to_its_leaf() {
  return collective_translation_product_overflow_keeps_a_bounded_leaf_for<C_Polyhedron>(true)
    && collective_translation_product_overflow_keeps_a_bounded_leaf_for<NNC_Polyhedron>(true);
}

/*!
 * @verifies PPL-SPEC-001363
 */
template <typename Polyhedron>
bool
short_nominal_guard_tracks_its_remaining_dependencies_for(bool inconsistent) {
  const Variable A(0), B(1), C(2), frame(3);
  Polyhedron actual(4);
  actual.add_constraint(A >= 256); actual.add_constraint(A <= 258);
  actual.add_constraint(B >= 256); actual.add_constraint(B <= 258);
  actual.add_constraint(C >= 256); actual.add_constraint(C <= 257);
  actual.add_constraint(frame == 7);
  Constraint_System guard;
  Constraint nominal = (A <= 1);
  nominal.set_space_dimension(2); // Its B coefficient is zero.
  guard.insert(nominal);
  guard.insert(B <= 1);
  guard.insert(A+B <= (inconsistent ? -1 : 1));
  const Constraint_System saved_guard(guard);
  Variables_Set vars(A, C); vars.insert(B);
  const Variables_Set saved_vars(vars);
  Polyhedron expected(4, inconsistent ? EMPTY : UNIVERSE);
  if (!inconsistent) {
    // The accepted residues form a closed triangle times [0,1].
    expected.add_constraint(A >= 0); expected.add_constraint(B >= 0);
    expected.add_constraint(A+B <= 1);
    expected.add_constraint(C >= 0); expected.add_constraint(C <= 1);
    expected.add_constraint(frame == 7);
  }
  actual.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &guard, 16, true);
  return actual.OK() && actual == expected && vars == saved_vars
    && guard == saved_guard;
}

/*!
  \brief Check short nominal guards defer only rows with unwrapped
  dependencies.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
short_nominal_guards_defer_only_rows_with_unwrapped_dependencies() {
  return wrap_boundary_fixture_with_bounded_coefficients([] {
    return short_nominal_guard_tracks_its_remaining_dependencies_for<C_Polyhedron>(false)
      && short_nominal_guard_tracks_its_remaining_dependencies_for<NNC_Polyhedron>(false);
  });
}

/*!
  \brief Check short nominal guards detect an empty residue hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001363
*/
bool
short_nominal_guards_detect_an_empty_residue_hull() {
  return wrap_boundary_fixture_with_bounded_coefficients([] {
    return short_nominal_guard_tracks_its_remaining_dependencies_for<C_Polyhedron>(true)
      && short_nominal_guard_tracks_its_remaining_dependencies_for<NNC_Polyhedron>(true);
  });
}

} // namespace

BEGIN_MAIN
  DO_TEST(reject_wrap_guard_with_empty_variable_set);
  DO_TEST(empty_wrap_variable_set_applies_scalar_contradiction);
  DO_TEST(empty_wrap_variable_set_preserves_scalar_tautology);
  DO_TEST(reject_wrap_variable_set_beyond_dimension);
  DO_TEST(wrapping_no_variables_without_a_guard_preserves_every_geometry);
  DO_TEST(wrapping_an_empty_receiver_preserves_bottom_dimension_and_inputs);
  // Nonempty byte wrapping needs a machine boundary or modulus that a
  // signed eight-bit native Coefficient cannot represent.
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  const bool test_machine_ranges = false;
#else
  const bool test_machine_ranges = true;
#endif
  if (test_machine_ranges) {
    DO_TEST_F16(wrap_bounded_unsigned_relation);
    DO_TEST_F8(wrap_bounded_unsigned_relation_under_guard);
    DO_TEST_F16A(undefined_overflow_forgets_bounded_unsigned_relation);
    DO_TEST_F8(undefined_overflow_retains_guarded_unsigned_bounds);
    DO_TEST_F8(impossible_overflow_preserves_bounded_unsigned_equality);
    DO_TEST_F8(impossible_overflow_with_guard_tightens_bounds);
    DO_TEST_F8(wrap_unbounded_relation_to_unsigned_box);
    DO_TEST_F8(wrap_unbounded_relation_under_order_guard);
    DO_TEST_F16(relational_wrap_with_explicit_precision);
    DO_TEST_F8(relational_wrap_guard_with_explicit_precision);
    DO_TEST_F8(unbounded_wrap_with_explicit_precision);
    DO_TEST_F8(guarded_unbounded_wrap_with_explicit_precision);
    DO_TEST_F8(wrap_sloping_unsigned_triangle);
    DO_TEST_F8(wrap_sloping_triangle_under_order_guard);
    DO_TEST_F8(wrap_distinct_large_coordinates_to_guarded_adjacent_values);
    DO_TEST_F8(wrap_preserves_fractional_unwrapped_coordinate);
    DO_TEST_F8(collective_wrap_threshold);
    DO_TEST_F8(unsigned_staged_unary_modular_guard);
    DO_TEST_F8(unsigned_coupled_order_modular_guard);
    DO_TEST_F8(signed_staged_lower_modular_guard);
    DO_TEST_F8(signed_negative_quadrant_modular_guard);
    DO_TEST_F8(sparse_sum_modular_guard);
    DO_TEST_F8(translated_diagonal_modular_guard);
    DO_TEST_F16(crossing_antidiagonal_modular_guard);
    DO_TEST_F8(guarded_modular_rewrap_and_empty_history);
    DO_TEST(impossible_overflow_keeps_the_unaffected_upper_endpoint);
    DO_TEST(impossible_overflow_keeps_the_unaffected_lower_endpoint);
    DO_TEST(unrepresentable_quadrant_counts_fall_back_without_translation_enumeration);
    DO_TEST(unrepresentable_quadrant_counts_retain_the_guard_and_unwrapped_frame);
    DO_TEST(collective_translation_product_overflow_preserves_the_unwrapped_frame);
    DO_TEST(collective_translation_product_overflow_applies_the_guard_to_its_leaf);
    DO_TEST(short_nominal_guards_defer_only_rows_with_unwrapped_dependencies);
    DO_TEST(short_nominal_guards_detect_an_empty_residue_hull);
  }
END_MAIN
