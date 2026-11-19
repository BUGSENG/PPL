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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"

namespace {

/* @verifies PPL-SPEC-001379 */
const Variable x(0);
/* @verifies PPL-SPEC-001379 */
const Variable y(1);
/*!
  @verifies PPL-SPEC-001406
*/
using Set = Pointset_Powerset<NNC_Polyhedron>;

/*!
  @verifies PPL-SPEC-001396
*/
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
  if (!rejects<std::length_error>([] {
        Set bad(not_a_dimension(), EMPTY);
      }) ||
      !rejects<std::length_error>([&] {
        s.add_space_dimensions_and_embed(not_a_dimension());
      }) ||
      !rejects<std::length_error>([&] {
        s.add_space_dimensions_and_project(not_a_dimension());
      }) ||
      !rejects<std::invalid_argument>([&] {
        zero.remove_space_dimensions(Variables_Set(x));
      }) ||
      !rejects<std::invalid_argument>([&] {
        s.remove_higher_space_dimensions(2);
      }) ||
      !rejects<std::invalid_argument>([&] {
        s.expand_space_dimension(y, 1);
      }) ||
      !rejects<std::invalid_argument>([&] {
        s.fold_space_dimensions(Variables_Set(y), x);
      }) ||
      !rejects<std::invalid_argument>([&] {
        s.fold_space_dimensions(Variables_Set(x), x);
      })) {
    return false;
  }
  Set large(Set::max_space_dimension(), EMPTY);
  if (!rejects<std::length_error>([&] {
        large.concatenate_assign(s);
      }) ||
      !rejects<std::length_error>([&] {
        s.expand_space_dimension(x, not_a_dimension());
      })) {
    return false;
  }
  return s.space_dimension() == 1 && zero.space_dimension() == 0 &&
         s.is_empty();
}

/*!
  @verifies PPL-SPEC-001396
*/
template <class Destination, class Source>
bool
empty_conversion_limit() {
  const dimension_type n =
    Pointset_Powerset<Destination>::max_space_dimension();
  if (n >= Pointset_Powerset<Source>::max_space_dimension()) {
    return true;
  }
  Pointset_Powerset<Source> source(n + 1, EMPTY);
  return rejects<std::length_error>([&] {
    Pointset_Powerset<Destination> bad(source);
  });
}

/*! Empty cross-base conversions still enforce the destination's maximum
 * extent.
 * @verifies PPL-SPEC-001396
 */
bool
conversion_dimensions() {
  return empty_conversion_limit<BD_Shape<mpq_class>, Grid>() &&
         empty_conversion_limit<Octagonal_Shape<mpq_class>, Grid>() &&
         empty_conversion_limit<BD_Shape<mpq_class>, NNC_Polyhedron>() &&
         empty_conversion_limit<Octagonal_Shape<mpq_class>, C_Polyhedron>();
}

/*! All empty affine wrappers still reject invalid denominators and
 * dimensions.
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
  return rejects<std::invalid_argument>([&] {
           s.affine_image(x, x, 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.affine_preimage(x, x, 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_image(x, EQUAL, x, 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_preimage(x, EQUAL, x, 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.bounded_affine_image(x, x, x, 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.bounded_affine_preimage(x, x, x, 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.affine_image(y, x);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.affine_preimage(x, y);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_image(x, bad, x);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_preimage(x, bad, x);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_image(Linear_Expression(x), bad, x + 1);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.generalized_affine_preimage(Linear_Expression(x), bad, x + 1);
         }) &&
         s.is_empty() && s.space_dimension() == 1;
}

/*!
  @verifies PPL-SPEC-001415
  @verifies PPL-SPEC-001416
  @verifies PPL-SPEC-001419
*/
template <class Base>
bool
strict_admission(bool allowed) {
  Pointset_Powerset<Base> s(1, EMPTY);
  bool rejected = rejects<std::invalid_argument>([&] {
    s.generalized_affine_image(x, LESS_THAN, x);
  });
  bool rejected_pre = rejects<std::invalid_argument>([&] {
    s.generalized_affine_preimage(x, LESS_THAN, x);
  });
  bool rejected_expr = rejects<std::invalid_argument>([&] {
    s.generalized_affine_image(Linear_Expression(x), LESS_THAN, x + 1);
  });
  return rejected != allowed && rejected_pre != allowed &&
         rejected_expr != allowed;
}

/*! Strict affine admission follows the base domain even for empty
 * collections.
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001419
 */
