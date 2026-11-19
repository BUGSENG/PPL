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
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \tparam Object Owned object type whose lifetime is observed.
  \param source Numerical input whose value and preservation are checked.
  \param dimension Ambient dimension of the independent geometric model.
  \param representation Storage representation selected by the control.
  \param force_representation Whether to explicitly select the tested storage
    representation.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
template <typename Object>
Object
resized_copy(const Object& source, dimension_type dimension,
             Representation representation, bool force_representation) {
  return force_representation ? Object(source, dimension, representation)
                              : Object(source, dimension);
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \param representation Storage representation selected by the control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
Representation
opposite(Representation representation) {
  return representation == DENSE ? SPARSE : DENSE;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \param source Numerical input whose value and preservation are checked.
  \param dimension Ambient dimension of the independent geometric model.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
check_copies(const Constraint& source, dimension_type dimension,
             const Constraint& expected) {
  const Constraint saved(source);
  bool ok = true;
  for (bool force : {false, true}) {
    const Representation representation =
      force ? opposite(source.representation()) : source.representation();
    const Constraint copy =
      resized_copy(source, dimension, representation, force);
    bool same = copy.OK() && copy.space_dimension() == dimension &&
                copy.representation() == representation &&
                copy.type() == expected.type();
    if (dimension == 0) {
      // R^0 has one point. Constant predicates denote either that point
      // or the empty set; their signed/scaled encodings need not coincide.
      same = ((copy.is_tautological() && expected.is_tautological()) ||
              (copy.is_inconsistent() && expected.is_inconsistent())) &&
             same;
    } else {
      same = copy == expected &&
             copy.inhomogeneous_term() == expected.inhomogeneous_term() &&
             same;
    }
    for (dimension_type i = 0; i < dimension; ++i) {
      same =
        copy.coefficient(Variable(i)) == expected.coefficient(Variable(i)) &&
        same;
    }
    ok = same && source == saved &&
         source.representation() == saved.representation() && ok;
  }
  return ok;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
strict_prefix_copies_preserve_the_epsilon_and_free_new_dimensions() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Constraint source(Constraint(2 * A + 3 * B + 5 * C + 7 > 0),
                            representation);
    for (dimension_type dimension : {0U, 1U, 3U, 5U}) {
      // Coefficient-prefix truncation: this is not existential elimination.
      Linear_Expression literal(7);
      if (dimension > 0) {
        literal += 2 * A;
      }
      if (dimension > 1) {
        literal += 3 * B;
      }
      if (dimension > 2) {
        literal += 5 * C;
      }
      literal.set_space_dimension(dimension);
      ok = check_copies(source, dimension, Constraint(literal > 0)) && ok;
    }
  }
  return ok;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
closed_prefix_copies_normalize_the_retained_coefficients() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Constraint source(Constraint(2 * A + 3 * B >= 0), representation);
    for (dimension_type dimension : {0U, 1U, 2U, 4U}) {
      Linear_Expression literal;
      if (dimension > 0) {
        literal += 2 * A;
      }
      if (dimension > 1) {
        literal += 3 * B;
      }
      literal.set_space_dimension(dimension);
      const Constraint expected(literal >= 0);
      // At dimension1, gcd(2)=2, so the canonical coefficient is1.
      if (dimension == 1 && expected.coefficient(A) != 1) {
        return false;
      }
      ok = check_copies(source, dimension, expected) && ok;
    }
  }
  return ok;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
equality_prefix_copies_preserve_the_constant_and_sign() {
  const Variable A(0), B(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Constraint source(Constraint(-2 * A + 3 * B + 6 == 0),
                            representation);
    for (dimension_type dimension : {0U, 1U, 2U, 4U}) {
      Linear_Expression literal(6);
      if (dimension > 0) {
        literal -= 2 * A;
      }
      if (dimension > 1) {
        literal += 3 * B;
      }
      literal.set_space_dimension(dimension);
      const Constraint expected(literal == 0);
      // -2*A+6==0 is exactly A-3==0, in canonical sign/scale.
      if (dimension == 1 && (expected.coefficient(A) != 1 ||
                             expected.inhomogeneous_term() != -3)) {
        return false;
      }
      ok = check_copies(source, dimension, expected) && ok;
    }
  }
  return ok;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
zero_dimensional_constraints_extend_without_coupling() {
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    for (int constant : {0, 1}) {
      const Constraint source(Constraint(Linear_Expression(constant) == 0),
                              representation);
      for (dimension_type dimension : {0U, 1U, 4U}) {
        Linear_Expression literal(constant);
        literal.set_space_dimension(dimension);
        ok = check_copies(source, dimension, Constraint(literal == 0)) && ok;
      }
    }
  }
  return ok;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
original_strict_dimension_changes_preserve_their_literal_sets() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    const Constraint lower(Constraint(A > 0), representation);
    for (dimension_type dimension : {1U, 4U}) {
      Linear_Expression literal(A);
      literal.set_space_dimension(dimension);
      ok = check_copies(lower, dimension, Constraint(literal > 0)) && ok;
    }
    const Constraint wider(Constraint(A + 2 * B + 3 * C > 0), representation);
    ok = check_copies(wider, 1, Constraint(A > 0)) && ok;
  }
  return ok;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \param source Numerical input whose value and preservation are checked.
  \param dimension Ambient dimension of the independent geometric model.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
check_destructive_resize(const Constraint& source, dimension_type dimension,
                         const Constraint& expected) {
  const Constraint saved(source);
  Constraint actual(source);
  actual.set_space_dimension(dimension);
  bool ok = actual.OK() && actual.space_dimension() == dimension &&
            actual.representation() == source.representation() &&
            actual.type() == expected.type();
  if (dimension == 0) {
    // At dimension zero the mathematical predicate is true or false;
    // compare that literal truth as well as the canonical invariant.
    ok = ((actual.is_tautological() && expected.is_tautological()) ||
          (actual.is_inconsistent() && expected.is_inconsistent())) &&
         ok;
  } else {
    ok = actual == expected && ok;
    // Strict constraints can use different positive scalings of the ordinary
    // coefficients with the same negative epsilon coefficient. Compare their
    // halfspaces; require raw canonical coefficients only in the closed case.
    if (actual.is_strict_inequality()) {
      // These strict prefix cases have one variable. Independently compare
      // their rational cutoffs and inequality orientation by cross-products.
      const Variable A(0);
      ok = dimension == 1 && expected.coefficient(A) != 0 &&
           sgn(actual.coefficient(A)) == sgn(expected.coefficient(A)) &&
           actual.coefficient(A) * expected.inhomogeneous_term() ==
             expected.coefficient(A) * actual.inhomogeneous_term() &&
           ok;
    } else {
      ok = actual.inhomogeneous_term() == expected.inhomogeneous_term() && ok;
      for (dimension_type i = 0; i < dimension; ++i) {
        ok = actual.coefficient(Variable(i)) ==
               expected.coefficient(Variable(i)) &&
             ok;
      }
    }
  }
  return ok && source == saved && source.OK();
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
destructive_closed_prefix_resize_restores_the_retained_gcd() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    // The removed coefficient 5 prevents an initial common factor.
    // After deleting B, 6A-14 has gcd 2 and denotes 3A-7.
    if (!check_destructive_resize(
          Constraint(6 * A + 5 * B >= 14, representation), 1,
          Constraint(3 * A >= 7)) ||
        !check_destructive_resize(
          Constraint(6 * A + 5 * B == 14, representation), 1,
          Constraint(3 * A == 7)) ||
        !check_destructive_resize(
          Constraint(6 * A + 5 * B <= -14, representation), 1,
          Constraint(3 * A <= -7))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
destructive_equality_resize_keeps_its_canonical_sign() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    // Deleting a coordinate is coefficient-prefix truncation, not
    // existential elimination. The two resulting points are -7/3 and 7/3.
    if (!check_destructive_resize(
          Constraint(5 * B - 6 * A == 14, representation), 1,
          Constraint(3 * A == -7)) ||
        !check_destructive_resize(
          Constraint(5 * B - 6 * A == -14, representation), 1,
          Constraint(3 * A == 7))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
destructive_strict_resize_preserves_the_epsilon_coordinate() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!check_destructive_resize(
          Constraint(6 * A + 5 * B + 11 * C > 14, representation), 1,
          Constraint(6 * A > 14)) ||
        !check_destructive_resize(
          Constraint(6 * A + 5 * B + 11 * C < -14, representation), 1,
          Constraint(6 * A < -14)) ||
        !check_destructive_resize(
          Constraint(6 * A + 0 * B > 14, representation), 1,
          Constraint(6 * A > 14))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
destructive_zero_dimensional_resize_has_the_literal_truth_value() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!check_destructive_resize(Constraint(A + 2 * B == 0, representation),
                                  0, Constraint(Linear_Expression(0) == 0)) ||
        !check_destructive_resize(Constraint(A + 2 * B == 14, representation),
                                  0,
                                  Constraint(Linear_Expression(0) == 14)) ||
        !check_destructive_resize(
          Constraint(A + 2 * B >= -14, representation), 0,
          Constraint(Linear_Expression(0) >= -14)) ||
        !check_destructive_resize(Constraint(A + 2 * B >= 14, representation),
                                  0,
                                  Constraint(Linear_Expression(0) >= 14)) ||
        !check_destructive_resize(Constraint(A + 2 * B > 0, representation),
                                  0, Constraint(Linear_Expression(0) > 0)) ||
        !check_destructive_resize(Constraint(A + 2 * B > -14, representation),
                                  0,
                                  Constraint(Linear_Expression(0) > -14))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint dimension changes against exact literal affine
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000106
*/
bool
destructive_resize_then_growth_does_not_restore_erased_coefficients() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (unsigned kind = 0; kind != 3; ++kind) {
      const Linear_Expression source_expr(6 * A + 5 * B + 11 * C - 14);
      const Constraint source(kind == 0   ? source_expr == 0
                              : kind == 1 ? source_expr >= 0
                                          : source_expr > 0,
                              representation);
      Constraint actual(source);
      actual.set_space_dimension(1);
      if (!actual.OK()) {
        return false;
      }
      actual.set_space_dimension(4);
      Linear_Expression retained(6 * A - 14);
      retained.set_space_dimension(4);
      const Constraint literal(kind == 0   ? retained == 0
                               : kind == 1 ? retained >= 0
                                           : retained > 0);
      if (!actual.OK() || actual.space_dimension() != 4 ||
          actual.representation() != representation || actual != literal ||
          actual.type() != literal.type() || actual.coefficient(B) != 0 ||
          actual.coefficient(C) != 0 ||
          actual.coefficient(Variable(3)) != 0 ||
          source.space_dimension() != 3 || source.coefficient(B) == 0 ||
          source.coefficient(C) == 0 || !source.OK()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(strict_prefix_copies_preserve_the_epsilon_and_free_new_dimensions);
DO_TEST(closed_prefix_copies_normalize_the_retained_coefficients);
DO_TEST(equality_prefix_copies_preserve_the_constant_and_sign);
DO_TEST(zero_dimensional_constraints_extend_without_coupling);
DO_TEST(original_strict_dimension_changes_preserve_their_literal_sets);
DO_TEST(destructive_closed_prefix_resize_restores_the_retained_gcd);
DO_TEST(destructive_equality_resize_keeps_its_canonical_sign);
DO_TEST(destructive_strict_resize_preserves_the_epsilon_coordinate);
DO_TEST(destructive_zero_dimensional_resize_has_the_literal_truth_value);
DO_TEST(destructive_resize_then_growth_does_not_restore_erased_coefficients);
END_MAIN
