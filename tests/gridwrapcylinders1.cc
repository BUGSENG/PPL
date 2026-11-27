/* Test finite wrapping and set cylindrification of Grid powersets.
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
#include <array>

namespace {

/* @verifies PPL-SPEC-001425 */
using Grid_Powerset = Pointset_Powerset<Grid>;

/* @verifies PPL-SPEC-001425 */
constexpr bool small_coefficients = PPL_COEFFICIENT_BITS == 8;

/* @verifies PPL-SPEC-001425 */
bool
matches(const Grid_Powerset& actual, const Grid_Powerset& expected) {
  return actual.space_dimension() == expected.space_dimension() &&
         actual.geometrically_equals(expected) && actual.OK() &&
         expected.OK();
}

/* @verifies PPL-SPEC-001425 */
bool
has_point(const Grid_Powerset& grids, const Linear_Expression& coordinates,
          int divisor = 1) {
  return grids.relation_with(point(coordinates, divisor))
    .implies(Poly_Gen_Relation::subsumes());
}

/* @verifies PPL-SPEC-001425 */
void
add_point(Grid_Powerset& grids, const Linear_Expression& coordinates,
          int divisor = 1) {
  Grid singleton(grids.space_dimension(), EMPTY);
  singleton.add_grid_generator(grid_point(coordinates, divisor));
  grids.add_disjunct(singleton);
}

// Even the narrowest supported wrapping width needs a frequency of 256.
// Use representable inputs so the checked-int8 exception comes from the
// requested wrapping operation, rather than from construction of a fixture.
/* @verifies PPL-SPEC-001425 */
bool
wrapping_unrepresentable_frequency(Bounded_Integer_Type_Width width,
                               Bounded_Integer_Type_Representation sign,
                               Bounded_Integer_Type_Overflow overflow,
                               bool simultaneous = false) {
  const Variable A(0), B(1);
  Variables_Set selected(A);
  if (simultaneous) {
    selected.insert(B);
  }
  Grid_Powerset source(2, EMPTY);
  add_point(source, A - B, 2);
  add_point(source, -A + B, 2);
  add_point(source, 0 * B);
  Grid_Powerset unselected(source), empty(2, EMPTY);
  unselected.wrap_assign(Variables_Set(), width, sign, overflow);
  empty.wrap_assign(selected, width, sign, overflow);
  if (!matches(unselected, source) || !empty.is_empty() ||
      empty.space_dimension() != 2 || !empty.OK()) {
    return false;
  }
#if !defined(PPL_NATIVE_INTEGERS)
  for (bool individually : {false, true}) {
    Grid_Powerset actual(source);
    bool caught = false;
    try {
      actual.wrap_assign(selected, width, sign, overflow,
                         nullptr, 16, individually);
    } catch (const std::overflow_error&) {
      caught = true;
    }
    // Destroy the failed receiver without querying its state.
    if (!caught) {
      return false;
    }
  }
#endif
  return source.OK();
}

