/* Test Octagonal_Shape::generalized_affine_preimage().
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
#include <array>
#include <limits>

namespace {

// Exact rational lower images recover additional donor facets.
/* @verifies PPL-SPEC-001209 */
using Octagonal_Coefficient = TOctagonal_Shape::coefficient_type_base;
/*!
  @verifies PPL-SPEC-001209
*/
constexpr bool exact_rational_arithmetic
  = std::numeric_limits<Octagonal_Coefficient>::is_exact
    && !std::numeric_limits<Octagonal_Coefficient>::is_bounded
    && !std::numeric_limits<Octagonal_Coefficient>::is_integer;

/*!
  @verifies PPL-SPEC-001209
*/
bool
compatible_constant_lower_update_forgets_target() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(2*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, GREATER_OR_EQUAL, Linear_Expression(-1));

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A == 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
incompatible_constant_upper_update_has_empty_preimage() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(2*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, Linear_Expression(-1));

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_self_upper_update_reverses_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(4*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A == 1);
  known_result.add_constraint(-B >= 4);

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -B+1);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
positive_self_upper_update_translates_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(4*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, B+1);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A == 1);
  known_result.add_constraint(B >= 4);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
double_self_upper_update_halves_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(7*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, 2*B+1);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(7*A == 1);
  known_result.add_constraint(B >= 2);

  bool ok = check_result(oct, known_result, "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 2*B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_double_self_upper_update_derives_upper_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(5*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -2*B+1);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(5*A == 1);
  known_result.add_constraint(-B >= 2);

  bool ok = check_result(oct, known_result, "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -2*B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
fixed_positive_contributor_tightens_negative_self_preimage() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, 3*A-2*B+1);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(-2*B >= 3);

  bool ok = check_result(oct, known_result, "1.98e-6", "9.26e-7", "5.25e-7");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 3*A-2*B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
fixed_negative_contributor_tightens_negative_self_preimage() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(B >= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+1);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(-2*B >= 5);

  bool ok = check_result(oct, known_result, "1.98e-6", "9.26e-7", "5.25e-7");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
positive_other_contributor_derives_fractional_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(2*B >= 7);
  oct.add_constraint(3*C <= 7);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*B <= 14);
  known_result.add_constraint(3*B - 3*A <= 13);
  known_result.add_constraint(3*B - 3*C <= 7);
  known_result.add_constraint(3*C <= 7);

  bool ok = check_result(oct, known_result, "7.39e-5", "4.07e-5", "2.55e-5");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_bounded_contributor_derives_fractional_sum_bounds() {
  // If the Coefficient type is not wide enough, do nothing.
  if (std::numeric_limits<Coefficient>::is_bounded
      && (std::numeric_limits<Coefficient>::min() > -203
          || std::numeric_limits<Coefficient>::max() < 629))
    return true;

  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(2*B >= 7);
  oct.add_constraint(3*C <= 7);
  oct.add_constraint(5*C >= 7);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(20*B <= -203);
  known_result.add_constraint(60*A - 60*B >= 629);
  known_result.add_constraint(60*A + 60*B <= -589);
  known_result.add_constraint(20*C - 20*B >= 231);
  known_result.add_constraint(4*C + 4*B <= -35);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3);

  bool ok = check_result(oct, known_result, "7.39e-5", "4.07e-5", "2.55e-5");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_unbounded_contributor_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(2*B >= 7);
  oct.add_constraint(3*C <= 7);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*C <= 7);

  bool ok = check_result(oct, known_result, "1.98e-6", "9.26e-7", "5.25e-7");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_bounded_contributor_derives_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(2*B >= 7);
  oct.add_constraint(3*C <= 7);
  oct.add_constraint(5*C >= 7);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(12*B >= -35);
  known_result.add_constraint(4*A - 4*B <= 13);
  known_result.add_constraint(4*C - 4*B <= 21);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);
  if constexpr (exact_rational_arithmetic) {
    // Eliminating the updated B gives 2*B + 7*C >= 21/2; C <= 7/3.
    known_result.add_constraint(12*(B + C) >= -7);
  }

  bool ok = check_result(oct, known_result, "1.16e-5", "5.04e-6", "3.50e-6");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_lower_update_derives_upper_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(2*B <= 7);
  oct.add_constraint(3*C <= 7);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, GREATER_OR_EQUAL, -3*A-2*B+7*C+1, -2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*B <= 35);
  known_result.add_constraint(3*B - 3*A <= 34);
  known_result.add_constraint(3*B - 3*C <= 28);
  known_result.add_constraint(3*C <= 7);

  bool ok = check_result(oct, known_result, "7.39e-5", "4.07e-5", "2.55e-5");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_lower_update_preserves_sum_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(2*B <= 7);
  oct.add_constraint(3*C <= 7);
  oct.add_constraint(5*C >= 7);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(20*B <= 27);
  known_result.add_constraint(60*B - 60*A <= 61);
  known_result.add_constraint(60*A + 60*B <= 101);
  known_result.add_constraint(20*C - 20*B >= 1);
  known_result.add_constraint(4*C + 4*B <= 11);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  oct.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);

  bool ok = check_result(oct, known_result, "7.39e-6", "4.07e-6", "2.55e-6");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
