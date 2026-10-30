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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <array>

namespace {

using Grid_Powerset = Pointset_Powerset<Grid>;

bool
matches(const Grid_Powerset& actual, const Grid_Powerset& expected) {
  return actual.space_dimension() == expected.space_dimension() &&
         actual.geometrically_equals(expected) && actual.OK() &&
         expected.OK();
}

bool
has_point(const Grid_Powerset& grids, const Linear_Expression& coordinates,
          int divisor = 1) {
  return grids.relation_with(point(coordinates, divisor))
    .implies(Poly_Gen_Relation::subsumes());
}

void
add_point(Grid_Powerset& grids, const Linear_Expression& coordinates,
          int divisor = 1) {
  Grid singleton(grids.space_dimension(), EMPTY);
  singleton.add_grid_generator(grid_point(coordinates, divisor));
  grids.add_disjunct(singleton);
}

bool
unsigned_byte_wrapping_preserves_finite_disjunctive_image() {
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

bool
signed_byte_wrapping_uses_twos_complement_boundary_images() {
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

bool
simultaneous_wrapping_retains_correlation_between_disjuncts() {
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

Grid
rational_slice(int first_coordinate) {
  const Variable A(0), B(1);
  Grid result(2, EMPTY);
  result.add_grid_generator(grid_point(2 * first_coordinate * A + B, 2));
  result.add_grid_generator(parameter(3 * B, 2));
  return result;
}

bool
signed_word_wrapping_preserves_unwrapped_rational_progressions() {
  const Variable A(0), B(1);
  Grid_Powerset actual(2, EMPTY), expected(2, EMPTY);
  for (int x : {65537, -65537, 32768, -32769}) {
    actual.add_disjunct(rational_slice(x));
  }
  for (int x : {1, -1, -32768, 32767}) {
    expected.add_disjunct(rational_slice(x));
  }
  actual.wrap_assign(Variables_Set(A), BITS_16, SIGNED_2_COMPLEMENT,
                     OVERFLOW_WRAPS);
  return matches(actual, expected) && has_point(actual, 2 * A + B, 2) &&
         has_point(actual, -A + 2 * B) &&
         has_point(actual, -65536 * A + B, 2) &&
         has_point(actual, 32767 * A - B) && !has_point(actual, A + B) &&
         !has_point(actual, B, 2) &&
         !has_point(actual, 131073 * A + 2 * B, 4);
}

bool
impossible_overflow_discards_only_out_of_range_disjuncts() {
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

bool
set_cylindrification_preserves_two_distinct_rational_slices() {
  const Variable A(0), B(1), C(2);
  Grid first(3, EMPTY), second(3, EMPTY);
  first.add_grid_generator(grid_point(3 * A - 6 * B + 10 * C, 6));
  first.add_grid_generator(parameter(2 * A + 3 * B));
  second.add_grid_generator(grid_point(-4 * A + 8 * B + C, 2));
  second.add_grid_generator(parameter(3 * A + 2 * C));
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
  first_cylinder.add_grid_generator(grid_point(5 * C, 3));
  first_cylinder.add_grid_generator(grid_line(A));
  first_cylinder.add_grid_generator(grid_line(B));
  second_cylinder.add_grid_generator(grid_point(C, 2));
  second_cylinder.add_grid_generator(parameter(2 * C));
  second_cylinder.add_grid_generator(grid_line(A));
  second_cylinder.add_grid_generator(grid_line(B));
  Grid_Powerset expected(3, EMPTY);
  expected.add_disjunct(first_cylinder);
  expected.add_disjunct(second_cylinder);
  return matches(actual, expected) && saved.OK() &&
         has_point(actual, A - B + 5 * C, 3) &&
         has_point(actual, 2 * A + 7 * B + C, 2) &&
         has_point(actual, -A + 5 * C, 2) && !has_point(actual, A + B + C) &&
         !has_point(actual, A + B + 3 * C, 2) &&
         !has_point(saved, A - B + 5 * C, 3);
}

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
