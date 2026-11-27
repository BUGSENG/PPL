/* Test Grid::wrap_assign().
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
#include <initializer_list>

namespace {

#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
bool
wrapping_frequency_exceeds_configured_range(
    Bounded_Integer_Type_Width width = BITS_8) {
  const Variable A(0), B(1);
  Grid_Generator_System rows;
  rows.insert(grid_point(A + B, 2));
  rows.insert(parameter(A));
  const Grid source(rows), saved(source);
  for (auto sign : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (auto mode : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                      OVERFLOW_IMPOSSIBLE}) {
      Grid actual(source);
      bool overflow = false;
      try {
        actual.wrap_assign(Variables_Set(A), width, sign, mode);
      } catch (const std::overflow_error&) {
        overflow = true;
      }
      if (!overflow) return false;
    }
  }
  return source == saved && source.OK();
}
#endif

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
unsigned_wrap_preserves_coupled_parity_and_integralizes_coordinate() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x + 24 %= 8*y) / 2);
  gr.add_congruence((y %= 1) / 3);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  Grid known_result(2);
  known_result.add_congruence((x + 24 %= 8*y) / 2);
  known_result.add_congruence((y %= 0) / 1);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_unsigned_overflow_forgets_coupling_but_keeps_integrality() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence(x + 24 %= 8*y);
  gr.add_congruence((y %= 1) / 2);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(3);
  known_result.add_congruence(x %= 0);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
impossible_unsigned_overflow_retains_transformed_modulus() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x + 24 %= 8*y) / 255);
  gr.add_congruence(x %= 0);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);

  Grid known_result(2);
  known_result.add_congruence(x %= 0);
  known_result.add_congruence((32*x + 3 %= y) / 255);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
unsigned_wrap_preserves_largest_in_range_fixed_value() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(4);
  gr.add_congruence((x %= 255) / 0);

  Variables_Set vars(x, w);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  Grid known_result(4);
  known_result.add_congruence((x %= 255) / 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
impossible_overflow_selects_same_small_signed_and_unsigned_value() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr1(4);
  gr1.add_congruence((x %= 10) / 255);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_IMPOSSIBLE);

  Grid known_result(4);
  known_result.add_congruence((x %= 10) / 0);

  bool ok = (gr1 == known_result && gr2 == known_result);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
impossible_overflow_selects_distinct_signed_and_unsigned_representatives() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr1(4);
  gr1.add_congruence((x %= 245) / 255);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_IMPOSSIBLE);

  Grid known_result1(4);
  known_result1.add_congruence((x %= 245) / 0);
  Grid known_result2(4);
  known_result2.add_congruence((x %= -10) / 0);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_overflow_preserves_unwrapped_fixed_coordinate() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence(x + 24 %= 8*y);
  gr.add_congruence((y %= 1) / 0);

  Variables_Set vars(x, y);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(3);
  known_result.add_congruence(x %= 0);
  known_result.add_congruence((y %= 1) / 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

// Expression with a greater space dimension than the grid.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrapping_rejects_out_of_range_selected_variable() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(3);
  gr.add_congruence((z == -2) / 0);
  gr.add_congruence((x ==  0) / 0);

  Variables_Set vars(x, w);

  try {
    gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Constraint with a greater space dimension than the grid.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrapping_rejects_oversized_context_constraint() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(3);
  gr.add_congruence((z == -2) / 0);
  gr.add_congruence((x ==  0) / 0);

  Constraint_System pcs;
  pcs.insert(x+y+z+w == 2);

  Variables_Set vars(x, y);

  try {
    gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED, &pcs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrapping_ignores_advisory_constraint_system() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(4);
  gr.add_congruence((x %= 1) / 2);

  Constraint_System pcs;
  pcs.insert(x+y+z+w == 2);

  Variables_Set vars(x, w);

  // The constraint system pcs will be ignored.
  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &pcs);

  Grid known_result(4);
  known_result.add_congruence((x %= 1) / 2);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_overflow_forgets_out_of_range_fixed_coordinate() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x %= 256) / 0);
  gr.add_congruence(y %= 0);

  Variables_Set vars(x);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(2);
  known_result.add_congruence((x %= 0) / 1);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
unsigned_wrapping_maps_full_period_to_zero() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x %= 256) / 0);
  gr.add_congruence(y %= 0);

  Variables_Set vars(x);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  Grid known_result(2);
  known_result.add_congruence((x %= 0) / 0);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_overflow_preserves_in_range_fixed_coordinate() {
  Variable x(0);
  Variable y(1);
  Grid gr(2);
  gr.add_congruence((x %= 25) / 0);
  gr.add_congruence(y %= 0);

  Variables_Set vars(x);

  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);

  Grid known_result(2);
  known_result.add_congruence((x %= 25) / 0);
  known_result.add_congruence(y %= 0);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001305
*/
bool
coprime_period_and_wrap_modulus_generate_integrality() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 245) / 255);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2);
  known_result1.add_congruence((x %= 0) / 1);
  Grid known_result2(2);
  known_result2.add_congruence((x %= 0) / 1);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