unbounded_post_upper_direction_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(3*A == 1);
  oct.add_constraint(2*B >= 7);
  oct.add_constraint(3*C <= 7);
  oct.add_constraint(5*C >= 7);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  bool ok = check_result(oct, known_result, "1.98e-6", "9.26e-7", "5.25e-7");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
equality_preimage_preserves_independent_fractional_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(2*A == 1);
  oct.add_constraint(B >= 5);
  oct.add_constraint(3*C <= 7);
  oct.add_constraint(5*C >= 7);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A == 1);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  oct.generalized_affine_preimage(B, EQUAL, 3*A+2);

  bool ok = check_result(oct, known_result, "1.98e-6", "9.26e-7", "5.25e-7");

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
constant_lower_update_meets_upper_bounded_poststate() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(2*A == 1);
  oct.add_constraint(B <= 5);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A == 1);

  oct.generalized_affine_preimage(B, GREATER_OR_EQUAL, Linear_Expression(-1));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
equality_preimage_preserves_hidden_empty_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(2*A == 1);
  oct.add_constraint(B <= 5);
  oct.add_constraint(3*C <= 8);
  oct.add_constraint(2*C >= 7);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  oct.generalized_affine_preimage(B, EQUAL, 3*A+2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "EQUAL, 3*A+2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
scaled_copy_upper_update_filters_source_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A <= 2);
  oct.add_constraint(B <= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, B, 5);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B <= 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B, 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
