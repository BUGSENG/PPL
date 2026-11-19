/* Test BD interval-bound export into an exact destination domain.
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

/* @verifies PPL-SPEC-001136 */
using Shape = BD_Shape<mpq_class>;

// A real destination domain implementing the documented native-bound callback
// contract. A false restriction result means its point set is actually empty.
/* @verifies PPL-SPEC-001136 */
class Exact_Destination {
  C_Polyhedron polyhedron;

public:
  /* @verifies PPL-SPEC-001136 */
  explicit Exact_Destination(dimension_type dimension)
    : polyhedron(dimension) {
  }

  /* @verifies PPL-SPEC-001136 */
  explicit Exact_Destination(const C_Polyhedron& value) : polyhedron(value) {
  }

  /* @verifies PPL-SPEC-001136 */
  dimension_type
  space_dimension() const {
    return polyhedron.space_dimension();
  }

  /* @verifies PPL-SPEC-001136 */
  void
  set_empty() {
    polyhedron = C_Polyhedron(space_dimension(), EMPTY);
  }

  /* @verifies PPL-SPEC-001136 */
  bool
  restrict_lower(dimension_type dimension, const mpq_class& value) {
    polyhedron.add_constraint(value.get_den() * Variable(dimension) >=
                              value.get_num());
    return !polyhedron.is_empty();
  }

  /* @verifies PPL-SPEC-001136 */
  bool
  restrict_upper(dimension_type dimension, const mpq_class& value) {
    polyhedron.add_constraint(value.get_den() * Variable(dimension) <=
                              value.get_num());
    return !polyhedron.is_empty();
  }

  // Reject an accidental Checked_Number callback instead of accepting a copy
  // through an implicit conversion; the published callback type is native T.
  /* @verifies PPL-SPEC-001136 */
  template <typename Other>
  bool
  restrict_lower(dimension_type, const Other&) = delete;

  /* @verifies PPL-SPEC-001136 */
  template <typename Other>
  bool
  restrict_upper(dimension_type, const Other&) = delete;

  /* @verifies PPL-SPEC-001136 */
  const C_Polyhedron&
  pointset() const {
    return polyhedron;
  }
};

/* @verifies PPL-SPEC-001136 */
C_Polyhedron
literal_rectangle(int lower_a, int upper_a, int lower_b, int upper_b,
                  int denominator = 1, bool free_c = false) {
  const Variable A(0), B(1), C(2);
  Generator_System generators;
  generators.insert(point(lower_a * A + lower_b * B, denominator));
  generators.insert(point(lower_a * A + upper_b * B, denominator));
  generators.insert(point(upper_a * A + lower_b * B, denominator));
  generators.insert(point(upper_a * A + upper_b * B, denominator));
  if (free_c) {
    generators.insert(line(C));
  }
  return C_Polyhedron(generators);
}

/* @verifies PPL-SPEC-001136 */
bool
same_source(const Shape& source, const Shape& saved) {
  return source.OK() && saved.OK() && source == saved;
}