full_wrap_period_selects_unique_signed_or_unsigned_representative() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 245) / 256);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2);
  known_result1.add_congruence((x %= 245) / 0);
  Grid known_result2(2);
  known_result2.add_congruence((x %= -11) / 0);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}


/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrapping_rejects_fixed_nonintegral_coordinate() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((2*x %= 245) / 0);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2, EMPTY);
  Grid known_result2(2, EMPTY);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrapping_rejects_nonintegral_periodic_residue() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((4*x %= 3) / 2);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2, EMPTY);
  Grid known_result2(2, EMPTY);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrapping_integralizes_compatible_fractional_period() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((4*x %= 2) / 1);
  Grid gr2(gr1);

  Variables_Set vars(x);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);

  Grid known_result1(2);
  known_result1.add_congruence((x %= 0) / 1);
  Grid known_result2(2);
  known_result2.add_congruence((x %= 0) / 1);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_overflow_rejects_fixed_nonintegral_coordinate() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((2*x %= 245) / 0);
  Grid gr2(gr1);

  Variables_Set vars(x, y);

  gr1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);
  gr2.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_UNDEFINED);

  Grid known_result1(2, EMPTY);
  Grid known_result2(2, EMPTY);

  bool ok = (gr1 == known_result1 && gr2 == known_result2);

  print_congruences(gr1, "*** gr1.wrap_assign(...) ***");
  print_congruences(gr2, "*** gr2.wrap_assign(...) ***");

  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrapping_advisory_context_does_not_remove_odd_residue() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Grid gr(4);
  gr.add_congruence((x %= 1) / 2);

  Constraint_System pcs;
  pcs.insert(x+y == 2);

  Variables_Set vars(x, w);

  // The constraint system pcs will be ignored.
  gr.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &pcs);

  Grid known_result(4);
  known_result.add_congruence((x %= 1) / 2);

  bool ok = (gr == known_result);

  print_congruences(gr, "*** gr.wrap_assign(...) ***");

  return ok;
}