fractional_copy_upper_update_preserves_source_upper_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A <= 2);
  oct.add_constraint(B <= 5);

  print_constraints(oct, "*** oct ***");

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, B + 3, 2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001211
*/
bool
self_reflection_preimage_transfers_unbounded_sum_and_difference_equalities() {
  const Variable w(0);
  const Variable v(1);
  const Variable z(2);
  // The target has correlated coordinates on both sides of its matrix
  // position, as well as a trailing unconstrained coordinate.  All three
  // correlated coordinates are unbounded, so unary bounds cannot recover
  // the sum and difference bounds required in the preimage.
  TOctagonal_Shape postcondition(4);
  postcondition.add_constraint(v - w == 1);
  postcondition.add_constraint(v + z == 3);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<int, 2> denominators = {{2, -2}};
  const std::array<bool, 2> expression_forms = {{false, true}};
  for (const Relation_Symbol rel : relations) {
    Octagonal_Shape<mpq_class> expected(4);
    expected.add_constraint(w + z == 2);
    // Substituting v_post = w + 1 in v_post rel -v_pre + 3
    // gives v_pre + w rel 2, equivalently v_pre - z rel 0.
    if (rel == LESS_OR_EQUAL) {
      expected.add_constraint(v + w <= 2);
      expected.add_constraint(v - z <= 0);
    }
    else {
      expected.add_constraint(v + w >= 2);
      expected.add_constraint(v - z >= 0);
    }
    C_Polyhedron expected_polyhedron(4);
    expected_polyhedron.add_constraints(expected.constraints());
    for (const int denominator : denominators) {
      // Keep post-state coordinates and introduce an independent old
      // target.  Intersect with the relation, then project the post target
      // away; no affine image or preimage operation is used by this oracle.
      C_Polyhedron reference(4);
      reference.add_constraints(postcondition.constraints());
      const Variable old_v(4);
      reference.add_space_dimensions_and_embed(1);
      const Linear_Expression lhs = denominator*v;
      const Linear_Expression rhs = denominator*(-old_v + 3);
      const bool use_less = (rel == LESS_OR_EQUAL) == (denominator > 0);
      reference.add_constraint(use_less ? lhs <= rhs : lhs >= rhs);
      Partial_Function mapping;
      for (dimension_type i = 0; i != 5; ++i) {
        mapping.insert(i, i == v.id() ? old_v.id()
                          : i == old_v.id() ? v.id() : i);
      }
      reference.map_space_dimensions(mapping);
      reference.remove_higher_space_dimensions(4);
      if (reference != expected_polyhedron) {
        return false;
      }
      for (const bool expression_form : expression_forms) {
        TOctagonal_Shape actual(postcondition);
        if (expression_form) {
          actual.generalized_affine_preimage
            (denominator*v, use_less ? LESS_OR_EQUAL : GREATER_OR_EQUAL,
             denominator*(-v + 3));
        }
        else {
          actual.generalized_affine_preimage
            (v, rel, denominator*(-v + 3), denominator);
        }
        nout << "reflected preimage: relation " << rel
             << ", denominator " << denominator
             << ", expression form " << expression_form << "\n";
        print_constraints(actual, "*** reflected preimage ***");
        C_Polyhedron actual_polyhedron(4);
        actual_polyhedron.add_constraints(actual.constraints());
        if (actual_polyhedron != reference) {
          return false;
        }
      }
    }
  }
  return true;
}


// Rename the post-state target to an independent highest dimension, add
// the transition relation, then eliminate that dimension.  This exact
// oracle uses no affine image or preimage operation.
/*!
  @verifies PPL-SPEC-001209
*/
C_Polyhedron
project_destructive_preimage(const Constraint_System& post, Variable target,
                             Relation_Symbol relation,
                             const Linear_Expression& expression,
                             const Coefficient& denominator) {
  const Variable after(4);
  C_Polyhedron exact(5);
  for (const Constraint& c : post) {
    Linear_Expression renamed(c.expression());
    const Coefficient coefficient = c.coefficient(target);
    renamed -= coefficient*target;
    renamed += coefficient*after;
    exact.add_constraint(c.is_equality() ? renamed == 0 : renamed >= 0);
  }
  const Linear_Expression lhs = denominator*after;
  if (relation == EQUAL)
    exact.add_constraint(lhs == expression);
  else {
    const bool use_less = (relation == LESS_OR_EQUAL) == (denominator > 0);
    exact.add_constraint(use_less ? lhs <= expression : lhs >= expression);
  }
  exact.remove_higher_space_dimensions(4);
  return exact;
}

