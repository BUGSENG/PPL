/* Test Grid::simplify_using_context_assign().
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
END_MAIN