/*!
  \brief Check closure exports the exact unary hull of correlated bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
closure_exports_the_exact_unary_hull_of_correlated_bounds() {
  const Variable A(0), B(1);
  Shape source(3);
  source.add_constraint(A >= -4);
  source.add_constraint(A - B <= 2);
  source.add_constraint(B <= 3);
  const Shape saved(source);
  Exact_Destination destination(3);
  // Do not query or convert source before this call: export must expose
  // closure.
  source.export_interval_constraints(destination);
  const C_Polyhedron expected = literal_rectangle(-4, 5, -6, 3, 1, true);
  return same_source(source, saved) && destination.pointset().OK() &&
         destination.pointset() == expected;
}

/*!
  \brief Check fractional bounds retain exact numerators and denominators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
fractional_bounds_retain_exact_numerators_and_denominators() {
  const Variable A(0), B(1);
  Shape source(2);
#if PPL_COEFFICIENT_BITS == 8
  // Larger coprime denominators overflow the polyhedral destination's DD
  // arithmetic before its interval-export result can be observed.
  source.add_constraint(2 * A >= -1);
  source.add_constraint(3 * A <= 1);
  source.add_constraint(2 * B >= -1);
  source.add_constraint(3 * B <= 2);
#else
  source.add_constraint(2 * A >= -3);
  source.add_constraint(3 * A <= 5);
  source.add_constraint(4 * B >= -7);
  source.add_constraint(5 * B <= 9);
#endif
  const Shape saved(source);
  Exact_Destination destination(2);
  source.export_interval_constraints(destination);
#if PPL_COEFFICIENT_BITS == 8
  // A is [-1/2,1/3], B is [-1/2,2/3]; common denominator 6.
  const C_Polyhedron expected = literal_rectangle(-3, 2, -3, 4, 6);
#else
  // A is [-3/2,5/3], B is [-7/4,9/5]; common denominator 60.
  const C_Polyhedron expected = literal_rectangle(-90, 100, -105, 108, 60);
#endif
  return same_source(source, saved) && destination.pointset().OK() &&
         destination.pointset() == expected;
}

/*!
  \brief Check one sided export preserves free and extra destination
  coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
one_sided_export_preserves_free_and_extra_destination_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  Shape source(3);
  source.add_constraint(A <= 7);
  source.add_constraint(B >= -3);
  const Shape saved(source);
  C_Polyhedron initial(4);
  initial.add_constraint(D >= 2);
  initial.add_constraint(D <= 5);
  Exact_Destination destination(initial);
  source.export_interval_constraints(destination);
  Generator_System generators;
  generators.insert(point(7 * A - 3 * B + 2 * D));
  generators.insert(point(7 * A - 3 * B + 5 * D));
  generators.insert(ray(-A));
  generators.insert(ray(B));
  generators.insert(line(C));
  const C_Polyhedron expected(generators);
  return same_source(source, saved) && destination.pointset().OK() &&
         destination.space_dimension() == 4 &&
         destination.pointset() == expected;
}

/*!
  \brief Check closure detects a lazy empty source and empties the
  destination.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
closure_detects_a_lazy_empty_source_and_empties_the_destination() {
  const Variable A(0);
  Shape source(2);
  source.add_constraint(A >= 1);
  source.add_constraint(A <= 0);
  const Shape saved(source);
  Exact_Destination destination(3);
  source.export_interval_constraints(destination);
  return same_source(source, saved) && source.is_empty() &&
         destination.pointset().OK() && destination.space_dimension() == 3 &&
         destination.pointset().is_empty();
}

/*!
  \brief Check an exported upper bound can empty an existing destination.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
an_exported_upper_bound_can_empty_an_existing_destination() {
  const Variable C(2);
  Shape source(3);
  source.add_constraint(C <= 1);
  const Shape saved(source);
  C_Polyhedron initial(3);
  initial.add_constraint(C >= 2);
  Exact_Destination destination(initial);
  source.export_interval_constraints(destination);
  return same_source(source, saved) && destination.pointset().OK() &&
         destination.space_dimension() == 3 &&
         destination.pointset().is_empty();
}

/*!
  \brief Check an exported lower bound can empty an existing destination.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
an_exported_lower_bound_can_empty_an_existing_destination() {
  const Variable C(2);
  Shape source(3);
  source.add_constraint(C >= 2);
  const Shape saved(source);
  C_Polyhedron initial(3);
  initial.add_constraint(C <= 1);
  Exact_Destination destination(initial);
  source.export_interval_constraints(destination);
  return same_source(source, saved) && destination.pointset().OK() &&
         destination.space_dimension() == 3 &&
         destination.pointset().is_empty();
}

/*!
  \brief Check zero dimensional sources have the expected existential effect.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
zero_dimensional_sources_have_the_expected_existential_effect() {
  const C_Polyhedron segment = literal_rectangle(-1, 2, 3, 3);
  const Shape universe(0);
  Exact_Destination unchanged(segment);
  universe.export_interval_constraints(unchanged);
  if (!universe.OK() || unchanged.pointset() != segment) {
    return false;
  }
  const Shape empty(0, EMPTY);
  Exact_Destination erased(segment);
  empty.export_interval_constraints(erased);
  return empty.OK() && erased.pointset().OK() &&
         erased.space_dimension() == 2 && erased.pointset().is_empty();
}

/*!
  \brief Check dimension rejection precedes a fresh successful export.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001136
*/
bool
dimension_rejection_precedes_a_fresh_successful_export() {
  const Variable A(0), B(1), C(2), D(3);
  Shape source(3);
  source.add_constraint(C <= 4);
  const Shape saved(source);
  bool caught = false;
  {
    Exact_Destination too_small(2);
    try {
      source.export_interval_constraints(too_small);
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    // Do not inspect a destination after the exceptional return.
  }
  if (!caught) {
    return false;
  }
  Exact_Destination destination(4);
  source.export_interval_constraints(destination);
  Generator_System generators;
  generators.insert(point(4 * C));
  generators.insert(ray(-C));
  generators.insert(line(A));
  generators.insert(line(B));
  generators.insert(line(D));
  const C_Polyhedron expected(generators);
  return same_source(source, saved) && destination.pointset().OK() &&
         destination.space_dimension() == 4 &&
         destination.pointset() == expected;
}

} // namespace

BEGIN_MAIN
DO_TEST(closure_exports_the_exact_unary_hull_of_correlated_bounds);
DO_TEST(fractional_bounds_retain_exact_numerators_and_denominators);
DO_TEST(one_sided_export_preserves_free_and_extra_destination_coordinates);
DO_TEST(closure_detects_a_lazy_empty_source_and_empties_the_destination);
DO_TEST(an_exported_upper_bound_can_empty_an_existing_destination);
DO_TEST(an_exported_lower_bound_can_empty_an_existing_destination);
DO_TEST(zero_dimensional_sources_have_the_expected_existential_effect);
DO_TEST(dimension_rejection_precedes_a_fresh_successful_export);
END_MAIN