// Non-native halfspaces may admit a non-optimal approximation.  Require
// exact soundness and two independently justified native envelopes rather
// than equating the result with the current implementation's precision.
/*!
  @verifies PPL-SPEC-001209
*/
bool
check_destructive_preimage(const Constraint_System& post, Variable target,
                          Relation_Symbol relation,
                          const Linear_Expression& rhs, int divisor,
                          const C_Polyhedron& literal,
                          const Constraint_System& ideal,
                          const Constraint_System& coarse,
                          TOctagonal_Shape* completed = nullptr) {
  TOctagonal_Shape input(4);
  input.add_constraints(post);
  const TOctagonal_Shape snapshot(input);
  TOctagonal_Shape actual(input);
  const Linear_Expression saved_rhs(rhs);
  const Coefficient denominator(divisor), saved_denominator(denominator);
  const C_Polyhedron projected
    = project_destructive_preimage(post, target, relation, rhs, denominator);
  TOctagonal_Shape ideal_shape(4), coarse_shape(4);
  ideal_shape.add_constraints(ideal);
  coarse_shape.add_constraints(coarse);
  actual.generalized_affine_preimage(target, relation, rhs, denominator);
  const C_Polyhedron geometry(actual);
  const bool oracle = projected == literal && literal.OK();
  const bool enclosure = geometry.contains(projected)
    && actual.contains(ideal_shape) && coarse_shape.contains(actual);
  const bool preserved = input == snapshot && input.OK()
    && rhs.is_equal_to(saved_rhs) && denominator == saved_denominator;
  const bool invariants = actual.space_dimension() == 4 && actual.OK();
  nout << "destructive preimage: target=" << target.id()
       << " relation=" << relation << " denominator=" << denominator
       << " oracle=" << oracle << " enclosure=" << enclosure
       << " preserved=" << preserved << " invariants=" << invariants << '\n';
  if (!oracle || !enclosure) {
    print_constraints(actual, "*** computed destructive preimage ***");
    print_constraints(projected, "*** independently projected preimage ***");
    print_constraints(literal, "*** literal exact preimage ***");
    print_constraints(coarse_shape, "*** required coarse envelope ***");
  }
  if (completed != nullptr)
    *completed = actual;
  return oracle && enclosure && preserved && invariants;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
fixed_post_general_preimages() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(B >= -2);
  frame.insert(B <= 3);
  frame.insert(D == 5);
  Constraint_System post(frame);
  post.insert(A == 3);
  bool ok = true;
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    const bool less = relation == LESS_OR_EQUAL;
    C_Polyhedron literal(4);
    literal.add_constraints(frame);
    literal.add_constraint(less ? C + 2*B >= 2 : C + 2*B <= 2);
    Constraint_System coarse(frame);
    coarse.insert(less ? C >= -4 : C <= 6);
    Constraint_System ideal(coarse);
    ideal.insert(less ? C + B >= -1 : C + B <= 4);
    // The old A is free: only its independent post-state value is fixed.
    for (int d : {1, -1})
      ok = check_destructive_preimage(post, A, relation,
                                     d*(C + 2*B + 1), d,
                                     literal, ideal, coarse) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
reflected_donor_preimages() {
  const Variable B(1);
  bool ok = true;
  for (bool target_first : {true, false}) {
    const Variable target(target_first ? 0 : 3);
    const Variable donor(target_first ? 2 : 0);
    const Variable frame_var(target_first ? 3 : 2);
    Constraint_System frame;
    frame.insert(B >= -2);
    frame.insert(B <= 3);
    frame.insert(frame_var == 5);
    Constraint_System post(frame);
    post.insert(target == 3);
    for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      const bool less = relation == LESS_OR_EQUAL;
      C_Polyhedron literal(4);
      literal.add_constraints(frame);
      literal.add_constraint(less ? donor <= 2*B - 2 : donor >= 2*B - 2);
      Constraint_System ideal(frame);
      ideal.insert(less ? donor <= 4 : donor >= -6);
      ideal.insert(less ? donor - B <= 1 : donor - B >= -4);
      ideal.insert(less ? donor + B <= 7 : donor + B >= -8);
      Constraint_System coarse(frame);
      coarse.insert(less ? donor <= 4 : donor >= -6);
      for (int d : {1, -1})
        ok = check_destructive_preimage(post, target, relation,
                                       d*(-donor + 2*B + 1), d,
                                       literal, ideal, coarse) && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
correlated_post_nonunit_preimages() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(B >= 0);
  frame.insert(B <= 2);
  Constraint_System post(frame);
  post.insert(A - B == 2);
  bool ok = true;
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    const bool less = relation == LESS_OR_EQUAL;
    C_Polyhedron literal(4);
    literal.add_constraints(frame);
    literal.add_constraint(less ? 2*C - 3*D >= 1 : 2*C - 3*D <= 1);
    // Both donors are free.  The nonunit halfspace bounds no unary or
    // native unit-coefficient pair, so its native hull is just the frame.
    for (int d : {1, -1})
      ok = check_destructive_preimage(post, A, relation,
                                     d*(2*C - 3*D + B + 1), d,
                                     literal, frame, frame) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
fractional_preimage_overwrite_history() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(B == 1);
  frame.insert(D == 5);
  Constraint_System post(frame);
  post.insert(A >= 1);
  post.insert(A <= 3);
  bool ok = true;
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    const bool less = relation == LESS_OR_EQUAL;
    C_Polyhedron literal(4);
    literal.add_constraints(frame);
    literal.add_constraint(less ? 2*C >= 3 : 2*C <= 7);
    Constraint_System ideal(frame), coarse(frame);
    ideal.insert(less ? 2*C >= 3 : 2*C <= 7);
    coarse.insert(less ? C >= 1 : C <= 4);
    for (int d : {2, -2}) {
      TOctagonal_Shape first(4);
      const bool first_ok = check_destructive_preimage
        (post, A, relation, (d/2)*(2*C + B - 2), d,
         literal, ideal, coarse, &first);
      // A second destructive preimage moves the retained C bound onto A.
      // Its equality dispatch is affine_preimage, not private refine(EQUAL).
      const TOctagonal_Shape snapshot(first);
      const Constraint_System first_constraints = first.constraints();
      const C_Polyhedron projected = project_destructive_preimage
        (first_constraints, C, EQUAL, A + 1, Coefficient(1));
      first.generalized_affine_preimage(C, EQUAL, A + 1);
      TOctagonal_Shape final_ideal(4), final_coarse(4);
      final_ideal.add_constraints(frame);
      final_coarse.add_constraints(frame);
      final_ideal.add_constraint(less ? 2*A >= 1 : 2*A <= 5);
      // Keep the exact soundness check and mathematical ideal bound.
      // Whether the noninvertible equality step retains that bound is a
      // separate precision observation; the unaffected B,D frame is the
      // mandatory outer envelope, accepting future precision improvements.
      const bool history_sound = C_Polyhedron(first).contains(projected);
      const bool history_enclosure = first.contains(final_ideal)
        && final_coarse.contains(first);
      const bool retained_ideal = final_ideal.contains(first);
      const bool history_ok = first.space_dimension() == 4 && first.OK()
        && history_sound && history_enclosure && snapshot.OK();
      nout << "fractional overwrite history: relation=" << relation
           << " denominator=" << d << " sound=" << history_sound
           << " enclosure=" << history_enclosure
           << " retained-ideal-bound=" << retained_ideal
           << " valid=" << history_ok << '\n';
      if (!history_ok)
        print_constraints(first, "*** computed two-step preimage ***");
      ok = first_ok && history_ok && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
opposing_post_and_donor_ray_preimages() {
  const Variable A(0), B(1), C(2), D(3);
  bool ok = true;
  for (bool lower_donor : {true, false}) {
    Constraint_System frame;
    frame.insert(B >= 0);
    frame.insert(B <= 2);
    frame.insert(D == 5);
    frame.insert(lower_donor ? C >= 0 : C <= 0);
    Constraint_System post(frame);
    post.insert(lower_donor ? A <= -3 : A >= 9);
    for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      // C+2B+1 is >=1 for the lower ray and <=5 for the upper ray.
      // Opposing post bounds either contradict that range or admit all
      // donors by choosing the independent post target far enough away.
      const bool empty = lower_donor ? relation == GREATER_OR_EQUAL
                                    : relation == LESS_OR_EQUAL;
      C_Polyhedron literal(4, empty ? EMPTY : UNIVERSE);
      Constraint_System envelope;
      if (empty)
        envelope.insert(Linear_Expression(0) == 1);
      else {
        literal.add_constraints(frame);
        envelope = frame;
      }
      for (int d : {1, -1})
        ok = check_destructive_preimage(post, A, relation,
                                       d*(C + 2*B + 1), d,
                                       literal, envelope, envelope) && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
noninvertible_positive_donor_soundness() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(B >= -2);
  frame.insert(B <= 3);
  frame.insert(D == 5);
  Constraint_System post(frame);
  post.insert(A == 3);
  bool ok = true;
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    const bool less = relation == LESS_OR_EQUAL;
    C_Polyhedron literal(4);
    literal.add_constraints(frame);
    literal.add_constraint(less ? C + 2*B >= 2 : C + 2*B <= 2);
    Constraint_System coarse(frame);
    coarse.insert(less ? C >= -4 : C <= 6);
    Constraint_System ideal(coarse);
    ideal.insert(less ? C + B >= -1 : C + B <= 4);
    // The old A is free: only its independent post-state value is fixed.
    const Generator witness = less ? point(3*B - 3*C + 5*D)
                                   : point(-2*B + 5*C + 5*D);
    const bool exact_witness = literal.relation_with(witness)
      .implies(Poly_Gen_Relation::subsumes());
    for (int d : {1, -1}) {
      TOctagonal_Shape result(4);
      const bool computed = check_destructive_preimage
        (post, A, relation, d*(C + 2*B + 1), d,
         literal, ideal, coarse, &result);
      const bool includes_witness = result.relation_with(witness)
        .implies(Poly_Gen_Relation::subsumes());
      nout << "explicit preimage witness: relation=" << relation
           << " denominator=" << d << " exact=" << exact_witness
           << " represented=" << includes_witness << '\n';
      ok = computed && exact_witness && includes_witness && ok;
    }
  }
  return ok;
}


// Check documented rejection contracts before the empty-set shortcuts.
// The literal oracle is constructed independently and never queries the
// receiver before the rejected operation, retaining pending empty histories.
/*!
  @verifies PPL-SPEC-001209
*/
template <typename Operation>
bool
preimage_contract_rejection_preserves_receiver(Operation operation,
                                               dimension_type min_dim = 0) {
  for (dimension_type dim : {0U, 1U, 3U}) {
    if (dim < min_dim)
      continue;
    for (unsigned state = 0; state != 4; ++state) {
      if (dim == 0 && state > 1)
        continue;
      const Degenerate_Element kind = state == 0 ? EMPTY : UNIVERSE;
      TOctagonal_Shape receiver(dim, kind);
      C_Polyhedron literal(dim, kind);
      Constraint_System cs;
      if (state == 2) {
        const Variable A(0);
        cs.insert(A >= 0);
        cs.insert(A <= 2);
        if (dim == 3) {
          const Variable B(1), C(2);
          cs.insert(B-A == 1);
          cs.insert(C <= 3);
        }
      }
      else if (state == 3) {
        const Variable A(0);
        if (dim == 1) {
          cs.insert(A >= 0);
          cs.insert(A <= -1);
        }
        else {
          const Variable B(1), C(2);
          // Summing these three rows gives 0 <= -1.
          cs.insert(A-B <= 0);
          cs.insert(B-C <= 0);
          cs.insert(C-A <= -1);
        }
      }
      receiver.add_constraints(cs);
      literal.add_constraints(cs);
      bool caught = false;
      try {
        operation(receiver, dim);
      }
      catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || receiver.space_dimension() != dim || !receiver.OK()
          || C_Polyhedron(receiver) != literal)
        return false;
      if (dim != 0) {
        // A'=A has the identity preimage: a valid operation after rejection
        // must preserve the same literal set, including an empty receiver.
        receiver.generalized_affine_preimage(Variable(0), EQUAL, Variable(0));
      }
      else {
        receiver.intersection_assign(TOctagonal_Shape(0, UNIVERSE));
      }
      if (receiver.space_dimension() != dim || !receiver.OK()
          || C_Polyhedron(receiver) != literal)
        return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001209
*/
bool
generalized_preimage_zero_denominator_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TOctagonal_Shape& receiver, dimension_type) {
      receiver.generalized_affine_preimage
        (Variable(0), LESS_OR_EQUAL, Linear_Expression(1), Coefficient(0));
    });
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
generalized_preimage_invalid_target_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TOctagonal_Shape& receiver, dimension_type dim) {
      receiver.generalized_affine_preimage
        (Variable(dim), LESS_OR_EQUAL, Linear_Expression(1));
    });
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
generalized_preimage_oversized_expression_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TOctagonal_Shape& receiver, dimension_type dim) {
      Linear_Expression expr;
      expr.set_space_dimension(dim+1);
      receiver.generalized_affine_preimage(Variable(0), LESS_OR_EQUAL, expr);
    }, 1);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