// These are literal representatives of the signed eight-bit interval.
// Wrapping subtracts a multiple of 256; impossible overflow discards
// out-of-range values, while undefined overflow forgets their value.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
signed_overflow_modes_distinguish_discard_forget_and_wrap() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1);
  struct Case {
    int value;
    int wrapped;
    bool in_range;
  };
  const Case cases[] = {{-129, 127, false}, {-128, -128, true},
                        {127, 127, true}, {128, -128, false},
                        {255, -1, false}, {256, 0, false},
                        {-257, -1, false}, {-256, 0, false}};
  bool ok = true;
  for (const auto& c : cases) {
    for (Bounded_Integer_Type_Overflow overflow :
         {OVERFLOW_WRAPS, OVERFLOW_IMPOSSIBLE, OVERFLOW_UNDEFINED}) {
      Grid actual(3);
      actual.add_constraint(A == c.value);
      actual.add_constraint(B == 2);
      const Variables_Set vars(A);
      actual.wrap_assign(vars, BITS_8, SIGNED_2_COMPLEMENT, overflow);
      const bool empty = overflow == OVERFLOW_IMPOSSIBLE && !c.in_range;
      Grid expected(3, empty ? EMPTY : UNIVERSE);
      if (!empty) {
        expected.add_constraint(B == 2);
        if (overflow == OVERFLOW_WRAPS)
          expected.add_constraint(A == c.wrapped);
        else if (c.in_range)
          expected.add_constraint(A == c.value);
        else
          expected.add_congruence(A %= 0);
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "signed eight-bit constant " << c.value << ", overflow "
           << static_cast<int>(overflow) << ": " << case_ok << "\n";
      if (!case_ok) {
        print_congruences(actual, "*** actual signed constant wrap ***");
        print_congruences(expected, "*** expected signed constant wrap ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// Wrapping A in (1,2,3)+Z(6,2,0)+R(0,0,1) adds the 256A period.
// Thus B remains even and A-3B remains -5 modulo 256.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
single_coordinate_wrapping_preserves_coupled_parameter_period() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid post(3, EMPTY);
  post.add_grid_generator(grid_point(A + 2*B + 3*C));
  post.add_grid_generator(parameter(6*A + 2*B));
  post.add_grid_generator(grid_line(C));
  Grid expected(3);
  expected.add_congruence((B %= 0) / 2);
  expected.add_congruence((A - 3*B %= -5) / 256);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(post);
    const Variables_Set vars(A);
    actual.wrap_assign(vars, BITS_8, representation, OVERFLOW_WRAPS);
    const bool case_ok = actual == expected && actual.OK();
    nout << "relational period wrap, representation "
         << static_cast<int>(representation) << ": " << case_ok << "\n";
    if (!case_ok) {
      print_congruences(actual, "*** actual relational wrap ***");
      print_congruences(expected, "*** expected relational wrap ***");
    }
    ok &= case_ok;
  }
  return ok;
}

// Only A is wrapped: B may remain fractional.  Enforcing A's
// integrality selects odd parameter indices; its 256 period then gives
// B=3/2+2Z and 2B-4A=-1 modulo 1024.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
partial_wrapping_preserves_fractional_unselected_coordinate() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid actual(3, EMPTY);
  actual.add_grid_generator(grid_point(A + B, 2));
  actual.add_grid_generator(parameter(A + 2*B, 2));
  actual.add_grid_generator(grid_line(C));
  const Variables_Set vars(A);
  actual.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  Grid expected(3);
  expected.add_congruence((2*B %= 3) / 4);
  expected.add_congruence((2*B - 4*A %= -1) / 1024);
  const bool ok = actual == expected && actual.OK();
  print_congruences(actual, "*** actual fractional relational wrap ***");
  print_congruences(expected, "*** expected fractional relational wrap ***");
  return ok;
}


// A period of 256 has exactly one representative in either eight-bit
// range.  The signed midpoint belongs to the negative half of that range.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
full_period_wrapping_selects_signed_midpoint_representative() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1);
  bool ok = true;
  for (int value : {128, 255}) {
    for (Bounded_Integer_Type_Representation representation :
         {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      Grid actual(3);
      actual.add_congruence((A %= value) / 256);
      actual.add_constraint(B == 2);
      const Variables_Set vars(A);
      actual.wrap_assign(vars, BITS_8, representation, OVERFLOW_WRAPS);
      const int expected_value = representation == UNSIGNED ? value
        : (value == 128 ? -128 : -1);
      Grid expected(3);
      expected.add_constraint(A == expected_value);
      expected.add_constraint(B == 2);
      const bool correct = actual == expected && actual.OK();
      nout << "periodic value " << value << ", representation "
           << static_cast<int>(representation) << ", expected "
           << expected_value << ": " << correct << "\n";
      print_congruences(actual, "*** actual periodic representative ***");
      ok &= correct;
    }
  }
  return ok;
}

// Integer input points of A=1/3+(256/3)Z form A=171+256Z.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool fractional_period_representatives() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3, EMPTY);
    actual.add_grid_generator(grid_point(A + 6*B, 3));
    actual.add_grid_generator(parameter(256*A, 3));
    actual.add_grid_generator(grid_line(C));
    Grid initial(3);
    initial.add_congruence((3*A %= 1) / 256);
    initial.add_constraint(B == 2);
    const bool valid_initial = actual == initial && actual.OK();
    const Variables_Set vars(A);
    actual.wrap_assign(vars, BITS_8, representation, OVERFLOW_WRAPS);
    // Integer members require k=2 mod3 in (1+256*k)/3, giving171 mod256.
    const int expected_value = representation == UNSIGNED ? 171 : -85;
    Grid expected(3);
    expected.add_constraint(A == expected_value);
    expected.add_constraint(B == 2);
    const bool correct = valid_initial && actual == expected && actual.OK();
    nout << "fractional period, representation "
         << static_cast<int>(representation) << ", expected "
         << expected_value << ": " << correct << "\n";
    print_congruences(actual, "*** actual fractional-period representative ***");
    ok &= correct;
  }
  return ok;
}

