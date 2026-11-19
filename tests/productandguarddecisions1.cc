/* Test direct-product query provenance and public operation guards.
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
#include <stdexcept>

namespace {

/* @verifies PPL-SPEC-001445 */
template <typename First, typename Second>
using Direct_Product = typename Domain_Product<First, Second>::Direct_Product;

/*!
  \brief Check second component saturates a constraint ignored by the first.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001445
*/
bool
second_component_saturates_a_constraint_ignored_by_the_first() {
  const Variable A(0), B(1);
  Direct_Product<Grid, C_Polyhedron> value(2);
  // Grid refinement ignores these nonequality constraints. The polyhedron
  // is the literal singleton (3,-2), obtained using opposed halfspaces.
  value.refine_with_constraint(A >= 3);
  value.refine_with_constraint(A <= 3);
  value.refine_with_constraint(B >= -2);
  value.refine_with_constraint(B <= -2);
  Generator_System points;
  points.insert(point(3 * A - 2 * B));
  const C_Polyhedron expected(points);
  const Constraint boundary(A == 3);
  const Poly_Con_Relation included_saturated =
    Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  if (!value.OK() || !value.domain1().is_universe() ||
      value.domain2() != expected ||
      value.domain1().relation_with(boundary) !=
        Poly_Con_Relation::strictly_intersects() ||
      value.relation_with(boundary) != included_saturated) {
    return false;
  }
  const auto saved = value;
  value.refine_with_constraint(A >= 4);
  return value.is_empty() && saved.OK() && saved.domain2() == expected &&
         saved.relation_with(boundary) == included_saturated;
}

/*!
  \brief Check second component proves a congruence from opposed halfspaces.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001445
*/
bool
second_component_proves_a_congruence_from_opposed_halfspaces() {
  const Variable A(0), B(1);
  Direct_Product<Grid, C_Polyhedron> value(2);
  value.refine_with_constraint(2 * A >= 1);
  value.refine_with_constraint(2 * A <= 1);
  // B remains a free real coordinate; no false discreteness is inferred.
  Generator_System generators;
  generators.insert(point(A, 2));
  generators.insert(line(B));
  const C_Polyhedron expected(generators);
  const Congruence equality(2 * A == 1);
  const Congruence proper((2 * A %= 1) / 3);
  const auto included_saturated =
    Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  const auto equality_relation = value.relation_with(equality);
  const auto proper_relation = value.relation_with(proper);
  return value.OK() && value.domain1().is_universe() &&
         value.domain2() == expected &&
         value.domain1().relation_with(equality) ==
           Poly_Con_Relation::strictly_intersects() &&
         equality_relation == included_saturated &&
         proper_relation.implies(Poly_Con_Relation::is_included()) &&
         !proper_relation.implies(Poly_Con_Relation::is_disjoint()) &&
         value.relation_with(point(A + 6 * B, 2)) ==
           Poly_Gen_Relation::subsumes() &&
         value.relation_with(point(2 * A)) == Poly_Gen_Relation::nothing();
}

/*!
  \brief Check closed product minimized constraints describe an owned
  rational segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001443
*/
bool
closed_product_minimized_constraints_describe_an_owned_rational_segment() {
  const Variable A(0), B(1);
  Direct_Product<Grid, C_Polyhedron> value(2);
  value.refine_with_constraint(2 * A >= 1);
  value.refine_with_constraint(2 * A <= 5);
  value.refine_with_constraint(B == -1);
  Generator_System generators;
  generators.insert(point(A - 2 * B, 2));
  generators.insert(point(5 * A - 2 * B, 2));
  const C_Polyhedron expected(generators);
  Constraint_System extracted = value.minimized_constraints();
  if (!value.OK() || extracted.has_strict_inequalities() ||
      C_Polyhedron(extracted) != expected) {
    return false;
  }
  extracted.insert(A <= 0);
  return C_Polyhedron(extracted).is_empty() && value.OK() &&
         value.domain2() == expected &&
         C_Polyhedron(value.minimized_constraints()) == expected;
}

