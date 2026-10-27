/* Compound-domain mathematical value controls.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
namespace {

const Variable x(0), y(1);
using Set = Pointset_Powerset<NNC_Polyhedron>;
template <class Exception, class F>
bool
rejects(F f) {
  try {
    f();
  } catch (const Exception&) {
    return true;
  }
  return false;
}
/*! Empty values retain a valid ambient dimension across every extent change.
 * @verifies PPL-SPEC-001392
 * @verifies PPL-SPEC-001420
 * @verifies PPL-SPEC-001421
 * @verifies PPL-SPEC-001422
 * @verifies PPL-SPEC-001423
 */
bool
dimensions() {
  Set s(1, EMPTY), zero(0, EMPTY);
  if (!rejects<std::length_error>([] { Set bad(not_a_dimension(), EMPTY); }) ||
      !rejects<std::length_error>(
          [&] { s.add_space_dimensions_and_embed(not_a_dimension()); }) ||
      !rejects<std::length_error>(
          [&] { s.add_space_dimensions_and_project(not_a_dimension()); }) ||
      !rejects<std::invalid_argument>(
          [&] { zero.remove_space_dimensions(Variables_Set(x)); }) ||
      !rejects<std::invalid_argument>(
          [&] { s.remove_higher_space_dimensions(2); }) ||
      !rejects<std::invalid_argument>(
          [&] { s.expand_space_dimension(y, 1); }) ||
      !rejects<std::invalid_argument>(
          [&] { s.fold_space_dimensions(Variables_Set(y), x); }) ||
      !rejects<std::invalid_argument>(
          [&] { s.fold_space_dimensions(Variables_Set(x), x); }))
    return false;
  Set large(Set::max_space_dimension(), EMPTY);
  if (!rejects<std::length_error>([&] { large.concatenate_assign(s); }) ||
      !rejects<std::length_error>(
          [&] { s.expand_space_dimension(x, not_a_dimension()); }))
    return false;
  return s.space_dimension() == 1 && zero.space_dimension() == 0 &&
         s.is_empty();
}
template <class Destination, class Source>
bool
empty_conversion_limit() {
  const dimension_type n =
      Pointset_Powerset<Destination>::max_space_dimension();
  if (n >= Pointset_Powerset<Source>::max_space_dimension())
    return true;
  Pointset_Powerset<Source> source(n + 1, EMPTY);
  return rejects<std::length_error>(
      [&] { Pointset_Powerset<Destination> bad(source); });
}
/*! Empty cross-base conversions still enforce the destination's maximum extent.
 * @verifies PPL-SPEC-001396
 */
bool
conversion_dimensions() {
  return empty_conversion_limit<BD_Shape<mpq_class>, Grid>() &&
         empty_conversion_limit<Octagonal_Shape<mpq_class>, Grid>() &&
         empty_conversion_limit<BD_Shape<mpq_class>, NNC_Polyhedron>() &&
         empty_conversion_limit<Octagonal_Shape<mpq_class>, C_Polyhedron>();
}
/*! All empty affine wrappers still reject invalid denominators and dimensions.
 * @verifies PPL-SPEC-001413
 * @verifies PPL-SPEC-001414
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001417
 * @verifies PPL-SPEC-001418
 * @verifies PPL-SPEC-001419
 */
bool
empty_affine_admission() {
  Set s(1, EMPTY);
  const Relation_Symbol bad = static_cast<Relation_Symbol>(0);
  return rejects<std::invalid_argument>([&] { s.affine_image(x, x, 0); }) &&
         rejects<std::invalid_argument>([&] { s.affine_preimage(x, x, 0); }) &&
         rejects<std::invalid_argument>(
             [&] { s.generalized_affine_image(x, EQUAL, x, 0); }) &&
         rejects<std::invalid_argument>(
             [&] { s.generalized_affine_preimage(x, EQUAL, x, 0); }) &&
         rejects<std::invalid_argument>(
             [&] { s.bounded_affine_image(x, x, x, 0); }) &&
         rejects<std::invalid_argument>(
             [&] { s.bounded_affine_preimage(x, x, x, 0); }) &&
         rejects<std::invalid_argument>([&] { s.affine_image(y, x); }) &&
         rejects<std::invalid_argument>([&] { s.affine_preimage(x, y); }) &&
         rejects<std::invalid_argument>(
             [&] { s.generalized_affine_image(x, bad, x); }) &&
         rejects<std::invalid_argument>(
             [&] { s.generalized_affine_preimage(x, bad, x); }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_image(Linear_Expression(x), bad, x + 1);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_preimage(Linear_Expression(x), bad, x + 1);
         }) &&
         s.is_empty() && s.space_dimension() == 1;
}
template <class Base>
bool
strict_admission(bool allowed) {
  Pointset_Powerset<Base> s(1, EMPTY);
  bool rejected = rejects<std::invalid_argument>(
      [&] { s.generalized_affine_image(x, LESS_THAN, x); });
  bool rejected_pre = rejects<std::invalid_argument>(
      [&] { s.generalized_affine_preimage(x, LESS_THAN, x); });
  bool rejected_expr = rejects<std::invalid_argument>([&] {
    s.generalized_affine_image(Linear_Expression(x), LESS_THAN, x + 1);
  });
  return rejected != allowed && rejected_pre != allowed &&
         rejected_expr != allowed;
}
/*! Strict affine admission follows the base domain even for empty collections.
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001419
 */
