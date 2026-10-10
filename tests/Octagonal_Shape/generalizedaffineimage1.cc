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

namespace {

bool
test01() {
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
test02() {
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
test03() {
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
test04() {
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
test05() {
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
test06() {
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
test07() {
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
test08() {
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
test09() {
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
test10() {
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
test11() {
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
test12() {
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
test13() {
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
test14() {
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
test15() {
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
test16() {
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
test17() {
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
test18() {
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
test19() {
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
test20() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(test17);
  DO_TEST(test18);
  DO_TEST(test19);
  DO_TEST(test20);
  DO_TEST(free_positive_donor);
  DO_TEST(free_negative_donor);
  DO_TEST(reverse_scaled_donor);
  DO_TEST(lower_ray_donor);
  DO_TEST(upper_ray_donor);
  DO_TEST(two_free_donors);
  DO_TEST(nonunit_free_donor);
  DO_TEST(fractional_donor_history);
END_MAIN
