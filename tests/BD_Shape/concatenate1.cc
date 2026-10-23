/* Test BD_Shape::concatenate_assign().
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

/*! @verifies PPL-SPEC-001104 */
bool
concatenate_disjoint_coordinate_blocks() {
  // Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  // Variable x4(3);
  Variable x5(4);
  Variable x6(5);
  // Variable x7(6);
  Variable x8(7);
  Variable x9(8);

  TBD_Shape bds1(6);
  bds1.add_constraint(x2 - x3 <= 0);
  bds1.add_constraint(x3 <= 2);
  bds1.add_constraint(x6 - x5 <= 2);
  bds1.add_constraint(x5 <= 3);

  TBD_Shape bds2(3);
  bds2.add_constraint(x2 - x3 <= 2);
  bds2.add_constraint(x3 <= 7);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.concatenate_assign(bds2);

  BD_Shape<mpq_class> known_result(9);
  known_result.add_constraint(x2 - x3 <= 0);
  known_result.add_constraint(x3 <= 2);
  known_result.add_constraint(x6 - x5 <= 2);
  known_result.add_constraint(x5 <= 3);
  known_result.add_constraint(x8 - x9 <= 2);
  known_result.add_constraint(x9 <= 7);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.concatenate_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001104 */
bool
empty_zero_dimensional_left_operand_absorbs_product() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x <= 3);
  bds1.add_constraint(x - y <= 4);

  TBD_Shape bds2(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.concatenate_assign(bds1);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2.concatenate_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001104 */
bool
zero_dimensional_universe_preserves_left_operand() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x <= 0);
  cs.insert(y == 3);
  cs.insert(3*x - 3*y <= 5);

  TBD_Shape bds1(2);
  bds1.add_constraints(cs);

  TBD_Shape bds2(0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.concatenate_assign(bds2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 0);
  known_result.add_constraint(y == 3);
  known_result.add_constraint(x - y <= 2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.concatenate_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001104 */
bool
concatenate_orthant_and_bounded_rectangle() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds1(3);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(C >= 0);

  TBD_Shape bds2(2);
  bds2.add_constraint(A >= 0);
  bds2.add_constraint(A <= 1);
  bds2.add_constraint(B >= 0);
  bds2.add_constraint(B <= 2);
  bds2.add_constraint(A - B <= 0);
  bds2.add_constraint(B - A <= 1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.concatenate_assign(bds2);

  BD_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D <= 1);
  known_result.add_constraint(E >= 0);
  known_result.add_constraint(E <= 2);
  known_result.add_constraint(D - E <= 0);
  known_result.add_constraint(E - D <= 1);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.concatenate_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001104 */
bool
empty_zero_dimensional_right_operand_absorbs_product() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x <= 3);
  bds1.add_constraint(x - y <= 4);

  TBD_Shape bds2(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.concatenate_assign(bds2);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.concatenate_assign(bds2) ***");

  return ok;
}


// The singleton zero-dimensional universe is the Cartesian-product unit.
// Its left occurrence must enter the ordinary nonempty concatenation path.
/*! @verifies PPL-SPEC-001104 */
bool
zero_dimensional_universe_as_left_operand_preserves_the_complete_right_shape() {
  const Variable A(0), B(1), C(2);
  for (unsigned history = 0; history != 4; ++history) {
    Constraint_System input;
    input.set_space_dimension(3);
    input.insert(A-B == -2);
    input.insert(B >= -1);
    input.insert(B <= 3);
    input.insert(C-A <= 4);
    TBD_Shape right(input);
    if (history == 1)
      (void) right.minimized_constraints();
    if (history == 2)
      right.add_constraint(C >= -3);
    if (history == 3)
      right.add_constraint(A-B >= 0);
    const TBD_Shape saved(right);
    TBD_Shape product(0, UNIVERSE);
    product.concatenate_assign(right);
    if (product.space_dimension() != right.space_dimension()
        || product != right || right != saved
        || !product.OK() || !right.OK())
      return false;
  }
  return true;
}



/*! @verifies PPL-SPEC-001104 */
bool
zero_dimensional_unit_between_nonempty_factors_preserves_product_associativity() {
  const Variable A(0), B(1), C(2);
  Constraint_System first_rows;
  first_rows.insert(A-B == -2);
  first_rows.insert(B >= -1);
  first_rows.insert(B <= 3);
  Constraint_System last_rows;
  last_rows.set_space_dimension(3);
  last_rows.insert(C-A <= 4);
  last_rows.insert(B == 2);
  const TBD_Shape first(first_rows), last(last_rows), unit(0);
  TBD_Shape left(first), right(unit);
  left.concatenate_assign(unit);
  left.concatenate_assign(last);
  right.concatenate_assign(last);
  TBD_Shape alternate(first);
  alternate.concatenate_assign(right);
  Constraint_System literal(first_rows);
  literal.set_space_dimension(5);
  for (auto row = last_rows.begin(); row != last_rows.end(); ++row) {
    Linear_Expression expression(row->inhomogeneous_term());
    for (dimension_type i = 0; i != 3; ++i)
      expression += row->coefficient(Variable(i))*Variable(i+2);
    literal.insert(row->is_equality() ? expression == 0 : expression >= 0);
  }
  return left.space_dimension() == 5 && alternate.space_dimension() == 5
    && C_Polyhedron(left.constraints()) == C_Polyhedron(literal)
    && left == alternate && left.OK() && alternate.OK()
    && first == TBD_Shape(first_rows) && last == TBD_Shape(last_rows);
}

/*! @verifies PPL-SPEC-001104 */
bool
concatenating_free_blocks_after_the_zero_dimensional_unit_keeps_exact_coordinate_offsets() {
  const Variable A(0), B(1);
  TBD_Shape actual(0), first(2);
  first.add_constraint(A == -1);
  first.add_constraint(B-A <= 3);
  actual.concatenate_assign(first);
  actual.concatenate_assign(TBD_Shape(2));
  TBD_Shape last(1);
  last.add_constraint(A >= 5);
  actual.concatenate_assign(last);
  Constraint_System literal;
  literal.set_space_dimension(5);
  literal.insert(A == -1);
  literal.insert(B-A <= 3);
  literal.insert(Variable(4) >= 5);
  return actual.space_dimension() == 5 && actual.OK()
    && C_Polyhedron(actual.constraints()) == C_Polyhedron(literal)
    && !actual.constrains(Variable(2)) && !actual.constrains(Variable(3));
}

/*! @verifies PPL-SPEC-001104 */
template <typename Raw>
bool
minimal_right_empty_product() {
  BD_Shape<Raw> left(1);
  const BD_Shape<Raw> right(2, EMPTY);
  left.concatenate_assign(right);
  nout << "minimal: dimension=" << left.space_dimension()
       << " empty=" << left.is_empty() << '\n';
  return left.space_dimension() == 3 && left.is_empty() && left.OK();
}

/*! @verifies PPL-SPEC-001104 */
template <typename Raw>
bool
cartesian_empty_product_table() {
  bool ok = true;
  for (dimension_type left_dimension :
       {dimension_type(0), dimension_type(1), dimension_type(3)}) {
    for (dimension_type right_dimension :
         {dimension_type(0), dimension_type(2), dimension_type(4)}) {
      for (bool empty_left : {false, true}) {
        // Test nonempty, explicitly empty and inconsistent right operands.
        for (unsigned right_state = 0; right_state != 3; ++right_state) {
          BD_Shape<Raw> left(left_dimension,
                            empty_left ? EMPTY : UNIVERSE);
          BD_Shape<Raw> right(right_dimension,
                             right_state == 1 ? EMPTY : UNIVERSE);
          if (!empty_left && left_dimension != 0)
            left.add_constraint(Variable(0) == -1);
          if (right_state == 0 && right_dimension != 0)
            right.add_constraint(Variable(0) == 2);
          if (right_state == 2) {
            if (right_dimension == 0)
              right.add_constraint(Linear_Expression(0) == 1);
            else {
              right.add_constraint(Variable(0) >= 3);
              right.add_constraint(Variable(0) <= 2);
            }
          }
          const BD_Shape<Raw> saved_right(right);
          left.concatenate_assign(right);
          const dimension_type dim = left_dimension + right_dimension;
          const bool expected_empty = empty_left || right_state != 0;
          bool cell = left.space_dimension() == dim
            && left.is_empty() == expected_empty && left.OK()
            && right == saved_right && right.OK();
          if (!expected_empty) {
            Constraint_System expected;
            expected.set_space_dimension(dim);
            if (left_dimension != 0)
              expected.insert(Variable(0) == -1);
            if (right_dimension != 0)
              expected.insert(Variable(left_dimension) == 2);
            cell = C_Polyhedron(left.constraints()) == C_Polyhedron(expected)
              && cell;
          }
          if (!cell)
            nout << "product mismatch: left_dim=" << left_dimension
                 << " right_dim=" << right_dimension
                 << " left_empty=" << empty_left
                 << " right_state=" << right_state
                 << " expected_empty=" << expected_empty
                 << " actual_empty=" << left.is_empty() << '\n';
          ok = cell && ok;
        }
      }
    }
  }
  return ok;
}


// An independent oracle: these constraints are literal coordinates of
// X x X, rather than a copied or concatenated instance of X.
/*! @verifies PPL-SPEC-001104 */
template <typename Raw>
bool
self_product_table() {
  bool ok = true;
  unsigned cells = 0;
  for (dimension_type dimension :
       {dimension_type(0), dimension_type(1), dimension_type(3)}) {
    for (unsigned state = 0; state != 4; ++state) {
      // 0: universe; 1: explicit empty; 2: inconsistent constraints;
      // 3: a nonempty shape with fixed and relational coordinates.
      BD_Shape<Raw> shape(dimension, state == 1 ? EMPTY : UNIVERSE);
      if (state == 2) {
        if (dimension == 0)
          shape.add_constraint(Linear_Expression(0) == 1);
        else {
          shape.add_constraint(Variable(0) >= 3);
          shape.add_constraint(Variable(0) <= 2);
        }
      }
      if (state == 3 && dimension != 0) {
        shape.add_constraint(Variable(0) == -1);
        if (dimension == 3) {
          shape.add_constraint(Variable(1) >= 2);
          shape.add_constraint(Variable(1) <= 5);
          shape.add_constraint(Variable(2) - Variable(1) == 2);
        }
      }
      shape.concatenate_assign(shape);
      const bool expected_empty = state == 1 || state == 2;
      bool cell = shape.space_dimension() == 2*dimension
        && shape.is_empty() == expected_empty && shape.OK();
      if (!expected_empty) {
        Constraint_System expected;
        expected.set_space_dimension(2*dimension);
        if (state == 3 && dimension == 1) {
          expected.insert(Variable(0) == -1);
          expected.insert(Variable(1) == -1);
        }
        if (state == 3 && dimension == 3) {
          expected.insert(Variable(0) == -1);
          expected.insert(Variable(1) >= 2);
          expected.insert(Variable(1) <= 5);
          expected.insert(Variable(2) - Variable(1) == 2);
          expected.insert(Variable(3) == -1);
          expected.insert(Variable(4) >= 2);
          expected.insert(Variable(4) <= 5);
          expected.insert(Variable(5) - Variable(4) == 2);
        }
        cell = C_Polyhedron(shape.constraints()) == C_Polyhedron(expected)
          && cell;
      }
      nout << "self-product: input_dimension=" << dimension
           << " state=" << state
           << " result_dimension=" << shape.space_dimension()
           << " empty=" << shape.is_empty()
           << " pass=" << cell << '\n';
      ++cells;
      ok = cell && ok;
    }
  }
  nout << "self-product cells=" << cells << '\n';
  return ok;
}

/*! @verifies PPL-SPEC-001104 */
bool
self_products_preserve_emptiness_and_coordinate_constraints() {
  bool ok = self_product_table<mpq_class>();
  ok = self_product_table<mpz_class>() && ok;
#if PPL_SUPPORTED_FLOAT
  ok = self_product_table<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = self_product_table<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = self_product_table<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-001104 */
bool
positive_dimensional_empty_right_operand_absorbs_product() {
  bool ok = minimal_right_empty_product<mpq_class>();
  ok = minimal_right_empty_product<mpz_class>() && ok;
#if PPL_SUPPORTED_FLOAT
  ok = minimal_right_empty_product<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = minimal_right_empty_product<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = minimal_right_empty_product<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-001104 */
bool
empty_product_states_preserve_absorption_and_dimension_addition() {
  bool ok = cartesian_empty_product_table<mpq_class>();
  ok = cartesian_empty_product_table<mpz_class>() && ok;
#if PPL_SUPPORTED_FLOAT
  ok = cartesian_empty_product_table<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = cartesian_empty_product_table<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = cartesian_empty_product_table<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(concatenate_disjoint_coordinate_blocks);
  DO_TEST(empty_zero_dimensional_left_operand_absorbs_product);
  DO_TEST(zero_dimensional_universe_preserves_left_operand);
  DO_TEST(concatenate_orthant_and_bounded_rectangle);
  DO_TEST(empty_zero_dimensional_right_operand_absorbs_product);
  DO_TEST(zero_dimensional_universe_as_left_operand_preserves_the_complete_right_shape);
  DO_TEST(zero_dimensional_unit_between_nonempty_factors_preserves_product_associativity);
  DO_TEST(concatenating_free_blocks_after_the_zero_dimensional_unit_keeps_exact_coordinate_offsets);
  DO_TEST(positive_dimensional_empty_right_operand_absorbs_product);
  DO_TEST(empty_product_states_preserve_absorption_and_dimension_addition);
  DO_TEST(self_products_preserve_emptiness_and_coordinate_constraints);
END_MAIN