// Exact integer residues for distinct reduced frequency/value denominators.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
fractional_period_controls() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  struct Case {
    int value_numerator;
    int value_denominator;
    int frequency_denominator;
    int integral_rhs;
    int unsigned_value;
    int signed_value;
  };
  const Case cases[] = {{1, 5, 5, 1, 205, -51},
                        {2, 5, 15, 6, 154, -102},
                        {-1, 3, 3, -1, 85, 85},
                        {2, 1, 3, 6, 2, 2}};
  bool ok = true;
  for (const auto& c : cases) {
    for (Bounded_Integer_Type_Representation representation :
         {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      Grid actual(3, EMPTY);
      actual.add_grid_generator
        (grid_point(c.value_numerator*A + 2*c.value_denominator*B,
                    c.value_denominator));
      actual.add_grid_generator(parameter(256*A, c.frequency_denominator));
      actual.add_grid_generator(grid_line(C));
      Grid initial(3);
      initial.add_congruence
        ((c.frequency_denominator*A %= c.integral_rhs) / 256);
      initial.add_constraint(B == 2);
      const bool valid_initial = actual == initial && actual.OK();
      actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                         OVERFLOW_WRAPS);
      Grid expected(3);
      const int expected_value = representation == UNSIGNED
        ? c.unsigned_value : c.signed_value;
      expected.add_constraint(A == expected_value);
      expected.add_constraint(B == 2);
      const bool correct = valid_initial && actual == expected && actual.OK();
      nout << "fractional denominator " << c.frequency_denominator
           << ", value " << c.value_numerator << "/"
           << c.value_denominator << ", representation "
           << static_cast<int>(representation) << ": " << correct << "\n";
      if (!correct) {
        print_congruences(actual, "*** actual fractional residue ***");
        print_congruences(expected, "*** expected fractional residue ***");
      }
      ok &= correct;
    }
  }
  // A=1/2+(256/3)Z contains no integer: 6A=3 modulo512 is impossible.
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3, EMPTY);
    actual.add_grid_generator(grid_point(A + 4*B, 2));
    actual.add_grid_generator(parameter(256*A, 3));
    actual.add_grid_generator(grid_line(C));
    Grid initial(3);
    initial.add_congruence((6*A %= 3) / 512);
    initial.add_constraint(B == 2);
    const bool valid_initial = actual == initial && actual.OK();
    actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                       OVERFLOW_WRAPS);
    const Grid expected(3, EMPTY);
    const bool correct = valid_initial && actual == expected && actual.OK();
    nout << "fractional period without integer members, representation "
         << static_cast<int>(representation) << ": " << correct << "\n";
    ok &= correct;
  }
  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
fractional_impossible_representatives() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3);
    actual.add_congruence((3*A %= 1) / 256);
    actual.add_constraint(B == 2);
    const Grid initial(actual);
    actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                       OVERFLOW_IMPOSSIBLE);
    Grid expected(3);
    const int value = representation == UNSIGNED ? 171 : -85;
    expected.add_constraint(A == value);
    expected.add_constraint(B == 2);
    const bool correct = initial.contains(expected)
      && actual.contains(expected) && actual == expected && actual.OK();
    nout << "fractional impossible, representation "
         << static_cast<int>(representation) << ", expected " << value
         << ": " << correct << "\n";
    print_congruences(actual, "*** actual fractional impossible ***");
    print_congruences(expected, "*** expected fractional impossible ***");
    ok &= correct;
  }
  return ok;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
half_range_impossible_retains_both_values() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Bounded_Integer_Type_Representation representation :
       {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid actual(3);
    actual.add_congruence((A %= 0) / 128);
    actual.add_constraint(B == 2);
    const Grid initial(actual);
    Grid first(3);
    first.add_constraint(A == 0);
    first.add_constraint(B == 2);
    Grid second(3);
    const int second_value = representation == UNSIGNED ? 128 : -128;
    second.add_constraint(A == second_value);
    second.add_constraint(B == 2);
    const bool valid_initial = initial.contains(first)
      && initial.contains(second) && initial.OK();
    actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                       OVERFLOW_IMPOSSIBLE);
    // The documented Grid policy leaves a non-singleton projection unchanged.
    const bool correct = valid_initial && actual.contains(first)
      && actual.contains(second) && actual == initial && actual.OK();
    nout << "half-range impossible, representation "
         << static_cast<int>(representation) << ", valid values 0 and "
         << second_value << ": " << correct << "\n";
    print_congruences(actual, "*** actual half-range impossible ***");
    ok &= correct;
  }
  return ok;
}


