/* Test Grid::simplify_using_context_assign().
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

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
equivalent_shifted_context_removes_all_input_congruences() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 0) / 2);
  gr1.add_congruence((y %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(gr1);
  gr2.affine_image(x, x + 6);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2, UNIVERSE);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
disjoint_shifted_context_keeps_separating_parity() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 0) / 2);
  gr1.add_congruence((y %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(gr1);
  gr2.affine_image(x, x + 1);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2, UNIVERSE);
  known_result.add_congruence((x %= 0) / 2);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
stronger_context_removes_redundant_coordinate_period() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 0) / 2);
  gr1.add_congruence((y %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2, UNIVERSE);
  gr2.add_congruence((x %= 0) / 4);
  gr2.add_congruence((y %= 0) / 1);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2, UNIVERSE);
  known_result.add_congruence((y %= 0) / 2);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
context_simplification_keeps_necessary_equality() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 0) / 0);
  gr1.add_congruence((y %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2, UNIVERSE);
  gr2.add_congruence((x %= 0) / 4);
  gr2.add_congruence((y %= 0) / 0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2, UNIVERSE);
  known_result.add_congruence((x %= 0) / 0);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
fixed_origin_context_implies_coupled_equality() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x + y %= 0) / 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2, UNIVERSE);
  gr2.add_congruence((x %= 0) / 0);
  gr2.add_congruence((y %= 0) / 0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2, UNIVERSE);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
coupled_equality_context_needs_only_one_coordinate_equality() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 0) / 0);
  gr1.add_congruence((y %= 0) / 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((x + y %= 0) / 0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result1(2);
  known_result1.add_congruence((x %= 0) / 0);
  Grid known_result2(2);
  known_result2.add_congruence((y %= 0) / 0);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result1 || gr1 == known_result2);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
coupled_integrality_context_needs_only_one_coordinate_period() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x %= 0) / 1);
  gr1.add_congruence((y %= 0) / 1);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((x + y %= 0) / 1);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result1(2);
  known_result1.add_congruence((x %= 0) / 1);
  Grid known_result2(2);
  known_result2.add_congruence((y %= 0) / 1);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result1 || gr1 == known_result2);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_input_simplifies_to_equality_disjoint_from_context() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((x + y %= 0) / 0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2);
  known_result.add_congruence((x + y %= 1) / 0);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_input_simplifies_to_fractional_equality_disjoint_from_integrality() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((x + y %= 0) / 1);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2);
  known_result.add_congruence((2*x + 2*y %= 1) / 0);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_input_simplifies_to_odd_equality_disjoint_from_even_context() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((x + y %= 0) / 2);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2);
  known_result.add_congruence((x + y %= 1) / 0);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_context_allows_universe_simplification() {
  Variable x(0);
  Variable y(1);

  Grid gr1(2);
  gr1.add_congruence((x + y %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2, EMPTY);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(2);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
context_eliminates_shared_auxiliary_modular_coordinate() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr1(3);
  gr1.add_congruence((x + 2*z %= 2) / 4);
  gr1.add_congruence((y + z %= 2) / 4);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3);
  gr2.add_congruence((z %= 1) / 4);
  gr2.add_congruence((y %= 1) / 4);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(3);
  known_result.add_congruence((2*y - x %= 2) / 4);

  Grid gr3(gr1);
  gr3.intersection_assign(gr2);
  print_congruences(gr3,
                    "*** gr3.intersection_assign(gr2) ***");
  Grid gr4(gr1);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");

  gr4.intersection_assign(gr2);
  print_congruences(gr4,
                    "*** gr4.intersection_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
context_simplification_keeps_necessary_fractional_congruences() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr1(3);
  gr1.add_congruence((x - 2*y %= 2) / 4);
  gr1.add_congruence((x + 2*z %= 1) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3);
  gr2.add_congruence((2*z %= 1) / 2);
  gr2.add_congruence((2*y %= 1) / 2);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(gr1);

  Grid gr3(gr1);
  gr3.intersection_assign(gr2);
  print_congruences(gr3,
                    "*** gr3.intersection_assign(gr2) ***");
  Grid gr4(gr1);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");

  gr4.intersection_assign(gr2);
  print_congruences(gr4,
                    "*** gr4.intersection_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
both_zero_dimensional_empty_grids_simplify_to_universe() {

  Grid gr1(0, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(0, EMPTY);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(0, UNIVERSE);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                   "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
zero_dimensional_empty_input_remains_empty_in_universe_context() {

  Grid gr1(0, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(0, EMPTY);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
zero_dimensional_empty_context_allows_universe_result() {

  Grid gr1(0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(0, EMPTY);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(0);

  bool ok = !gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
zero_dimensional_universe_context_preserves_universe() {

  Grid gr1(0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_result(0);

  bool ok = gr1.simplify_using_context_assign(gr2);
  ok &= (gr1 == known_result);

  print_congruences(gr1,
                    "*** gr1.simplify_using_context_assign(gr2) ***");
  return ok;
}


// A simplification need not have a unique representation.  Test its
// public meet-preservation and weakening properties against a literal
// intersection, rather than prescribing the constraints it must retain.
/*!
  @verifies PPL-SPEC-001285
*/
bool
check_contextual_intersection(const Grid& input, const Grid& context,
                              const Grid& expected) {
  Grid actual(input);
  const Grid saved_context(context);
  const bool nonempty = actual.simplify_using_context_assign(context);
  Grid meet(actual);
  meet.intersection_assign(context);
  const bool ok = actual.contains(input) && meet == expected
    && (expected.is_empty() || nonempty) && context == saved_context
    && actual.space_dimension() == input.space_dimension()
    && actual.OK() && meet.OK();
  if (!ok) {
    print_congruences(actual, "*** actual contextual simplification ***");
    print_congruences(meet, "*** actual preserved intersection ***");
    print_congruences(expected, "*** expected preserved intersection ***");
  }
  return ok;
}

