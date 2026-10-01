/* Test Polyhedron::generalized_affine_preimage().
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

  NNC_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A + B));
  ph.add_generator(closure_point(2*A));
  ph.add_generator(closure_point(2*A + 2*B));
  ph.add_generator(closure_point(3*A + B));

  print_constraints(ph, "*** ph ***");

  // A longer way of computing the generalized affine preimage below.
  NNC_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  Variable C(2);
  known_result.add_constraint(B < C+2);
  Variables_Set vset;
  vset.insert(B);
  known_result.remove_space_dimensions(vset);

  ph.generalized_affine_preimage(B, LESS_THAN, B+2);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage(B, LESS_THAN, B+2) ***");

  return ok;
}

// Build the relation in separate old/new coordinates. No affine image or
// preimage operation is used by the oracle.
template <typename Expression>
Linear_Expression
shift_expression(const Expression& expression, dimension_type offset) {
  Linear_Expression shifted(expression.inhomogeneous_term());
  for (dimension_type i = 0; i < expression.space_dimension(); ++i)
    shifted += expression.coefficient(Variable(i))*Variable(offset + i);
  return shifted;
}

void
add_relation(NNC_Polyhedron& relation, const Linear_Expression& lhs,
             Relation_Symbol symbol, const Linear_Expression& rhs) {
  switch (symbol) {
  case LESS_THAN: relation.add_constraint(lhs < rhs); break;
  case LESS_OR_EQUAL: relation.add_constraint(lhs <= rhs); break;
  case EQUAL: relation.add_constraint(lhs == rhs); break;
  case GREATER_OR_EQUAL: relation.add_constraint(lhs >= rhs); break;
  case GREATER_THAN: relation.add_constraint(lhs > rhs); break;
  case NOT_EQUAL: throw std::invalid_argument("nonconvex oracle relation");
  }
}

template <typename PH>
bool
check_expression_preimage(const PH& post, const Linear_Expression& lhs,
                          Relation_Symbol symbol,
                          const Linear_Expression& rhs,
                          const NNC_Polyhedron* expected = nullptr) {
  const dimension_type dim = post.space_dimension();
  // Copy before querying constraints, so pending input constraints remain
  // pending in the implementation under test.
  PH actual(post);
  NNC_Polyhedron relation(2*dim);
  const Constraint_System cs = post.constraints();
  for (const auto& constraint : cs) {
    const Linear_Expression shifted
      = shift_expression(constraint, dim);
    if (constraint.is_equality())
      relation.add_constraint(shifted == 0);
    else if (constraint.is_strict_inequality())
      relation.add_constraint(shifted > 0);
    else
      relation.add_constraint(shifted >= 0);
  }
  for (dimension_type i = 0; i < dim; ++i) {
    if (lhs.coefficient(Variable(i)) == 0)
      relation.add_constraint(Variable(i) == Variable(dim + i));
  }
  add_relation(relation, shift_expression(lhs, dim), symbol, rhs);
  relation.remove_higher_space_dimensions(dim);

  actual.generalized_affine_preimage(lhs, symbol, rhs);
  const bool oracle_ok = expected == nullptr || relation == *expected;
  const bool ok = oracle_ok && actual.space_dimension() == dim
    && NNC_Polyhedron(actual) == relation && actual.OK();
  nout << "expression preimage: relation " << static_cast<int>(symbol)
       << ", dimension " << dim << ": " << ok << "\n";
  if (!ok) {
    print_constraints(post, "*** postcondition ***");
    print_constraints(actual, "*** actual preimage ***");
    print_constraints(relation, "*** relation/projection preimage ***");
    if (expected != nullptr)
      print_constraints(*expected, "*** handwritten expected preimage ***");
  }
  return ok;
}

template <typename PH>
bool
multi_variable_preimages(bool nnc) {
  const Variable A(0), B(1), C(2), D(3);
  PH post(4);
  post.add_constraint(A >= 0);
  post.add_constraint(A <= 3);
  post.add_constraint(C >= 0);
  post.add_constraint(C <= 2);
  post.add_constraint(B >= 1);
  post.add_constraint(B <= 4);
  post.add_constraint(D == A + C);
  if (nnc)
    post.add_constraint(A + C < 4);
  // The missing B coefficient and unused final coordinate are deliberate.
  Linear_Expression lhs(2*A - 3*C + 1);
  lhs.set_space_dimension(4);
  for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                GREATER_OR_EQUAL, GREATER_THAN}) {
    if (!nnc && (symbol == LESS_THAN || symbol == GREATER_THAN))
      continue;
    for (bool overlap : {false, true}) {
      const Linear_Expression rhs
        = overlap ? -A + 2*B + 3*C - 2 : -2*B + 3;
      if (!check_expression_preimage(post, lhs, symbol, rhs))
        return false;
    }
  }
  return true;
}

bool
test02() {
  return multi_variable_preimages<C_Polyhedron>(false)
    && multi_variable_preimages<NNC_Polyhedron>(true);
}

template <typename PH>
bool
negative_nonunit_preimages(bool nnc) {
  const Variable A(0), B(1);
  PH post(2);
  if (nnc) {
    post.add_constraint(A > 0);
    post.add_constraint(A < 3);
  }
  else {
    post.add_constraint(A >= 0);
    post.add_constraint(A <= 3);
  }
  post.add_constraint(B == 2);
  // -2*A' + 1 ranges over (-5, 1), or [-5, 1] when closed.
  for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                GREATER_OR_EQUAL, GREATER_THAN}) {
    if (!nnc && (symbol == LESS_THAN || symbol == GREATER_THAN))
      continue;
    NNC_Polyhedron expected(2);
    expected.add_constraint(B == 2);
    if (symbol == EQUAL || symbol == LESS_THAN || symbol == LESS_OR_EQUAL)
      expected.add_constraint(nnc ? A > -1 : A >= -1);
    if (symbol == EQUAL || symbol == GREATER_THAN || symbol == GREATER_OR_EQUAL)
      expected.add_constraint(nnc ? A < 1 : A <= 1);
    if (!check_expression_preimage(post, -2*A + 1, symbol, 3*A - 2,
                                   &expected))
      return false;
  }
  return true;
}

bool
test03() {
  return negative_nonunit_preimages<C_Polyhedron>(false)
    && negative_nonunit_preimages<NNC_Polyhedron>(true);
}

bool
test04() {
  const Variable A(0), B(1);
  NNC_Polyhedron post(2);
  post.add_constraint(A > 0);
  post.add_constraint(A < 4);
  post.add_constraint(B == 1);
  Linear_Expression constant(1);
  constant.set_space_dimension(2);
  NNC_Polyhedron expected(post);
  expected.add_constraint(A >= 2);
  if (!check_expression_preimage(post, constant, LESS_OR_EQUAL, A - B,
                                 &expected))
    return false;
  // Zero-dimensional guards can keep the single point or eliminate it.
  for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                GREATER_OR_EQUAL, GREATER_THAN}) {
    NNC_Polyhedron zero(0);
    NNC_Polyhedron expected_zero(0,
      (symbol == LESS_OR_EQUAL || symbol == EQUAL || symbol == GREATER_OR_EQUAL)
        ? UNIVERSE : EMPTY);
    if (!check_expression_preimage(zero, Linear_Expression(2), symbol,
                                   Linear_Expression(2), &expected_zero))
      return false;
  }
  C_Polyhedron zero(0);
  NNC_Polyhedron empty_zero(0, EMPTY);
  return check_expression_preimage(zero, Linear_Expression(2), EQUAL,
                                   Linear_Expression(3), &empty_zero);
}

bool
test05() {
  const Variable A(0), B(1), C(2);
  for (bool overlap : {false, true}) {
    const Linear_Expression lhs(A + B);
    const Linear_Expression rhs = overlap ? A + C : Linear_Expression(C);
    NNC_Polyhedron empty(3, EMPTY);
    if (!check_expression_preimage(empty, lhs, EQUAL, rhs))
      return false;
    NNC_Polyhedron latent_empty(3);
    latent_empty.add_constraint(A + B >= 2);
    latent_empty.add_constraint(A + B <= 1);
    if (!check_expression_preimage(latent_empty, lhs, EQUAL, rhs))
      return false;
  }
  // Disjoint variables: the relation itself contradicts a nonempty target.
  C_Polyhedron post(3);
  post.add_constraint(A + B >= 2);
  post.add_constraint(C <= 1);
  NNC_Polyhedron expected(3, EMPTY);
  return check_expression_preimage(post, A + B, LESS_OR_EQUAL,
                                   Linear_Expression(C), &expected);
}

template <typename PH>
bool
reject_expression_preimage(const PH& post, const Linear_Expression& lhs,
                           Relation_Symbol symbol,
                           const Linear_Expression& rhs) {
  PH actual(post);
  try {
    actual.generalized_affine_preimage(lhs, symbol, rhs);
  }
  catch (const std::invalid_argument&) {
    nout << "rejected expression preimage\n";
    return actual == post && actual.space_dimension() == post.space_dimension()
      && actual.OK();
  }
  return false;
}

bool
test06() {
  const Variable A(0), B(1);
  C_Polyhedron closed(1);
  closed.add_constraint(A >= 0);
  NNC_Polyhedron nnc(closed);
  for (Relation_Symbol symbol : {LESS_THAN, GREATER_THAN}) {
    if (!reject_expression_preimage(closed, Linear_Expression(A), symbol,
                                   A + 1))
      return false;
  }
  for (bool left : {false, true}) {
    const Linear_Expression lhs(left ? B : A);
    const Linear_Expression rhs(left ? A : B);
    if (!reject_expression_preimage(closed, lhs, EQUAL, rhs)
        || !reject_expression_preimage(nnc, lhs, EQUAL, rhs))
      return false;
  }
  return reject_expression_preimage(closed, Linear_Expression(A), NOT_EQUAL,
                                    A + 1)
    && reject_expression_preimage(nnc, Linear_Expression(A), NOT_EQUAL, A + 1);
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
END_MAIN
