/* Test native shape conversions from exact rational geometry.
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
#include <utility>

namespace {

#if PPL_CAN_CONTROL_FPU &&                                                   \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)

// These literal vertices are an independent geometric oracle; none is
// extracted by converting the shape under test or rounding a native number.
/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
C_Polyhedron
quadrilateral(int a0, int b0, int a1, int b1, int a2, int b2, int a3, int b3,
              int denominator = 1, bool free_c = false) {
  const Variable A(0), B(1), C(2);
  Generator_System generators;
  generators.insert(point(a0 * A + b0 * B, denominator));
  generators.insert(point(a1 * A + b1 * B, denominator));
  generators.insert(point(a2 * A + b2 * B, denominator));
  generators.insert(point(a3 * A + b3 * B, denominator));
  if (free_c) {
    generators.insert(line(C));
  }
  return C_Polyhedron(generators);
}

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
C_Polyhedron
triangle(int a0, int b0, int a1, int b1, int a2, int b2) {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(a0 * A + b0 * B));
  generators.insert(point(a1 * A + b1 * B));
  generators.insert(point(a2 * A + b2 * B));
  return C_Polyhedron(generators);
}

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
template <template <typename> class Shape>
Shape<mpq_class>
dyadic_source(bool octagonal) {
  const Variable A(0), B(1);
  Shape<mpq_class> source(3);
#if PPL_COEFFICIENT_BITS == 8
  // Keep the independent polyhedral oracle's DD intermediates representable.
  if (octagonal) {
    source.add_constraint(2 * (A + B) >= -1);
    source.add_constraint(2 * (A + B) <= 1);
    source.add_constraint(2 * (A - B) >= -1);
    source.add_constraint(2 * (A - B) <= 1);
  } else {
    source.add_constraint(2 * A >= -1);
    source.add_constraint(2 * A <= 1);
    source.add_constraint(B - A >= 0);
    source.add_constraint(2 * (B - A) <= 1);
  }
#else
  if (octagonal) {
    // S=A+B is [-3/2,5/2], D=A-B is [-5/4,7/4].
    source.add_constraint(2 * (A + B) >= -3);
    source.add_constraint(2 * (A + B) <= 5);
    source.add_constraint(4 * (A - B) >= -5);
    source.add_constraint(4 * (A - B) <= 7);
  } else {
    // A is [-3/2,5/4], D=B-A is [1/2,5/2].
    source.add_constraint(2 * A >= -3);
    source.add_constraint(4 * A <= 5);
    source.add_constraint(2 * (B - A) >= 1);
    source.add_constraint(2 * (B - A) <= 5);
  }
#endif
  return source;
}

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
template <template <typename> class Shape, typename Native>
bool
dyadic_conversion(bool octagonal) {
  Shape<mpq_class> source = dyadic_source<Shape>(octagonal);
  // Copying the source does not force its pending closure. The converting
  // constructor must perform the closure needed before copying the matrix.
  const Shape<mpq_class> saved(source);
  const Shape<Native> converted(source);
  const C_Polyhedron expected =
#if PPL_COEFFICIENT_BITS == 8
    octagonal ? quadrilateral(-1, 0, 0, -1, 0, 1, 1, 0, 2, true)
              : quadrilateral(-1, -1, -1, 0, 1, 1, 1, 2, 2, true);
#else
    octagonal ? quadrilateral(-11, -1, 1, -13, 5, 15, 17, 3, 8, true)
              : quadrilateral(-6, -4, -6, 4, 5, 7, 5, 15, 4, true);
#endif
  const C_Polyhedron actual(converted);
  const Shape<mpq_class> reconstructed(converted);
  if (!source.OK() || !saved.OK() || !converted.OK() || !reconstructed.OK() ||
      source != saved || actual != expected ||
      C_Polyhedron(source) != expected ||
      C_Polyhedron(reconstructed) != expected) {
    return false;
  }
  // Query every literal point and the free-coordinate line through the
  // native generator-relation path. These dyadic bounds have small exact
  // numerators and denominators even with wider native floating types.
  const Generator_System& witnesses = expected.generators();
  for (const auto& generator : std::as_const(witnesses)) {
    if (!converted.relation_with(generator)
          .implies(Poly_Gen_Relation::subsumes())) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
template <template <typename> class Shape, typename Native>
bool
nonbinary_conversion(bool octagonal) {
  const Variable A(0), B(1);
  Shape<mpq_class> source(2);
#if PPL_COEFFICIENT_BITS == 8
  if (octagonal) {
    source.add_constraint(A + B >= 0);
    source.add_constraint(3 * (A + B) <= 1);
    source.add_constraint(A - B >= 0);
    source.add_constraint(3 * (A - B) <= 1);
  } else {
    source.add_constraint(A >= 0);
    source.add_constraint(3 * A <= 1);
    source.add_constraint(B - A >= 0);
    source.add_constraint(3 * (B - A) <= 1);
  }
#else
  if (octagonal) {
    // S=A+B is [-2/3,1/3], D=A-B is [-1/5,2/5].
    source.add_constraint(3 * (A + B) >= -2);
    source.add_constraint(3 * (A + B) <= 1);
    source.add_constraint(5 * (A - B) >= -1);
    source.add_constraint(5 * (A - B) <= 2);
  } else {
    // A is [-2/3,1/3], D=B-A is [-1/5,2/5].
    source.add_constraint(3 * A >= -2);
    source.add_constraint(3 * A <= 1);
    source.add_constraint(5 * (B - A) >= -1);
    source.add_constraint(5 * (B - A) <= 2);
  }
#endif
  const Shape<mpq_class> saved(source);
  const Shape<Native> converted(source);
  // Observe native bounds exactly without exporting their dyadic numerators
  // to the configured (possibly bounded) polyhedral coefficient type.
  const Shape<mpq_class> actual(converted);
  const C_Polyhedron expected =
#if PPL_COEFFICIENT_BITS == 8
    octagonal ? quadrilateral(0, 0, 1, -1, 1, 1, 2, 0, 6)
              : quadrilateral(0, 0, 0, 1, 1, 1, 1, 2, 3);
#else
    octagonal ? quadrilateral(-13, -7, -4, -16, 2, 8, 11, -1, 30)
              : quadrilateral(-10, -13, -10, -4, 5, 2, 5, 11, 15);
#endif
  // The exact source must be contained, while a deliberately coarse dyadic
  // outer shape rules out a vacuous answer such as the universe.
  const C_Polyhedron coarse_outer =
    octagonal ? quadrilateral(-1, 0, 0, -1, 0, 1, 1, 0)
              : quadrilateral(-1, -2, -1, 0, 1, 0, 1, 2);
  const Shape<mpq_class> exact_expected(expected);
  const Shape<mpq_class> exact_outer(coarse_outer);
  // Exact containment includes every literal rational vertex. Native
  // generator-relation checks belong to the dyadic fixture above: rounded
  // nonbinary bounds may need more integer bits than Coefficient provides.
  return source.OK() && saved.OK() && converted.OK() && actual.OK() &&
         source == saved && C_Polyhedron(source) == expected &&
         actual.contains(exact_expected) && exact_outer.contains(actual);
}

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
template <template <typename> class Shape, typename Native>
bool
empty_and_universe_conversion() {
  const Variable A(0);
  for (dimension_type dimension :
       {dimension_type(0), dimension_type(1), dimension_type(3)}) {
    const Shape<mpq_class> empty(dimension, EMPTY);
    const Shape<mpq_class> universe(dimension, UNIVERSE);
    const Shape<Native> converted_empty(empty);
    const Shape<Native> converted_universe(universe);
    if (!converted_empty.OK() || !converted_universe.OK() ||
        converted_empty.space_dimension() != dimension ||
        converted_universe.space_dimension() != dimension ||
        !converted_empty.is_empty() || !converted_universe.is_universe() ||
        C_Polyhedron(converted_empty) != C_Polyhedron(dimension, EMPTY) ||
        C_Polyhedron(converted_universe) !=
          C_Polyhedron(dimension, UNIVERSE)) {
      return false;
    }
  }
  Shape<mpq_class> latent_empty(2);
  latent_empty.add_constraint(A <= 0);
  latent_empty.add_constraint(A >= 1);
  // Do not query emptiness or constraints before the converting constructor.
  const Shape<Native> converted_latent_empty(latent_empty);
  return converted_latent_empty.OK() &&
         converted_latent_empty.space_dimension() == 2 &&
         converted_latent_empty.is_empty() && latent_empty.is_empty();
}

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
template <template <typename> class Shape, typename Native>
bool
conversion_and_copy_histories(bool octagonal) {
  const Variable A(0), B(1);
  Shape<mpq_class> source(2);
  if (octagonal) {
    source.add_constraint(A + B >= 0);
    source.add_constraint(A + B <= 2);
    source.add_constraint(A - B >= -2);
    source.add_constraint(A - B <= 0);
  } else {
    source.add_constraint(A >= 0);
    source.add_constraint(A <= 2);
    source.add_constraint(B - A >= 1);
    source.add_constraint(B - A <= 3);
  }
  Shape<Native> converted(source);
  const Shape<Native> copied(converted, POLYNOMIAL_COMPLEXITY);
  Shape<Native> assigned(3, EMPTY);
  assigned = copied;
  const C_Polyhedron original = octagonal
                                  ? quadrilateral(-1, 1, 0, 0, 0, 2, 1, 1)
                                  : quadrilateral(0, 1, 0, 3, 2, 3, 2, 5);
  // Source mutation cannot change an independently owned native conversion.
  if (octagonal) {
    source.add_constraint(A + B <= 1);
  } else {
    source.add_constraint(2 * A <= 1);
  }
  const C_Polyhedron changed_source =
    octagonal ? quadrilateral(-2, 2, 0, 0, -1, 3, 1, 1, 2)
              : quadrilateral(0, 2, 0, 6, 1, 3, 1, 7, 2);
  const Shape<Native> next_conversion(source);
  if (C_Polyhedron(converted) != original ||
      C_Polyhedron(next_conversion) != changed_source ||
      C_Polyhedron(source) != changed_source) {
    return false;
  }
  // Native mutation must likewise leave its copies and original source
  // intact.
  if (octagonal) {
    converted.add_constraint(A >= 0);
  } else {
    converted.add_constraint(B <= 2);
  }
  const C_Polyhedron changed_conversion =
    octagonal ? triangle(0, 0, 0, 2, 1, 1) : triangle(0, 1, 0, 2, 1, 2);
  return source.OK() && converted.OK() && copied.OK() && assigned.OK() &&
         next_conversion.OK() && assigned.space_dimension() == 2 &&
         C_Polyhedron(converted) == changed_conversion &&
         C_Polyhedron(copied) == original &&
         C_Polyhedron(assigned) == original &&
         C_Polyhedron(source) == changed_source;
}

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
template <template <typename> class Shape, typename Native>
bool
conversion_group(unsigned int which, bool octagonal,
                 const char* native_name) {
  nout << "native type: " << native_name << '\n';
  if (which == 0) {
    return dyadic_conversion<Shape, Native>(octagonal);
  }
  if (which == 1) {
    return nonbinary_conversion<Shape, Native>(octagonal);
  }
  if (which == 2) {
    return empty_and_universe_conversion<Shape, Native>();
  }
  return conversion_and_copy_histories<Shape, Native>(octagonal);
}

#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
       // || PPL_SUPPORTED_LONG_DOUBLE)

/* @verifies PPL-SPEC-001059
   @verifies PPL-SPEC-001149 */