/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
impossible_scalar_phase_counts() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  struct Case {
    int numerator;
    int denominator;
    int offset;
    int unsigned_count;
    int signed_count;
    int unsigned_value;
    int signed_value;
  };
  // Counts and singleton values are literal solutions of q*A = n modulo p.
  // A count of two asks only that the documented non-singleton grid remains.
  const Case cases[] = {
    {200, 1, 1, 2, 1, 0, 1},
    {200, 1, 100, 1, 2, 100, 0},
    {512, 1, 300, 0, 0, 0, 0},
    {512, 3, 1, 1, 0, 171, 0},
    {512, 3, -1, 0, 0, 0, 0},
    {64, 3, 1, 4, 4, 0, 0}
  };
  bool ok = true;
  for (const Case& current : cases) {
    for (Bounded_Integer_Type_Representation representation :
         {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      Grid actual(3);
      actual.add_congruence((current.denominator*A %= current.offset)
                            / current.numerator);
      actual.add_constraint(B == 2);
      const Grid initial(actual);
      Grid expected(initial);
      const int count = representation == UNSIGNED
        ? current.unsigned_count : current.signed_count;
      const int value = representation == UNSIGNED
        ? current.unsigned_value : current.signed_value;
      if (count == 0)
        expected = Grid(3, EMPTY);
      else if (count == 1) {
        expected = Grid(3);
        expected.add_constraint(A == value);
        expected.add_constraint(B == 2);
      }
      else
        expected.add_congruence((A %= 0) / 1);
      actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                         OVERFLOW_IMPOSSIBLE);
      const bool correct = actual.OK() && expected.OK()
        && actual.space_dimension() == 3
        && initial.contains(expected) && actual == expected;
      nout << "impossible phase p=" << current.numerator
           << ", q=" << current.denominator << ", n=" << current.offset
           << ", representation=" << static_cast<int>(representation)
           << ", count=" << count << ": " << correct << "\n";
      print_congruences(actual, "*** actual scalar phase count ***");
      print_congruences(expected, "*** expected scalar phase count ***");
      ok &= correct;
    }
  }
  return ok;
}


// Literal post grids are proved from integer parameter residues. General
// fallback cases require ideal <= actual <= frame, without optimality claims.
/*!
  @verifies PPL-SPEC-001305
*/
bool
check_residue_wrap(const Grid& input, const Variables_Set& vars,
                   Bounded_Integer_Type_Width width,
                   Bounded_Integer_Type_Representation representation,
                   Bounded_Integer_Type_Overflow overflow,
                   const Grid& ideal, const Grid& frame,
                   bool exact, bool expected_empty = false) {
  const Grid saved(input);
  Grid actual(input);
  // Do not minimize or print input first: contradictory congruences exercise
  // the ordinary lazy update path inside wrap_assign.
  actual.wrap_assign(vars, width, representation, overflow);
  const bool ok = ideal.OK() && frame.OK() && actual.OK()
    && ideal.is_empty() == expected_empty
    && actual.space_dimension() == input.space_dimension()
    && actual.contains(ideal) && frame.contains(actual)
    && (!exact || actual == ideal) && input == saved;
  if (!ok) {
    nout << "residue wrap: width=" << static_cast<unsigned>(width)
         << " representation=" << static_cast<unsigned>(representation)
         << " overflow=" << static_cast<unsigned>(overflow) << '\n';
    print_congruences(actual, "*** actual residue wrap ***");
    print_congruences(ideal, "*** literal ideal ***");
    print_congruences(frame, "*** permitted frame ***");
  }
  return ok;
}

// A=(1+2k)/3 has integral members 1+2Z. Undefined overflow permits
// every bounded integer, whose grid hull is Z; B=2 and free C survive.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_fractional_anchor_integer_hull() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid expected(3);
  expected.add_congruence((A %= 0) / 1);
  expected.add_constraint(B == 2);
  for (Representation storage : {DENSE, SPARSE}) {
    Linear_Expression origin(A + 6*B), step(2*A);
    origin.set_representation(storage);
    step.set_representation(storage);
    Grid input(3, EMPTY);
    input.add_grid_generator(grid_point(origin, 3));
    input.add_grid_generator(parameter(step, 3));
    input.add_grid_generator(grid_line(C));
    Grid witness(3);
    witness.add_constraint(A == 1);
    witness.add_constraint(B == 2);
    if (!input.contains(witness) || witness.is_empty()) return false;
    for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      if (!check_residue_wrap(input, Variables_Set(A), BITS_8, r,
                              OVERFLOW_UNDEFINED, expected, expected, true))
        return false;
    }
  }
  return true;
}

