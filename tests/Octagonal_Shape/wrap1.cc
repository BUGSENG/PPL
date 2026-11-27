/* Test Octagonal_Shape::wrap_assign().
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

/*!
  @verifies PPL-SPEC-001225
*/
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

/*!
  @verifies PPL-SPEC-001225
*/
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

// The old disabled cases used x + 1024 == 8*y, which is not an
// octagonal constraint. Use a representable difference relation instead.
// All constants and doubled octagonal bounds below fit the selected profile.
/*! @verifies PPL-SPEC-001225 */
bool
wrapping_policies_and_guards_on_difference_relation() {
  typedef TOctagonal_Shape::coefficient_type_base T;
  if ((std::numeric_limits<T>::is_bounded
       && std::numeric_limits<T>::max() < 1024)
      || (std::numeric_limits<Coefficient>::is_bounded
          && std::numeric_limits<Coefficient>::max() < 1024)) {
    nout << "Skipping exact difference wrapping: coefficient range is too small."
         << std::endl;
    return true;
  }
  const Variable x(0), y(1);
  struct Case {
    Bounded_Integer_Type_Overflow overflow;
    bool bounded;
    bool individually;
  };
  const Case cases[] = {
    { OVERFLOW_UNDEFINED, true, true },
    { OVERFLOW_IMPOSSIBLE, true, true },
    { OVERFLOW_WRAPS, false, true },
    { OVERFLOW_WRAPS, true, false },
    { OVERFLOW_WRAPS, false, false }
  };
  bool ok = true;
  for (const Case& test : cases) {
    for (bool guarded : { false, true }) {
      TOctagonal_Shape actual(2);
      actual.add_constraint(x - y == 128);
      if (test.bounded) {
        actual.add_constraint(x >= -64);
        actual.add_constraint(x <= 448);
      }
      const TOctagonal_Shape source(actual);
      const Variables_Set vars(x, y);
      Constraint_System guard;
      guard.insert(x <= y);
      const Constraint_System saved_guard(guard);
      TOctagonal_Shape expected(2);
      expected.add_constraint(x >= 0);
      expected.add_constraint(x <= 255);
      expected.add_constraint(y >= 0);
      expected.add_constraint(y <= 255);
      if (test.overflow == OVERFLOW_IMPOSSIBLE) {
        expected.add_constraint(x - y == 128);
      }
      else if (test.overflow == OVERFLOW_WRAPS && test.bounded) {
        // The wrapped difference is either +128 or -128. Its two
        // segments have endpoint sums 128 and 382. The guard retains
        // only the segment y = x + 128, with 0 <= x <= 127.
        if (guarded)
          expected.add_constraint(y - x == 128);
        else {
          expected.add_constraint(x - y <= 128);
          expected.add_constraint(y - x <= 128);
          expected.add_constraint(x + y >= 128);
          expected.add_constraint(x + y <= 382);
        }
      }
      // Undefined overflow and unbounded wrapping forget both
      // coordinates' old relation, retaining the machine range.
      if (guarded)
        expected.add_constraint(x <= y);
      actual.wrap_assign(vars, BITS_8, UNSIGNED, test.overflow,
                         guarded ? &guard : nullptr, 32, test.individually);
      nout << "difference wrap: overflow=" << test.overflow
           << " bounded=" << test.bounded << " guarded=" << guarded
           << " individually=" << test.individually << std::endl;
      const bool case_ok = actual == expected && actual.OK()
        && actual.space_dimension() == 2 && guard == saved_guard
        && source.relation_with(x - y == 128)
             .implies(Poly_Con_Relation::is_included());
      print_constraints(actual, "*** wrapped difference ***");
      print_constraints(expected, "*** literal expected difference ***");
      ok = case_ok && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001225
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

/*!
  \brief Check collective wrap has required native range.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001225
*/
bool
collective_wrap_has_required_native_range() {
  typedef TOctagonal_Shape PSET;
  typedef PSET::coefficient_type_base T;
  // The fixture also needs to represent doubled octagonal bounds.
  return !(std::numeric_limits<T>::is_bounded
           && (std::numeric_limits<T>::max() < 516
               || (!std::numeric_limits<T>::is_iec559
                   && std::numeric_limits<T>::min() > -516)));
}

/*!
  @verifies PPL-SPEC-001225
*/
bool
collective_wrap_threshold() {
  typedef TOctagonal_Shape PSET;
  bool ok = true;
  ok &= check_collective_wrap<PSET>(2, 3, false, false);
  ok &= check_collective_wrap<PSET>(2, 4, true, false);
  // B crosses the limit; C is a later coordinate. The guard is valid.
  ok &= check_collective_wrap<PSET>(3, 3, false, true);
  ok &= check_collective_wrap<PSET>(3, 8, true, true);
  return ok;
}

/*! @verifies PPL-SPEC-001225 */
bool
wrapping_empty_octagons_and_empty_selections() {
  const Variable A(0), B(1);
  TOctagonal_Shape source(2);
  source.add_constraint(A - B == 3);
  for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                          OVERFLOW_IMPOSSIBLE}) {
      TOctagonal_Shape unselected(source), empty(2, EMPTY);
      unselected.wrap_assign(Variables_Set(), BITS_8, representation, overflow);
      empty.wrap_assign(Variables_Set(A, B), BITS_8, representation, overflow);
      if (unselected != source || !unselected.OK() || !empty.is_empty()
          || empty.space_dimension() != 2 || !empty.OK()) {
        return false;
      }
    }
  }
  return source.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(wrapping_empty_octagons_and_empty_selections);
  // All nonempty byte wraps construct a machine endpoint in the global
  // Coefficient before processing the coordinates: 128 signed or 256 unsigned.
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  const bool test_machine_ranges = false;
#else
  const bool test_machine_ranges = true;
#endif
  if (test_machine_ranges) {
    DO_TEST_F8(unsigned_byte_wrap_preserves_octagonal_sum_and_difference_bounds);
    DO_TEST_F8(wrapped_value_guard_tightens_octagonal_residues);
    if (collective_wrap_has_required_native_range()) {
      DO_TEST_F8(collective_wrap_threshold);
    } else {
      nout << "Skipping collective wrap: coefficient range is too small."
           << std::endl;
    }
    DO_TEST(wrapping_policies_and_guards_on_difference_relation);
  }
END_MAIN