// The fractional context has A=1/3+k/2, B=2/3+k/2 and free C.
// 2A-B=1 modulo 3 requires k=2 modulo 6.
/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
fractional_shared_parameter_context_combines_coprime_residues() {
  const Variable A(0), B(1), C(2);
  Grid context(3, EMPTY);
  context.add_grid_generator(grid_point(A + 2*B, 3));
  context.add_grid_generator(parameter(A + B, 2));
  context.add_grid_generator(grid_line(C));
  Grid input(3);
  input.add_congruence((2*A - B %= 1) / 3);
  Grid expected(3);
  expected.add_constraint(3*A - 3*B == -1);
  expected.add_congruence((3*A %= 4) / 9);
  return check_contextual_intersection(input, context, expected);
}

// The context parameter moves A and B together by an integer, whereas
// the input requires even steps and also fixes C=A+B.
/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
context_simplification_preserves_parameter_parity_and_fixed_sum() {
  const Variable A(0), B(1), C(2);
  Grid context(3, EMPTY);
  context.add_grid_generator(grid_point(2*A + 3*B, 6));
  context.add_grid_generator(parameter(A + B));
  context.add_grid_generator(grid_line(C));
  Grid input(3);
  input.add_congruence((3*A %= 1) / 6);
  input.add_congruence((2*B %= 1) / 4);
  input.add_constraint(C == A + B);
  Grid expected(3);
  expected.add_congruence((3*A %= 1) / 6);
  expected.add_constraint(6*B - 6*A == 1);
  expected.add_constraint(6*C - 12*A == 1);
  return check_contextual_intersection(input, context, expected);
}

// The equality A=B conflicts with the fractional context's
// A-B=-1/3.  The chosen simplification may vary, but its meet is empty.
/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
incompatible_fractional_difference_context_preserves_empty_meet() {
  const Variable A(0), B(1), C(2);
  Grid context(3, EMPTY);
  context.add_grid_generator(grid_point(A + 2*B, 3));
  context.add_grid_generator(parameter(A + B, 2));
  context.add_grid_generator(grid_line(C));
  Grid input(3);
  input.add_constraint(A == B);
  input.add_congruence((C %= 1) / 2);
  const Grid expected(3, EMPTY);
  return check_contextual_intersection(input, context, expected);
}

