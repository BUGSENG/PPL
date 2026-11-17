/* Test Octagonal_Shape::generalized_affine_image().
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
#include <utility>
#include "rationalreference.hh"
#include <initializer_list>
#include <limits>

namespace {

/*!
  @verifies PPL-SPEC-001208
*/
bool
lower_update_transfers_offset_difference() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B <= 5);
  oct.add_constraint(A <= B);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B - A >= 2);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, A+2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, A+2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
equality_update_matches_affine_translation() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B >= 0);
  oct.add_constraint(A - B >= 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);

  oct.generalized_affine_image(A, EQUAL, A + 2);

  known_result.affine_image(A, A + 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image"
                    "(A, EQUAL, A + 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
relational_update_preserves_explicit_empty_input() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.generalized_affine_image(A, LESS_OR_EQUAL, B + 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image"
                    "(A, LESS_OR_EQUAL, B + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
self_lower_update_preserves_projected_other_axis_interval() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(x >= 2);
  oct.add_constraint(x - y <= 3);
  oct.add_constraint(y <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= 1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(- y <= 1);

  oct.generalized_affine_image(x, GREATER_OR_EQUAL, 2*x - 2, 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(x,"
                         "GREATER_OR_EQUAL, 2*x - 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
other_axis_lower_update_preserves_source_interval() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(3);
  oct.add_constraint(x >= 2);
  oct.add_constraint(x - y <= 3);
  oct.add_constraint(y <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= 2);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(x - y <= 1);

  oct.generalized_affine_image(y, GREATER_OR_EQUAL, 2*x - 2, 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(y, "
                         "GREATER_OR_EQUAL, 2*x - 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
constant_update_preserves_hidden_emptiness() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= 4);
  oct.add_constraint(x <= -6);
  oct.add_constraint(y == 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2 , EMPTY);

  oct.generalized_affine_image(y, LESS_OR_EQUAL, Linear_Expression(2));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(y, "
                         "LESS_OR_EQUAL, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
constant_equality_update_preserves_empty_input() {
  Variable x(0);
  //  Variable y(1);

  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);

  oct.generalized_affine_image(x, EQUAL, Linear_Expression(6));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(x, EQUAL, 6) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
constant_upper_update_replaces_target_halfspace() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A <= 3);

  oct.generalized_affine_image(A, LESS_OR_EQUAL, Linear_Expression(3));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(A, "
                         "LESS_OR_EQUAL, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
constant_equality_update_matches_affine_assignment() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B >= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(B, Linear_Expression(5));

  oct.generalized_affine_image(B, EQUAL, Linear_Expression(5));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, EQUAL, 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
constant_lower_update_forgets_old_sum_equality() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A + B == 0);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(B <= 1);

  oct.generalized_affine_image(A, GREATER_OR_EQUAL, Linear_Expression(2));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(A, "
                         "GREATER_OR_EQUAL, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
self_upper_translation_preserves_sum_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(C + A <= 3);
  known_result.add_constraint(C + B <= 3);

  oct.generalized_affine_image(C, LESS_OR_EQUAL, C + 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(C, "
                         "LESS_OR_EQUAL, C + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
self_equality_translation_matches_affine_image() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(C, C + 1);

  oct.generalized_affine_image(C, EQUAL, C + 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(C, "
                    "EQUAL, C+1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
self_lower_translation_preserves_difference_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B - A >= -2);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(C + A <= 2);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, B - 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                         "GREATER_OR_EQUAL, B - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
other_axis_upper_update_retains_difference_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= C + 3);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(C + A <= 2);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, C + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                         "LESS_OR_EQUAL, C + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
other_axis_equality_update_matches_affine_copy() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <=2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(B, C + 3);

  oct.generalized_affine_image(B, EQUAL, C + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, EQUAL, C+3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
self_upper_translation_removes_old_lower_endpoint() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(B <= 4);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, B + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, B + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_denominator_copy_upper_update_creates_sum_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(B + C <= -3);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, C + 3, -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, C + 3, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_denominator_first_axis_copy_creates_sum_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(A + B <= -3);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, A + 3, -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, A + 3, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
positive_copy_lower_update_creates_difference_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(B - A >= 3);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, A + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, A + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_denominator_first_axis_copy_creates_sum_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(A + B >= -3);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, A + 3, -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, A + 3, -1) ***");

  return ok;
}


// These images overwrite only the target. Literal bounds are derived from
// the independent donor intervals; the polyhedral control checks soundness.
/*!
  @verifies PPL-SPEC-001208
*/
bool
check_donor_image(const Constraint_System& input,
                  const Variable target, const Relation_Symbol relation,
                  const Linear_Expression& expression, const int denominator,
                  const Constraint_System& literal,
                  TOctagonal_Shape* completed = nullptr,
                  const Constraint_System* envelope = nullptr) {
  TOctagonal_Shape actual(input);
  const TOctagonal_Shape original(actual);
  const TOctagonal_Shape expected(literal);
  Rational_Reference::Polyhedron concrete(input);
  concrete.unconstrain(target);
  const Linear_Expression left = denominator*target;
  if (relation == EQUAL) {
    concrete.add_constraint(left == expression);
  }
  else if ((relation == LESS_OR_EQUAL) == (denominator > 0)) {
    concrete.add_constraint(left <= expression);
  }
  else {
    concrete.add_constraint(left >= expression);
  }
  actual.generalized_affine_image(target, relation, expression, denominator);
  bool precision_ok;
  if (envelope == nullptr) {
    precision_ok = actual == expected;
  }
  else {
    const TOctagonal_Shape coarse(*envelope);
    precision_ok = actual.contains(expected) && coarse.contains(actual)
      && coarse.OK();
  }
  const bool shape_ok = precision_ok && actual.OK();
  const bool original_ok = original == TOctagonal_Shape(input) && original.OK();
  const Rational_Reference::Polyhedron represented(actual.constraints());
  const bool sound = represented.contains(concrete);
  nout << "donor image: relation=" << relation
       << ", denominator=" << denominator
       << ", shape_ok=" << shape_ok << ", sound=" << sound
       << ", original_ok=" << original_ok << endl;
  print_constraints(actual, "Actual donor image");
  print_constraints(expected, "Literal donor image");
  if (completed != nullptr) {
    *completed = actual;
  }
  return shape_ok && sound && original_ok;
}

// A free donor leaves only the bounded residual A-C in [-3,7].
/*!
  @verifies PPL-SPEC-001208
*/
bool
free_positive_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(D == 5);
    if (relation != GREATER_OR_EQUAL) {
      literal.insert(A-C <= 7);
    }
    if (relation != LESS_OR_EQUAL) {
      literal.insert(A-C >= -3);
    }
    if (!check_donor_image(input, A, relation, C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// Reflection leaves A+C in [-3,7], which only the octagonal domain retains.
/*!
  @verifies PPL-SPEC-001208
*/
bool
free_negative_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(D == 5);
    if (relation != GREATER_OR_EQUAL) {
      literal.insert(A+C <= 7);
    }
    if (relation != LESS_OR_EQUAL) {
      literal.insert(A+C >= -3);
    }
    if (!check_donor_image(input, A, relation, -C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// The later target has residual D-A=-2C+3 in [-1,5], for either denominator sign.
/*!
  @verifies PPL-SPEC-001208
*/
bool
reverse_scaled_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  const int signs[] = {-1, 1};
  for (const Relation_Symbol relation : relations) {
    for (const int sign : signs) {
      Constraint_System input;
      input.insert(B == -1);
      input.insert(C >= -1);
      input.insert(C <= 2);
      input.insert(D == 3);
      Constraint_System literal;
      literal.insert(B == -1);
      literal.insert(C >= -1);
      literal.insert(C <= 2);
      if (relation != GREATER_OR_EQUAL) {
        literal.insert(D-A <= 5);
      }
      if (relation != LESS_OR_EQUAL) {
        literal.insert(D-A >= -1);
      }
      if (!check_donor_image(input, D, relation,
                            sign*(2*A-4*C+6), 2*sign, literal)) {
        return false;
      }
    }
  }
  return true;
}

// With C>=0, A-C is bounded and the lower A-B endpoint is -1.
/*!
  @verifies PPL-SPEC-001208
*/
bool
lower_ray_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(C >= 0);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(C >= 0);
    literal.insert(D == 5);
    if (relation != GREATER_OR_EQUAL) {
      literal.insert(A-C <= 7);
    }
    if (relation != LESS_OR_EQUAL) {
      literal.insert(A-C >= -3);
      literal.insert(A-B >= -1);
    }
    if (relation == GREATER_OR_EQUAL) {
      // The general non-octagonal update can lose donor correlations.
      // Require soundness between the ideal image and this scalar envelope,
      // so a future more precise implementation will also pass.
      Constraint_System envelope;
      envelope.insert(A >= -3);
      envelope.insert(B >= -2);
      envelope.insert(B <= 3);
      envelope.insert(C >= 0);
      envelope.insert(D == 5);
      if (!check_donor_image(input, A, relation, C+2*B+1, 1, literal,
                            nullptr, &envelope)) {
        return false;
      }
    }
    else if (!check_donor_image(input, A, relation, C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// With C<=4, the upper A-B endpoint is 8; no lower target bound is inferred.
/*!
  @verifies PPL-SPEC-001208
*/
bool
upper_ray_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(C <= 4);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(C <= 4);
    literal.insert(D == 5);
    if (relation != GREATER_OR_EQUAL) {
      literal.insert(A-C <= 7);
      literal.insert(A-B <= 8);
    }
    if (relation != LESS_OR_EQUAL) {
      literal.insert(A-C >= -3);
    }
    if (!check_donor_image(input, A, relation, C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// Two independent free donors make every unary or binary target form unbounded.
/*!
  @verifies PPL-SPEC-001208
*/
bool
two_free_donors() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= 0);
    input.insert(B <= 2);
    input.set_space_dimension(4);
    Constraint_System literal;
    literal.insert(B >= 0);
    literal.insert(B <= 2);
    literal.set_space_dimension(4);
    if (!check_donor_image(input, A, relation, 2*C-3*D+B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// A=2C+B+1 still gives no finite A+/-C bound when C is free.
/*!
  @verifies PPL-SPEC-001208
*/
bool
nonunit_free_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= 0);
    input.insert(B <= 2);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= 0);
    literal.insert(B <= 2);
    literal.insert(D == 5);
    if (!check_donor_image(input, A, relation, 2*C+B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// A=C-1/2 is followed by C=A+1, overwriting the old C and its rounded relation.
/*!
  @verifies PPL-SPEC-001208
*/
bool
fractional_donor_history() {
  const Variable A(0), B(1), C(2), D(3);
  const int signs[] = {-1, 1};
  for (const int sign : signs) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B == 1);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B == 1);
    literal.insert(D == 5);
    literal.insert(2*A-2*C == -1);
    TOctagonal_Shape actual(4);
    if (!check_donor_image(input, A, EQUAL,
                          sign*(2*C+B-2), 2*sign, literal, &actual)) {
      return false;
    }
    Constraint_System final_literal;
    final_literal.insert(B == 1);
    final_literal.insert(D == 5);
    final_literal.insert(C-A == 1);
    if (!check_donor_image(actual.constraints(), C, EQUAL,
                          A+1, 1, final_literal)) {
      return false;
    }
  }
  return true;
}

// Give pre-state coordinates separate names. This reference never invokes
// either tested abstract-domain transfer or a Polyhedron affine transfer.
/*!
  @verifies PPL-SPEC-001208
*/
Rational_Reference::Polyhedron
self_donor_exact_image(const Constraint_System& input, const Variable target,
                       const Relation_Symbol relation,
                       const Linear_Expression& expression, int denominator) {
  const dimension_type dim = 6;
  Rational_Reference::Polyhedron reference(2*dim);
  for (const auto& constraint : std::as_const(input)) {
    Linear_Expression lifted(constraint.inhomogeneous_term());
    for (dimension_type j = 0; j != dim; ++j) {
      lifted += constraint.coefficient(Variable(j))*Variable(dim+j);
    }
    reference.add_constraint(constraint.is_equality()
                             ? lifted == 0 : lifted >= 0);
  }
  Linear_Expression old_value(expression.inhomogeneous_term());
  for (dimension_type j = 0; j != dim; ++j) {
    old_value += expression.coefficient(Variable(j))*Variable(dim+j);
    if (j != target.id()) {
      reference.add_constraint(Variable(j) == Variable(dim+j));
    }
  }
  const int magnitude = denominator > 0 ? denominator : -denominator;
  const Linear_Expression transfer = magnitude*target
    - (denominator > 0 ? old_value : -old_value);
  if (relation == EQUAL) reference.add_constraint(transfer == 0);
  else if (relation == LESS_OR_EQUAL) reference.add_constraint(transfer <= 0);
  else reference.add_constraint(transfer >= 0);
  reference.remove_higher_space_dimensions(dim);
  return reference;
}

/*!
  @verifies PPL-SPEC-001208
*/
template <typename Shape>
bool
check_self_donor_image(const Constraint_System& input, const Variable target,
                       const Relation_Symbol relation,
                       const Linear_Expression& expression, int denominator,
                       const Constraint_System& literal,
                       const Constraint_System& frame,
                       const Shape* previous = nullptr,
                       Shape* completed = nullptr) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  const Shape source = previous == nullptr ? Shape(input) : *previous;
  const Shape saved_source(source);
  const Linear_Expression saved_expression(expression);
  Shape actual(source);
  const Rational_Reference::Polyhedron exact = self_donor_exact_image(input, target, relation,
                                                   expression, denominator);
  const Rational_Reference::Polyhedron expected(literal), unchanged(frame);
  const bool literal_ok = exact == expected && !exact.is_empty();
  actual.generalized_affine_image(target, relation, expression, denominator);
  const Rational_Reference::Polyhedron represented(actual.constraints());
  // For escaping/free self donors, exact == frame, so these two independent
  // containments force equality. For correlated/history cases only soundness
  // and the unchanged donor frame are mandatory; precision is diagnostic.
  const bool sound = represented.contains(exact);
  const bool frame_ok = unchanged.contains(represented);
  const bool preserved = source == saved_source
    && expression.is_equal_to(saved_expression)
    && expression.representation() == saved_expression.representation();
  const bool invariants = actual.space_dimension() == 6 && actual.OK()
    && source.space_dimension() == 6 && source.OK();
  nout << "self-donor image: target=" << target << " relation=" << relation
       << " denominator=" << denominator
       << " representation=" << expression.representation()
       << " literal=" << literal_ok << " sound=" << sound
       << " frame=" << frame_ok << " preserved=" << preserved
       << " invariants=" << invariants
       << " exact_retained=" << (represented == exact) << '\n';
  if (!literal_ok || !sound || !frame_ok || !preserved || !invariants) {
    print_constraints(actual, "Actual self-donor image");
    print_constraints(exact, "Independent exact self-donor image");
    print_constraints(unchanged, "Mandatory unchanged donor frame");
  }
  if (completed != nullptr) *completed = actual;
  return literal_ok && sound && frame_ok && preserved && invariants;
}

/*!
  @verifies PPL-SPEC-001208
*/
Constraint_System
self_donor_frame(bool bounded_donor) {
  const Variable B(1), D(2), C(3), F(5);
  Constraint_System result;
  result.insert(B-D == 1);
  if (bounded_donor) {
    result.insert(B >= -1);
    result.insert(B <= 1);
  }
  result.insert(C == 2);
  result.insert(F == -3);
  return result;
}

/*!
  @verifies PPL-SPEC-001208
*/
Constraint_System
self_donor_followup_frame() {
  const Variable D(2), C(3), F(5);
  Constraint_System result;
  // Old B in [-1,1] and B-D=1 gives D in [-2,0] after overwriting B.
  result.insert(D >= -2);
  result.insert(D <= 0);
  result.insert(C == 2);
  result.insert(F == -3);
  return result;
}

// Models 0/1 have a free old target, 2..5 have an escaping ray, 6 uses
// coefficient 3/2, 7 uses a correlated residual, and 8/9 chain a second image.
/*!
  @verifies PPL-SPEC-001208
*/
bool
self_donor_model(unsigned model) {
  const Variable B(1), C(3);
  for (Representation representation : {DENSE, SPARSE}) {
    for (dimension_type target_id : {dimension_type(0), dimension_type(4)}) {
      const Variable A(target_id);
      for (int sign : {-1, 1}) {
        for (int orientation : {-1, 1}) {
          Constraint_System frame = self_donor_frame(model != 7);
          Constraint_System input(frame);
          const int shift = model == 1 || model == 4 ? -3 : 2;
          const int self_coefficient = model == 1 || model == 4 || model == 5 ? -2 : 2;
          if (model == 2 || model == 4) input.insert(A >= -2);
          if (model == 3 || model == 5) input.insert(A <= 3);
          Linear_Expression normal = self_coefficient*A + orientation*B + shift;
          if (model == 6) normal = 3*A + 2*orientation*B + 1;
          if (model == 7) {
            input.insert(orientation*(A-B) >= 1);
            input.insert(orientation*(A-B) <= 2);
            normal = 2*orientation*(A-B) + C + shift;
          }
          // The fractional case's denominator is 2; the other models are
          // deliberately represented by equivalent signed scaled fractions.
          const Linear_Expression expression
            (sign*(model == 6 ? normal : 2*normal), dimension_type(6),
             representation);
          const int denominator = 2*sign;
          const Relation_Symbol relations[] = {LESS_OR_EQUAL,
                                               GREATER_OR_EQUAL, EQUAL};
          for (Relation_Symbol relation : relations) {
            if ((model == 2 || model == 5) && relation != LESS_OR_EQUAL)
              continue;
            if ((model == 3 || model == 4 || model >= 8)
                && relation != GREATER_OR_EQUAL) continue;
            if (model < 6 && relation == EQUAL) continue;
            Constraint_System literal(frame);
            if (model == 7) {
              // orientation*(old A-B) in[1,2] and C=2 gives [6,8].
              if (relation != GREATER_OR_EQUAL) literal.insert(A <= 6+shift);
              if (relation != LESS_OR_EQUAL) literal.insert(A >= 4+shift);
            }
            TOctagonal_Shape after_first(6);
            if (!check_self_donor_image(input, A, relation, expression,
                                        denominator, literal, frame,
                                        static_cast<const TOctagonal_Shape*>(nullptr),
                                        &after_first)) return false;
            if (model >= 8) {
              const auto final_frame = self_donor_followup_frame();
              Constraint_System final_literal(final_frame);
              const bool reflected = model == 9;
              final_literal.insert(reflected ? B+A >= 1 : B-A == 1);
              const Linear_Expression second(reflected ? -A+1 : A+1,
                                              dimension_type(6),
                                              representation);
              if (!check_self_donor_image(frame, B,
                    reflected ? GREATER_OR_EQUAL : EQUAL, second, 1,
                    final_literal, final_frame, &after_first)) return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool self_free_positive_multiplier() { return self_donor_model(0); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_free_negative_multiplier() { return self_donor_model(1); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_lower_positive_escape() { return self_donor_model(2); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_upper_positive_escape() { return self_donor_model(3); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_lower_negative_escape() { return self_donor_model(4); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_upper_negative_escape() { return self_donor_model(5); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_fractional_signed_denominators() { return self_donor_model(6); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_correlated_unbounded_residual() { return self_donor_model(7); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_image_then_donor_copy() { return self_donor_model(8); }
/*!
  @verifies PPL-SPEC-001208
*/
bool self_image_then_reflected_donor_cut() { return self_donor_model(9); }


/*!
  @verifies PPL-SPEC-001208
*/
template <typename Raw>
bool
bounded_donor_support_matrix(unsigned kind, Relation_Symbol relation) {
  const bool equality = relation == EQUAL;
  for (dimension_type target_id : {dimension_type(0), dimension_type(2)}) {
    const Variable A(target_id), B(target_id == 0 ? 1 : 0),
      C(target_id == 0 ? 2 : 1);
    for (int sign_b : {-1, 1}) {
      for (int sign_c : {-1, 1}) {
        for (int pair : {0, 1}) {
          const int magnitude_b = kind == 0 ? 2 : kind == 1 ? 1
            : kind == 2 ? 3 + pair : pair == 0 ? 1 : 3;
          const int magnitude_c = kind == 0 ? 2 : kind == 1 ? 1
            : kind == 2 ? 4 - pair : pair == 0 ? 3 : 1;
          if (pair == 1 && kind < 2)
            continue;
          const int coefficient_b = sign_b*magnitude_b;
          const int coefficient_c = sign_c*magnitude_c;
          for (Representation representation : {DENSE, SPARSE}) {
            for (int denominator_sign : {-1, 1}) {
              const int denominator = 2;
              Constraint_System input;
              input.insert(A == 7);
              input.insert(B >= -2);
              input.insert(B <= 4);
              input.insert(C >= -4);
              input.insert(C <= 2);
              Octagonal_Shape<Raw> actual(input);
              const Octagonal_Shape<Raw> saved(actual);
              const Linear_Expression expression(
                denominator_sign*(coefficient_b*B+coefficient_c*C+2),
                dimension_type(3), representation);
              const Linear_Expression saved_expression(expression);
              actual.generalized_affine_image(A, relation,
                                               expression, 2*denominator_sign);
              Constraint_System expected;
              expected.set_space_dimension(3);
              // The four donor corners generate the graph; an upper image
              // additionally has the -A ray, and a lower image has the +A ray.
              // A support is finite only when it does not grow along that ray.
              for (dimension_type i = 0; i != 3; ++i) {
                for (dimension_type j = i; j != 3; ++j) {
                  for (int sign_i : {-1, 1}) {
                    for (int sign_j : {-1, 1}) {
                      if (i == j && sign_j != 1)
                        continue;
                      const int coefficient_a = (i == A.id() ? sign_i : 0)
                        + (j != i && j == A.id() ? sign_j : 0);
                      if ((relation == LESS_OR_EQUAL && coefficient_a < 0)
                          || (relation == GREATER_OR_EQUAL
                              && coefficient_a > 0))
                        continue;
                      Linear_Expression normal(sign_i*Variable(i));
                      if (j != i)
                        normal += sign_j*Variable(j);
                      bool first_corner = true;
                      Coefficient maximum = 0;
                      for (int b : {-2, 4}) {
                        for (int c : {-4, 2}) {
                          const int a_numerator = coefficient_b*b
                            +coefficient_c*c+2;
                          Coefficient value = coefficient_a*a_numerator;
                          value += denominator*normal.coefficient(B)*b;
                          value += denominator*normal.coefficient(C)*c;
                          if (first_corner || value > maximum)
                            maximum = value;
                          first_corner = false;
                        }
                      }
                      expected.insert(denominator*normal <= maximum);
                    }
                  }
                }
              }
              // Every corner coordinate is integral because donor endpoints
              // and the affine constant are even. All literal supports are
              // therefore exactly representable even in integer storage.
              const Rational_Reference::Polyhedron represented(actual.constraints());
              const Rational_Reference::Polyhedron literal(expected);
              if (represented != literal || !actual.OK() || actual.is_empty()
                  || saved != Octagonal_Shape<Raw>(input)
                  || !expression.is_equal_to(saved_expression)
                  || expression.representation() != representation) {
                nout << "bounded donors: kind=" << kind << " target=" << target_id
                     << " b=" << coefficient_b << " c=" << coefficient_c
                     << " equality=" << equality << '\n';
                print_constraints(actual, "actual bounded-donor image");
                print_constraints(literal, "literal support image");
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool bounded_donor_supported_types(unsigned kind, bool equality) {
  const Relation_Symbol relation = equality ? EQUAL : LESS_OR_EQUAL;
  bool ok = bounded_donor_support_matrix<mpq_class>(kind, relation)
    && bounded_donor_support_matrix<mpz_class>(kind, relation);
#if PPL_SUPPORTED_FLOAT
  ok = bounded_donor_support_matrix<float>(kind, relation) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = bounded_donor_support_matrix<double>(kind, relation) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = bounded_donor_support_matrix<long double>(kind, relation) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
unit_bounded_donor_upper_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(0, false);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
subunit_bounded_donor_upper_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(1, false);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
superunit_bounded_donor_upper_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(2, false);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
mixed_magnitude_bounded_donor_upper_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(3, false);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
unit_bounded_donor_affine_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(0, true);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
subunit_bounded_donor_affine_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(1, true);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
superunit_bounded_donor_affine_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(2, true);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
mixed_magnitude_bounded_donor_affine_images_match_literal_octagonal_supports() {
  return bounded_donor_supported_types(3, true);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
unit_bounded_donor_lower_images_match_literal_octagonal_supports() {
  return bounded_donor_support_matrix<mpq_class>(0, GREATER_OR_EQUAL);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
subunit_bounded_donor_lower_images_match_literal_octagonal_supports() {
  return bounded_donor_support_matrix<mpq_class>(1, GREATER_OR_EQUAL);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
superunit_bounded_donor_lower_images_match_literal_octagonal_supports() {
  return bounded_donor_support_matrix<mpq_class>(2, GREATER_OR_EQUAL);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
mixed_magnitude_bounded_donor_lower_images_match_literal_octagonal_supports() {
  return bounded_donor_support_matrix<mpq_class>(3, GREATER_OR_EQUAL);
}

// On a rectangular old state, substitute the affine graph into each output
// octagonal normal. The resulting linear expression is maximized by selecting
// an old endpoint independently for each coefficient. A missing selected
// endpoint means that support is unbounded. The lower image also has the +A
// output ray, independently of the old value of A.
/*!
  @verifies PPL-SPEC-001208
*/
bool
rectangular_lower_image_has_exact_supports(dimension_type target_id,
                                         int self_coefficient,
                                         int donor_coefficient,
                                         int divisor, bool ray) {
  const Variable A(target_id), B((target_id+1)%3), C((target_id+2)%3);
  int lower[3], upper[3];
  bool has_lower[] = {true, true, true};
  bool has_upper[] = {true, true, true};
  lower[A.id()] = -3;
  upper[A.id()] = 7;
  lower[B.id()] = -2;
  upper[B.id()] = 4;
  lower[C.id()] = -4;
  upper[C.id()] = 2;
  if (ray) {
    // Retain precisely the endpoint needed to minimize the B contribution.
    has_upper[B.id()] = donor_coefficient < 0;
    has_lower[B.id()] = donor_coefficient > 0;
  }
  Constraint_System input;
  for (dimension_type i = 0; i != 3; ++i) {
    if (has_lower[i])
      input.insert(Variable(i) >= lower[i]);
    if (has_upper[i])
      input.insert(Variable(i) <= upper[i]);
  }
  const Linear_Expression graph(self_coefficient*A+donor_coefficient*B+C+2);
  Constraint_System expected;
  for (dimension_type i = 0; i != 3; ++i) {
    for (dimension_type j = i; j != 3; ++j) {
      for (int sign_i : {-1, 1}) {
        for (int sign_j : {-1, 1}) {
          if (i == j && sign_j != 1)
            continue;
          Linear_Expression normal(sign_i*Variable(i));
          if (j != i)
            normal += sign_j*Variable(j);
          const int target_normal = (i == A.id() ? sign_i : 0)
            + (j != i && j == A.id() ? sign_j : 0);
          if (target_normal > 0)
            continue;
          Coefficient maximum = 2*target_normal;
          bool bounded = true;
          for (dimension_type k = 0; k != 3; ++k) {
            Coefficient coefficient = target_normal*graph.coefficient(Variable(k));
            if (k != A.id())
              coefficient += divisor*normal.coefficient(Variable(k));
            if (coefficient > 0) {
              if (!has_upper[k]) {
                bounded = false;
                break;
              }
              maximum += coefficient*upper[k];
            }
            else if (coefficient < 0) {
              if (!has_lower[k]) {
                bounded = false;
                break;
              }
              maximum += coefficient*lower[k];
            }
          }
          if (bounded)
            expected.insert(divisor*normal <= maximum);
        }
      }
    }
  }
  const Octagonal_Shape<mpq_class> literal(expected);
  for (int denominator_sign : {-1, 1}) {
    for (Representation representation : {DENSE, SPARSE}) {
      Octagonal_Shape<mpq_class> actual(input);
      const Linear_Expression expression(denominator_sign*graph,
                                         dimension_type(3), representation);
      const Linear_Expression saved_expression(expression);
      actual.generalized_affine_image(A, GREATER_OR_EQUAL, expression,
                                     denominator_sign*divisor);
      if (actual != literal || !actual.OK()
          || !expression.is_equal_to(saved_expression)
          || expression.representation() != representation) {
        nout << "rectangular lower image: target=" << target_id
             << " self=" << self_coefficient << " donor=" << donor_coefficient
             << " divisor=" << divisor << " ray=" << ray << '\n';
        print_constraints(actual, "actual rectangular lower image");
        print_constraints(literal, "literal rectangular support image");
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
rectangular_lower_image_matrix(bool ray, int orientation) {
  for (dimension_type target_id : {dimension_type(0), dimension_type(1),
                                   dimension_type(2)}) {
    for (int magnitude : {1, 3}) {
      for (int divisor : {2, 3}) {
        if (ray) {
          if (!rectangular_lower_image_has_exact_supports(
                target_id, 0, orientation*magnitude, divisor, true))
            return false;
        }
        else {
          for (int donor : {-1, 1}) {
            if (!rectangular_lower_image_has_exact_supports(
                  target_id, orientation*magnitude, donor, divisor, false))
              return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool lower_ray_lower_images_preserve_finite_binary_supports() {
  return rectangular_lower_image_matrix(true, 1);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool upper_ray_lower_images_preserve_finite_binary_supports() {
  return rectangular_lower_image_matrix(true, -1);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool positive_self_lower_images_preserve_bounded_old_coordinate_supports() {
  return rectangular_lower_image_matrix(false, 1);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool negative_self_lower_images_preserve_bounded_old_coordinate_supports() {
  return rectangular_lower_image_matrix(false, -1);
}

/*!
  @verifies PPL-SPEC-001208
*/
template <typename Raw>
bool
nonrational_lower_images_retain_donor_zero_deductions() {
  const Variable B(0);
  for (dimension_type target_id : {dimension_type(1), dimension_type(2)}) {
    const Variable A(target_id);
    for (int denominator_sign : {-1, 1}) {
      Octagonal_Shape<Raw> actual(3);
      actual.add_constraint(A == 7);
      actual.add_constraint(B >= -2);
      actual.add_constraint(B <= 4);
      actual.generalized_affine_image(A, GREATER_OR_EQUAL,
                                     2*denominator_sign*B, denominator_sign);
      // A >= 2B implies B-A <= -B <= 2. The donor-zero fallback
      // must keep that bound even though A is not coordinate zero.
      Coefficient numerator, denominator;
      bool maximum;
      if (!actual.OK()
          || !actual.maximize(B-A, numerator, denominator, maximum)
          || numerator != 2*denominator)
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool nonrational_lower_images_preserve_prior_donor_zero_precision() {
  bool ok = nonrational_lower_images_retain_donor_zero_deductions<mpz_class>();
#if PPL_SUPPORTED_FLOAT
  ok = nonrational_lower_images_retain_donor_zero_deductions<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = nonrational_lower_images_retain_donor_zero_deductions<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = nonrational_lower_images_retain_donor_zero_deductions<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

#ifdef PPL_GMP_INTEGERS
// Keep these large-denominator controls independent of the configured test
// scalar. Bounded Coefficient configurations cannot represent their inputs.
// The oracle consists only of unchanged donor cuts and a rational post-state
// inequality; it never invokes an affine transfer on a reference domain.
/*!
  @verifies PPL-SPEC-001208
*/
template <typename Raw>
bool
check_denominator_image(const char* type_name, dimension_type target_id,
                        int lower, int upper,
                        const Coefficient& coefficient,
                        const Coefficient& denominator,
                        Relation_Symbol relation) {
  const Variable A(target_id), B(1-target_id);
  Constraint_System input;
  input.insert(A == 7);
  input.insert(B >= lower);
  input.insert(B <= upper);
  Coefficient divisor(denominator), normalized_coefficient(coefficient);
  if (divisor < 0) {
    neg_assign(divisor);
    neg_assign(normalized_coefficient);
  }
  Rational_Reference::Polyhedron frame(2);
  frame.add_constraint(B >= lower);
  frame.add_constraint(B <= upper);
  Rational_Reference::Polyhedron exact(frame);
  exact.add_constraint(relation == LESS_OR_EQUAL
                       ? divisor*A <= normalized_coefficient*B
                       : divisor*A >= normalized_coefficient*B);
  const bool upper_endpoint = (relation == LESS_OR_EQUAL)
    == (normalized_coefficient > 0);
  Rational_Reference::Polyhedron endpoint(exact);
  endpoint.add_constraint(B == (upper_endpoint ? upper : lower));
  endpoint.add_constraint(divisor*A == normalized_coefficient*B);

  Octagonal_Shape<Raw> actual(input);
  const Linear_Expression expression(coefficient*B);
  actual.generalized_affine_image(A, relation, expression, denominator);
  const bool bounded = relation == LESS_OR_EQUAL
    ? actual.bounds_from_above(A) : actual.bounds_from_below(A);
  const Rational_Reference::Polyhedron represented(actual.constraints());
  const bool sound = represented.contains(exact);
  const bool retains_endpoint = represented.contains(endpoint);
  const bool preserves_frame = frame.contains(represented);
  const bool ok = !endpoint.is_empty() && sound && retains_endpoint
    && preserves_frame && bounded && actual.OK();
  if (!ok) {
    nout << "denominator image: type=" << type_name << " target=" << target_id
         << " donor=[" << lower << ',' << upper << "] coefficient="
         << coefficient << " denominator=" << denominator
         << " relation=" << relation << " sound=" << sound
         << " endpoint=" << retains_endpoint << " frame=" << preserves_frame
         << " bounded=" << bounded << '\n';
    print_constraints(actual, "Actual directed-denominator image");
    print_constraints(exact, "Independent rational image");
    print_constraints(endpoint, "Required exact rational endpoint");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
template <typename Raw>
bool
finite_denominator_matrix(const char* type_name, unsigned precision) {
  Coefficient power(1);
  power <<= precision;
  struct Donor_Range {
    int lower;
    int upper;
  };
  const Donor_Range negative{-2, -1}, zero{0, 0}, positive{1, 2};
  unsigned cases = 0;
  // At 2^p+1 the divisor needs rounding, while the power-of-two numerator
  // stays exact. Cross both relations, signs, axes and finite donor signs.
  for (int denominator_sign : {-1, 1}) {
    for (int coefficient_sign : {-1, 1}) {
      for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
        for (dimension_type target : {dimension_type(0), dimension_type(1)}) {
          for (const Donor_Range& state : {negative, zero, positive}) {
            ++cases;
            if (!check_denominator_image<Raw>(type_name, target,
                  state.lower, state.upper, coefficient_sign*power,
                  denominator_sign*(power+1), relation)) return false;
          }
        }
      }
    }
  }
  // Neighboring exactly representable, unit-ratio and inexact divisors
  // provide boundary controls without repeating the entire sign matrix.
  for (int offset : {-1, 0, 3}) {
    for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      for (dimension_type target : {dimension_type(0), dimension_type(1)}) {
        const Donor_Range& state = offset < 0 ? negative
          : offset == 0 ? zero : positive;
        const int coefficient_sign = target == 0 ? -1 : 1;
        const int denominator_sign = offset == 0 ? -1 : 1;
        ++cases;
        if (!check_denominator_image<Raw>(type_name, target,
              state.lower, state.upper, coefficient_sign*power,
              denominator_sign*(power+offset), relation)) return false;
      }
    }
  }
  nout << "finite denominator controls: type=" << type_name
       << " cases=" << cases << '\n';
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001208
*/
template <typename Raw>
bool
overflow_denominator_matrix(const char* type_name) {
  Coefficient power(1);
  power <<= std::numeric_limits<Raw>::digits + 1;
  unsigned cases = 0;
  // The first exponent is still finite; the next crosses the native range.
  // The exact power-of-two numerator cannot suffer coefficient rounding.
  for (int offset : {-1, 0}) {
    Coefficient divisor(1);
    divisor <<= std::numeric_limits<Raw>::max_exponent + offset;
    ++divisor;
    for (int denominator_sign : {-1, 1}) {
      for (int coefficient_sign : {-1, 1}) {
        for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
          for (dimension_type target : {dimension_type(0), dimension_type(1)}) {
            const int value = target == 1 ? 0
              : relation == LESS_OR_EQUAL ? -1 : 1;
            ++cases;
            if (!check_denominator_image<Raw>(type_name, target, value, value,
                  coefficient_sign*power, denominator_sign*divisor, relation))
              return false;
          }
        }
      }
    }
  }
  Coefficient far_divisor(1);
  far_divisor <<= std::numeric_limits<Raw>::max_exponent + 8;
  ++far_divisor;
  ++cases;
  if (!check_denominator_image<Raw>(type_name, 0, 1, 1, power, far_divisor,
                                    GREATER_OR_EQUAL)) return false;
  nout << "range-crossing denominator controls: type=" << type_name
       << " cases=" << cases << '\n';
  return true;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-001208
*/
template <typename Raw>
bool
signed_integral_denominator_matrix(const char* type_name) {
  Coefficient native_max;
  assign_r(native_max, (std::numeric_limits<Raw>::max)(), ROUND_NOT_NEEDED);
  const Coefficient divisors[] = {Coefficient(2), native_max-1, native_max+1};
  unsigned cases = 0;
  for (const Coefficient& divisor : divisors) {
    for (int denominator_sign : {-1, 1}) {
      for (int coefficient_sign : {-1, 1}) {
        for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
          for (int value : {-1, 1}) {
            const dimension_type target = coefficient_sign > 0 ? 0 : 1;
            ++cases;
            if (!check_denominator_image<Raw>(type_name, target, value, value,
                  Coefficient(coefficient_sign), denominator_sign*divisor,
                  relation)) return false;
          }
        }
      }
    }
  }
  for (dimension_type target : {dimension_type(0), dimension_type(1)}) {
    for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      ++cases;
      if (!check_denominator_image<Raw>(type_name, target, 0, 0, Coefficient(1),
                                       -(native_max+1), relation)) return false;
    }
  }
  nout << "signed integral denominator controls: type=" << type_name
       << " cases=" << cases << '\n';
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
template <typename Raw>
bool
unbounded_donor_denominator_matrix(const char* type_name, unsigned precision) {
  Coefficient power(1);
  power <<= precision + 1;
  const Coefficient divisor = power + 1;
  unsigned cases = 0;
  for (dimension_type target : {dimension_type(0), dimension_type(2)}) {
    const Variable A(target), B((target+1)%3), C((target+2)%3);
    const int value = target == 0 ? -1 : 1;
    for (int unit_sign : {-1, 1}) {
      for (int denominator_sign : {-1, 1}) {
        for (int coefficient_sign : {-1, 1}) {
          for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
            for (bool self : {false, true}) {
              const Coefficient denominator = denominator_sign*divisor;
              const Linear_Expression expression(unit_sign*denominator*B
                + denominator_sign*coefficient_sign*power*(self ? A : C));
              const Coefficient rest
                = coefficient_sign*power*(self ? 7 : value);
              Constraint_System input;
              input.insert(A == 7);
              input.insert(C == value);
              Rational_Reference::Polyhedron frame(3);
              frame.add_constraint(C == value);
              Rational_Reference::Polyhedron exact(frame);
              exact.add_constraint(relation == LESS_OR_EQUAL
                ? divisor*(A-unit_sign*B) <= rest
                : divisor*(A-unit_sign*B) >= rest);
              Rational_Reference::Polyhedron endpoint(exact);
              endpoint.add_constraint(B == 0);
              endpoint.add_constraint(divisor*(A-unit_sign*B) == rest);
              Octagonal_Shape<Raw> actual(3);
              actual.add_constraints(input);
              actual.generalized_affine_image(A, relation, expression,
                                             denominator);
              const bool bounded = relation == LESS_OR_EQUAL
                ? actual.bounds_from_above(A-unit_sign*B)
                : actual.bounds_from_below(A-unit_sign*B);
              const Rational_Reference::Polyhedron represented(actual.constraints());
              ++cases;
              if (!actual.OK() || endpoint.is_empty() || !bounded
                  || !represented.contains(exact)
                  || !represented.contains(endpoint)
                  || !frame.contains(represented)) {
                nout << "unbounded donor denominator: type=" << type_name
                     << " target=" << target << " relation=" << relation
                     << " donor coefficient=" << unit_sign
                     << " self=" << self << " denominator=" << denominator
                     << " rest=" << rest << '\n';
                print_constraints(actual, "Actual unbounded-donor image");
                print_constraints(exact, "Independent rational relation");
                print_constraints(endpoint,
                                  "Required rational relation endpoint");
                return false;
              }
            }
          }
        }
      }
    }
  }
  nout << "unbounded donor denominator controls: type=" << type_name
       << " cases=" << cases << '\n';
  return true;
}

#if PPL_SUPPORTED_FLOAT
/*!
  @verifies PPL-SPEC-001208
*/
bool
float_denominator_rounding_preserves_exact_image_endpoints() {
  return finite_denominator_matrix<float>("float",
                                          std::numeric_limits<float>::digits)
    && overflow_denominator_matrix<float>("float");
}
#endif // PPL_SUPPORTED_FLOAT

#if PPL_SUPPORTED_DOUBLE
/*!
  @verifies PPL-SPEC-001208
*/
bool
double_denominator_rounding_preserves_exact_image_endpoints() {
  return finite_denominator_matrix<double>("double",
                                           std::numeric_limits<double>::digits)
    && overflow_denominator_matrix<double>("double");
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
small_positive_fraction_below_one_keeps_its_rational_endpoint() {
  Coefficient numerator(1);
  numerator <<= std::numeric_limits<double>::digits + 1;
  return check_denominator_image<double>("double witness", 0, 1, 1, numerator,
                                        numerator+1, GREATER_OR_EQUAL);
}
#endif // PPL_SUPPORTED_DOUBLE

#if PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001208
*/
bool
long_double_denominator_rounding_preserves_exact_image_endpoints() {
  return finite_denominator_matrix<long double>("long double",
           std::numeric_limits<long double>::digits)
    && overflow_denominator_matrix<long double>("long double");
}
#endif // PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-001208
*/
bool
exact_rational_denominators_retain_their_required_endpoints() {
  return finite_denominator_matrix<mpq_class>("mpq_class", 53);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
exact_integer_denominators_retain_their_required_endpoints() {
  return finite_denominator_matrix<mpz_class>("mpz_class", 53);
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
narrow_signed_denominators_round_within_their_finite_range() {
  return signed_integral_denominator_matrix<signed char>("signed char");
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
wide_signed_denominators_round_within_their_finite_range() {
  return signed_integral_denominator_matrix<long long>("long long");
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
one_free_donor_retains_relations_from_finite_and_self_residuals() {
  bool ok = unbounded_donor_denominator_matrix<mpq_class>("mpq_class", 53)
    && unbounded_donor_denominator_matrix<mpz_class>("mpz_class", 53);
#if PPL_SUPPORTED_FLOAT
  ok = unbounded_donor_denominator_matrix<float>("float",
         std::numeric_limits<float>::digits) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unbounded_donor_denominator_matrix<double>("double",
         std::numeric_limits<double>::digits) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unbounded_donor_denominator_matrix<long double>("long double",
         std::numeric_limits<long double>::digits) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}
#endif // defined(PPL_GMP_INTEGERS)

} // namespace

BEGIN_MAIN
  DO_TEST(lower_update_transfers_offset_difference);
  DO_TEST(equality_update_matches_affine_translation);
  DO_TEST(relational_update_preserves_explicit_empty_input);
  DO_TEST(self_lower_update_preserves_projected_other_axis_interval);
  DO_TEST(other_axis_lower_update_preserves_source_interval);
  DO_TEST(constant_update_preserves_hidden_emptiness);
  DO_TEST(constant_equality_update_preserves_empty_input);
  DO_TEST(constant_upper_update_replaces_target_halfspace);
  DO_TEST(constant_equality_update_matches_affine_assignment);
  DO_TEST(constant_lower_update_forgets_old_sum_equality);
  DO_TEST(self_upper_translation_preserves_sum_relations);
  DO_TEST(self_equality_translation_matches_affine_image);
  DO_TEST(self_lower_translation_preserves_difference_bound);
  DO_TEST(other_axis_upper_update_retains_difference_bound);
  DO_TEST(other_axis_equality_update_matches_affine_copy);
  DO_TEST(self_upper_translation_removes_old_lower_endpoint);
  DO_TEST(negative_denominator_copy_upper_update_creates_sum_bound);
  DO_TEST(negative_denominator_first_axis_copy_creates_sum_bound);
  DO_TEST(positive_copy_lower_update_creates_difference_bound);
  DO_TEST(negative_denominator_first_axis_copy_creates_sum_lower_bound);
  DO_TEST(free_positive_donor);
  DO_TEST(free_negative_donor);
  DO_TEST(reverse_scaled_donor);
  DO_TEST(lower_ray_donor);
  DO_TEST(upper_ray_donor);
  DO_TEST(two_free_donors);
  DO_TEST(nonunit_free_donor);
  DO_TEST(fractional_donor_history);
  DO_TEST(self_free_positive_multiplier);
  DO_TEST(self_free_negative_multiplier);
  DO_TEST(self_lower_positive_escape);
  DO_TEST(self_upper_positive_escape);
  DO_TEST(self_lower_negative_escape);
  DO_TEST(self_upper_negative_escape);
  DO_TEST(self_fractional_signed_denominators);
  DO_TEST(self_correlated_unbounded_residual);
  DO_TEST(self_image_then_donor_copy);
  DO_TEST(self_image_then_reflected_donor_cut);
  DO_TEST(unit_bounded_donor_upper_images_match_literal_octagonal_supports);
  DO_TEST(subunit_bounded_donor_upper_images_match_literal_octagonal_supports);
  DO_TEST(superunit_bounded_donor_upper_images_match_literal_octagonal_supports);
  DO_TEST(mixed_magnitude_bounded_donor_upper_images_match_literal_octagonal_supports);
  DO_TEST(unit_bounded_donor_affine_images_match_literal_octagonal_supports);
  DO_TEST(subunit_bounded_donor_affine_images_match_literal_octagonal_supports);
  DO_TEST(superunit_bounded_donor_affine_images_match_literal_octagonal_supports);
  DO_TEST(mixed_magnitude_bounded_donor_affine_images_match_literal_octagonal_supports);
  DO_TEST(unit_bounded_donor_lower_images_match_literal_octagonal_supports);
  DO_TEST(subunit_bounded_donor_lower_images_match_literal_octagonal_supports);
  DO_TEST(superunit_bounded_donor_lower_images_match_literal_octagonal_supports);
  DO_TEST(mixed_magnitude_bounded_donor_lower_images_match_literal_octagonal_supports);
  DO_TEST(lower_ray_lower_images_preserve_finite_binary_supports);
  DO_TEST(upper_ray_lower_images_preserve_finite_binary_supports);
  DO_TEST(positive_self_lower_images_preserve_bounded_old_coordinate_supports);
  DO_TEST(negative_self_lower_images_preserve_bounded_old_coordinate_supports);
  DO_TEST(nonrational_lower_images_preserve_prior_donor_zero_precision);
#ifdef PPL_GMP_INTEGERS
#if PPL_SUPPORTED_FLOAT
  DO_TEST(float_denominator_rounding_preserves_exact_image_endpoints);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(double_denominator_rounding_preserves_exact_image_endpoints);
  DO_TEST(small_positive_fraction_below_one_keeps_its_rational_endpoint);
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(long_double_denominator_rounding_preserves_exact_image_endpoints);
#endif // PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(exact_rational_denominators_retain_their_required_endpoints);
  DO_TEST(exact_integer_denominators_retain_their_required_endpoints);
  DO_TEST(narrow_signed_denominators_round_within_their_finite_range);
  DO_TEST(wide_signed_denominators_round_within_their_finite_range);
  DO_TEST(one_free_donor_retains_relations_from_finite_and_self_residuals);
#endif // defined(PPL_GMP_INTEGERS)
END_MAIN