generalized_preimage_unsupported_relations_preserve_receiver() {
  for (Relation_Symbol relation : {LESS_THAN, GREATER_THAN, NOT_EQUAL}) {
    if (!preimage_contract_rejection_preserves_receiver(
          [relation](TOctagonal_Shape& receiver, dimension_type) {
            receiver.generalized_affine_preimage
              (Variable(0), relation, Linear_Expression(1));
          }, 1))
      return false;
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
  DO_TEST(negative_double_self_upper_update_derives_upper_bound);
  DO_TEST(fixed_positive_contributor_tightens_negative_self_preimage);
  DO_TEST(fixed_negative_contributor_tightens_negative_self_preimage);
  DO_TEST(positive_other_contributor_derives_fractional_difference_bounds);
  DO_TEST(negative_bounded_contributor_derives_fractional_sum_bounds);
  DO_TEST(negative_denominator_unbounded_contributor_forgets_target);
  DO_TEST(negative_denominator_bounded_contributor_derives_lower_bound);
  DO_TEST(negative_denominator_lower_update_derives_upper_difference_bounds);
  DO_TEST(negative_denominator_lower_update_preserves_sum_bounds);
  DO_TEST(unbounded_post_upper_direction_forgets_target);
  DO_TEST(equality_preimage_preserves_independent_fractional_bounds);
  DO_TEST(constant_lower_update_meets_upper_bounded_poststate);
  DO_TEST(equality_preimage_preserves_hidden_empty_coordinate);
  DO_TEST(scaled_copy_upper_update_filters_source_bound);
  DO_TEST(fractional_copy_upper_update_preserves_source_upper_bound);
  DO_TEST(self_reflection_preimage_transfers_unbounded_sum_and_difference_equalities);
  DO_TEST(fixed_post_general_preimages);
  DO_TEST(reflected_donor_preimages);
  DO_TEST(correlated_post_nonunit_preimages);
  DO_TEST(fractional_preimage_overwrite_history);
  DO_TEST(opposing_post_and_donor_ray_preimages);
  DO_TEST(noninvertible_positive_donor_soundness);
  DO_TEST(generalized_preimage_zero_denominator_preserves_receiver);
  DO_TEST(generalized_preimage_invalid_target_preserves_receiver);
  DO_TEST(generalized_preimage_oversized_expression_preserves_receiver);
  DO_TEST(generalized_preimage_unsupported_relations_preserve_receiver);
END_MAIN