bool
empty_strict_admission() {
  return strict_admission<C_Polyhedron>(false) &&
         strict_admission<NNC_Polyhedron>(true) &&
         strict_admission<Grid>(true) &&
         strict_admission<Rational_Box>(true) &&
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
  return rejects<std::invalid_argument>([&] {
           s.add_constraint(y >= 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.add_constraints(cs);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.refine_with_constraint(y >= 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.refine_with_constraints(cs);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.add_congruence(y %= 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.add_congruences(gs);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.refine_with_congruence(y %= 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.refine_with_congruences(gs);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.unconstrain(y);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.unconstrain(Variables_Set(y));
         }) &&
         rejects<std::invalid_argument>([&] {
           s.relation_with(y >= 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.relation_with(y %= 0);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.relation_with(point(y));
         }) &&
         rejects<std::invalid_argument>([&] {
           s.bounds_from_above(y);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.bounds_from_below(y);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.maximize(y, n, d, attained);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.minimize(y, n, d, attained, witness);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.intersection_assign(t);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.difference_assign(t);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.geometrically_covers(t);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.geometrically_equals(t);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.time_elapse_assign(t);
         }) &&
         rejects<std::invalid_argument>([&] {
           s.drop_some_non_integer_points(Variables_Set(y));
         }) &&
         rejects<std::invalid_argument>([&] {
           s.wrap_assign(Variables_Set(y), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
         });
}

/*! Empty disjuncts cannot introduce strict intersection into a union
 * relation.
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

/*!
  @verifies PPL-SPEC-001413
  @verifies PPL-SPEC-001414
  @verifies PPL-SPEC-001415
  @verifies PPL-SPEC-001416
  @verifies PPL-SPEC-001417
  @verifies PPL-SPEC-001418
  @verifies PPL-SPEC-001419
*/
template <class Base, class Operation>
bool
independent_empty_affine_arguments(Operation operation) {
  for (unsigned scenario = 0; scenario != 5; ++scenario) {
    Pointset_Powerset<Base> value(2, EMPTY);
    const Variable var(scenario == 1 ? 2 : 0);
    const Linear_Expression expr(Variable(scenario == 2 ? 2 : 1));
    const Coefficient denominator(scenario == 3 ? 0 : scenario == 4 ? -1 : 1);
    const bool rejected = rejects<std::invalid_argument>([&] {
      operation(value, var, expr, denominator);
    });
    if (rejected != (scenario >= 1 && scenario <= 3) ||
        value.space_dimension() != 2 || value.size() != 0 || !value.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001413
  @verifies PPL-SPEC-001414
  @verifies PPL-SPEC-001415
  @verifies PPL-SPEC-001416
  @verifies PPL-SPEC-001417
  @verifies PPL-SPEC-001418
  @verifies PPL-SPEC-001419
*/
template <class Base, class Operation>
bool
independent_empty_bounded_arguments(Operation operation) {
  for (unsigned scenario = 0; scenario != 6; ++scenario) {
    Pointset_Powerset<Base> value(2, EMPTY);
    const Variable var(scenario == 1 ? 2 : 0);
    const Linear_Expression lower(Variable(scenario == 2 ? 2 : 0));
    const Linear_Expression upper(Variable(scenario == 3 ? 2 : 1));
    const Coefficient denominator(scenario == 4 ? 0 : scenario == 5 ? -1 : 1);
    const bool rejected = rejects<std::invalid_argument>([&] {
      operation(value, var, lower, upper, denominator);
    });
    if (rejected != (scenario >= 1 && scenario <= 4) ||
        value.space_dimension() != 2 || value.size() != 0 || !value.OK()) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001413
 * @verifies PPL-SPEC-001414
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001417
 * @verifies PPL-SPEC-001418
 */
template <class Base>
bool
independent_empty_affine_guards() {
  return independent_empty_affine_arguments<Base>(
           [](auto& s, Variable v, const Linear_Expression& e,
              const Coefficient& d) {
             s.affine_image(v, e, d);
           }) &&
         independent_empty_affine_arguments<Base>(
           [](auto& s, Variable v, const Linear_Expression& e,
              const Coefficient& d) {
             s.affine_preimage(v, e, d);
           }) &&
         independent_empty_affine_arguments<Base>(
           [](auto& s, Variable v, const Linear_Expression& e,
              const Coefficient& d) {
             s.generalized_affine_image(v, EQUAL, e, d);
           }) &&
         independent_empty_affine_arguments<Base>(
           [](auto& s, Variable v, const Linear_Expression& e,
              const Coefficient& d) {
             s.generalized_affine_preimage(v, EQUAL, e, d);
           }) &&
         independent_empty_bounded_arguments<Base>(
           [](auto& s, Variable v, const Linear_Expression& l,
              const Linear_Expression& u, const Coefficient& d) {
             s.bounded_affine_image(v, l, u, d);
           }) &&
         independent_empty_bounded_arguments<Base>(
           [](auto& s, Variable v, const Linear_Expression& l,
              const Linear_Expression& u, const Coefficient& d) {
             s.bounded_affine_preimage(v, l, u, d);
           });
}

/*!
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001419
 */
template <class Base>
bool
independent_empty_expression_guards(bool strict_allowed) {
  for (bool preimage : {false, true}) {
    for (unsigned scenario = 0; scenario != 8; ++scenario) {
      Pointset_Powerset<Base> value(2, EMPTY);
      const Linear_Expression lhs(Variable(scenario == 1 ? 2 : 0));
      const Linear_Expression rhs(Variable(scenario == 2 ? 2 : 1));
      const Relation_Symbol relations[] = {
        EQUAL,         EQUAL,
        EQUAL,         static_cast<Relation_Symbol>(0),
        LESS_OR_EQUAL, GREATER_OR_EQUAL,
        LESS_THAN,     GREATER_THAN};
      const Relation_Symbol relation = relations[scenario];
      const bool rejected = rejects<std::invalid_argument>([&] {
        if (preimage) {
          value.generalized_affine_preimage(lhs, relation, rhs);
        } else {
          value.generalized_affine_image(lhs, relation, rhs);
        }
      });
      const bool invalid = (scenario >= 1 && scenario <= 3) ||
                           (scenario >= 6 && !strict_allowed);
      if (rejected != invalid || value.space_dimension() != 2 ||
          value.size() != 0 || !value.OK()) {
        return false;
      }

      Pointset_Powerset<Base> by_variable(2, EMPTY);
      const Variable var(scenario == 1 ? 2 : 0);
      const bool variable_rejected = rejects<std::invalid_argument>([&] {
        if (preimage) {
          by_variable.generalized_affine_preimage(var, relation, rhs);
        } else {
          by_variable.generalized_affine_image(var, relation, rhs);
        }
      });
      if (variable_rejected != invalid ||
          by_variable.space_dimension() != 2 || by_variable.size() != 0 ||
          !by_variable.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001413
 * @verifies PPL-SPEC-001414
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001417
 * @verifies PPL-SPEC-001418
 * @verifies PPL-SPEC-001419
 */
bool
empty_affine_guards_across_base_domains() {
  return independent_empty_affine_guards<C_Polyhedron>() &&
         independent_empty_affine_guards<NNC_Polyhedron>() &&
         independent_empty_affine_guards<Grid>() &&
         independent_empty_affine_guards<Rational_Box>() &&
         independent_empty_affine_guards<BD_Shape<mpq_class>>() &&
         independent_empty_affine_guards<Octagonal_Shape<mpq_class>>() &&
         independent_empty_expression_guards<C_Polyhedron>(false) &&
         independent_empty_expression_guards<NNC_Polyhedron>(true) &&
         independent_empty_expression_guards<Grid>(true) &&
         independent_empty_expression_guards<Rational_Box>(true) &&
         independent_empty_expression_guards<BD_Shape<mpq_class>>(false) &&
         independent_empty_expression_guards<Octagonal_Shape<mpq_class>>(
           false);
}

/*! Empty unions validate descriptors even though intersection stays empty.
 * @verifies PPL-SPEC-001407
 * @verifies PPL-SPEC-001408
 */
template <class Base>
bool
empty_descriptor_admission() {
  for (unsigned operation = 0; operation != 8; ++operation) {
    for (bool compatible : {false, true}) {
      Pointset_Powerset<Base> value(1, EMPTY);
      const Variable v(compatible ? 0 : 1);
      const Constraint c(v == 0);
      const Constraint_System cs(c);
      const Congruence cg(c);
      const Congruence_System cgs(cg);
      const bool rejected = rejects<std::invalid_argument>([&] {
        switch (operation) {
        case 0:
          value.add_constraint(c);
          break;
        case 1:
          value.refine_with_constraint(c);
          break;
        case 2:
          value.add_constraints(cs);
          break;
        case 3:
          value.refine_with_constraints(cs);
          break;
        case 4:
          value.add_congruence(cg);
          break;
        case 5:
          value.refine_with_congruence(cg);
          break;
        case 6:
          value.add_congruences(cgs);
          break;
        case 7:
          value.refine_with_congruences(cgs);
          break;
        }
      });
      if (rejected == compatible || value.space_dimension() != 1 ||
          value.size() != 0 || !value.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001407
 * @verifies PPL-SPEC-001408
 */
bool
empty_descriptor_admission_across_base_domains() {
  return empty_descriptor_admission<C_Polyhedron>() &&
         empty_descriptor_admission<NNC_Polyhedron>() &&
         empty_descriptor_admission<Grid>() &&
         empty_descriptor_admission<Rational_Box>() &&
         empty_descriptor_admission<BD_Shape<mpq_class>>() &&
         empty_descriptor_admission<Octagonal_Shape<mpq_class>>();
}

/*! @verifies PPL-SPEC-001402
 * @verifies PPL-SPEC-001405
 * @verifies PPL-SPEC-001422
 * @verifies PPL-SPEC-001425
 */
template <class Base>
bool
independent_query_fold_and_wrapping_dimensions() {
  using Powerset = Pointset_Powerset<Base>;
  Powerset value(1, EMPTY), larger(2, EMPTY);
  Coefficient n(7), d(11);
  bool attained = false;
  Generator witness = point();
  if (!rejects<std::invalid_argument>([&] {
        value.is_disjoint_from(larger);
      }) ||
      !rejects<std::invalid_argument>([&] {
        value.contains(larger);
      }) ||
      !rejects<std::invalid_argument>([&] {
        value.strictly_contains(larger);
      }) ||
      !rejects<std::invalid_argument>([&] {
        value.fold_space_dimensions(Variables_Set(), y);
      }) ||
      !rejects<std::invalid_argument>([&] {
        value.maximize(y, n, d, attained, witness);
      }) ||
      !rejects<std::invalid_argument>([&] {
        value.minimize(y, n, d, attained);
      })) {
    return false;
  }
  for (unsigned scenario = 0; scenario != 4; ++scenario) {
    const Variables_Set vars(scenario == 1 ? y : x);
    const Constraint_System cs(Variable(scenario == 2 ? 1 : 0) >= 0);
    const bool rejected = rejects<std::invalid_argument>([&] {
      value.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                        scenario == 0 ? nullptr : &cs);
    });
    if (rejected != (scenario == 1 || scenario == 2)) {
      return false;
    }
  }
  return value.space_dimension() == 1 && value.size() == 0 && value.OK() &&
         value.is_disjoint_from(value) && value.contains(value) &&
         value.strictly_contains(value);
}

/*! @verifies PPL-SPEC-001402
 * @verifies PPL-SPEC-001405
 * @verifies PPL-SPEC-001422
 * @verifies PPL-SPEC-001425
 */
bool
query_fold_and_wrapping_dimensions_across_base_domains() {
  return independent_query_fold_and_wrapping_dimensions<C_Polyhedron>() &&
         independent_query_fold_and_wrapping_dimensions<NNC_Polyhedron>() &&
         independent_query_fold_and_wrapping_dimensions<Grid>() &&
         independent_query_fold_and_wrapping_dimensions<Rational_Box>() &&
         independent_query_fold_and_wrapping_dimensions<
           BD_Shape<mpq_class>>() &&
         independent_query_fold_and_wrapping_dimensions<
           Octagonal_Shape<mpq_class>>();
}

/*! Dimension errors are detected even when neither collection has a disjunct.
 * @verifies PPL-SPEC-001403
 * @verifies PPL-SPEC-001411
 * @verifies PPL-SPEC-001420
 */
template <class Base>
bool
empty_geometric_binary_dimensions() {
  Pointset_Powerset<Base> left(1, EMPTY), right(2, EMPTY);
  const Base component(2, EMPTY);
  if (!rejects<std::invalid_argument>([&] {
        left.geometrically_covers(right);
      }) ||
      !rejects<std::invalid_argument>([&] {
        left.geometrically_equals(right);
      }) ||
      !rejects<std::invalid_argument>([&] {
        left.difference_assign(right);
      }) ||
      !rejects<std::invalid_argument>([&] {
        check_containment(component, left);
      })) {
    return false;
  }
  left.remove_space_dimensions(Variables_Set());
  return left.space_dimension() == 1 && left.size() == 0 && left.OK() &&
         right.space_dimension() == 2 && right.size() == 0 && right.OK();
}

/*! @verifies PPL-SPEC-001403
 * @verifies PPL-SPEC-001411
 * @verifies PPL-SPEC-001420
 */
bool
geometric_binary_dimensions_across_base_domains() {
  return empty_geometric_binary_dimensions<C_Polyhedron>() &&
         empty_geometric_binary_dimensions<NNC_Polyhedron>() &&
         empty_geometric_binary_dimensions<Grid>() &&
         empty_geometric_binary_dimensions<Rational_Box>() &&
         empty_geometric_binary_dimensions<BD_Shape<mpq_class>>() &&
         empty_geometric_binary_dimensions<Octagonal_Shape<mpq_class>>();
}

} // namespace

BEGIN_MAIN
DO_TEST(dimensions);
DO_TEST(conversion_dimensions);
DO_TEST(empty_affine_admission);
DO_TEST(empty_strict_admission);
DO_TEST(empty_argument_dimensions);
DO_TEST(empty_relation);
DO_TEST(empty_affine_guards_across_base_domains);
DO_TEST(empty_descriptor_admission_across_base_domains);
DO_TEST(query_fold_and_wrapping_dimensions_across_base_domains);
DO_TEST(geometric_binary_dimensions_across_base_domains);
END_MAIN
