/* Test Octagonal_Shape::wrap_assign().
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
unsigned_byte_wrap_preserves_octagonal_sum_and_difference_bounds() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x >= 224);
  oct.refine_with_constraint(x-y <= 160);
  oct.refine_with_constraint(x+y <= 416);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  TOctagonal_Shape known_result(2);
  typedef TOctagonal_Shape::coefficient_type T;
  if (!std::numeric_limits<T>::is_bounded
      || (std::numeric_limits<T>::max() >= 510
          && (std::numeric_limits<T>::is_iec559
              || std::numeric_limits<T>::min() <= -510))) {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(x <= 255);
    known_result.refine_with_constraint(y >= 64);
    known_result.refine_with_constraint(y <= 192);
    known_result.refine_with_constraint(+x-y <= 160);
    known_result.refine_with_constraint(-x+y <= 160);
    known_result.refine_with_constraint(+x+y >= 96);
    known_result.refine_with_constraint(+x+y <= 416);
  }
  else {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(y >= 0);
  }

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

bool
wrapped_value_guard_tightens_octagonal_residues() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x >= 224);
  oct.refine_with_constraint(x-y <= 160);
  oct.refine_with_constraint(x+y <= 416);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  TOctagonal_Shape known_result(2);
  typedef TOctagonal_Shape::coefficient_type_base T;
  if (!std::numeric_limits<T>::is_bounded
      || (std::numeric_limits<T>::max() >= 510
          && (std::numeric_limits<T>::is_iec559
              || std::numeric_limits<T>::min() <= -510))) {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(y >= 96);
    known_result.refine_with_constraint(-x+y >= 96);
    known_result.refine_with_constraint(+x+y <= 160);
  }
  else {
    known_result.refine_with_constraint(x >= 0);
    known_result.refine_with_constraint(y >= 0);
    known_result.refine_with_constraint(+x-y <= 0);
  }

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

#if 0
bool
undefined_overflow_forgets_axis_but_preserves_other_interval() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);
  oct.refine_with_constraint(-64 <= x);
  oct.refine_with_constraint(x <= 448);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(x <= 255);
  known_result.refine_with_constraint(y >= 120);
  known_result.refine_with_constraint(y <= 184);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
guarded_undefined_overflow_preserves_other_interval() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);
  oct.refine_with_constraint(-64 <= x);
  oct.refine_with_constraint(x <= 448);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED, &cs);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(y >= 120);
  known_result.refine_with_constraint(y <= 184);
  known_result.refine_with_constraint(x <= y);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
impossible_overflow_intersects_integer_range() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);
  oct.refine_with_constraint(-64 <= x);
  oct.refine_with_constraint(x <= 448);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(x <= 255);
  known_result.refine_with_constraint(x + 1024 == 8*y);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
guarded_impossible_overflow_tightens_finite_axis() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);
  oct.refine_with_constraint(-64 <= x);
  oct.refine_with_constraint(x <= 448);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE, &cs);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(7*x <= 1024);
  known_result.refine_with_constraint(x + 1024 == 8*y);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
unbounded_wrap_forgets_scaled_coordinate_relation() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(x <= 255);
  known_result.refine_with_constraint(y >= 0);
  known_result.refine_with_constraint(y <= 255);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
guarded_unbounded_wrap_retains_ordering() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(y <= 255);
  known_result.refine_with_constraint(x <= y);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
joint_bounded_wrap_preserves_scaled_relation_enclosure() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);
  oct.refine_with_constraint(-64 <= x);
  oct.refine_with_constraint(x <= 448);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, 0, 32, false);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(x <= 255);
  known_result.refine_with_constraint(x + 24*y >= 3072);
  known_result.refine_with_constraint(193*x + 504*y <= 129792);
  known_result.refine_with_constraint(x - 8*y >= -1280);
  known_result.refine_with_constraint(x - 8*y <= -768);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
guarded_joint_wrap_tightens_scaled_relation_enclosure() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);
  oct.refine_with_constraint(-64 <= x);
  oct.refine_with_constraint(x <= 448);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 32, false);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(x <= y);
  known_result.refine_with_constraint(x - 8*y >= -1280);
  known_result.refine_with_constraint(x - 8*y <= -1024);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
joint_unbounded_wrap_forgets_scaled_relation() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, 0, 32, false);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(x <= 255);
  known_result.refine_with_constraint(y >= 0);
  known_result.refine_with_constraint(y <= 255);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}

bool
guarded_joint_unbounded_wrap_retains_ordering() {
  Variable x(0);
  Variable y(1);
  TOctagonal_Shape oct(2);
  oct.refine_with_constraint(x + 1024 == 8*y);

  print_constraints(oct, "*** oct ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x <= y);

  oct.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 32, false);

  TOctagonal_Shape known_result(2);
  known_result.refine_with_constraint(x >= 0);
  known_result.refine_with_constraint(y <= 255);
  known_result.refine_with_constraint(x <= y);

  bool ok = (oct == known_result);

  print_constraints(oct, "*** oct.wrap_assign(...) ***");

  return ok;
}
#endif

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

bool
collective_wrap_threshold() {
  typedef TOctagonal_Shape PSET;
  typedef PSET::coefficient_type_base T;
  // The shared range guard also includes doubled octagonal bounds.
  if (std::numeric_limits<T>::is_bounded
      && (std::numeric_limits<T>::max() < 516
          || (!std::numeric_limits<T>::is_iec559
              && std::numeric_limits<T>::min() > -516))) {
    nout << "Skipping collective wrap: coefficient range is too small."
         << std::endl;
    return true;
  }
  bool ok = true;
  ok &= check_collective_wrap<PSET>(2, 3, false, false);
  ok &= check_collective_wrap<PSET>(2, 4, true, false);
  // B crosses the limit; C is a later coordinate. The guard is valid.
  ok &= check_collective_wrap<PSET>(3, 3, false, true);
  ok &= check_collective_wrap<PSET>(3, 8, true, true);
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST_F8(unsigned_byte_wrap_preserves_octagonal_sum_and_difference_bounds);
  DO_TEST_F8(wrapped_value_guard_tightens_octagonal_residues);
  DO_TEST_F8(collective_wrap_threshold);
END_MAIN