/*!
  \brief Check unsigned byte wrapping preserves finite disjunctive image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool
unsigned_byte_wrapping_preserves_finite_disjunctive_image() {
  if constexpr (small_coefficients) {
    return wrapping_unrepresentable_frequency(
      BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  }
  const Variable A(0);
  const std::array<int, 10> inputs = {
    {-513, -257, -256, -1, 0, 255, 256, 257, 511, 512}};
  Grid_Powerset actual(1, EMPTY);
  for (int x : inputs) {
    add_point(actual, x * A);
  }
  actual.wrap_assign(Variables_Set(A), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  Grid_Powerset expected(1, EMPTY);
  for (int x : {0, 1, 255}) {
    add_point(expected, x * A);
  }
  if (!matches(actual, expected)) {
    return false;
  }
  for (int x = -1; x <= 256; ++x) {
    if (has_point(actual, x * A) != (x == 0 || x == 1 || x == 255)) {
      return false;
    }
  }
  return !has_point(actual, A, 2);
}

/*!
  \brief Check signed byte wrapping uses twos complement boundary images.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool
signed_byte_wrapping_uses_twos_complement_boundary_images() {
  if constexpr (small_coefficients) {
    return wrapping_unrepresentable_frequency(
      BITS_8, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);
  }
  const Variable A(0);
  const std::array<int, 10> inputs = {
    {-385, -129, -128, -1, 0, 127, 128, 255, 256, 384}};
  Grid_Powerset actual(1, EMPTY);
  for (int x : inputs) {
    add_point(actual, x * A);
  }
  actual.wrap_assign(Variables_Set(A), BITS_8, SIGNED_2_COMPLEMENT,
                     OVERFLOW_WRAPS);
  Grid_Powerset expected(1, EMPTY);
  for (int x : {-128, -1, 0, 127}) {
    add_point(expected, x * A);
  }
  if (!matches(actual, expected)) {
    return false;
  }
  for (int x = -129; x <= 128; ++x) {
    if (has_point(actual, x * A) !=
        (x == -128 || x == -1 || x == 0 || x == 127)) {
      return false;
    }
  }
  return !has_point(actual, A, 2);
}

/*!
  \brief Check simultaneous wrapping retains correlation between disjuncts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool
simultaneous_wrapping_retains_correlation_between_disjuncts() {
  if constexpr (small_coefficients) {
    return wrapping_unrepresentable_frequency(
      BITS_8, UNSIGNED, OVERFLOW_WRAPS, true);
  }
  const Variable A(0), B(1);
  Grid_Powerset source(2, EMPTY);
  add_point(source, 257 * A - B);
  add_point(source, -A + 257 * B);
  add_point(source, 512 * A - 256 * B);
  Grid_Powerset expected(2, EMPTY);
  add_point(expected, A + 255 * B);
  add_point(expected, 255 * A + B);
  add_point(expected, 0 * B);
  Variables_Set wrapped;
  wrapped.insert(A);
  wrapped.insert(B);
  for (bool individually : {false, true}) {
    Grid_Powerset actual(source);
    actual.wrap_assign(wrapped, BITS_8, UNSIGNED, OVERFLOW_WRAPS, nullptr, 16,
                       individually);
    if (!matches(actual, expected) || !has_point(actual, A + 255 * B) ||
        !has_point(actual, 255 * A + B) || !has_point(actual, 0 * B) ||
        has_point(actual, A + B) || has_point(actual, 255 * A + 255 * B)) {
      return false;
    }
  }
  return source.space_dimension() == 2 && source.OK();
}

/* @verifies PPL-SPEC-001425 */
Grid
rational_slice(int first_coordinate) {
  const Variable A(0), B(1);
  Grid result(2, EMPTY);
  result.add_grid_generator(grid_point(2 * first_coordinate * A + B, 2));
  result.add_grid_generator(parameter(3 * B, 2));
  return result;
}