template <template <typename> class Shape>
bool
supported_conversion_group(unsigned int which, bool octagonal) {
  bool ok = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  ok = conversion_group<Shape, float>(which, octagonal, "float") && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  ok = conversion_group<Shape, double>(which, octagonal, "double") && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  ok =
    conversion_group<Shape, long double>(which, octagonal, "long double") &&
    ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
#if !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || \
                              PPL_SUPPORTED_LONG_DOUBLE))
  PPL_USED(which);
  PPL_USED(octagonal);
  nout << "No supported native floating-point type: body inactive.\n";
#endif // !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT ||
       // PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE))
  return ok;
}

/*!
  \brief Check bd dyadic correlations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001059
*/
bool
bd_dyadic_correlations() {
  return supported_conversion_group<BD_Shape>(0, false);
}

/*!
  \brief Check octagonal dyadic correlations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001149
*/
bool
octagonal_dyadic_correlations() {
  return supported_conversion_group<Octagonal_Shape>(0, true);
}

/*!
  \brief Check bd nonbinary outward witnesses.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001059
*/
bool
bd_nonbinary_outward_witnesses() {
  return supported_conversion_group<BD_Shape>(1, false);
}

/*!
  \brief Check octagonal nonbinary outward witnesses.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001149
*/
bool
octagonal_nonbinary_outward_witnesses() {
  return supported_conversion_group<Octagonal_Shape>(1, true);
}