// Integer A selects k=1 mod3 in (A,B)=(1/3,3)+k(2/3,4).
// The exact post hull is Z x (7+12Z); a fallback may keep only B=3 mod4.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_fractional_anchor_correlated_frame() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(A + 9*B, 3));
  input.add_grid_generator(parameter(2*A + 12*B, 3));
  input.add_grid_generator(grid_line(C));
  Grid ideal(3), frame(3);
  ideal.add_congruence((A %= 0) / 1);
  ideal.add_congruence((B %= 7) / 12);
  frame.add_congruence((A %= 0) / 1);
  frame.add_congruence((B %= 3) / 4);
  Grid witness(3);
  witness.add_constraint(A == 1);
  witness.add_constraint(B == 7);
  if (witness.is_empty() || !input.contains(witness)
      || !ideal.contains(witness) || !frame.contains(ideal)) return false;
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    if (!check_residue_wrap(input, Variables_Set(A), BITS_8, r,
                            OVERFLOW_UNDEFINED, ideal, frame, false))
      return false;
  }
  return true;
}

// Independent integer members of (1+2k)/3 and (1+3l)/5 exist.
// Wrapping both coordinates with undefined overflow has hull Z^2 x {7}.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_two_fractional_selected_coordinates() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(5*A + 3*B + 105*C, 15));
  input.add_grid_generator(parameter(2*A, 3));
  input.add_grid_generator(parameter(3*B, 5));
  Grid expected(3);
  expected.add_congruence((A %= 0) / 1);
  expected.add_congruence((B %= 0) / 1);
  expected.add_constraint(C == 7);
  Grid witness(3);
  witness.add_constraint(A == 1);
  witness.add_constraint(B == 2);
  witness.add_constraint(C == 7);
  if (witness.is_empty() || !input.contains(witness)) return false;
  // The integer hull is the same for either width. Retain the word case
  // when its frequency fits the configured coefficient.
  const auto width = PPL_COEFFICIENT_BITS == 16 ? BITS_8 : BITS_16;
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    if (!check_residue_wrap(input, Variables_Set(A, B), width, r,
                            OVERFLOW_UNDEFINED, expected, expected, true))
      return false;
  }
  return true;
}

// With an integral stored point and a half-integer step, the documented
// inexpensive enforcement may retain fractional values. Require an enclosure.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
undefined_integral_anchor_fractional_parameter_enclosure() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(2*B));
  input.add_grid_generator(parameter(A, 2));
  input.add_grid_generator(grid_line(C));
  Grid ideal(3);
  ideal.add_congruence((A %= 0) / 1);
  ideal.add_constraint(B == 2);
  if (!input.contains(ideal) || ideal.is_empty()) return false;
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    if (!check_residue_wrap(input, Variables_Set(A), BITS_8, r,
                            OVERFLOW_UNDEFINED, ideal, input, false))
      return false;
  }
  return true;
}

// Two independent donor classes retain distinct relational residues when A,C
// receive their 256 periods. This is not a scalar representative test.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrap_two_correlated_residue_classes() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2), D(3);
  Grid input(4, EMPTY);
  input.add_grid_generator(grid_point(A + 2*B + 5*C + 7*D));
  input.add_grid_generator(parameter(12*A + 3*B));
  input.add_grid_generator(parameter(10*C + 2*D));
  Grid expected(4);
  expected.add_congruence((B %= 2) / 3);
  expected.add_congruence((D %= 7) / 2);
  expected.add_congruence((A - 4*B %= -7) / 256);
  expected.add_congruence((C - 5*D %= -30) / 256);
  if (!expected.contains(input) || expected.is_empty()) return false;
  Variables_Set wrapped;
  wrapped.insert(A);
  wrapped.insert(C);
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    if (!check_residue_wrap(input, wrapped, BITS_8, r,
                            OVERFLOW_WRAPS, expected, expected, true))
      return false;
  }
  return true;
}

