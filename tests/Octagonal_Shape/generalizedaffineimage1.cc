/* Test Octagonal_Shape::generalized_affine_image().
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
#include <initializer_list>

namespace {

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
  C_Polyhedron concrete(input);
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
  const C_Polyhedron represented(actual.constraints());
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
C_Polyhedron
self_donor_exact_image(const Constraint_System& input, const Variable target,
                       const Relation_Symbol relation,
                       const Linear_Expression& expression, int denominator) {
  const dimension_type dim = 6;
  C_Polyhedron reference(2*dim);
  for (Constraint_System::const_iterator i = input.begin(),
       end = input.end(); i != end; ++i) {
    Linear_Expression lifted(i->inhomogeneous_term());
    for (dimension_type j = 0; j != dim; ++j) {
      lifted += i->coefficient(Variable(j))*Variable(dim+j);
    }
    reference.add_constraint(i->is_equality() ? lifted == 0 : lifted >= 0);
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
  const C_Polyhedron exact = self_donor_exact_image(input, target, relation,
                                                   expression, denominator);
  const C_Polyhedron expected(literal), unchanged(frame);
  const bool literal_ok = exact == expected && !exact.is_empty();
  actual.generalized_affine_image(target, relation, expression, denominator);
  const C_Polyhedron represented(actual.constraints());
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

bool self_free_positive_multiplier() { return self_donor_model(0); }
bool self_free_negative_multiplier() { return self_donor_model(1); }
bool self_lower_positive_escape() { return self_donor_model(2); }
bool self_upper_positive_escape() { return self_donor_model(3); }
bool self_lower_negative_escape() { return self_donor_model(4); }
bool self_upper_negative_escape() { return self_donor_model(5); }
bool self_fractional_signed_denominators() { return self_donor_model(6); }
bool self_correlated_unbounded_residual() { return self_donor_model(7); }
bool self_image_then_donor_copy() { return self_donor_model(8); }
bool self_image_then_reflected_donor_cut() { return self_donor_model(9); }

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
END_MAIN