bool
empty_strict_admission() {
  return strict_admission<C_Polyhedron>(false) &&
         strict_admission<NNC_Polyhedron>(true) &&
         strict_admission<Grid>(true) && strict_admission<Rational_Box>(true) &&
         strict_admission<BD_Shape<mpq_class>>(false) &&
         strict_admission<Octagonal_Shape<mpq_class>>(false);
}
/*! Empty descriptor and binary operations enforce their dimension contracts.
 * @verifies PPL-SPEC-001403
 * @verifies PPL-SPEC-001404
 * @verifies PPL-SPEC-001405
 * @verifies PPL-SPEC-001406
 * @verifies PPL-SPEC-001407
 * @verifies PPL-SPEC-001408
 * @verifies PPL-SPEC-001409
 * @verifies PPL-SPEC-001410
 * @verifies PPL-SPEC-001411
 * @verifies PPL-SPEC-001424
 * @verifies PPL-SPEC-001425
 */
bool
empty_argument_dimensions() {
  Set s(1, EMPTY), t(2, EMPTY);
  Constraint_System cs;
  cs.insert(y >= 0);
  Congruence_System gs;
  gs.insert(y %= 0);
  Coefficient n, d;
  bool attained;
  Generator witness = point();
  return rejects<std::invalid_argument>([&] { s.add_constraint(y >= 0); }) &&
         rejects<std::invalid_argument>([&] { s.add_constraints(cs); }) &&
         rejects<std::invalid_argument>(
             [&] { s.refine_with_constraint(y >= 0); }) &&
         rejects<std::invalid_argument>(
             [&] { s.refine_with_constraints(cs); }) &&
         rejects<std::invalid_argument>([&] { s.add_congruence(y %= 0); }) &&
         rejects<std::invalid_argument>([&] { s.add_congruences(gs); }) &&
         rejects<std::invalid_argument>(
             [&] { s.refine_with_congruence(y %= 0); }) &&
         rejects<std::invalid_argument>(
             [&] { s.refine_with_congruences(gs); }) &&
         rejects<std::invalid_argument>([&] { s.unconstrain(y); }) &&
         rejects<std::invalid_argument>(
             [&] { s.unconstrain(Variables_Set(y)); }) &&
         rejects<std::invalid_argument>([&] { s.relation_with(y >= 0); }) &&
         rejects<std::invalid_argument>([&] { s.relation_with(y %= 0); }) &&
         rejects<std::invalid_argument>([&] { s.relation_with(point(y)); }) &&
         rejects<std::invalid_argument>([&] { s.bounds_from_above(y); }) &&
         rejects<std::invalid_argument>([&] { s.bounds_from_below(y); }) &&
         rejects<std::invalid_argument>(
             [&] { s.maximize(y, n, d, attained); }) &&
         rejects<std::invalid_argument>(
             [&] { s.minimize(y, n, d, attained, witness); }) &&
         rejects<std::invalid_argument>([&] { s.intersection_assign(t); }) &&
         rejects<std::invalid_argument>([&] { s.difference_assign(t); }) &&
         rejects<std::invalid_argument>([&] { s.geometrically_covers(t); }) &&
         rejects<std::invalid_argument>([&] { s.geometrically_equals(t); }) &&
         rejects<std::invalid_argument>([&] { s.time_elapse_assign(t); }) &&
         rejects<std::invalid_argument>(
             [&] { s.drop_some_non_integer_points(Variables_Set(y)); }) &&
         rejects<std::invalid_argument>([&] {
           s.wrap_assign(Variables_Set(y), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
         });
}
/*! Empty disjuncts cannot introduce strict intersection into a union relation.
 * @verifies PPL-SPEC-001406
 */
bool
empty_relation() {
  NNC_Polyhedron p(1);
  p.add_constraint(x >= 0);
  p.add_constraint(x <= 1);
  Set s(p);
  s.add_disjunct(NNC_Polyhedron(1, EMPTY));
  return s.relation_with(x >= 0).implies(Poly_Con_Relation::is_included()) &&
         !s.relation_with(x >= 0).implies(
             Poly_Con_Relation::strictly_intersects());
}

} // namespace
BEGIN_MAIN
DO_TEST(dimensions);
DO_TEST(conversion_dimensions);
DO_TEST(empty_affine_admission);
DO_TEST(empty_strict_admission);
DO_TEST(empty_argument_dimensions);
DO_TEST(empty_relation);
END_MAIN
