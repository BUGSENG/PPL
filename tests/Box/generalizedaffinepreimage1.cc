/*Test Box::generalized_affine_preimage().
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

#include "../checked_test_conversions.hh"
#include "ppl_test.hh"
#include "rationalreference.hh"
#include <array>
#include <limits>

namespace {

/*!
  @verifies PPL-SPEC-001024
*/
bool
compatible_constant_lower_update_forgets_target() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(2*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL,
                                  Linear_Expression(-1));
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL,
                                 Linear_Expression(-1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
incompatible_constant_upper_update_has_empty_preimage() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(2*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, Linear_Expression(-1));
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, Linear_Expression(-1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
negative_self_upper_update_reverses_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(4*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
positive_self_upper_update_translates_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(4*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
double_self_upper_update_halves_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(2*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, 2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, 2*B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 2*B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 2*B+1) ***");

  return ok;
}

/*!
  \brief Compare generalized affine box preimages with exact polyhedral
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
negative_double_self_upper_update_derives_upper_bound() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(5*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -2*B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -2*B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -2*B+1) ***");

  return ok;
}

/*!
  \brief Compare generalized affine box preimages with exact polyhedral
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
fixed_positive_contributor_shifts_negative_self_preimage() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(5*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, 3*A-2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, 3*A-2*B+1);

  bool ok = check_result(box, Rational_Box(ph),
                         "6.71e-8", "6.71e-8", "6.71e-8");

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 3*A-2*B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
fixed_negative_contributor_shifts_negative_self_preimage() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
positive_other_contributor_matches_polyhedral_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 0);
  box.add_constraint(2*C <= 1);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
negative_other_contributor_matches_polyhedral_preimage() {
  // If the Coefficient type is not wide enough, do nothing.
  if (std::numeric_limits<Coefficient>::is_bounded
      && (std::numeric_limits<Coefficient>::min() > -203
          || std::numeric_limits<Coefficient>::max() < 629))
    return true;

  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 7);
  box.add_constraint(C >= 7);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3) ***");

  return ok;
}

/*!
  \brief Compare generalized affine box preimages with exact polyhedral
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
negative_denominator_unbounded_contributor_matches_oracle() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(4*A == 1);
  box.add_constraint(2*B >= 7);
  box.add_constraint(5*C <= 7);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
negative_denominator_bounded_contributor_matches_oracle() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 7);
  box.add_constraint(C >= 0);
  box.add_constraint(C <= 1);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, -2);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, -2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
negative_denominator_lower_update_uses_upper_post_endpoint() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B <= 4);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL, -3*A-2*B+C+1, -2);
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, -3*A-2*B+C+1, -2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -3*A-2*B+C+1, -2) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -3*A-2*B+C+1, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
negative_denominator_lower_update_with_negative_other_slope() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(2*B <= 3);
  box.add_constraint(C <= 9);
  box.add_constraint(C >= 7);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-C+1, -3);
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-C+1, -3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-C+1, -3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-C+1, -3) ***");

  return ok;
}

/*!
  \brief Compare generalized affine box preimages with exact polyhedral
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
unbounded_post_upper_direction_matches_polyhedral_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(2*B >= 7);
  box.add_constraint(C <= 7);
  box.add_constraint(5*C >= 7);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001026
*/
Constraint
relation(const Linear_Expression& lhs, Relation_Symbol rel,
         const Linear_Expression& rhs) {
  switch (rel) {
  case LESS_THAN:
    return lhs < rhs;
  case LESS_OR_EQUAL:
    return lhs <= rhs;
  case GREATER_OR_EQUAL:
    return lhs >= rhs;
  case GREATER_THAN:
    return lhs > rhs;
  default:
    return lhs == rhs;
  }
}

// These cases have no updated variable in expr.  Keep its post-state
// coordinate while adding the relation, then project it away and leave
// the fresh old-state coordinate unconstrained.
/*!
  @verifies PPL-SPEC-001024
*/
bool
check_preimage(const TBox& input, Variable var, Relation_Symbol rel,
               const Linear_Expression& expr, int denominator,
               const Rational_Reference::Polyhedron& expected) {
  const dimension_type dim = input.space_dimension();
  Rational_Reference::Polyhedron exact(input);
  exact.add_space_dimensions_and_embed(1);
  if (denominator > 0) {
    exact.add_constraint(relation(denominator*var, rel, expr));
  }
  else {
    exact.add_constraint(relation(expr, rel, denominator*var));
  }
  Partial_Function swap;
  for (dimension_type i = 0; i < dim; ++i)
    swap.insert(i, i == var.id() ? dim : i);
  swap.insert(dim, var.id());
  exact.map_space_dimensions(swap);
  exact.remove_higher_space_dimensions(PPL_Test::checked_integer_cast<unsigned>(dim));

  TBox actual(input);
  actual.generalized_affine_preimage(var, rel, expr, denominator);
  const Rational_Reference::Polyhedron result(actual);
  nout << "noninvertible preimage: relation=" << rel
       << ", denominator=" << denominator << '\n';
  print_constraints(result, "*** result ***");
  print_constraints(expected, "*** expected ***");
  return exact == expected && result == expected;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
strictness_and_denominator_signs_select_correct_preimage_endpoint() {
  const Variable A(0), B(1), C(2);
  struct Case {
    Relation_Symbol rel;
    int denominator;
    int coefficient;
    int offset;
    bool open;
    Relation_Symbol expected_rel;
    int expected_numerator;
  };
  // A' ranges over [1/2, 3/2], or its open counterpart.  Substitute
  // the relevant endpoint in A' rel (coefficient*B + offset)/denominator;
  // the last two fields state the resulting bound on 2*B explicitly.
  const std::array<Case, 15> cases = {{
    {LESS_OR_EQUAL,     1,  1,  3, false, GREATER_OR_EQUAL, -5},
    {LESS_THAN,         1,  1, -3, false, GREATER_THAN,      7},
    {GREATER_OR_EQUAL,  1,  1, -3, false, LESS_OR_EQUAL,     9},
    {GREATER_THAN,      1,  1,  3, false, LESS_THAN,        -3},
    {LESS_OR_EQUAL,    -3, -1,  3, false, GREATER_OR_EQUAL,  9},
    {LESS_THAN,        -3, -1,  3, false, GREATER_THAN,      9},
    {GREATER_OR_EQUAL, -3, -1,  3, false, LESS_OR_EQUAL,    15},
    {GREATER_THAN,     -3, -1,  3, false, LESS_THAN,       15},
    {LESS_OR_EQUAL,     1,  1,  3, true,  GREATER_THAN,     -5},
    {GREATER_OR_EQUAL,  1,  1, -3, true,  LESS_THAN,         9},
    {LESS_OR_EQUAL,    -3, -1,  3, true,  GREATER_THAN,      9},
    {GREATER_OR_EQUAL, -3, -1,  3, true,  LESS_THAN,        15},
    {LESS_OR_EQUAL,     1,  1,  0, false, GREATER_OR_EQUAL,  1},
    {LESS_OR_EQUAL,     3,  1,  3, false, GREATER_OR_EQUAL, -3},
    {GREATER_OR_EQUAL,  3,  1, -3, false, LESS_OR_EQUAL,    15}
  }};
  for (const Case& c : cases) {
    TBox input(3);
    input.add_constraint(c.open ? 2*A > 1 : 2*A >= 1);
    input.add_constraint(c.open ? 2*A < 3 : 2*A <= 3);
    input.add_constraint(C == 2);
    Rational_Reference::Polyhedron expected(3);
    expected.add_constraint(C == 2);
    expected.add_constraint(relation(2*B, c.expected_rel,
                                     Linear_Expression(c.expected_numerator)));
    if (!check_preimage(input, A, c.rel, c.coefficient*B + c.offset,
                        c.denominator, expected))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
unbounded_relevant_post_endpoint_leaves_source_unrestricted() {
  const Variable A(0), B(1), C(2);
  const std::array<Relation_Symbol, 4> relations = {{
    LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  for (Relation_Symbol rel : relations) {
    for (int denominator : {-1, 1}) {
      TBox input(3);
      input.add_constraint(rel == LESS_THAN || rel == LESS_OR_EQUAL
                           ? A <= 1 : A >= 1);
      input.add_constraint(B >= -1);
      input.add_constraint(B <= 1);
      input.add_constraint(C == 2);
      // The relevant endpoint of A' is unbounded: every allowed B has
      // a suitable post-state A', regardless of the denominator sign.
      Rational_Reference::Polyhedron expected(3);
      expected.add_constraint(B >= -1);
      expected.add_constraint(B <= 1);
      expected.add_constraint(C == 2);
      if (!check_preimage(input, A, rel, B + 3, denominator, expected))
        return false;
    }
  }
  const TBox empty(3, EMPTY);
  const Rational_Reference::Polyhedron expected(3, EMPTY);
  return check_preimage(empty, A, LESS_OR_EQUAL, B + 3, 1, expected)
    && check_preimage(empty, A, GREATER_OR_EQUAL, B - 3, -1, expected);
}

/*!
  @verifies PPL-SPEC-001024
*/
bool
constant_rhs_preimage_distinguishes_strict_and_nonstrict_relations() {
  const Variable B(1);
  const std::array<Relation_Symbol, 4> relations = {{
    LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  TBox input(2);
  input.add_constraint(B == 1);
  for (Relation_Symbol rel : relations) {
    // The only post-state value is the constant RHS itself: strict
    // relations have empty preimages, and nonstrict relations forget B.
    const bool strict = rel == LESS_THAN || rel == GREATER_THAN;
    const Rational_Reference::Polyhedron expected(2, strict ? EMPTY : UNIVERSE);
    if (!check_preimage(input, B, rel, Linear_Expression(1), 1, expected))
      return false;
  }
  return true;
}

// Build the old/new relation directly: the first dim coordinates are the
// post-state, and fresh coordinates represent the pre-state.  Only variables
// absent from lhs must agree in the two states.  Project away the post-state
// without using either generalized affine transformer as an oracle.
/*!
  @verifies PPL-SPEC-001026
*/
bool
check_expression_preimage(const TBox& input, const Linear_Expression& lhs,
                          Relation_Symbol rel, const Linear_Expression& rhs,
                          const Rational_Box& expected) {
  TBox actual(input);
  const dimension_type dim = input.space_dimension();
  Rational_Reference::Polyhedron exact(input);
  exact.add_space_dimensions_and_embed(PPL_Test::checked_integer_cast<unsigned>(dim));
  Linear_Expression old_rhs(rhs.inhomogeneous_term());
  Variables_Set post_variables;
  for (dimension_type i = 0; i < dim; ++i) {
    const Variable post(i), old(dim + i);
    post_variables.insert(post);
    old_rhs += rhs.coefficient(post)*old;
    if (lhs.coefficient(post) == 0) {
      exact.add_constraint(post == old);
    }
  }
  exact.add_constraint(relation(lhs, rel, old_rhs));
  exact.remove_space_dimensions(post_variables);

  actual.generalized_affine_preimage(lhs, rel, rhs);
  nout << "expression preimage oracle: relation=" << rel
       << ", dimension=" << dim << '\n';
  print_constraints(actual, "*** actual preimage ***");
  print_constraints(expected, "*** expected interval hull ***");
  return exact.box() == expected
    && Rational_Reference::Polyhedron(actual) == Rational_Reference::Polyhedron(expected);
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
rhs_independent_of_updated_axes_forgets_all_old_targets() {
  const Variable A(0), B(1), C(2), D(3);
  TBox input(3);
  input.add_constraint(A == 1);
  input.add_constraint(B == 2);
  input.add_constraint(C == -1);
  Rational_Box expected(3);
  expected.add_constraint(B == 2);
  expected.add_constraint(C == -1);
  struct Case {
    Relation_Symbol rel;
    int offset;
  };
  // The post-state expression 3*A'-1 is 2.  Each chosen RHS satisfies
  // the relation, independently of old A, which must therefore be free.
  const std::array<Case, 5> cases = {{
    {LESS_THAN, 1}, {LESS_OR_EQUAL, 1}, {EQUAL, 0},
    {GREATER_OR_EQUAL, -1}, {GREATER_THAN, -1}
  }};
  for (const Case& c : cases) {
    if (!check_expression_preimage(input, 3*A - 1, c.rel, B + c.offset,
                                   expected)) {
      return false;
    }
  }
  // All three updated variables are absent from the RHS; none may retain
  // its post-state bound, including an intermediate or the last variable.
  TBox multiple(4);
  multiple.add_constraint(A == 1);
  multiple.add_constraint(B == 2);
  multiple.add_constraint(C == 3);
  multiple.add_constraint(D == 2);
  Rational_Box multiple_expected(4);
  multiple_expected.add_constraint(D == 2);
  return check_expression_preimage(multiple, A + 2*B - C, EQUAL,
                                   Linear_Expression(D), multiple_expected);
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
partially_overlapping_rhs_filters_old_contributor() {
  const Variable A(0), B(1), C(2), D(3);
  TBox input(4);
  input.add_constraint(A == 1);
  input.add_constraint(B == 3);
  input.add_constraint(C == 2);
  input.add_constraint(D == -1);
  const std::array<Relation_Symbol, 5> relations = {{
    LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  for (Relation_Symbol rel : relations) {
    // 2*A'-C'+1 is 1, so 1 rel -2*C+3 reduces to C rel 1.
    // Old A is free; B and D are unchanged.
    Rational_Box expected(4);
    expected.add_constraint(B == 3);
    expected.add_constraint(D == -1);
    expected.add_constraint(relation(C, rel, Linear_Expression(1)));
    if (!check_expression_preimage(input, 2*A - C + 1, rel, -2*C + B,
                                   expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
difference_equality_preimage_has_universe_updated_coordinate_hull() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A == 1);
  input.add_constraint(B == 2);
  input.add_constraint(2*C > -1);
  input.add_constraint(2*C < 3);
  Rational_Box expected(3);
  expected.add_constraint(2*C > -1);
  expected.add_constraint(2*C < 3);
  // The exact preimage has A-B=3.  Either coordinate can be arbitrary,
  // so the box hull forgets A and B and preserves the open interval of C.
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(A + B, representation);
    const Linear_Expression rhs(A - B, representation);
    if (!check_expression_preimage(input, lhs, EQUAL, rhs, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
constant_update_contradiction_survives_target_projection() {
  const Variable A(0), B(1);
  const Rational_Box empty(2, EMPTY);
  const TBox marked_empty(2, EMPTY);
  if (!check_expression_preimage(marked_empty, Linear_Expression(A), EQUAL,
                                 Linear_Expression(B), empty)) {
    return false;
  }
  TBox latent_empty(2);
  latent_empty.set_interval(A, TBox::interval_type(EMPTY));
  if (!check_expression_preimage(latent_empty, Linear_Expression(A), EQUAL,
                                 Linear_Expression(0), empty)) {
    return false;
  }
  TBox contradiction(2);
  contradiction.add_constraint(A == 1);
  // No post-state satisfies A'=0.  Forgetting old A must not erase the
  // contradiction produced while enforcing that relation.
  if (!check_expression_preimage(contradiction, Linear_Expression(A), EQUAL,
                                 Linear_Expression(0), empty)) {
    return false;
  }
  const TBox zero_dim(0);
  return check_expression_preimage(zero_dim, Linear_Expression(1), LESS_THAN,
                                   Linear_Expression(2), Rational_Box(0))
    && check_expression_preimage(zero_dim, Linear_Expression(2), LESS_THAN,
                                 Linear_Expression(1), Rational_Box(0, EMPTY));
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
constant_lhs_preimage_is_ordinary_filtering() {
  const Variable A(0), B(1);
  TBox input(2);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 2);
  input.add_constraint(B == 3);
  const std::array<Relation_Symbol, 5> relations = {{
    LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  // A constant lhs updates no variable: this is ordinary filtering by
  // 1 rel A, with both original interval endpoints retained as applicable.
  for (Relation_Symbol rel : relations) {
    Rational_Box expected(2);
    expected.add_constraint(A >= 0);
    expected.add_constraint(A <= 2);
    expected.add_constraint(B == 3);
    expected.add_constraint(relation(Linear_Expression(1), rel, A));
    if (!check_expression_preimage(input, Linear_Expression(1), rel,
                                   Linear_Expression(A), expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
invalid_expression_preimages_preserve_input_and_diagnostic() {
  const Variable A(0), B(1);
  struct Case {
    Linear_Expression lhs;
    Relation_Symbol rel;
    Linear_Expression rhs;
  };
  const std::array<Case, 3> cases = {{
    {Linear_Expression(B), EQUAL, Linear_Expression(A)},
    {Linear_Expression(A), EQUAL, Linear_Expression(B)},
    {Linear_Expression(A), NOT_EQUAL, Linear_Expression(0)}
  }};
  for (const Case& c : cases) {
    TBox actual(1);
    actual.add_constraint(A == 2);
    const TBox before(actual);
    try {
      actual.generalized_affine_preimage(c.lhs, c.rel, c.rhs);
      return false;
    }
    catch (const std::invalid_argument& e) {
      nout << "expression preimage rejection: " << e.what() << '\n';
      if (actual != before) {
        return false;
      }
    }
  }
  return true;
}


// Independently eliminate the post-state A' in 2*s*A'+1 rel 2*B.
// Old A is unrestricted; unchanged B retains its frame and the resulting cut.
/*!
  @verifies PPL-SPEC-001026
*/
bool
open_expression_preimage_positive_equality() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A > 0);
  input.add_constraint(A < 1);
  input.add_constraint(B >= -2);
  input.add_constraint(B <= 2);
  input.add_constraint(C == 2);
  const TBox saved(input);
  Rational_Box expected(3);
  expected.add_constraint(2*B > 1);
  expected.add_constraint(2*B < 3);
  expected.add_constraint(C == 2);
  // B=A'+1/2, hence B is precisely (1/2,3/2).
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(2*A + 1 + 0*C, representation);
    const Linear_Expression rhs(2*B + 0*C, representation);
    if (!check_expression_preimage(input, lhs, EQUAL, rhs, expected))
      return false;
  }
  return input == saved && input.OK();
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
open_expression_preimage_negative_equality() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= 0);
  input.add_constraint(A < 1);
  input.add_constraint(B >= -2);
  input.add_constraint(B <= 2);
  input.add_constraint(C == -2);
  const TBox saved(input);
  Rational_Box expected(3);
  expected.add_constraint(2*B > -1);
  expected.add_constraint(2*B <= 1);
  expected.add_constraint(C == -2);
  // B=1/2-A': the unattained post-state upper face gives B>-1/2.
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(-2*A + 1 + 0*C, representation);
    const Linear_Expression rhs(2*B + 0*C, representation);
    if (!check_expression_preimage(input, lhs, EQUAL, rhs, expected))
      return false;
  }
  return input == saved && input.OK();
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
open_expression_preimage_unattained_lower_value() {
  const Variable A(0), B(1), C(2);
  for (int sign : {-1, 1}) {
    TBox input(3);
    input.add_constraint(sign > 0 ? A > 0 : A >= 0);
    input.add_constraint(sign > 0 ? A <= 1 : A < 1);
    input.add_constraint(B >= -2);
    input.add_constraint(B <= 2);
    input.add_constraint(C == 3);
    const TBox saved(input);
    Rational_Box expected(3);
    expected.add_constraint(B <= 2);
    expected.add_constraint(C == 3);
    expected.add_constraint(sign > 0 ? 2*B > 1 : 2*B > -1);
    // The LHS infimum is 1 (positive sign) or -1 (negative sign),
    // unattained in either case. Existence requires a strict B lower face.
    for (Relation_Symbol rel : {LESS_OR_EQUAL, LESS_THAN}) {
      for (Representation representation : {DENSE, SPARSE}) {
        const Linear_Expression lhs(sign*2*A + 1 + 0*C, representation);
        const Linear_Expression rhs(2*B + 0*C, representation);
        if (!check_expression_preimage(input, lhs, rel, rhs, expected))
          return false;
      }
    }
    if (input != saved || !input.OK()) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001026
*/
bool
open_expression_preimage_unattained_upper_value() {
  const Variable A(0), B(1), C(2);
  for (int sign : {-1, 1}) {
    TBox input(3);
    input.add_constraint(sign > 0 ? A >= 0 : A > 0);
    input.add_constraint(sign > 0 ? A < 1 : A <= 1);
    input.add_constraint(B >= -2);
    input.add_constraint(B <= 2);
    input.add_constraint(C == -3);
    const TBox saved(input);
    Rational_Box expected(3);
    expected.add_constraint(B >= -2);
    expected.add_constraint(C == -3);
    expected.add_constraint(sign > 0 ? 2*B < 3 : 2*B < 1);
    // The LHS supremum is 3 (positive sign) or 1 (negative sign),
    // unattained in either case. Existence requires a strict B upper face.
    for (Relation_Symbol rel : {GREATER_OR_EQUAL, GREATER_THAN}) {
      for (Representation representation : {DENSE, SPARSE}) {
        const Linear_Expression lhs(sign*2*A + 1 + 0*C, representation);
        const Linear_Expression rhs(2*B + 0*C, representation);
        if (!check_expression_preimage(input, lhs, rel, rhs, expected))
          return false;
      }
    }
    if (input != saved || !input.OK()) return false;
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001022
*/
template <typename Update>
bool preimage_rejection_preserves_state(Update update, const char* method) {
  const Variable x(0), y(1);
  for (bool empty : {false, true}) {
    TBox actual(2, empty ? EMPTY : UNIVERSE);
    actual.add_constraint(x >= 0);
    actual.add_constraint(x <= 2);
    actual.add_constraint(y == 3);
    const TBox before(actual);
    bool rejected = false;
    try { update(actual); }
    catch (const std::invalid_argument& e) {
      rejected = true;
      nout << e.what() << '\n';
      if (std::string(e.what()).find(method) == std::string::npos) return false;
    }
    if (!rejected || actual != before || !actual.OK()) return false;
    actual.affine_preimage(x, x + 1);
    TBox expected(2, empty ? EMPTY : UNIVERSE);
    expected.add_constraint(x >= -1);
    expected.add_constraint(x <= 1);
    expected.add_constraint(y == 3);
    if (actual != expected || !actual.OK()) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001024
*/
bool variable_preimage_rejects_invalid_updates_without_mutation() {
  const Variable x(0), outside(2);
  const char* const method = "generalized_affine_preimage";
  return preimage_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_preimage(x, EQUAL, x + 1, 0); }, method)
    && preimage_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_preimage(x, EQUAL, outside); }, method)
    && preimage_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_preimage(outside, EQUAL, x); }, method)
    && preimage_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_preimage(x, NOT_EQUAL, x); }, method);
}

/*!
  @verifies PPL-SPEC-001026
*/
bool zero_dimensional_constant_relation_preimages() {
  for (int rhs : {1, 2, 3}) {
    for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                     GREATER_OR_EQUAL, GREATER_THAN}) {
      const bool true_relation = relation == LESS_THAN ? 2 < rhs
        : relation == LESS_OR_EQUAL ? 2 <= rhs
        : relation == EQUAL ? 2 == rhs
        : relation == GREATER_OR_EQUAL ? 2 >= rhs : 2 > rhs;
      for (bool initially_empty : {false, true}) {
        TBox actual(0, initially_empty ? EMPTY : UNIVERSE);
        actual.generalized_affine_preimage(Linear_Expression(2), relation,
                                            Linear_Expression(rhs));
        if (actual.space_dimension() != 0
            || actual.is_empty() != (initially_empty || !true_relation)
            || !actual.OK()) return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(compatible_constant_lower_update_forgets_target);
DO_TEST(incompatible_constant_upper_update_has_empty_preimage);
DO_TEST(negative_self_upper_update_reverses_post_lower_bound);
DO_TEST(positive_self_upper_update_translates_post_lower_bound);
DO_TEST(double_self_upper_update_halves_post_lower_bound);
DO_TEST_MAY_OVERFLOW_IF_INEXACT(negative_double_self_upper_update_derives_upper_bound, TBox);
DO_TEST_MAY_OVERFLOW_IF_INEXACT(fixed_positive_contributor_shifts_negative_self_preimage, TBox);
DO_TEST(fixed_negative_contributor_shifts_negative_self_preimage);
DO_TEST(positive_other_contributor_matches_polyhedral_preimage);
DO_TEST(negative_other_contributor_matches_polyhedral_preimage);
DO_TEST_F8_MAY_OVERFLOW_IF_INEXACT(negative_denominator_unbounded_contributor_matches_oracle, TBox);
DO_TEST(negative_denominator_bounded_contributor_matches_oracle);
DO_TEST(negative_denominator_lower_update_uses_upper_post_endpoint);
DO_TEST(negative_denominator_lower_update_with_negative_other_slope);
DO_TEST_MAY_OVERFLOW_IF_INEXACT(unbounded_post_upper_direction_matches_polyhedral_preimage, TBox);
DO_TEST(strictness_and_denominator_signs_select_correct_preimage_endpoint);
DO_TEST(unbounded_relevant_post_endpoint_leaves_source_unrestricted);
DO_TEST(constant_rhs_preimage_distinguishes_strict_and_nonstrict_relations);
DO_TEST(rhs_independent_of_updated_axes_forgets_all_old_targets);
DO_TEST(partially_overlapping_rhs_filters_old_contributor);
DO_TEST(difference_equality_preimage_has_universe_updated_coordinate_hull);
DO_TEST(constant_update_contradiction_survives_target_projection);
DO_TEST(constant_lhs_preimage_is_ordinary_filtering);
DO_TEST(invalid_expression_preimages_preserve_input_and_diagnostic);
  DO_TEST(open_expression_preimage_positive_equality);
  DO_TEST(open_expression_preimage_negative_equality);
  DO_TEST(open_expression_preimage_unattained_lower_value);
  DO_TEST(open_expression_preimage_unattained_upper_value);
  DO_TEST(variable_preimage_rejects_invalid_updates_without_mutation);
  DO_TEST(zero_dimensional_constant_relation_preimages);
END_MAIN