/*!
  \brief Check signed word wrapping preserves unwrapped rational
  progressions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool
signed_word_wrapping_preserves_unwrapped_rational_progressions() {
  if constexpr (small_coefficients) {
    return wrapping_unrepresentable_frequency(
      BITS_16, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);
  }
  const Variable A(0), B(1);
  Grid_Powerset actual(2, EMPTY), expected(2, EMPTY);
  // Use the corresponding signed byte boundary when the word frequency
  // and its rational slice numerators exceed the coefficient range.
  const auto width = PPL_COEFFICIENT_BITS == 16 ? BITS_8 : BITS_16;
  const int half_range = width == BITS_8 ? 128 : 32768;
  const int period = 2 * half_range;
  for (int x : {period + 1, -period - 1, half_range, -half_range - 1}) {
    actual.add_disjunct(rational_slice(x));
  }
  for (int x : {1, -1, -half_range, half_range - 1}) {
    expected.add_disjunct(rational_slice(x));
  }
  actual.wrap_assign(Variables_Set(A), width, SIGNED_2_COMPLEMENT,
                     OVERFLOW_WRAPS);
  return matches(actual, expected) && has_point(actual, 2 * A + B, 2) &&
         has_point(actual, -A + 2 * B) &&
         has_point(actual, -period * A + B, 2) &&
         has_point(actual, (half_range - 1) * A - B) &&
         !has_point(actual, A + B) && !has_point(actual, B, 2) &&
         !has_point(actual, (2 * period + 1) * A + 2 * B, 4);
}

/*!
  \brief Check impossible overflow discards only out of range disjuncts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001425
*/
bool
impossible_overflow_discards_only_out_of_range_disjuncts() {
  if constexpr (small_coefficients) {
    return wrapping_unrepresentable_frequency(
      BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  }
  const Variable A(0);
  Grid_Powerset actual(1, EMPTY);
  for (int x : {-1, 0, 1, 255, 256}) {
    add_point(actual, x * A);
  }
  actual.wrap_assign(Variables_Set(A), BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  Grid_Powerset expected(1, EMPTY);
  for (int x : {0, 1, 255}) {
    add_point(expected, x * A);
  }
  if (!matches(actual, expected) || has_point(actual, -A) ||
      has_point(actual, 256 * A) || has_point(actual, 2 * A)) {
    return false;
  }
  Grid_Powerset all_outside(1, EMPTY);
  add_point(all_outside, -A);
  add_point(all_outside, 256 * A);
  all_outside.wrap_assign(Variables_Set(A), BITS_8, UNSIGNED,
                          OVERFLOW_IMPOSSIBLE);
  return all_outside.is_empty() && all_outside.space_dimension() == 1 &&
         all_outside.OK();
}

/*!
  \brief Check set cylindrification preserves two distinct rational slices.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001409
*/
bool
set_cylindrification_preserves_two_distinct_rational_slices() {
  const Variable A(0), B(1), C(2);
  Grid first(3, EMPTY), second(3, EMPTY);
  // Keep two disjoint fractional slices and an oblique progression in
  // each input. Smaller dyadic coordinates leave room for Grid conversion
  // and membership-query intermediates in the checked-int8 profile.
  if constexpr (small_coefficients) {
    first.add_grid_generator(grid_point(A - 2 * B + C, 4));
    first.add_grid_generator(parameter(A + B));
    second.add_grid_generator(grid_point(-A + 2 * B + C, 2));
    second.add_grid_generator(parameter(A + C));
  } else {
    first.add_grid_generator(grid_point(3 * A - 6 * B + 10 * C, 6));
    first.add_grid_generator(parameter(2 * A + 3 * B));
    second.add_grid_generator(grid_point(-4 * A + 8 * B + C, 2));
    second.add_grid_generator(parameter(3 * A + 2 * C));
  }
  Grid_Powerset actual(3, EMPTY);
  actual.add_disjunct(first);
  actual.add_disjunct(second);
  const Grid_Powerset saved(actual);
  actual.unconstrain(Variables_Set());
  if (!matches(actual, saved)) {
    return false;
  }
  Variables_Set freed;
  freed.insert(A);
  freed.insert(B);
  actual.unconstrain(freed);

  Grid first_cylinder(3, EMPTY), second_cylinder(3, EMPTY);
  const int first_numerator = small_coefficients ? 1 : 5;
  const int first_denominator = small_coefficients ? 4 : 3;
  first_cylinder.add_grid_generator(
    grid_point(first_numerator * C, first_denominator));
  first_cylinder.add_grid_generator(grid_line(A));
  first_cylinder.add_grid_generator(grid_line(B));
  second_cylinder.add_grid_generator(grid_point(C, 2));
  second_cylinder.add_grid_generator(
    parameter((small_coefficients ? 1 : 2) * C));
  second_cylinder.add_grid_generator(grid_line(A));
  second_cylinder.add_grid_generator(grid_line(B));
  Grid_Powerset expected(3, EMPTY);
  expected.add_disjunct(first_cylinder);
  expected.add_disjunct(second_cylinder);
  return matches(actual, expected) && saved.OK() &&
         has_point(actual, A - B + first_numerator * C, first_denominator) &&
         has_point(actual, 2 * A + 7 * B + C, 2) &&
         has_point(actual, -A + 5 * C, 2) && !has_point(actual, A + B + C) &&
         !has_point(actual, A + B + 3 * C, small_coefficients ? 4 : 2) &&
         !has_point(saved, A - B + first_numerator * C, first_denominator);
}

/*!
  \brief Check full set cylindrification respects bottom and scalar
  histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001409
*/
bool
full_set_cylindrification_respects_bottom_and_scalar_histories() {
  const Variable A(0), B(1);
  Grid_Powerset actual(2, EMPTY);
  add_point(actual, A + 2 * B, 3);
  add_point(actual, -A + 5 * B, 2);
  Variables_Set all;
  all.insert(A);
  all.insert(B);
  actual.unconstrain(all);
  const Grid_Powerset expected(2, UNIVERSE);
  Grid_Powerset empty(2, EMPTY);
  empty.unconstrain(all);
  Grid_Powerset scalar(0, UNIVERSE), scalar_empty(0, EMPTY);
  scalar.unconstrain(Variables_Set());
  scalar_empty.unconstrain(Variables_Set());
  return matches(actual, expected) && has_point(actual, A + B, 7) &&
         has_point(actual, -100 * A + 13 * B) && empty.is_empty() &&
         empty.space_dimension() == 2 && empty.OK() && scalar.is_universe() &&
         scalar.space_dimension() == 0 && scalar.OK() &&
         scalar_empty.is_empty() && scalar_empty.space_dimension() == 0 &&
         scalar_empty.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(unsigned_byte_wrapping_preserves_finite_disjunctive_image);
DO_TEST(signed_byte_wrapping_uses_twos_complement_boundary_images);
DO_TEST(simultaneous_wrapping_retains_correlation_between_disjuncts);
DO_TEST(signed_word_wrapping_preserves_unwrapped_rational_progressions);
DO_TEST(impossible_overflow_discards_only_out_of_range_disjuncts);
DO_TEST(set_cylindrification_preserves_two_distinct_rational_slices);
DO_TEST(full_set_cylindrification_respects_bottom_and_scalar_histories);
END_MAIN
