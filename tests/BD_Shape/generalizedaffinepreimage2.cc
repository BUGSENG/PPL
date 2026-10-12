/* Test BD_Shape::generalized_affine_preimage().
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
test01() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(2*A == 1);
  bds.add_constraint(B >= 5);
  bds.add_constraint(3*C <= 7);
  bds.add_constraint(5*C >= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, EQUAL, 3*A+2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A == 1);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  bool ok = check_result(bds, known_result, "3.66e-7", "2.28e-7", "1.59e-7");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "EQUAL, -1) ***");

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(2*A == 1);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, GREATER_OR_EQUAL, Linear_Expression(-1));

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A == 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(2*A == 1);
  bds.add_constraint(B <= 5);
  bds.add_constraint(3*C <= 8);
  bds.add_constraint(2*C >= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, EQUAL, 3*A+2);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds,  known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "EQUAL, 3*A+2) ***");

  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  BD_Shape<mpq_class> bds(2);
  bds.add_constraint(B - A <= 2);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(A, LESS_OR_EQUAL, B, 5);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B <= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B, 5) ***");

  return ok;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(B - A <= 2);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(A, GREATER_OR_EQUAL, B + 3);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, B + 3) ***");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A);
  Linear_Expression e2(B + 3);

  TBD_Shape bds(2);
  bds.add_constraint(B - A <= 2);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, B + 3) ***");

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(A - B);
  Linear_Expression e2(B + C + 2);

  TBD_Shape bds(3);
  bds.add_constraint(B - A <= 2);
  bds.add_constraint(C <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A - B, "
                    "GREATER_OR_EQUAL, B + C + 2) ***");

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(A - B);
  Linear_Expression e2(2);

  TBD_Shape bds(3);
  bds.add_constraint(B - A <= 2);
  bds.add_constraint(C <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A - B, "
                    "GREATER_OR_EQUAL, 2) ***");

  return ok;
}

bool
test09() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(A - B);
  Linear_Expression e2(C + 2);

  TBD_Shape bds(3);
  bds.add_constraint(B - A <= 2);
  bds.add_constraint(C <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A - B, "
                    "GREATER_OR_EQUAL, C + 2) ***");

  return ok;
}

bool
test10() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(0);
  Linear_Expression e2(1);

  TBD_Shape bds(3);
  bds.add_constraint(A <= 2);
  bds.add_constraint(A - B <= 2);
  bds.add_constraint(C <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(0, "
                    "GREATER_OR_EQUAL, 1) ***");

  return ok;
}

bool
test11() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(B + C);
  Linear_Expression e2(3);

  TBD_Shape bds(3);
  bds.add_constraint(A <= 2);
  bds.add_constraint(A - B <= 2);
  bds.add_constraint(C <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B + C, "
                    "GREATER_OR_EQUAL, 3) ***");

  return ok;
}

bool
test12() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(B + C);
  Linear_Expression e2(B + C);

  TBD_Shape bds(3);
  bds.add_constraint(A <= 2);
  bds.add_constraint(B <= 2);
  bds.add_constraint(B - C <= 3);
  bds.add_constraint(C <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B + C, "
                    "GREATER_OR_EQUAL, B + C) ***");

  return ok;
}

bool
test13() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(B - A);
  Linear_Expression e2(A);

  TBD_Shape bds(3);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A >= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B - A, "
                    "GREATER_OR_EQUAL, A) ***");

  return ok;
}

bool
test14() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(B - A);
  Linear_Expression e2(2*A);

  TBD_Shape bds(3);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A >= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B - A, "
                    "EQUAL, 2*A) ***");

  return ok;
}

bool
test15() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(A - B);
  Linear_Expression e2(B - C);

  TBD_Shape bds(3);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A >= 2);
  bds.add_constraint(C >= -2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C >= -2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A - B, "
                    "LESS_OR_EQUAL, B - C) ***");

  return ok;
}

bool
test16() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C);
  Linear_Expression e2(A + B);

  TBD_Shape bds(3);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 5);
  known_result.add_constraint(A <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(C, "
                    "LESS_OR_EQUAL, A + B) ***");

  return ok;
}

bool
test17() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C);
  Linear_Expression e2(A + 2*B + C);

  TBD_Shape bds(3);
  bds.add_constraint(B <= 1);
  bds.add_constraint(A <= 2);
  bds.add_constraint(C <= 2);
  bds.add_constraint(A - B <= 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A - B <= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(C, "
                    "EQUAL, A + 2*B + C) ***");

  return ok;
}

bool
test18() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A - B);
  Linear_Expression e2(10);

  TBD_Shape bds(2);
  bds.add_constraint(B <= 1);
  bds.add_constraint(A >= 2);
  bds.add_constraint(A - B >= 11);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(A - B, "
                    "LESS_OR_EQUAL, 10) ***");

  return ok;
}

bool
test19() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Linear_Expression e1(2*A - 2*C);
  Linear_Expression e2(6);

  TBD_Shape bds(4);
  bds.add_constraint(D - A <= 1);
  bds.add_constraint(C - B <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(D - B <= 6);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(2*A - 2*C, "
                    "LESS_OR_EQUAL, 6) ***");

  return ok;
}

bool
test20() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Linear_Expression e1(4*A - 2*B + 3*C);
  Linear_Expression e2(1 + C);

  TBD_Shape bds(4);
  bds.add_constraint(D - A <= 1);
  bds.add_constraint(C - B <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(e1, EQUAL, e2);

  BD_Shape<mpq_class> known_result(4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(4*A - 2*B + 3*C, "
                    "EQUAL, 1 + C) ***");

  return ok;
}

// Relate distinct post-state and pre-state coordinates, then eliminate the
// post-state.  The oracle uses no affine image or preimage operation.
bool
check_negative_lhs_preimage(const TBD_Shape& post,
                            const Linear_Expression& lhs,
                            Relation_Symbol rel,
                            const Linear_Expression& rhs,
                            const C_Polyhedron& expected) {
  TBD_Shape actual(post);
  const dimension_type dim = post.space_dimension();
  C_Polyhedron exact(post);
  exact.add_space_dimensions_and_embed(dim);
  Linear_Expression old_rhs(rhs.inhomogeneous_term());
  Variables_Set post_variables;
  for (dimension_type i = 0; i < dim; ++i) {
    const Variable after(i), before(dim + i);
    post_variables.insert(after);
    old_rhs += rhs.coefficient(after)*before;
    if (lhs.coefficient(after) == 0) {
      exact.add_constraint(after == before);
    }
  }
  if (rel == LESS_OR_EQUAL) {
    exact.add_constraint(lhs <= old_rhs);
  }
  else if (rel == GREATER_OR_EQUAL) {
    exact.add_constraint(lhs >= old_rhs);
  }
  else {
    exact.add_constraint(lhs == old_rhs);
  }
  exact.remove_space_dimensions(post_variables);

  actual.generalized_affine_preimage(lhs, rel, rhs);
  nout << "negative lhs preimage: relation=" << rel << '\n';
  print_constraints(actual, "*** computed preimage ***");
  print_constraints(exact, "*** projected preimage ***");
  print_constraints(expected, "*** hand-derived preimage ***");
  const C_Polyhedron result(actual);
  return exact == expected && actual.space_dimension() == dim && actual.OK()
    && result == exact;
}

bool
test21() {
  const Variable A(0), B(1), C(2);
  TBD_Shape post(3);
  post.add_constraint(A >= 1);
  post.add_constraint(A <= 3);
  post.add_constraint(B >= -4);
  post.add_constraint(B <= 4);
  post.add_constraint(C - B == 1);

  // All exact bounds below are integral and representable by every
  // configured coefficient type.
  // -2*A' + 8 rel sign*2*A + 2.  Both signs overlap the overwritten
  // variable, and exercise both signs of the inverse denominator after
  // the expression overload reverses the inequality for its negative lhs.
  for (int sign : {-1, 1}) {
    for (Relation_Symbol rel : {LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL}) {
      C_Polyhedron expected(3);
      expected.add_constraint(B >= -4);
      expected.add_constraint(B <= 4);
      expected.add_constraint(C - B == 1);
      if (rel != GREATER_OR_EQUAL) {
        expected.add_constraint(sign*A >= 0);
      }
      if (rel != LESS_OR_EQUAL) {
        expected.add_constraint(sign*A <= 2);
      }
      if (!check_negative_lhs_preimage(post, -2*A + 8, rel,
                                      sign*2*A + 2, expected)) {
        return false;
      }
    }
  }
  return true;
}

bool
test22() {
  const Variable A(0), B(1), C(2);
  TBD_Shape post(3);
  post.add_constraint(A >= 1);
  post.add_constraint(A <= 3);
  post.add_constraint(B >= -4);
  post.add_constraint(B <= 4);
  post.add_constraint(C - B == 1);

  // -2*A' + 8 rel -2*B + 2: A is absent from the rhs and must be
  // forgotten, while B and C retain their relation in the pre-state.
  for (Relation_Symbol rel : {LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL}) {
    C_Polyhedron expected(3);
    expected.add_constraint(C - B == 1);
    expected.add_constraint(B >= (rel == LESS_OR_EQUAL ? -4 : -2));
    expected.add_constraint(B <= (rel == GREATER_OR_EQUAL ? 4 : 0));
    // Equality delegates to a positive unit-slope affine preimage and
    // preserves these representable difference bounds exactly.
    if (!check_negative_lhs_preimage(post, -2*A + 8, rel,
                                    -2*B + 2, expected)) {
      return false;
    }
  }
  return true;
}

bool
test23() {
  const Variable A(0), B(1);
  const TBD_Shape post(3, EMPTY);
  const C_Polyhedron expected(3, EMPTY);
  return check_negative_lhs_preimage(post, -2*A + 8, LESS_OR_EQUAL,
                                     -2*B + 2, expected);
}


// These oracles use an independent post-state coordinate and literal scalar
// endpoint elimination. General transfers need only contain the exact set;
// no chosen octagonal/difference hull or solution representation is required.
template <typename Shape>
C_Polyhedron bd_matrix_project_relation(const C_Polyhedron& post, Variable target,
                                    Relation_Symbol relation,
                                    const Linear_Expression& rhs, int divisor) {
  const dimension_type dim = post.space_dimension();
  const Variable before(dim);
  C_Polyhedron exact(post);
  exact.add_space_dimensions_and_embed(1);
  Linear_Expression old_rhs(rhs.inhomogeneous_term());
  for (dimension_type i = 0; i != dim; ++i) {
    const Variable v(i);
    old_rhs += rhs.coefficient(v)*(i == target.id() ? before : v);
  }
  const Linear_Expression left = divisor*target;
  const bool less = (relation == LESS_OR_EQUAL) == (divisor > 0);
  if (relation == EQUAL)
    exact.add_constraint(left == old_rhs);
  else if (less)
    exact.add_constraint(left <= old_rhs);
  else
    exact.add_constraint(left >= old_rhs);
  Partial_Function swap;
  for (dimension_type i = 0; i <= dim; ++i)
    swap.insert(i, i == target.id() ? dim : i == dim ? target.id() : i);
  exact.map_space_dimensions(swap);
  exact.remove_higher_space_dimensions(dim);
  return exact;
}

void
bd_matrix_quotient_cut(C_Polyhedron& literal, const Linear_Expression& rhs,
                    const Linear_Expression& endpoint, int divisor,
                    bool lower) {
  if (lower == (divisor > 0))
    literal.add_constraint(rhs >= divisor*endpoint);
  else
    literal.add_constraint(rhs <= divisor*endpoint);
}

template <typename Shape>
bool
bd_matrix_check_cell(unsigned family, unsigned order, bool cached,
                  Relation_Symbol relation, int divisor, int sign) {
  const Variable A(order == 0 ? 0 : 2), B(order == 0 ? 1 : 0);
  const Variable C(order == 0 ? 2 : 1), D(3);
  // B and C retain their coordinates. Families 6 and 7 have one and two
  // unbounded donor directions respectively; D is an independent fixed frame.
  Constraint_System frame;
  frame.insert(B >= -2);
  if (family != 7)
    frame.insert(B <= 3);
  if (family != 6 && family != 7)
    frame.insert(C >= 1);
  frame.insert(C <= 2);
  frame.insert(D == 5);
  if (family == 8) {
    frame.insert(B-C <= 0);
    frame.insert(C-B <= 1);
  }
  Constraint_System input(frame);
  input.insert(A >= 0);
  input.insert(A <= 4);
  // A correlated post-state adds a second endpoint cutoff rather than
  // reducing the oracle to a Cartesian interval computation.
  const bool correlated = family == 3 || family == 4 || family == 8;
  if (correlated) {
    input.insert(A-B <= 2);
    input.insert(B-A <= 1);
  }
  C_Polyhedron post(4);
  post.add_constraints(input);
  C_Polyhedron literal(4);
  literal.add_constraints(frame);
  if (correlated) {
    literal.add_constraint(B >= -2);
    literal.add_constraint(B <= 5);
  }
  Linear_Expression rhs(0);
  switch (family) {
  case 1: rhs = divisor*(B + sign); break;
  case 2: rhs = divisor*(-B + sign); break;
  case 3: rhs = divisor*(sign*A + 2); break;
  case 4: rhs = (divisor > 0 ? 1 : -1)*(2*sign*A + B - C + 1); break;
  case 5: rhs = Linear_Expression(divisor*(sign == -1 ? -1 : sign == 0 ? 2 : 5)); break;
  case 6: rhs = (divisor > 0 ? 1 : -1)*(sign*C + B + 1); break;
  case 7: rhs = (divisor > 0 ? 1 : -1)*(sign*B + 2*C + 1); break;
  case 8: rhs = (divisor > 0 ? 1 : -1)*(sign*B + C + 1); break;
  case 9: rhs = divisor*(B + C - 1); break;
  default: return false;
  }
  if (relation != GREATER_OR_EQUAL) {
    bd_matrix_quotient_cut(literal, rhs, Linear_Expression(0), divisor, true);
    if (correlated)
      bd_matrix_quotient_cut(literal, rhs, B-1, divisor, true);
  }
  if (relation != LESS_OR_EQUAL) {
    bd_matrix_quotient_cut(literal, rhs, Linear_Expression(4), divisor, false);
    if (correlated)
      bd_matrix_quotient_cut(literal, rhs, B+2, divisor, false);
  }
  const C_Polyhedron projected
    = bd_matrix_project_relation<Shape>(post, A, relation, rhs, divisor);
  const bool expected_empty = family == 5
    && (relation == EQUAL ? sign != 0
        : relation == LESS_OR_EQUAL ? sign == -1 : sign == 1);
  if (projected != literal || post.is_empty()
      || literal.is_empty() != expected_empty)
    return false;
  Shape original(4);
  original.add_constraints(input);
  if (C_Polyhedron(original) != post)
    return false;
  if (cached)
    original.minimized_constraints();
  const Shape saved(original);
  Shape actual(original);
  actual.generalized_affine_preimage(A, relation, rhs, divisor);
  C_Polyhedron frame_poly(4);
  frame_poly.add_constraints(frame);
  bool ok = actual.OK() && actual.space_dimension() == 4
    && C_Polyhedron(actual).contains(literal)
    && frame_poly.contains(C_Polyhedron(actual))
    && C_Polyhedron(original) == post && C_Polyhedron(saved) == post;
  // Only BD's documented distinct-variable w+c substitution is required
  // to be exact. The general and reflected transfers permit coarser output.
  if (true && family == 1 && relation == EQUAL)
    ok = C_Polyhedron(actual) == literal && ok;
  if (family == 9) {
    // A second overwrite C'=-A+1, with both denominator encodings. Substitute
    // that value into every literal first-stage halfspace, then cross-check
    // with another fresh-coordinate projection. Old C is unconstrained.
    const Linear_Expression second_rhs = divisor*(-A+1);
    C_Polyhedron second_literal(4);
    for (const Constraint& c : literal.constraints()) {
      Linear_Expression expression(c.inhomogeneous_term());
      for (dimension_type i = 0; i != 4; ++i) {
        const Variable v(i);
        expression += c.coefficient(v)*(i == C.id() ? -A+1
                                                    : Linear_Expression(v));
      }
      second_literal.add_constraint(c.is_equality() ? expression == 0
                                                    : expression >= 0);
    }
    const C_Polyhedron second_projected
      = bd_matrix_project_relation<Shape>(literal, C, EQUAL, second_rhs, divisor);
    if (second_projected != second_literal || second_literal.is_empty())
      return false;
    actual.generalized_affine_preimage(C, EQUAL, second_rhs, divisor);
    C_Polyhedron second_frame(4);
    second_frame.add_constraint(B >= -2);
    second_frame.add_constraint(B <= 3);
    second_frame.add_constraint(D == 5);
    ok = actual.OK() && C_Polyhedron(actual).contains(second_literal)
      && second_frame.contains(C_Polyhedron(actual)) && ok;
  }
  if (!ok) {
    nout << "bd_matrix preimage family=" << family << " order=" << order
         << " cached=" << cached << " relation=" << relation
         << " divisor=" << divisor << " sign=" << sign << '\n';
    print_constraints(actual, "*** computed enclosure ***");
    print_constraints(literal, "*** literal exact preimage ***");
  }
  return ok;
}

template <typename Shape>
bool
bd_matrix_run_matrix(unsigned family) {
  bool ok = true;
  for (unsigned order : {0U, 1U}) {
    for (bool cached : {false, true}) {
      for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL}) {
        for (int divisor : {-2, -1, 1, 2}) {
          for (int sign : {-1, 1})
            ok = bd_matrix_check_cell<Shape>(family, order, cached, relation,
                                          divisor, sign) && ok;
          if (family == 5)
            ok = bd_matrix_check_cell<Shape>(family, order, cached, relation,
                                          divisor, 0) && ok;
        }
      }
    }
  }
  return ok;
}

bool
bd_matrix_unit_donor_substitution() {
  return bd_matrix_run_matrix<TBD_Shape>(1);
}

bool
bd_matrix_reflected_donor_cutoffs() {
  return bd_matrix_run_matrix<TBD_Shape>(2);
}

bool
bd_matrix_overlapping_unit_target() {
  return bd_matrix_run_matrix<TBD_Shape>(3);
}

bool
bd_matrix_nonunit_target_and_two_donors() {
  return bd_matrix_run_matrix<TBD_Shape>(4);
}

bool
bd_matrix_constant_feasible_and_impossible_relations() {
  return bd_matrix_run_matrix<TBD_Shape>(5);
}

bool
bd_matrix_one_unbounded_donor() {
  return bd_matrix_run_matrix<TBD_Shape>(6);
}

bool
bd_matrix_two_unbounded_donor_directions() {
  return bd_matrix_run_matrix<TBD_Shape>(7);
}

bool
bd_matrix_correlated_donor_cache_histories() {
  return bd_matrix_run_matrix<TBD_Shape>(8);
}

bool
bd_matrix_successive_overwrite_projection() {
  return bd_matrix_run_matrix<TBD_Shape>(9);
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
  DO_TEST(test21);
  DO_TEST(test22);
  DO_TEST(test23);
  DO_TEST(bd_matrix_unit_donor_substitution);
  DO_TEST(bd_matrix_reflected_donor_cutoffs);
  DO_TEST(bd_matrix_overlapping_unit_target);
  DO_TEST(bd_matrix_nonunit_target_and_two_donors);
  DO_TEST(bd_matrix_constant_feasible_and_impossible_relations);
  DO_TEST(bd_matrix_one_unbounded_donor);
  DO_TEST(bd_matrix_two_unbounded_donor_directions);
  DO_TEST(bd_matrix_correlated_donor_cache_histories);
  DO_TEST(bd_matrix_successive_overwrite_projection);
END_MAIN
