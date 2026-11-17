/* Test Grid::generalized_affine_preimage(var, ...).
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

// Simplest expression.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
constant_equality_and_modular_preimages() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence(B %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 0 ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 2);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 2) ***");

  return ok;
}

// Simple expression, including positive modulus.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
constant_preimage_with_positive_modulus() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 3);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 3) ***");

  return ok;
}

// Simple expression, including negative modulus.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
translated_preimage_with_negative_modulus() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, A + 1, 1, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-A));
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, A + 1, 1, 0) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    known_gr.add_grid_generator(grid_point());

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, A + 1, 1, -7);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, A + 1, 1, -7) ***");

  return ok;
}

// Simple expression, with denominator.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
rational_equality_and_modular_preimages() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((A + B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, A + 1, 2, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-3*A));
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, A + 1, 2, 0) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    known_gr.add_grid_generator(grid_point(-A));

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, A + 1, 2, 3);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, A + 1, 2, 3) ***");

  return ok;
}

// Negative denominator.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
negative_denominator_equality_and_modular_preimages() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((A - B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, A + 2, -2, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-2*A));
  known_gr.add_grid_generator(grid_point(2*A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, A + 2, -2, 0) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    known_gr.add_grid_generator(grid_point());

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, A + 2, -2, 1);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, A + 2, -2, 1) ***");

  return ok;
}

// Expression of many variables.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
multivariable_modular_preimage_combines_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 5);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*A));
  known_gr.add_grid_generator(grid_point(2*A + 3*B));
  known_gr.add_grid_generator(grid_line(3*A + C));
  known_gr.add_grid_generator(grid_point(4*A));  // Original modulus.
  known_gr.add_grid_generator(grid_point(7*A));  // Transformation modulus.

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 5) ***");

  return ok;
}

// Equality expression.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
zero_modulus_preimage_matches_affine_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 0);

  Grid known_gr = Grid(3);
  known_gr.add_congruence((B %= 0) / 3);
  known_gr.add_congruence((A - 2*C %= 0) / 2);

  known_gr.affine_preimage(A, A - C + 2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 0) ***");

  return ok;
}

// Empty grid.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
modular_preimage_preserves_marked_empty_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(5, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A - 2*C + 3, 4, 7);

  Grid known_gr(5, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A - 2*C + 3, 4, 7) ***");

  return ok;
}

// Empty with congruences.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
modular_preimage_preserves_latent_empty_grid() {
  Variable A(0);

  Grid gr(1);
  gr.add_constraint(A == 0);
  gr.add_constraint(A == 3);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1);

  Grid known_gr(1, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1) ***");

  return ok;
}

// Universe.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
modular_translation_preimage_preserves_universe() {
  Variable A(0);

  Grid gr(1);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1);

  Grid known_gr(1);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1) ***");

  return ok;
}

// Zero denominator.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
modular_preimage_rejects_zero_denominator() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_preimage(B, EQUAL, A + 2, 0);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Expression of a greater space dimension than the grid.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
modular_preimage_rejects_oversized_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_preimage(B, EQUAL, D + 2, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Variable of a greater space dimension than the grid.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
modular_preimage_rejects_oversized_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_preimage(D, EQUAL, A + 2, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Expression with a 0 modulus, where the variable occurs in
// the expression.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
self_referential_equality_preimage_restores_coupled_parameters() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  // Equality expression.
  gr.generalized_affine_preimage(B, EQUAL, A + B, 1, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(parameter(2*B));
  known_gr.add_grid_generator(parameter(A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(B, EQUAL, A + B, 1, 0) ***");

  return ok;
}

// Expression with a negative modulus, where the variable occurs in
// the expression.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
self_referential_modular_preimage_with_negative_modulus() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(B, EQUAL, A + B, 1, -7);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(parameter(2*B));
  known_gr.add_grid_generator(parameter(A + B));
  known_gr.add_grid_generator(parameter(B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(B, EQUAL, A + B, 1, -7) ***");

  return ok;
}

// Test similar to strict_self_referential_preimage_matches_projection in
// tests/Polyhedron/generalizedaffinepreimage2.cc
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
modular_self_shift_preimage_matches_temporary_dimension_construction() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A + B));
  gr.add_grid_generator(grid_point(2*A));
  gr.add_grid_generator(grid_point(2*A + 2*B));
  gr.add_grid_generator(grid_point(3*A + B));

  Grid known_gr(gr);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(B, EQUAL, B+2, 1, 5);

  // A longer way of computing the generalized affine preimage below.
  known_gr.add_space_dimensions_and_embed(1);
  known_gr.add_congruence((B %= C+2) / 5);
  Variables_Set vset;
  vset.insert(B);
  known_gr.remove_space_dimensions(vset);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A + 2*B, EQUAL, A - B, 3) ***");

  return ok;
}


// The right hand side has lower dimension than the overwritten variable.
// C' = (A - 1)/2 modulo 3 and C' = 1 require A = 3 modulo 6.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
lower_dimensional_rhs_preimage_preserves_target_congruence() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*A + 5*B));
  known_gr.add_grid_generator(parameter(6*A));
  known_gr.add_grid_generator(grid_line(C));

  for (int sign = -1; sign <= 1; sign += 2) {
    Grid gr(3);
    gr.add_constraint(B == 5);
    gr.add_constraint(C == 1);
    gr.generalized_affine_preimage(C, EQUAL, A - 1, 2, sign*3);
    print_congruences(gr, "*** lower-dimensional modular preimage ***");
    if (gr != known_gr || gr.space_dimension() != 3) {
      return false;
    }
  }
  return true;
}

// The input is nonempty, but C' = A/2 modulo 1 is incompatible with
// an even A and C' = 1/2.  Forgetting C must not make the result nonempty.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
incompatible_target_residue_makes_modular_preimage_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 0) / 2);
  gr.add_constraint(B == 5);
  gr.add_constraint(2*C == 1);
  if (gr.is_empty()) {
    return false;
  }

  gr.generalized_affine_preimage(C, EQUAL, A, 2, -1);
  Grid known_gr(3, EMPTY);
  print_congruences(gr, "*** incompatible modular preimage ***");
  return gr == known_gr && gr.space_dimension() == 3;
}

// The target is absent from a right hand side of greater dimension.
// With D = 7, C' = (A + D - 1)/2 modulo 3 and C' = 1
// require A = -4 modulo 6; B and D keep their fixed values.
/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
higher_dimensional_rhs_preimage_preserves_fixed_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid known_gr(4, EMPTY);
  known_gr.add_grid_generator(grid_point(-4*A + 5*B + 7*D));
  known_gr.add_grid_generator(parameter(6*A));
  known_gr.add_grid_generator(grid_line(C));

  for (int sign = -1; sign <= 1; sign += 2) {
    Grid gr(4);
    gr.add_constraint(B == 5);
    gr.add_constraint(C == 1);
    gr.add_constraint(D == 7);
    gr.generalized_affine_preimage(C, EQUAL, A + D - 1, 2, sign*3);
    print_congruences(gr, "*** absent target in larger modular preimage ***");
    if (gr != known_gr || gr.space_dimension() != 4) {
      return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001290
*/
template <typename Operation>
bool
grid_transform_rejection_preserves_input(const Grid& original,
                                        Operation operation) {
  Grid actual(original);
  bool caught = false;
  try { operation(actual); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && actual.OK() && actual == original;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_preimage_rejects_bad_variable_and_expression_contracts() {
  for (dimension_type dim : {0U, 2U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Grid original(dim, kind);
      Linear_Expression oversized(1);
      oversized.set_space_dimension(dim+1);
      if (!grid_transform_rejection_preserves_input(original, [](Grid& x) {
            x.generalized_affine_preimage(Variable(0), EQUAL, Linear_Expression(1), 0);
          })
          || !grid_transform_rejection_preserves_input(original,
                 [dim](Grid& x) {
                   x.generalized_affine_preimage(Variable(dim), EQUAL, Linear_Expression(1));
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_preimage(oversized, EQUAL, Linear_Expression(1));
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_preimage(Linear_Expression(1), EQUAL, oversized);
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [](Grid& x) {
                   x.generalized_affine_preimage(Linear_Expression(0), NOT_EQUAL,
                            Linear_Expression(0));
                 }))
        return false;
      if (dim != 0
          && (!grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_preimage(Variable(0), EQUAL, oversized);
                 })
              || !grid_transform_rejection_preserves_input(original,
                 [](Grid& x) {
                   x.generalized_affine_preimage(Variable(0), NOT_EQUAL, Linear_Expression(1));
                 })))
        return false;
      Grid valid(original);
      valid.add_space_dimensions_and_embed(1);
      valid.generalized_affine_preimage(Variable(0), EQUAL, 2*Variable(0)+1);
      if (!valid.OK() || valid != Grid(dim+1, kind))
        return false;
    }
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_preimage_rejects_modulated_inequalities_on_nonempty_inputs() {
  const Variable A(0), B(1);
  Grid original(2);
  original.add_congruence((A == 2) / 0);
  original.add_congruence((B == 1) / 0);
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    for (int modulus : {-3, 3}) {
      if (!grid_transform_rejection_preserves_input(original,
            [=](Grid& x) { x.generalized_affine_preimage(A, symbol, B+1, 1, modulus); })
          || !grid_transform_rejection_preserves_input(original,
            [=](Grid& x) { x.generalized_affine_preimage(2*A, symbol, B+1, modulus); }))
        return false;
    }
  }
  Grid valid(original);
  valid.generalized_affine_preimage(A, EQUAL, A+1);
  Grid literal(2);
  literal.add_congruence((A == 1) / 0);
  literal.add_congruence((B == 1) / 0);
  return valid.OK() && valid == literal;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_preimage_has_literal_integer_periods_and_rational_singletons() {
  const Variable A(0), B(1);
  for (int d : {-1, 1}) {
    for (int modulus : {-3, 0, 3}) {
      Grid actual(2);
      actual.add_congruence((A == 2) / 0);
      actual.add_congruence((B == 1) / 0);
      actual.generalized_affine_preimage(A, EQUAL, A+2*B+3, d, modulus);
      Grid_Generator_System rows;
      // 2=(A+5)/d modulo modulus: A=2d-5+d*modulus*k.
      rows.insert(grid_point((2*d-5)*A+B));
      if (modulus != 0) rows.insert(parameter(modulus*A));
      Grid literal(rows);
      if (!actual.OK() || actual != literal)
        return false;
    }
  }
  for (int d : {-2, 2}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_preimage(A, EQUAL, 2*A+B, d, 0);
    Grid_Generator_System rows;
    rows.insert(grid_point((2*d-1)*A+2*B, 2));
    Grid literal(rows);
    if (!actual.OK() || actual != literal)
      return false;
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_preimage_handles_noninvertible_and_inequality_relations() {
  const Variable A(0), B(1);
  for (int modulus : {-3, 0, 3}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_preimage(A, EQUAL, B+4, 1, modulus);
    Grid literal(2, modulus == 0 ? EMPTY : UNIVERSE);
    if (modulus != 0) literal.add_congruence((B == 1) / 0);
    if (!actual.OK() || actual != literal)
      return false;
  }
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_preimage(A, symbol, A+B);
    Grid literal(2);
    literal.add_congruence((B == 1) / 0);
    if (!actual.OK() || actual != literal)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001290
*/
Grid
literal_singleton_modular_preimage(int a, int d, int modulus,
                                  Representation representation) {
  const Variable A(0), B(1);
  Grid_Generator_System rows(2, representation);
  // Post A'=2, B'=B=1 and A'=(a*A+B)/d modulo m give
  // A=(2*d-1)/a+(d*m/a)*Z, with B unchanged.
  rows.insert(grid_point((2*d-1)*A+a*B, a, representation));
  if (modulus != 0)
    rows.insert(parameter((d*modulus)*A, a, representation));
  return Grid(rows);
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_modular_preimages_retain_valid_points_with_scaled_periods() {
  const Variable A(0), B(1);
  for (int a : {1, 2}) {
    for (int d : {1, 2}) {
      Grid actual(2);
      actual.add_constraint(A == 2);
      actual.add_constraint(B == 1);
      actual.generalized_affine_preimage(A, EQUAL, a*A+B, d, 3);
      const Grid literal = literal_singleton_modular_preimage(a, d, 3, SPARSE);
      if (actual != literal || !actual.OK())
        return false;
      // For a=2,d=1, old (2,1) gives5, congruent to post A'=2 mod3.
      if (a == 2 && d == 1
          && !actual.relation_with(grid_point(2*A+B))
              .implies(Poly_Gen_Relation::subsumes()))
        return false;
      // For a=1,d=2, old (0,1) gives1/2, not congruent to2 mod3.
      if (a == 1 && d == 2
          && actual.relation_with(grid_point(B))
              .implies(Poly_Gen_Relation::subsumes()))
        return false;
    }
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_modular_preimages_solve_signed_rational_periods_in_both_representations() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int a : {-3, -2, -1, 1, 2, 3}) {
      for (int d : {-3, -2, -1, 1, 2, 3}) {
        for (int modulus : {-5, -3, 0, 3, 5}) {
          Congruence_System post(2, representation);
          post.insert(A == 2);
          post.insert(B == 1);
          Grid actual(post);
          actual.generalized_affine_preimage(A, EQUAL, a*A+B, d, modulus);
          const Grid literal
            = literal_singleton_modular_preimage(a, d, modulus, representation);
          if (actual != literal || !actual.OK()) {
            nout << "a=" << a << ", d=" << d << ", m=" << modulus << '\n';
            print_congruences(actual, "*** scaled modular preimage ***");
            print_congruences(literal, "*** independently solved lattice ***");
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_modular_preimages_transform_existing_independent_parameters() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool from_congruences : {false, true}) {
      for (int a : {-3, -2, 2, 3}) {
        for (int d : {-3, -2, 2, 3}) {
          for (int modulus : {-5, 0, 5}) {
            Grid_Generator_System post(3, representation);
            post.insert(grid_point(2*A+B, 1, representation));
            post.insert(parameter(4*A, 1, representation));
            post.insert(parameter(2*B, 1, representation));
            post.insert(grid_line(C, representation));
            Grid actual(post);
            if (from_congruences) {
              const Congruence_System rows(actual.congruences(), representation);
              actual = Grid(rows);
            }
            actual.generalized_affine_preimage(A, EQUAL, a*A+3*B-1,
                                               d, modulus);
            // Post (A',B,C)=(2+4p,1+2q,r) maps to
            // A=(2d-2)/a+(4d/a)p-(6/a)q+(dm/a)k,
            // B=1+2q, C=r, with p,q,k integral and r real.
            Grid_Generator_System literal_rows(3, representation);
            literal_rows.insert(grid_point((2*d-2)*A+a*B, a, representation));
            literal_rows.insert(parameter((4*d)*A, a, representation));
            literal_rows.insert(parameter(-6*A+(2*a)*B, a, representation));
            literal_rows.insert(grid_line(C, representation));
            if (modulus != 0)
              literal_rows.insert(parameter((d*modulus)*A, a, representation));
            const Grid literal(literal_rows);
            if (actual != literal || !actual.OK())
              return false;
          }
        }
      }
    }
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_modular_preimages_preserve_coupled_continuous_lines() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int a : {-3, 3}) {
      for (int d : {-2, 2}) {
        for (int modulus : {-5, 5}) {
          Grid_Generator_System post(3, representation);
          post.insert(grid_point(2*A+7*C, 1, representation));
          post.insert(grid_line(B, representation));
          Grid actual(post);
          actual.generalized_affine_preimage(A, EQUAL, a*A+3*B-1, d, modulus);
          // The free post B direction maps to(-3/a,1,0).
          Grid_Generator_System literal_rows(3, representation);
          literal_rows.insert(grid_point((2*d+1)*A+(7*a)*C, a, representation));
          literal_rows.insert(grid_line(-3*A+a*B, representation));
          literal_rows.insert(parameter((d*modulus)*A, a, representation));
          const Grid literal(literal_rows);
          if (actual != literal || !actual.OK())
            return false;
        }
      }
    }
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_modular_preimages_handle_known_and_lazy_empty_grids() {
  const Variable A(0);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int a : {-2, 2}) {
      for (int d : {-2, -1, 1, 2}) {
        for (int modulus : {-3, 3}) {
          Grid known_empty(2, EMPTY), universe(2);
          Congruence_System contradictory(2, representation);
          contradictory.insert((A %= 0) / 2);
          contradictory.insert((A %= 1) / 2);
          Grid lazy_empty(contradictory);
          // No semantic emptiness query precedes either inverse path.
          known_empty.generalized_affine_preimage(A, EQUAL, a*A+1, d, modulus);
          lazy_empty.generalized_affine_preimage(A, EQUAL, a*A+1, d, modulus);
          universe.generalized_affine_preimage(A, EQUAL, a*A+1, d, modulus);
          if (!known_empty.is_empty() || !lazy_empty.is_empty()
              || !universe.is_universe() || known_empty.space_dimension() != 2
              || lazy_empty.space_dimension() != 2 || !known_empty.OK()
              || !lazy_empty.OK() || !universe.OK())
            return false;
        }
      }
    }
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_modular_preimages_scale_a_nonfirst_target_and_preserve_free_axes() {
  const Variable A(0), B(1), C(2), D(3);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int a : {-3, -2, 2, 3}) {
      for (int d : {-2, -1, 1, 2}) {
        for (int modulus : {-3, 3}) {
          Congruence_System post(4, representation);
          post.insert(A == 1);
          post.insert(B == -2);
          post.insert(C == 4);
          Grid actual(post);
          actual.generalized_affine_preimage(C, EQUAL, 3*A-B+a*C+5,
                                             d, modulus);
          // 4=(a*C+10)/d modulo m, with A=1,B=-2,D free.
          Grid_Generator_System literal_rows(4, representation);
          literal_rows.insert(grid_point(a*A-(2*a)*B+(4*d-10)*C,
                                         a, representation));
          literal_rows.insert(parameter((d*modulus)*C, a, representation));
          literal_rows.insert(grid_line(D, representation));
          const Grid literal(literal_rows);
          if (actual != literal || actual.space_dimension() != 4 || !actual.OK())
            return false;
        }
      }
    }
  }
  return true;
}

/*! generalizedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
grid_successive_modular_preimages_combine_rational_steps_without_owner_aliases() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    Congruence_System post(2, representation);
    post.insert(A == 2);
    post.insert(B == 1);
    Grid actual(post);
    actual.generalized_affine_preimage(A, EQUAL, 2*A+B, 1, 3);
    const Grid first(actual);
    actual.generalized_affine_preimage(A, EQUAL, 3*A+B, 2, 5);
    // First A=1/2+(3/2)Z. Substitution in(3*A+1)/2 gives
    // A=Z+(10/3)Z=(1/3)Z, with B=1 throughout.
    Grid_Generator_System literal_rows(2, representation);
    literal_rows.insert(grid_point(B, 1, representation));
    literal_rows.insert(parameter(A, 3, representation));
    const Grid literal(literal_rows), saved(actual);
    if (actual != literal || !actual.OK()
        || first != literal_singleton_modular_preimage(2, 1, 3, representation)
        || !actual.relation_with(grid_point(A+3*B, 3))
            .implies(Poly_Gen_Relation::subsumes())
        || actual.relation_with(grid_point(A+6*B, 6))
            .implies(Poly_Gen_Relation::subsumes()))
      return false;
    actual = Grid(0, EMPTY);
    if (saved != literal || !saved.OK())
      return false;
  }
  return true;
}

} // namespace


BEGIN_MAIN
  DO_TEST(constant_equality_and_modular_preimages);
  DO_TEST(constant_preimage_with_positive_modulus);
  DO_TEST(translated_preimage_with_negative_modulus);
  DO_TEST(rational_equality_and_modular_preimages);
  DO_TEST(negative_denominator_equality_and_modular_preimages);
  DO_TEST(multivariable_modular_preimage_combines_periods);
  DO_TEST(zero_modulus_preimage_matches_affine_preimage);
  DO_TEST(modular_preimage_preserves_marked_empty_grid);
  DO_TEST(modular_preimage_preserves_latent_empty_grid);
  DO_TEST(modular_translation_preimage_preserves_universe);
  DO_TEST(modular_preimage_rejects_zero_denominator);
  DO_TEST(modular_preimage_rejects_oversized_expression);
  DO_TEST(modular_preimage_rejects_oversized_target);
  DO_TEST(self_referential_equality_preimage_restores_coupled_parameters);
  DO_TEST(self_referential_modular_preimage_with_negative_modulus);
  DO_TEST(modular_self_shift_preimage_matches_temporary_dimension_construction);
  DO_TEST(lower_dimensional_rhs_preimage_preserves_target_congruence);
  DO_TEST(incompatible_target_residue_makes_modular_preimage_empty);
  DO_TEST(higher_dimensional_rhs_preimage_preserves_fixed_frame);
  DO_TEST(grid_preimage_rejects_bad_variable_and_expression_contracts);
  DO_TEST(grid_preimage_rejects_modulated_inequalities_on_nonempty_inputs);
  DO_TEST(grid_preimage_has_literal_integer_periods_and_rational_singletons);
  DO_TEST(grid_preimage_handles_noninvertible_and_inequality_relations);
  DO_TEST(grid_modular_preimages_retain_valid_points_with_scaled_periods);
  DO_TEST(grid_modular_preimages_solve_signed_rational_periods_in_both_representations);
  DO_TEST(grid_modular_preimages_transform_existing_independent_parameters);
  DO_TEST(grid_modular_preimages_preserve_coupled_continuous_lines);
  DO_TEST(grid_modular_preimages_handle_known_and_lazy_empty_grids);
  DO_TEST(grid_modular_preimages_scale_a_nonfirst_target_and_preserve_free_axes);
  DO_TEST(grid_successive_modular_preimages_combine_rational_steps_without_owner_aliases);
END_MAIN
