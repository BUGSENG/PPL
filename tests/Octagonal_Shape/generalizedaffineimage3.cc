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

#include "../checked_test_conversions.hh"
#include "ppl_test.hh"
#include "rationalreference.hh"
#include <array>

namespace {

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_self_upper_update_uses_old_singleton() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x <= 4);
  oct.add_constraint(x >= -6);
  oct.add_constraint(y == 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 4);
  known_result.add_constraint(x >= -6);
  known_result.add_constraint(y <= 1);

  oct.generalized_affine_image(y, LESS_OR_EQUAL, -y + 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(y, "
                         "LESS_OR_EQUAL, -y + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_self_lower_update_uses_old_maximum() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x <= 4);
  oct.add_constraint(x >= -6);
  oct.add_constraint(y == 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x >= -7);
  known_result.add_constraint(y == 0);

  oct.generalized_affine_image(x, GREATER_OR_EQUAL, -x - 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(x, "
                    "GREATER_OR_EQUAL, -x - 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
fractional_self_upper_update_uses_scaled_endpoint() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 2);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, 3*B + 1, 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                         "LESS_OR_EQUAL, 3*B + 1, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
self_lower_translation_drops_upper_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B >= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B >= -1);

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
fractional_self_translation_preserves_sum_lower_bound() {
  Variable A(0);
  Variable B(1);
  Linear_Expression expr(2*A + 3);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B <= 1);
  oct.add_constraint(A + B == 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A >= 1);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(2*(-A - B) <= -3);

  oct.generalized_affine_image(A, GREATER_OR_EQUAL, 2*A + 3, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(A, "
                    "GREATER_OR_EQUAL, 2*A + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
fractional_self_upper_update_keeps_untouched_sum_class() {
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
  known_result.add_constraint(A + B <= 2);
  known_result.add_constraint(A <= 1);

  oct.generalized_affine_image(C, LESS_OR_EQUAL, 2*C + 1, 5);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(C, "
                         "LESS_OR_EQUAL, 2*C + 1, 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
scaled_self_equality_matches_affine_image() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(C, 5*C - 3, 4);

  oct.generalized_affine_image(C, EQUAL, 5*C - 3, 4);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(C, "
                    "EQUAL, 5*C - 3, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_self_fractional_lower_update_keeps_unaffected_sum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -1);
  known_result.add_constraint(C + A <= 2);
  known_result.add_constraint(A <= 1);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, -B - 2, 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                         "GREATER_OR_EQUAL, -B - 2, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_denominator_unbounded_expression_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(C + A <= 2);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, 4*A - 2*C + 3, -3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                         "LESS_OR_EQUAL, 4*A - 2*C + 3, -3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
multivariate_equality_matches_affine_image() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <=2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(B, 2*A - 4*B + C + 3, 3);

  oct.generalized_affine_image(B, EQUAL, 2*A - 4*B + C + 3, 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                         "EQUAL, 2*A - 4*B + C + 3, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
reject_relational_image_zero_denominator() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(x + y >= 0);
  oct.add_constraint(y >= 0);
  oct.add_constraint(z <= 2);
  oct.add_constraint(z - x >= 9);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::generalized_affine_image(v, e, d): it is illegal
    // to apply the method to a linear expression
    // with the denominator equal to zero.
    Coefficient d = 0;
    oct.generalized_affine_image(y, LESS_OR_EQUAL, y + 1, d);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
reject_variable_image_strict_less_relation() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to use a strict relation symbol.
    oct.generalized_affine_image(x, LESS_THAN, x + 1);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
reject_variable_image_strict_greater_relation() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to use a strict relation symbol.
    oct.generalized_affine_image(x, GREATER_THAN, x + 1);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
reject_variable_image_rhs_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to apply this method to an expression having space dimension
    // greater than the octagon's space dimension.
    oct.generalized_affine_image(y, GREATER_OR_EQUAL, z);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
reject_variable_image_target_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to apply this method to a variable having space dimension
    // greater than the octagon's space dimension.
    oct.generalized_affine_image(z, GREATER_OR_EQUAL, y);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
reject_expression_image_rhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::generalized_affine_image(lhs, r, rhs):
    // it is illegal to use a variable in the `rhs' expression that
    // does not appear in the octagon.
    oct.generalized_affine_image(A + B, GREATER_OR_EQUAL, B + C);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
reject_expression_image_lhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::generalized_affine_image(lhs, r, rhs):
    // it is illegal to use a variable in the `lhs' expression that
    // does not appear in the octagon.
    oct.generalized_affine_image(B + C, LESS_OR_EQUAL, A + 1);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
reject_expression_image_strict_greater_relation() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);
  oct.add_constraint(1 >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_image(lhs, r, rhs): it is illegal
    // to use a strict relation symbol.
    oct.generalized_affine_image(y - 3, GREATER_THAN, x + 1);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_denominator_other_axis_lower_update_creates_sum() {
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
  known_result.add_constraint(C + B >= -3);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, C + 3, -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, C + 3, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
positive_other_axis_lower_update_creates_difference() {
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
  known_result.add_constraint(B - C >= 3);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, C + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, C + 3) ***");

  return ok;
}

// Compare with the old/new-state relation, without using a polyhedral
// affine transformer.  Copy first: extracting input constraints must not
// close the representation on which the tested operation will run.
/*!
  @verifies PPL-SPEC-001208
*/
bool
check_reflected_image(const TOctagonal_Shape& input, const Variable var,
                      const Relation_Symbol rel, const int numerator,
                      const int denominator, const Rational_Reference::Polyhedron& expected,
                      const Rational_Reference::Polyhedron* envelope = nullptr) {
  TOctagonal_Shape result(input);
  const dimension_type dim = input.space_dimension();
  Rational_Reference::Polyhedron reference(input);
  reference.add_space_dimensions_and_embed(1);
  const Variable fresh(dim);
  const Linear_Expression rhs = -denominator*var + numerator;
  if ((rel == LESS_OR_EQUAL) == (denominator > 0)) {
    reference.add_constraint(denominator*fresh <= rhs);
  }
  else {
    reference.add_constraint(denominator*fresh >= rhs);
  }
  Partial_Function swap;
  for (dimension_type i = 0; i < dim; ++i) {
    swap.insert(i, i == var.id() ? dim : i);
  }
  swap.insert(dim, var.id());
  reference.map_space_dimensions(swap);
  reference.remove_higher_space_dimensions(PPL_Test::checked_integer_cast<unsigned>(dim));

  result.generalized_affine_image(var, rel, rhs, denominator);
  const Rational_Reference::Polyhedron actual(result);
  const bool reference_ok = reference == expected;
  const bool sound = actual.contains(reference);
  const bool precise = envelope != nullptr
    ? envelope->contains(actual) : actual == expected;
  nout << "reflected image of variable " << var.id()
       << (rel == LESS_OR_EQUAL ? " <= -old + " : " >= -old + ")
       << numerator << "/" << denominator << endl;
  if (!reference_ok || !sound || !precise) {
    nout << "reference_ok = " << reference_ok << ", sound = " << sound
         << ", precise = " << precise << endl;
    print_constraints(input, "*** input ***");
    print_constraints(reference, "*** exact relation image ***");
    print_constraints(result, "*** computed image ***");
    print_constraints(expected, "*** expected exact image ***");
    if (envelope != nullptr) {
      print_constraints(*envelope, "*** precision envelope ***");
    }
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
self_reflection_preserves_unbounded_equality_chain() {
  const std::array<dimension_type, 3> targets = {{0, 1, 2}};
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  for (const dimension_type target : targets) {
    const Variable v(target);
    const Variable w((target + 1) % 3);
    const Variable z((target + 2) % 3);
    const int offset = static_cast<int>(target) - 1;
    for (const Relation_Symbol rel : relations) {
      TOctagonal_Shape input(3);
      input.add_constraint(v - w == 1);
      input.add_constraint(w - z == 2);
      // Test both an already closed input and inputs needing closure.
      if (target == 1) {
        input.minimized_constraints();
      }
      // Eliminating old v = w + 1 leaves one sum bound and w = z + 2.
      // None of these three coordinates has a unary bound.
      Rational_Reference::Polyhedron expected(3);
      expected.add_constraint(w - z == 2);
      if (rel == LESS_OR_EQUAL) {
        expected.add_constraint(v + w <= offset - 1);
      }
      else {
        expected.add_constraint(v + w >= offset - 1);
      }
      const int d = rel == LESS_OR_EQUAL ? 2 : -2;
      if (!check_reflected_image(input, v, rel, d*offset, d, expected)) {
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
reflected_update_requires_opposite_one_sided_source_bound() {
  const Variable v(0);
  const Variable w(1);
  struct Case {
    bool old_lower;
    int other_sign;
    Relation_Symbol rel;
    int offset;
  };
  const std::array<Case, 4> cases = {{{true, 1, LESS_OR_EQUAL, 2},
                                    {true, -1, GREATER_OR_EQUAL, -2},
                                    {false, -1, GREATER_OR_EQUAL, 0},
                                    {false, 1, LESS_OR_EQUAL, 1}}};
  for (const Case& c : cases) {
    TOctagonal_Shape input(2);
    input.add_constraint(w >= 0);
    if (c.old_lower) {
      input.add_constraint(v + c.other_sign*w >= 1);
    }
    else {
      input.add_constraint(v + c.other_sign*w <= 1);
    }
    Rational_Reference::Polyhedron expected(2);
    expected.add_constraint(w >= 0);
    // Only the source bound in the opposite direction survives reflection.
    // Otherwise the unbounded old target permits every new target value.
    if (c.old_lower && c.rel == LESS_OR_EQUAL) {
      expected.add_constraint(v - c.other_sign*w <= c.offset - 1);
    }
    else if (!c.old_lower && c.rel == GREATER_OR_EQUAL) {
      expected.add_constraint(v - c.other_sign*w >= c.offset - 1);
    }
    if (!check_reflected_image(input, v, c.rel, -c.offset, -1, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
bounded_self_reflection_reverses_update_direction() {
  const Variable v(0);
  TOctagonal_Shape input(1);
  input.add_constraint(v >= -2);
  input.add_constraint(v <= 3);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  for (const Relation_Symbol rel : relations) {
    Rational_Reference::Polyhedron expected(1);
    if (rel == LESS_OR_EQUAL) {
      expected.add_constraint(v <= 5);
    }
    else {
      expected.add_constraint(v >= 0);
    }
    if (!check_reflected_image(input, v, rel, 3, 1, expected)) {
      return false;
    }
    const TOctagonal_Shape empty(3, EMPTY);
    const Rational_Reference::Polyhedron expected_empty(3, EMPTY);
    if (!check_reflected_image(empty, Variable(1), rel, -3, -1,
                               expected_empty)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
fractional_self_reflection_rounds_sum_bound_outward() {
  const Variable v(0);
  const Variable w(1);
  TOctagonal_Shape input(2);
  input.add_constraint(v - w == 1);
  const std::array<int, 3> denominators = {{2, 3, -3}};
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  typedef TOctagonal_Shape::coefficient_type_base Base;
  for (const int d : denominators) {
    // The exact sum bound is c - 1, with c = 1/d.
    const int positive_d = d > 0 ? d : -d;
    const int bound = d > 0 ? 1 - d : d - 1;
    for (const Relation_Symbol rel : relations) {
      Rational_Reference::Polyhedron expected(2);
      Rational_Reference::Polyhedron envelope(2);
      if (rel == LESS_OR_EQUAL) {
        expected.add_constraint(positive_d*(v + w) <= bound);
      }
      else {
        expected.add_constraint(positive_d*(v + w) >= bound);
      }
      if (std::numeric_limits<Base>::is_integer) {
        // Rounding the offset outward to an integer loses less than one.
        if (rel == LESS_OR_EQUAL) {
          envelope.add_constraint(v + w <= (d > 0 ? 0 : -1));
        }
        else {
          envelope.add_constraint(v + w >= (d > 0 ? -1 : -2));
        }
      }
      else if (!std::numeric_limits<Base>::is_exact && positive_d == 3) {
        // For these small thirds, 1/1024 is a conservative error ceiling
        // even for float.  Sound containment also checks rounding direction.
        if (rel == LESS_OR_EQUAL) {
          envelope.add_bound(positive_d*(v + w), LESS_OR_EQUAL,
                             mpq_class(bound) + mpq_class(positive_d, 1024));
        }
        else {
          envelope.add_bound(positive_d*(v + w), GREATER_OR_EQUAL,
                             mpq_class(bound) - mpq_class(positive_d, 1024));
        }
      }
      else {
        // Rational coefficients and binary floating halves are exact here.
        envelope = expected;
      }
      if (!check_reflected_image(input, v, rel, 1, d, expected, &envelope)) {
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
large_reflection_offset_keeps_representable_sum_bound() {
  const Variable v(0);
  const Variable w(1);
  TOctagonal_Shape input(2);
  input.add_constraint(v - w == 60);
  input.add_constraint(w >= -1);
  input.add_constraint(w <= 1);
  // The doubled offset 200 overflows an int8_t matrix coefficient, but
  // the reflected sum bound 100 - 60 = 40 remains representable.
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  for (const Relation_Symbol rel : relations) {
    Rational_Reference::Polyhedron expected(2);
    expected.add_constraint(w >= -1);
    expected.add_constraint(w <= 1);
    if (rel == LESS_OR_EQUAL) {
      expected.add_constraint(v + w <= 40);
    }
    else {
      expected.add_constraint(v + w >= 40);
    }
    if (!check_reflected_image(input, v, rel, 100, 1, expected)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(negative_self_upper_update_uses_old_singleton);
  DO_TEST(negative_self_lower_update_uses_old_maximum);
  DO_TEST(fractional_self_upper_update_uses_scaled_endpoint);
  DO_TEST(self_lower_translation_drops_upper_bound);
  DO_TEST(fractional_self_translation_preserves_sum_lower_bound);
  DO_TEST(fractional_self_upper_update_keeps_untouched_sum_class);
  DO_TEST(scaled_self_equality_matches_affine_image);
  DO_TEST(negative_self_fractional_lower_update_keeps_unaffected_sum);
  DO_TEST(negative_denominator_unbounded_expression_forgets_target);
  DO_TEST(multivariate_equality_matches_affine_image);
  DO_TEST(reject_relational_image_zero_denominator);
  DO_TEST(reject_variable_image_strict_less_relation);
  DO_TEST(reject_variable_image_strict_greater_relation);
  DO_TEST(reject_variable_image_rhs_outside_space);
  DO_TEST(reject_variable_image_target_outside_space);
  DO_TEST(reject_expression_image_rhs_outside_space);
  DO_TEST(reject_expression_image_lhs_outside_space);
  DO_TEST(reject_expression_image_strict_greater_relation);
  DO_TEST(negative_denominator_other_axis_lower_update_creates_sum);
  DO_TEST(positive_other_axis_lower_update_creates_difference);
  DO_TEST(self_reflection_preserves_unbounded_equality_chain);
  DO_TEST(reflected_update_requires_opposite_one_sided_source_bound);
  DO_TEST(bounded_self_reflection_reverses_update_direction);
  DO_TEST(fractional_self_reflection_rounds_sum_bound_outward);
  DO_TEST(large_reflection_offset_keeps_representable_sum_bound);
END_MAIN