// A=133+256k becomes a constant while its correlated B=7+2k is projected.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrap_power_period_preserves_projected_donor() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(133*A + 7*B));
  input.add_grid_generator(parameter(256*A + 2*B));
  input.add_grid_generator(grid_line(C));
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid expected(3);
    expected.add_constraint(A == (r == UNSIGNED ? 133 : -123));
    expected.add_congruence((B %= 7) / 2);
    if (!check_residue_wrap(input, Variables_Set(A), BITS_8, r,
                            OVERFLOW_WRAPS, expected, expected, true))
      return false;
  }
  return true;
}

// Both coordinates separately have integer members, but 2A=k, 2B=k+1
// has no common integer k. Ordinary congruence enforcement must detect this.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
impossible_joint_integer_parameter_contradiction() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(B + 6*C, 2));
  input.add_grid_generator(parameter(A + B, 2));
  const Grid empty(3, EMPTY);
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    if (!check_residue_wrap(input, Variables_Set(A, B), BITS_8, r,
                            OVERFLOW_IMPOSSIBLE, empty, empty, true, true))
      return false;
  }
  return true;
}

// In either eight-bit range, A=1+300k admits only k=0. The exact input
// witness has B=2; an allowed projection may retain B=2+3Z.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
impossible_unique_projection_correlated_enclosure() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range();
#endif
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(A + 2*B + 7*C));
  input.add_grid_generator(parameter(300*A + 3*B));
  Grid ideal(3), frame(3);
  ideal.add_constraint(A == 1);
  ideal.add_constraint(B == 2);
  ideal.add_constraint(C == 7);
  frame.add_constraint(A == 1);
  frame.add_congruence((B %= 2) / 3);
  frame.add_constraint(C == 7);
  if (ideal.is_empty() || !input.contains(ideal) || !frame.contains(ideal))
    return false;
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    if (!check_residue_wrap(input, Variables_Set(A), BITS_8, r,
                            OVERFLOW_IMPOSSIBLE, ideal, frame, false))
      return false;
  }
  return true;
}

/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
wrap_empty_selection_and_lazy_empty_histories() {
  const Variable A(0), B(1);
  const Variables_Set none;
  Grid nonempty(3);
  nonempty.add_congruence((2*A - B %= 3) / 7);
  for (Bounded_Integer_Type_Overflow o :
       {OVERFLOW_WRAPS, OVERFLOW_IMPOSSIBLE, OVERFLOW_UNDEFINED}) {
    for (Degenerate_Element element : {UNIVERSE, EMPTY}) {
      const Grid zero(0, element);
      if (!check_residue_wrap(zero, none, BITS_8, UNSIGNED, o, zero, zero,
                              true, element == EMPTY)) return false;
    }
    if (!check_residue_wrap(nonempty, none, BITS_8, UNSIGNED, o,
                            nonempty, nonempty, true)) return false;
    const Grid empty(3, EMPTY);
    if (!check_residue_wrap(empty, Variables_Set(A), BITS_8, UNSIGNED, o,
                            empty, empty, true, true)) return false;
    // Keep the contradiction lazy until the public wrap call.
    Grid inconsistent(3);
    inconsistent.add_congruence((A %= 0) / 2);
    inconsistent.add_congruence((A %= 1) / 2);
    if (!check_residue_wrap(inconsistent, Variables_Set(A), BITS_8, UNSIGNED,
                            o, empty, empty, true, true)) return false;
  }
  return true;
}

// Addition of the 256A and 65536B periods commutes. Literal elimination of k
// gives B=2 mod4 and 2A-3B=-4 mod512 after either order of wrapping.
/*! wrap1 behavior checks.
 * @verifies PPL-SPEC-001305
 */
bool
staged_width_wrap_retains_joint_residue() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  return wrapping_frequency_exceeds_configured_range()
    && wrapping_frequency_exceeds_configured_range(BITS_16);
