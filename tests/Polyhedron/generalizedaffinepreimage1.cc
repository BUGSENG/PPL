/* Test Polyhedron::generalized_affine_preimage().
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
 * @verifies PPL-SPEC-001349
 */
bool
lower_preimage_uses_postcondition_upper_endpoint() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, A+2);

  C_Polyhedron known_result(2, UNIVERSE);
  known_result.add_constraint(0 <= A);
  known_result.add_constraint(A <= 3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage"
                   "(B, GREATER_OR_EQUAL, A+2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001349
 */
bool
negative_denominator_lower_preimage_frees_old_coordinate() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, A+2, -2);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point());
  known_result.add_generator(point(4*A));
  known_result.add_generator(line(B));

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage"
                   "(B, GREATER_OR_EQUAL, A+2, -2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001349
 */
bool
self_referential_negative_denominator_preimage_matches_projection() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A <= 3);
  ph.add_constraint(3*A >= 1);
  ph.add_constraint(3*B >= 1);
  ph.add_constraint(2*A >= B);

  print_generators(ph, "*** ph ***");

  // A longer way of computing the generalized affine preimage below.
  C_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  Variable C(2);
  known_result.add_constraint(-3*B >= A-C+2);
  Variables_Set vset;
  vset.insert(B);
  known_result.remove_space_dimensions(vset);

  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, A-B+2, -3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage"
                   "(B, LESS_OR_EQUAL, A-B+2, -3) ***");

  return ok;
}


// A' ranges over [1,3].  The strict relation has a solution precisely
// when its right-hand side lies beyond the corresponding endpoint.
/*!
 * @verifies PPL-SPEC-001349
 */