/*!
  \brief Check bd variable image rejects disequality and a fresh exact image
  works.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001113
*/
bool
bd_variable_image_rejects_disequality_and_a_fresh_exact_image_works() {
  const Variable A(0), B(1);
  BD_Shape<mpq_class> rejected(2);
  rejected.add_constraint(A >= -2);
  rejected.add_constraint(A <= 3);
  rejected.add_constraint(B == 1);
  bool caught = false;
  try {
    rejected.generalized_affine_image(A, NOT_EQUAL, B + 2, 1);
  } catch (const std::invalid_argument&) {
    caught = true;
  }
  if (!caught) {
    return false;
  }
  // The rejected receiver is only destroyed. Recovery uses a fresh object.
  BD_Shape<mpq_class> fresh(2);
  fresh.add_constraint(A >= -2);
  fresh.add_constraint(A <= 3);
  fresh.add_constraint(B == 1);
  fresh.generalized_affine_image(A, EQUAL, B + 2, 1);
  Generator_System generators;
  generators.insert(point(3 * A + B));
  return fresh.OK() && C_Polyhedron(fresh) == C_Polyhedron(generators);
}

/*!
  \brief Check bd expression preimage rejects disequality and fresh equality
  projects.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001116
*/
bool
bd_expression_preimage_rejects_disequality_and_fresh_equality_projects() {
  const Variable A(0), B(1);
  BD_Shape<mpq_class> rejected(2);
  rejected.add_constraint(A == 2);
  rejected.add_constraint(B >= -1);
  rejected.add_constraint(B <= 3);
  bool caught = false;
  try {
    rejected.generalized_affine_preimage(Linear_Expression(A), NOT_EQUAL,
                                         Linear_Expression(B + 1));
  } catch (const std::invalid_argument&) {
    caught = true;
  }
  if (!caught) {
    return false;
  }
  BD_Shape<mpq_class> fresh(2);
  fresh.add_constraint(A == 2);
  fresh.add_constraint(B >= -1);
  fresh.add_constraint(B <= 3);
  fresh.generalized_affine_preimage(Linear_Expression(A), EQUAL,
                                    Linear_Expression(B + 1));
  // A'=B+1 with post A'=2 requires B=1; old A is unconstrained.
  Generator_System generators;
  generators.insert(point(B));
  generators.insert(line(A));
  return fresh.OK() && C_Polyhedron(fresh) == C_Polyhedron(generators);
}

/* @verifies PPL-SPEC-000923 */
template <typename Interval_Type>
bool
two_variable_dimension_guard() {
  using Form = Linear_Form<Interval_Type>;
  const dimension_type limit = Form::max_space_dimension();
  // Check before constructing a Variable or requesting any form allocation.
  // The six current configurations have a vector limit below the identifier
  // limit; failure here must not attempt an enormous fallback allocation.
  if (limit >= Variable::max_space_dimension()) {
    return false;
  }
  const Variable beyond_form_limit(limit);
  const Variable A(0);
  bool left_caught = false, right_caught = false;
  try {
    const Form rejected = Parma_Polyhedra_Library::operator-
      <Interval_Type>(beyond_form_limit, A);
    PPL_USED(rejected);
  } catch (const std::length_error&) {
    left_caught = true;
  }
  try {
    const Form rejected = Parma_Polyhedra_Library::operator-
      <Interval_Type>(A, beyond_form_limit);
    PPL_USED(rejected);
  } catch (const std::length_error&) {
    right_caught = true;
  }
  const Form fresh =
    Parma_Polyhedra_Library::operator- <Interval_Type>(Variable(2), A);
  return left_caught && right_caught && fresh.OK() &&
         fresh.space_dimension() == 3 && fresh.coefficient(A).lower() == -1 &&
         fresh.coefficient(A).upper() == -1 &&
         fresh.coefficient(Variable(1)).lower() == 0 &&
         fresh.coefficient(Variable(1)).upper() == 0 &&
         fresh.coefficient(Variable(2)).lower() == 1 &&
         fresh.coefficient(Variable(2)).upper() == 1 &&
         fresh.inhomogeneous_term().lower() == 0 &&
         fresh.inhomogeneous_term().upper() == 0;
}

/*!
  \brief Check two variable form rejects unrepresentable dimension before
  allocation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000923
*/
bool
two_variable_form_rejects_unrepresentable_dimension_before_allocation() {
  return two_variable_dimension_guard<Rational_Interval>() &&
         two_variable_dimension_guard<Integer_Interval>();
}

} // namespace

BEGIN_MAIN
DO_TEST(second_component_saturates_a_constraint_ignored_by_the_first);
DO_TEST(second_component_proves_a_congruence_from_opposed_halfspaces);
DO_TEST(
  closed_product_minimized_constraints_describe_an_owned_rational_segment);
DO_TEST(bd_variable_image_rejects_disequality_and_a_fresh_exact_image_works);
DO_TEST(
  bd_expression_preimage_rejects_disequality_and_fresh_equality_projects);
DO_TEST(
  two_variable_form_rejects_unrepresentable_dimension_before_allocation);
END_MAIN