#endif
  const Variable A(0), B(1);
  Grid input(2, EMPTY);
  input.add_grid_generator(grid_point(A + 2*B));
  input.add_grid_generator(parameter(6*A + 4*B));
  Grid expected(2);
  expected.add_congruence((B %= 2) / 4);
  // With two byte wraps the added contributions to 2*A - 3*B are
  // 512 and -768, so the corresponding residue instead has period 256.
  const auto second_width = PPL_COEFFICIENT_BITS == 16 ? BITS_8 : BITS_16;
  const int joint_period = second_width == BITS_8 ? 256 : 512;
  expected.add_congruence((2*A - 3*B %= -4) / joint_period);
  if (expected.is_empty() || !expected.contains(input)) return false;
  for (Bounded_Integer_Type_Representation r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Grid forward(input), reverse(input);
    forward.wrap_assign(Variables_Set(A), BITS_8, r, OVERFLOW_WRAPS);
    forward.wrap_assign(Variables_Set(B), second_width, r, OVERFLOW_WRAPS);
    reverse.wrap_assign(Variables_Set(B), second_width, r, OVERFLOW_WRAPS);
    reverse.wrap_assign(Variables_Set(A), BITS_8, r, OVERFLOW_WRAPS);
    if (!forward.OK() || !reverse.OK() || forward != expected
        || reverse != expected || forward != reverse) {
      print_congruences(forward, "*** forward width history ***");
      print_congruences(reverse, "*** reverse width history ***");
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(wrapping_rejects_out_of_range_selected_variable);
  DO_TEST(wrapping_rejects_oversized_context_constraint);
  DO_TEST(wrap_empty_selection_and_lazy_empty_histories);

  // Nonempty byte wraps need the frequency 256. Checked int8 can test the
  // range exception, while unchecked int8 can run the controls above.
#if defined(PPL_NATIVE_INTEGERS)
  const bool byte_wrap_or_range_error = PPL_COEFFICIENT_BITS > 8;
#else
  const bool byte_wrap_or_range_error = true;
#endif
  if (byte_wrap_or_range_error) {
    DO_TEST_F8(unsigned_wrap_preserves_coupled_parity_and_integralizes_coordinate);
    DO_TEST_F8(undefined_unsigned_overflow_forgets_coupling_but_keeps_integrality);
    DO_TEST_F8(impossible_unsigned_overflow_retains_transformed_modulus);
    DO_TEST_F8(unsigned_wrap_preserves_largest_in_range_fixed_value);
    DO_TEST_F8(impossible_overflow_selects_same_small_signed_and_unsigned_value);
    DO_TEST_F8(impossible_overflow_selects_distinct_signed_and_unsigned_representatives);
    DO_TEST_F8(undefined_overflow_preserves_unwrapped_fixed_coordinate);
    DO_TEST_F8(wrapping_ignores_advisory_constraint_system);
    DO_TEST_F8(undefined_overflow_forgets_out_of_range_fixed_coordinate);
    DO_TEST_F8(unsigned_wrapping_maps_full_period_to_zero);
    DO_TEST_F8(undefined_overflow_preserves_in_range_fixed_coordinate);
    DO_TEST_F8(coprime_period_and_wrap_modulus_generate_integrality);
    DO_TEST_F8(full_wrap_period_selects_unique_signed_or_unsigned_representative);
    DO_TEST_F8(wrapping_rejects_fixed_nonintegral_coordinate);
    DO_TEST_F8(wrapping_rejects_nonintegral_periodic_residue);
    DO_TEST_F8(wrapping_integralizes_compatible_fractional_period);
    DO_TEST_F8(undefined_overflow_rejects_fixed_nonintegral_coordinate);
    DO_TEST_F8(wrapping_advisory_context_does_not_remove_odd_residue);
    DO_TEST(signed_overflow_modes_distinguish_discard_forget_and_wrap);
    DO_TEST(single_coordinate_wrapping_preserves_coupled_parameter_period);
    DO_TEST(partial_wrapping_preserves_fractional_unselected_coordinate);
    DO_TEST(full_period_wrapping_selects_signed_midpoint_representative);
    DO_TEST(fractional_period_representatives);
    DO_TEST(fractional_period_controls);
    DO_TEST(fractional_impossible_representatives);
    DO_TEST(half_range_impossible_retains_both_values);
    DO_TEST(impossible_scalar_phase_counts);
    DO_TEST(undefined_fractional_anchor_integer_hull);
    DO_TEST(undefined_fractional_anchor_correlated_frame);
    DO_TEST(undefined_two_fractional_selected_coordinates);
    DO_TEST(undefined_integral_anchor_fractional_parameter_enclosure);
    DO_TEST(wrap_two_correlated_residue_classes);
    DO_TEST(wrap_power_period_preserves_projected_donor);
    DO_TEST(impossible_joint_integer_parameter_contradiction);
    DO_TEST(impossible_unique_projection_correlated_enclosure);
    DO_TEST(staged_width_wrap_retains_joint_residue);
  }
END_MAIN