bool
strict_preimage_relations_select_exact_post_endpoints() {
  const Variable A(0), B(1);
  NNC_Polyhedron post(2);
  post.add_constraint(A >= 1);
  post.add_constraint(A <= 3);
  post.add_constraint(B == 2);
  bool ok = true;
  for (int denominator : {2, -2}) {
    for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN}) {
      NNC_Polyhedron actual(post);
      actual.generalized_affine_preimage(A, symbol, A + 1, denominator);
      NNC_Polyhedron expected(2);
      expected.add_constraint(B == 2);
      if (denominator > 0) {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(A > 1); break;
        case LESS_OR_EQUAL: expected.add_constraint(A >= 1); break;
        case GREATER_OR_EQUAL: expected.add_constraint(A <= 5); break;
        case GREATER_THAN: expected.add_constraint(A < 5); break;
        default: return false;
        }
      }
      else {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(A < -3); break;
        case LESS_OR_EQUAL: expected.add_constraint(A <= -3); break;
        case GREATER_OR_EQUAL: expected.add_constraint(A >= -7); break;
        case GREATER_THAN: expected.add_constraint(A > -7); break;
        default: return false;
        }
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "inverse relation " << static_cast<int>(symbol)
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual inverse preimage ***");
        print_constraints(expected, "*** expected inverse preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// When A does not occur on the right, existence of A' is an endpoint
// condition on B, and the old value of A is unrestricted.
/*!
 * @verifies PPL-SPEC-001349
 */
bool
independent_preimage_relations_leave_old_coordinate_free() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point(A - 6*B));
  gs.insert(point(3*A - 6*B));
  gs.insert(point(A + 8*B));
  gs.insert(point(3*A + 8*B));
  const NNC_Polyhedron post(gs);
  bool ok = true;
  for (int denominator : {2, -2}) {
    for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN}) {
      NNC_Polyhedron actual(post);
      actual.generalized_affine_preimage(A, symbol, B, denominator);
      NNC_Polyhedron expected(2);
      expected.add_constraint(B >= -6);
      expected.add_constraint(B <= 8);
      if (denominator > 0) {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(B > 2); break;
        case LESS_OR_EQUAL: expected.add_constraint(B >= 2); break;
        case GREATER_OR_EQUAL: expected.add_constraint(B <= 6); break;
        case GREATER_THAN: expected.add_constraint(B < 6); break;
        default: return false;
        }
      }
      else {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(B < -2); break;
        case LESS_OR_EQUAL: expected.add_constraint(B <= -2); break;
        case GREATER_OR_EQUAL: expected.add_constraint(B >= -6); break;
        case GREATER_THAN: expected.add_constraint(B > -6); break;
        default: return false;
        }
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "noninvertible relation " << static_cast<int>(symbol)
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual projected preimage ***");
        print_constraints(expected, "*** expected projected preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// The postcondition A'=B+1 cancels the preserved coordinate B from
// A' rel (-A+B+1).  Both descriptions of that quotient have the same
// literal half-space preimage, including its open or closed boundary.
/*!
 * @verifies PPL-SPEC-001349
 */
bool
affine_post_equality_cancels_preserved_coordinate() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point(A));
  gs.insert(point(3*A + 2*B));
  const NNC_Polyhedron post(gs);
  bool ok = true;
  for (int denominator : {1, -1}) {
    const Linear_Expression expression
      = denominator > 0 ? -A + B + 1 : A - B - 1;
    for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN}) {
      NNC_Polyhedron actual(post);
      actual.generalized_affine_preimage(A, symbol, expression, denominator);
      NNC_Polyhedron expected(2);
      expected.add_constraint(B >= 0);
      expected.add_constraint(B <= 2);
      switch (symbol) {
      case LESS_THAN: expected.add_constraint(A < 0); break;
      case LESS_OR_EQUAL: expected.add_constraint(A <= 0); break;
      case EQUAL: expected.add_constraint(A == 0); break;
      case GREATER_OR_EQUAL: expected.add_constraint(A >= 0); break;
      case GREATER_THAN: expected.add_constraint(A > 0); break;
      default: return false;
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "coupled inverse relation " << static_cast<int>(symbol)
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual coupled preimage ***");
        print_constraints(expected, "*** expected coupled preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}


/*!
  @verifies PPL-SPEC-001349
*/
template <typename Operation>
bool
generalized_rejection_preserves_input(const C_Polyhedron& original,
                                     Operation operation) {
  C_Polyhedron actual(original);
  bool caught = false;
  try { operation(actual); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && actual.OK() && actual == original;
}

/*!
 * @verifies PPL-SPEC-001349
 */
bool
generalized_preimage_rejects_dimensions_denominators_and_disequalities() {
  for (dimension_type dim : {0U, 2U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const C_Polyhedron original(dim, kind);
      Linear_Expression oversized(1);
      oversized.set_space_dimension(dim+1);
      if (!generalized_rejection_preserves_input(original, [](C_Polyhedron& x) {
            x.generalized_affine_preimage(Variable(0), EQUAL, Linear_Expression(1), 0);
          })
          || !generalized_rejection_preserves_input(original,
                 [dim](C_Polyhedron& x) {
                   x.generalized_affine_preimage(Variable(dim), EQUAL, Linear_Expression(1));
                 }))
        return false;
      if (dim != 0
          && (!generalized_rejection_preserves_input(original,
                 [&oversized](C_Polyhedron& x) {
                   x.generalized_affine_preimage(Variable(0), EQUAL, oversized);
                 })
              || !generalized_rejection_preserves_input(original,
                 [](C_Polyhedron& x) {
                   x.generalized_affine_preimage(Variable(0), NOT_EQUAL, Linear_Expression(1));
                 })))
        return false;
      C_Polyhedron valid(original);
      valid.add_space_dimensions_and_embed(1);
      valid.generalized_affine_preimage(Variable(0), EQUAL, 2*Variable(0)+1);
      if (!valid.OK() || valid != C_Polyhedron(dim+1, kind))
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001349
 */
bool
generalized_preimage_distinguishes_closed_and_open_relation_contracts() {
  const Variable A(0);
  C_Polyhedron post(1);
  post.add_constraint(A == 3);
  for (Relation_Symbol symbol : {LESS_THAN, GREATER_THAN}) {
    if (Interfaces::is_necessarily_closed_for_interfaces(post)) {
      if (!generalized_rejection_preserves_input(post,
            [symbol, A](C_Polyhedron& x) {
              x.generalized_affine_preimage(A, symbol, 2*A+1);
            }))
        return false;
      const C_Polyhedron empty(1, EMPTY);
      if (!generalized_rejection_preserves_input(empty,
            [symbol, A](C_Polyhedron& x) {
              x.generalized_affine_preimage(A, symbol, 2*A+1);
            }))
        return false;
    }
    else {
      C_Polyhedron actual(post), literal(1);
      actual.generalized_affine_preimage(A, symbol, 2*A+1);
      if (symbol == LESS_THAN) literal.add_constraint(A > 1);
      else literal.add_constraint(A < 1);
      if (!actual.OK() || actual != literal)
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001349
 */
bool
generalized_preimage_reverses_literal_halfspaces_with_both_signs() {
  const Variable A(0), B(1);
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    for (int d : {-2, -1, 1, 2}) {
      C_Polyhedron actual(2);
      if (Interfaces::is_necessarily_closed_for_interfaces(actual)
          && (symbol == LESS_THAN || symbol == GREATER_THAN))
        continue;
      actual.add_constraint(A == 3);
      actual.add_constraint(B >= -1); actual.add_constraint(B <= 1);
      actual.generalized_affine_preimage(A, symbol, d*(A+B), d);
      C_Polyhedron literal(2);
      literal.add_constraint(B >= -1); literal.add_constraint(B <= 1);
      // The postvalue is 3: 3 symbol (old A + old B).
      switch (symbol) {
      case LESS_THAN: literal.add_constraint(A+B > 3); break;
      case LESS_OR_EQUAL: literal.add_constraint(A+B >= 3); break;
      case EQUAL: literal.add_constraint(A+B == 3); break;
      case GREATER_OR_EQUAL: literal.add_constraint(A+B <= 3); break;
      case GREATER_THAN: literal.add_constraint(A+B < 3); break;
      default: return false;
      }
      if (!actual.OK() || actual != literal)
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001351
 */
bool
generalized_preimage_of_a_coupled_lhs_uses_the_post_sum() {
  const Variable A(0), B(1);
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    C_Polyhedron actual(2);
    if (Interfaces::is_necessarily_closed_for_interfaces(actual)
        && (symbol == LESS_THAN || symbol == GREATER_THAN))
      continue;
    actual.add_constraint(A == 3); actual.add_constraint(B == 1);
    actual.generalized_affine_preimage(A+B, symbol, B+1);
    C_Polyhedron literal(2);
    // A'+B'=4, so 4 symbol (old B+1); old A is free.
    switch (symbol) {
    case LESS_THAN: literal.add_constraint(B > 3); break;
    case LESS_OR_EQUAL: literal.add_constraint(B >= 3); break;
    case EQUAL: literal.add_constraint(B == 3); break;
    case GREATER_OR_EQUAL: literal.add_constraint(B <= 3); break;
    case GREATER_THAN: literal.add_constraint(B < 3); break;
    default: return false;
    }
    if (!actual.OK() || actual != literal)
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(lower_preimage_uses_postcondition_upper_endpoint);
  DO_TEST(negative_denominator_lower_preimage_frees_old_coordinate);
  DO_TEST(self_referential_negative_denominator_preimage_matches_projection);
  DO_TEST(strict_preimage_relations_select_exact_post_endpoints);
  DO_TEST(independent_preimage_relations_leave_old_coordinate_free);
  DO_TEST(affine_post_equality_cancels_preserved_coordinate);
  DO_TEST(generalized_preimage_rejects_dimensions_denominators_and_disequalities);
  DO_TEST(generalized_preimage_distinguishes_closed_and_open_relation_contracts);
  DO_TEST(generalized_preimage_reverses_literal_halfspaces_with_both_signs);
  DO_TEST(generalized_preimage_of_a_coupled_lhs_uses_the_post_sum);
END_MAIN