// A universe context makes meet preservation require the exact input set.
// Exercise distinct public construction/cache histories without querying
// the receiver's emptiness before simplification.
/*!
  @verifies PPL-SPEC-001285
*/
Grid
universe_context_history(dimension_type dim, unsigned history) {
  Grid context(dim, history == 1 ? EMPTY : UNIVERSE);
  if (history == 1) {
    context.add_grid_generator(grid_point());
    for (dimension_type i = 0; i < dim; ++i) {
      context.add_grid_generator(grid_line(Variable(i)));
    }
  }
  else if (history == 2) {
    context.add_congruence((Linear_Expression(0) %= 0) / 7);
    (void) context.minimized_congruences();
  }
  else if (history == 3) {
    (void) context.minimized_grid_generators();
    (void) context.minimized_congruences();
  }
  return context;
}

/*!
  @verifies PPL-SPEC-001285
*/
bool
check_empty_receiver_simplification(Grid actual, const Grid& context,
                                    bool context_is_universe,
                                    unsigned repetitions = 1) {
  const Grid saved_context(context);
  const dimension_type dim = actual.space_dimension();
  for (unsigned repeat = 0; repeat < repetitions; ++repeat) {
    const bool nonempty = actual.simplify_using_context_assign(context);
    Grid meet(actual);
    meet.intersection_assign(context);
    const bool ok = !nonempty && meet.is_empty()
      && (context_is_universe ? actual.is_empty() : !actual.is_empty())
      && context == saved_context && actual.space_dimension() == dim
      && actual.OK() && context.OK() && meet.OK();
    if (!ok) {
      nout << "empty receiver: dimension=" << dim
           << " universe-context=" << context_is_universe
           << " repeat=" << repeat << " returned=" << nonempty << '\n';
      print_congruences(actual, "*** simplified receiver ***");
      print_congruences(context, "*** context ***");
      print_congruences(meet, "*** simplified meet ***");
      return false;
    }
    (void) actual.minimized_congruences();
    (void) actual.minimized_grid_generators();
  }
  return true;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_receiver_stays_empty_in_every_universe_context_history() {
  const dimension_type dimensions[] = { 1, 2, 5 };
  bool ok = true;
  for (unsigned d = 0; d < 3; ++d) {
    for (unsigned history = 0; history < 4; ++history) {
      ok &= check_empty_receiver_simplification(
        Grid(dimensions[d], EMPTY),
        universe_context_history(dimensions[d], history), true, 3);
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
contradictory_equalities_stay_empty_in_universe_context() {
  const dimension_type dimensions[] = { 1, 2, 5 };
  bool ok = true;
  for (unsigned d = 0; d < 3; ++d) {
    const dimension_type dim = dimensions[d];
    for (dimension_type axis = 0; axis < dim; ++axis) {
      for (unsigned history = 0; history < 4; ++history) {
        Grid actual(dim);
        actual.add_constraint(Variable(axis) == -2);
        actual.add_constraint(Variable(axis) == 3);
        ok &= check_empty_receiver_simplification(
          actual, universe_context_history(dim, history), true, 3);
      }
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
incompatible_residues_stay_empty_in_universe_context() {
  const dimension_type dimensions[] = { 1, 2, 5 };
  bool ok = true;
  for (unsigned d = 0; d < 3; ++d) {
    const dimension_type dim = dimensions[d];
    for (dimension_type axis = 0; axis < dim; ++axis) {
      for (unsigned history = 0; history < 4; ++history) {
        Grid actual(dim);
        actual.add_congruence((Variable(axis) %= 0) / 2);
        actual.add_congruence((Variable(axis) %= 1) / 2);
        ok &= check_empty_receiver_simplification(
          actual, universe_context_history(dim, history), true, 3);
      }
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_receiver_keeps_a_separator_for_equality_contexts() {
  const dimension_type dimensions[] = { 1, 2, 5 };
  const int offsets[] = { -3, 0, 4 };
  bool ok = true;
  for (unsigned d = 0; d < 3; ++d) {
    const dimension_type dim = dimensions[d];
    for (dimension_type axis = 0; axis < dim; ++axis) {
      for (unsigned offset = 0; offset < 3; ++offset) {
        for (unsigned warm = 0; warm < 2; ++warm) {
          Grid context(dim);
          context.add_constraint(Variable(axis) == offsets[offset]);
          if (warm != 0) {
            (void) context.minimized_grid_generators();
            (void) context.minimized_congruences();
          }
          ok &= check_empty_receiver_simplification(
            Grid(dim, EMPTY), context, false);
        }
      }
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_receiver_keeps_a_separator_for_nonunit_moduli() {
  const dimension_type dimensions[] = { 1, 2, 5 };
  const int offsets[] = { -2, 0, 5 };
  const int moduli[] = { 2, 3, 7 };
  bool ok = true;
  for (unsigned d = 0; d < 3; ++d) {
    const dimension_type dim = dimensions[d];
    for (dimension_type axis = 0; axis < dim; ++axis) {
      for (unsigned offset = 0; offset < 3; ++offset) {
        for (unsigned modulus = 0; modulus < 3; ++modulus) {
          for (unsigned warm = 0; warm < 2; ++warm) {
            Grid context(dim);
            context.add_congruence(
              (Variable(axis) %= offsets[offset]) / moduli[modulus]);
            if (warm != 0) {
              (void) context.minimized_grid_generators();
              (void) context.minimized_congruences();
            }
            ok &= check_empty_receiver_simplification(
              Grid(dim, EMPTY), context, false);
          }
        }
      }
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_receiver_keeps_a_fractional_separator_for_unit_moduli() {
  const dimension_type dimensions[] = { 1, 2, 5 };
  const int offsets[] = { -3, 0, 4 };
  bool ok = true;
  for (unsigned d = 0; d < 3; ++d) {
    const dimension_type dim = dimensions[d];
    for (dimension_type axis = 0; axis < dim; ++axis) {
      for (unsigned offset = 0; offset < 3; ++offset) {
        for (unsigned warm = 0; warm < 2; ++warm) {
          Grid context(dim);
          context.add_congruence((Variable(axis) %= offsets[offset]) / 1);
          if (warm != 0) {
            (void) context.minimized_grid_generators();
            (void) context.minimized_congruences();
          }
          ok &= check_empty_receiver_simplification(
            Grid(dim, EMPTY), context, false);
        }
      }
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
self_aliased_context_simplification_uses_the_saved_input_set() {
  const dimension_type dimensions[] = { 0, 1, 2, 5 };
  bool ok = true;
  for (unsigned d = 0; d < 4; ++d) {
    const dimension_type dim = dimensions[d];
    for (unsigned kind = 0; kind < (dim == 0 ? 2U : 3U); ++kind) {
      Grid actual(dim, kind == 0 ? EMPTY : UNIVERSE);
      if (kind == 2) {
        actual.add_congruence((Variable(dim - 1) %= 1) / 2);
      }
      const Grid original(actual);
      const bool nonempty = actual.simplify_using_context_assign(actual);
      Grid meet(actual);
      meet.intersection_assign(original);
      ok &= actual.is_universe() && meet == original
        && nonempty == !original.is_empty()
        && actual.space_dimension() == dim && actual.OK() && meet.OK();
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
empty_and_universe_contexts_keep_their_distinct_meet_contracts() {
  const dimension_type dimensions[] = { 0, 1, 2, 5 };
  bool ok = true;
  for (unsigned d = 0; d < 4; ++d) {
    const dimension_type dim = dimensions[d];
    for (unsigned kind = 0; kind < (dim == 0 ? 2U : 3U); ++kind) {
      for (unsigned empty_context = 0; empty_context < 2; ++empty_context) {
        Grid actual(dim, kind == 0 ? EMPTY : UNIVERSE);
        if (kind == 2) {
          actual.add_congruence((Variable(dim - 1) %= 1) / 2);
        }
        const Grid original(actual);
        const Grid context(dim, empty_context != 0 ? EMPTY : UNIVERSE);
        const bool nonempty = actual.simplify_using_context_assign(context);
        Grid meet(actual);
        meet.intersection_assign(context);
        ok &= (empty_context != 0
               ? (!nonempty && actual.is_universe() && meet.is_empty())
               : (actual == original && meet == original
                  && nonempty == !original.is_empty()))
          && actual.space_dimension() == dim && actual.OK() && meet.OK();
      }
    }
  }
  return ok;
}

/*! simplifyusingcontext1 behavior checks.
 * @verifies PPL-SPEC-001285
 */
bool
context_dimension_mismatches_throw_before_changing_either_grid() {
  const dimension_type dimensions[][2] = {
    { 0, 1 }, { 1, 0 }, { 1, 2 }, { 2, 1 }, { 2, 5 }, { 5, 2 }
  };
  bool ok = true;
  for (unsigned d = 0; d < 6; ++d) {
    for (unsigned empty_input = 0; empty_input < 2; ++empty_input) {
      for (unsigned empty_context = 0; empty_context < 2; ++empty_context) {
        Grid actual(dimensions[d][0], empty_input != 0 ? EMPTY : UNIVERSE);
        const Grid original(actual);
        const Grid context(dimensions[d][1],
                           empty_context != 0 ? EMPTY : UNIVERSE);
        const Grid saved_context(context);
        bool caught = false;
        try {
          (void) actual.simplify_using_context_assign(context);
        }
        catch (const std::invalid_argument&) {
          caught = true;
        }
        ok &= caught && actual == original && context == saved_context
          && actual.OK() && context.OK();
      }
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(equivalent_shifted_context_removes_all_input_congruences);
  DO_TEST(disjoint_shifted_context_keeps_separating_parity);
  DO_TEST(stronger_context_removes_redundant_coordinate_period);
  DO_TEST(context_simplification_keeps_necessary_equality);
  DO_TEST(fixed_origin_context_implies_coupled_equality);
  DO_TEST(coupled_equality_context_needs_only_one_coordinate_equality);
  DO_TEST(coupled_integrality_context_needs_only_one_coordinate_period);
  DO_TEST(empty_input_simplifies_to_equality_disjoint_from_context);
  DO_TEST(empty_input_simplifies_to_fractional_equality_disjoint_from_integrality);
  DO_TEST(empty_input_simplifies_to_odd_equality_disjoint_from_even_context);
  DO_TEST(empty_context_allows_universe_simplification);
  DO_TEST(context_eliminates_shared_auxiliary_modular_coordinate);
  DO_TEST(context_simplification_keeps_necessary_fractional_congruences);
  DO_TEST(both_zero_dimensional_empty_grids_simplify_to_universe);
  DO_TEST(zero_dimensional_empty_input_remains_empty_in_universe_context);
  DO_TEST(zero_dimensional_empty_context_allows_universe_result);
  DO_TEST(zero_dimensional_universe_context_preserves_universe);
  DO_TEST(fractional_shared_parameter_context_combines_coprime_residues);
  DO_TEST(context_simplification_preserves_parameter_parity_and_fixed_sum);
  DO_TEST(incompatible_fractional_difference_context_preserves_empty_meet);
  DO_TEST(empty_receiver_stays_empty_in_every_universe_context_history);
  DO_TEST(contradictory_equalities_stay_empty_in_universe_context);
  DO_TEST(incompatible_residues_stay_empty_in_universe_context);
  DO_TEST(empty_receiver_keeps_a_separator_for_equality_contexts);
  DO_TEST(empty_receiver_keeps_a_separator_for_nonunit_moduli);
  DO_TEST(empty_receiver_keeps_a_fractional_separator_for_unit_moduli);
  DO_TEST(self_aliased_context_simplification_uses_the_saved_input_set);
  DO_TEST(empty_and_universe_contexts_keep_their_distinct_meet_contracts);
  DO_TEST(context_dimension_mismatches_throw_before_changing_either_grid);
END_MAIN
