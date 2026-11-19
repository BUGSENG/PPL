/* Test resized copies of public coefficient objects.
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

namespace {

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \tparam Object Owned object type whose lifetime is observed.
  \param source Numerical input whose value and preservation are checked.
  \param dimension Ambient dimension of the independent geometric model.
  \param representation Storage representation selected by the control.
  \param force_representation Whether to explicitly select the tested storage
    representation.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
template <typename Object>
Object
resized_copy(const Object& source, dimension_type dimension,
             Representation representation, bool force_representation) {
  return force_representation ? Object(source, dimension, representation)
                              : Object(source, dimension);
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \param representation Storage representation selected by the control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
Representation
opposite(Representation representation) {
  return representation == DENSE ? SPARSE : DENSE;
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \param source Numerical input whose value and preservation are checked.
  \param dimension Ambient dimension of the independent geometric model.
  \param expected Independent expected value or diagnostic result.
  \param require_canonical_coefficients Whether to require the literal
    normalized coefficient representation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
check_copies(const Generator& source, dimension_type dimension,
             const Generator& expected, bool require_canonical_coefficients) {
  const Generator saved(source);
  bool ok = true;
  for (bool force : {false, true}) {
    const Representation representation =
      force ? opposite(source.representation()) : source.representation();
    const Generator copy =
      resized_copy(source, dimension, representation, force);
    bool same = copy.OK() && copy.space_dimension() == dimension &&
                copy.representation() == representation &&
                copy.type() == expected.type() && copy == expected;
    for (dimension_type i = 0; i < dimension; ++i) {
      if (copy.is_point() || copy.is_closure_point()) {
        same = copy.coefficient(Variable(i)) * expected.divisor() ==
                 expected.coefficient(Variable(i)) * copy.divisor() &&
               same;
      }
      if (require_canonical_coefficients) {
        same = copy.coefficient(Variable(i)) ==
                 expected.coefficient(Variable(i)) &&
               same;
      }
    }
    if (require_canonical_coefficients &&
        (copy.is_point() || copy.is_closure_point())) {
      same = copy.divisor() == expected.divisor() && same;
    }
    ok = same && source == saved &&
         source.representation() == saved.representation() && ok;
  }
  return ok;
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
closed_point_prefix_copies_normalize_rational_coordinates() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Generator source(point(2 * A + 3 * B, 4), representation);
    for (dimension_type dimension : {0U, 1U, 2U, 4U}) {
      Linear_Expression literal;
      if (dimension > 0) {
        literal += 2 * A;
      }
      if (dimension > 1) {
        literal += 3 * B;
      }
      literal.set_space_dimension(dimension);
      const Generator expected(point(literal, 4));
      // Retaining only A gives2/4=1/2, not a noncanonical2/4 row.
      if (dimension == 1 &&
          (expected.coefficient(A) != 1 || expected.divisor() != 2)) {
        return false;
      }
      ok = check_copies(source, dimension, expected, true) && ok;
    }
  }
  return ok;
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \param closure Whether to construct a closure rather than included point.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
live_nnc_prefix_copies(bool closure) {
  const Variable A(0), B(1), C(2);
  // A in(0,1], B=3/4, C=5/4: public minimization supplies an actual
  // included endpoint at A=1 and an excluded closure endpoint at A=0.
  NNC_Polyhedron owner(3);
  owner.add_constraint(A > 0);
  owner.add_constraint(A <= 1);
  owner.add_constraint(4 * B == 3);
  owner.add_constraint(4 * C == 5);
  const Generator_System& generators = owner.minimized_generators();
  bool found = false;
  bool ok = true;
  for (const Generator& generator : generators) {
    if (closure ? !generator.is_closure_point() : !generator.is_point()) {
      continue;
    }
    found = true;
    // All uses of the borrowed generator range finish while owner is live;
    // source and saved copies below own independent coefficient payloads.
    for (Representation representation : {DENSE, SPARSE}) {
      const Generator source(generator, representation);
      for (dimension_type dimension : {0U, 1U, 3U, 5U}) {
        Linear_Expression literal;
        if (dimension > 0 && !closure) {
          literal += 4 * A;
        }
        if (dimension > 1) {
          literal += 3 * B;
        }
        if (dimension > 2) {
          literal += 5 * C;
        }
        literal.set_space_dimension(dimension);
        const Generator expected =
          closure ? closure_point(literal, 4) : point(literal, 4);
        // NNC epsilon may affect syntactic normalization; the rational
        // coordinate oracle uses exact cross-products, not its scale.
        ok = check_copies(source, dimension, expected, false) && ok;
      }
    }
  }
  return found && owner.OK() && ok;
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
live_nnc_included_points_preserve_membership_after_resizing() {
  return live_nnc_prefix_copies(false);
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
live_nnc_closure_points_preserve_boundary_kind_after_resizing() {
  return live_nnc_prefix_copies(true);
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
nonzero_ray_and_line_prefix_copies_keep_the_retained_direction() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool line_kind : {false, true}) {
      const Generator source = line_kind
                                 ? line(-2 * A + 3 * B, representation)
                                 : ray(2 * A + 3 * B, representation);
      for (dimension_type dimension : {1U, 2U, 4U}) {
        Linear_Expression literal(line_kind ? -2 * A : 2 * A);
        if (dimension > 1) {
          literal += 3 * B;
        }
        literal.set_space_dimension(dimension);
        const Generator expected = line_kind ? line(literal) : ray(literal);
        ok = check_copies(source, dimension, expected, true) && ok;
      }
    }
  }
  // A ray/line whose retained prefix is zero is deliberately excluded:
  // this test does not choose its unresolved shrink contract.
  return ok;
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
zero_dimensional_point_kinds_extend_at_the_origin() {
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool closure : {false, true}) {
      const Generator source =
        closure ? closure_point(Linear_Expression(), 1, representation)
                : point(Linear_Expression(), 1, representation);
      for (dimension_type dimension : {0U, 1U, 4U}) {
        Linear_Expression literal;
        literal.set_space_dimension(dimension);
        const Generator expected =
          closure ? closure_point(literal) : point(literal);
        ok = check_copies(source, dimension, expected, true) && ok;
      }
    }
  }
  return ok;
}

/*!
  \brief Check generator resized copies against literal rational coordinates
    and kinds.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000189
*/
bool
original_live_nnc_point_extension_preserves_its_kind_and_zero_coordinates() {
  const Variable A(0);
  NNC_Polyhedron owner(1);
  owner.add_constraint(A == 1);
  const Generator_System& generators = owner.minimized_generators();
  bool found = false;
  bool ok = true;
  Linear_Expression literal(A);
  literal.set_space_dimension(4);
  const Generator expected(point(literal));
  for (const Generator& generator : generators) {
    if (!generator.is_point()) {
      continue;
    }
    found = true;
    for (Representation representation : {DENSE, SPARSE}) {
      const Generator source(generator, representation);
      ok = check_copies(source, 4, expected, false) && ok;
    }
  }
  return found && owner.OK() && ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(closed_point_prefix_copies_normalize_rational_coordinates);
DO_TEST(live_nnc_included_points_preserve_membership_after_resizing);
DO_TEST(live_nnc_closure_points_preserve_boundary_kind_after_resizing);
DO_TEST(nonzero_ray_and_line_prefix_copies_keep_the_retained_direction);
DO_TEST(zero_dimensional_point_kinds_extend_at_the_origin);
DO_TEST(
  original_live_nnc_point_extension_preserves_its_kind_and_zero_coordinates);
END_MAIN
