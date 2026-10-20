/* Test Polyhedron::wrap_assign().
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
#include <initializer_list>

namespace {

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

bool
collective_wrap_threshold() {
  bool ok = collective_wrap_threshold_for<C_Polyhedron>();
  ok &= collective_wrap_threshold_for<NNC_Polyhedron>();
  return ok;
}

// Every literal point below is an accepted integer residue of an original
// point. Wrapping may lose correlations: equality with their hull is only
// diagnostic; hull containment and the range/guard/frame are mandatory.
bool
guarded_wrap_strict_topology() {
#ifdef DERIVED_TEST
  return true;
#else
  return false;
#endif // defined(DERIVED_TEST)
}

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

Variables_Set
guarded_wrap_variables(bool sparse = false) {
  Variables_Set vars;
  vars.insert(Variable(0));
  vars.insert(Variable(sparse ? 2 : 1));
  return vars;
}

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
  for (Variables_Set::const_iterator i = vars.begin(), end = vars.end();
       i != end; ++i) {
    const Variable axis(*i);
    envelope.add_constraint(axis >= (signed_representation ? -128 : 0));
    envelope.add_constraint(axis <= (signed_representation ? 127 : 255));
  }
  for (Constraint_System::const_iterator i = guard.begin(), end = guard.end();
       i != end; ++i)
    envelope.add_constraint(*i);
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

BEGIN_MAIN
  DO_TEST_F16(wrap_bounded_unsigned_relation);
  DO_TEST_F16(wrap_bounded_unsigned_relation_under_guard);
  DO_TEST_F16A(undefined_overflow_forgets_bounded_unsigned_relation);
  DO_TEST_F8(undefined_overflow_retains_guarded_unsigned_bounds);
  DO_TEST_F16(impossible_overflow_preserves_bounded_unsigned_equality);
  DO_TEST_F16(impossible_overflow_with_guard_tightens_bounds);
  DO_TEST_F8(wrap_unbounded_relation_to_unsigned_box);
  DO_TEST_F8(wrap_unbounded_relation_under_order_guard);
  DO_TEST_F16(relational_wrap_with_explicit_precision);
  DO_TEST_F16(relational_wrap_guard_with_explicit_precision);
  DO_TEST_F8(unbounded_wrap_with_explicit_precision);
  DO_TEST_F8(guarded_unbounded_wrap_with_explicit_precision);
  DO_TEST_F16(wrap_sloping_unsigned_triangle);
  DO_TEST_F8(wrap_sloping_triangle_under_order_guard);
  DO_TEST(reject_wrap_guard_with_empty_variable_set);
  DO_TEST(empty_wrap_variable_set_applies_scalar_contradiction);
  DO_TEST(empty_wrap_variable_set_preserves_scalar_tautology);
  DO_TEST(reject_wrap_variable_set_beyond_dimension);
  DO_TEST_F8(wrap_distinct_large_coordinates_to_guarded_adjacent_values);
  DO_TEST_F8(wrap_preserves_fractional_unwrapped_coordinate);
  DO_TEST_F8(collective_wrap_threshold);
  DO_TEST_F16(unsigned_staged_unary_modular_guard);
  DO_TEST_F16(unsigned_coupled_order_modular_guard);
  DO_TEST_F16(signed_staged_lower_modular_guard);
  DO_TEST_F16(signed_negative_quadrant_modular_guard);
  DO_TEST_F16(sparse_sum_modular_guard);
  DO_TEST_F16(translated_diagonal_modular_guard);
  DO_TEST_F16(crossing_antidiagonal_modular_guard);
  DO_TEST_F16(guarded_modular_rewrap_and_empty_history);
END_MAIN