/*!
  \brief Check bd empty universe and latent emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001059
*/
bool
bd_empty_universe_and_latent_emptiness() {
  return supported_conversion_group<BD_Shape>(2, false);
}

/*!
  \brief Check octagonal empty universe and latent emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001149
*/
bool
octagonal_empty_universe_and_latent_emptiness() {
  return supported_conversion_group<Octagonal_Shape>(2, true);
}

/*!
  \brief Check bd conversion copy and mutation histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001059
*/
bool
bd_conversion_copy_and_mutation_histories() {
  return supported_conversion_group<BD_Shape>(3, false);
}

/*!
  \brief Check octagonal conversion copy and mutation histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001149
*/
bool
octagonal_conversion_copy_and_mutation_histories() {
  return supported_conversion_group<Octagonal_Shape>(3, true);
}

} // namespace

BEGIN_MAIN
DO_TEST(bd_dyadic_correlations);
DO_TEST(octagonal_dyadic_correlations);
DO_TEST(bd_nonbinary_outward_witnesses);
DO_TEST(octagonal_nonbinary_outward_witnesses);
DO_TEST(bd_empty_universe_and_latent_emptiness);
DO_TEST(octagonal_empty_universe_and_latent_emptiness);
DO_TEST(bd_conversion_copy_and_mutation_histories);
DO_TEST(octagonal_conversion_copy_and_mutation_histories);
END_MAIN
