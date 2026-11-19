/* Exact supports in octagonal conversions.
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include <cstdint>
#include <sstream>

namespace Parma_Polyhedra_Library {

struct Octagonal_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001164
    @verifies PPL-SPEC-001165
    @verifies PPL-SPEC-001166
  */
  template <typename T>
  static bool
  closure_is_stable(Octagonal_Shape<T>& value) {
    if (!value.marked_strongly_closed()) {
      return false;
    }
    const auto before = value.matrix;
    value.reset_strongly_closed();
    value.strong_closure_assign();
    return value.marked_strongly_closed() && value.matrix == before &&
           value.OK();
  }
};

struct BD_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001166
  */
  template <typename T>
  static bool
  is_cold(const BD_Shape<T>& source) {
    return !source.marked_empty() && !source.marked_shortest_path_closed();
  }

  /*!
    @verifies PPL-SPEC-001166
  */
  template <typename T, typename Action>
  static bool
  preserves_representation(const BD_Shape<T>& source, const Action& action) {
    const auto before = source.dbm;
    const bool closed = source.marked_shortest_path_closed();
    const bool empty = source.marked_empty();
    return action() && source.dbm == before &&
           source.marked_shortest_path_closed() == closed &&
           source.marked_empty() == empty && source.OK();
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

/*!
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
const Complexity_Class complexities[] = {
  ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY};

/*!
  @verifies PPL-SPEC-001164
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <typename T>
bool
combined_grid_supports() {
  const Variable z(0), w(1), x(2), y(3);
  Constraint_System equations;
  equations.insert(x - z - w == 0);
  equations.insert(y - z - w == 0);
  const Grid base(equations);
  Octagonal_Shape<T> expected(4);
  expected.add_constraint(x - y == 0);
  for (unsigned history = 0; history != 3; ++history) {
    Grid source(base);
    if (history == 1) {
      (void)source.minimized_congruences();
    }
    if (history == 2) {
      (void)source.minimized_grid_generators();
    }
    const Grid saved(source);
    for (const Complexity_Class complexity : complexities) {
      Octagonal_Shape<T> result(source, complexity);
      if (!Octagonal_Shape_Status_Test_Access::closure_is_stable(result) ||
          result != expected || source != saved || !source.OK()) {
        return false;
      }
    }
  }
  for (const int sign : {-1, 1}) {
    Grid_Generator_System generators;
    generators.insert(grid_point(0 * z));
    generators.insert(grid_line(2 * z + 3 * w + sign * 3 * x));
    const Grid source(generators);
    Octagonal_Shape<T> literal(3);
    literal.add_constraint(w - sign * x == 0);
    Octagonal_Shape<T> result(source);
    if (!Octagonal_Shape_Status_Test_Access::closure_is_stable(result) ||
        result != literal) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001165 */
bool
grid_basis_combinations_and_signed_direction_annihilation() {
  return combined_grid_supports<mpq_class>() &&
         combined_grid_supports<mpz_class>() &&
         combined_grid_supports<std::int8_t>();
}

/*! @verifies PPL-SPEC-001165 */
bool
fractional_grid_points_round_signed_supports_once() {
  const Variable x(0), y(1);
  for (const int sign : {-1, 1}) {
    Grid_Generator_System generators;
    generators.insert(grid_point(sign * x + sign * 2 * y, 3));
    const Grid source(generators), saved(source);
    Octagonal_Shape<mpq_class> exact_expected(2);
    exact_expected.add_constraint(3 * x == sign);
    exact_expected.add_constraint(3 * y == sign * 2);
    Octagonal_Shape<mpz_class> integer_expected(2);
    if (sign > 0) {
      integer_expected.add_constraint(x >= 0);
      integer_expected.add_constraint(2 * x <= 1);
      integer_expected.add_constraint(2 * y >= 1);
      integer_expected.add_constraint(y <= 1);
      integer_expected.add_constraint(x - y <= 0);
    } else {
      integer_expected.add_constraint(x <= 0);
      integer_expected.add_constraint(2 * x >= -1);
      integer_expected.add_constraint(2 * y <= -1);
      integer_expected.add_constraint(y >= -1);
      integer_expected.add_constraint(y - x <= 0);
    }
    integer_expected.add_constraint(x + y == sign);
    for (const Complexity_Class complexity : complexities) {
      Octagonal_Shape<mpq_class> exact(source, complexity);
      Octagonal_Shape<mpz_class> integer(source, complexity);
      Octagonal_Shape<std::int8_t> bounded(source, complexity);
      if (!Octagonal_Shape_Status_Test_Access::closure_is_stable(exact) ||
          !Octagonal_Shape_Status_Test_Access::closure_is_stable(integer) ||
          !Octagonal_Shape_Status_Test_Access::closure_is_stable(bounded) ||
          exact != exact_expected || integer != integer_expected ||
          Octagonal_Shape<mpz_class>(bounded) != integer_expected) {
        return false;
      }
    }
    if (source != saved || !source.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001165 */
bool
full_affine_lattices_and_degenerate_grids() {
  const Variable x(0), y(1);
  Grid_Generator_System generators;
  generators.insert(grid_point(0 * x));
  generators.insert(parameter(2 * x));
  generators.insert(parameter(3 * y));
  const Grid lattice(generators);
  for (const Complexity_Class complexity : complexities) {
    Octagonal_Shape<mpz_class> result(lattice, complexity);
    if (!Octagonal_Shape_Status_Test_Access::closure_is_stable(result) ||
        !result.is_universe()) {
      return false;
    }
  }
  for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    for (const dimension_type dimension : {0U, 2U}) {
      const Grid source(dimension, kind);
      const Octagonal_Shape<mpz_class> result(source);
      if (result != Octagonal_Shape<mpz_class>(dimension, kind) ||
          !result.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
Octagonal_Shape<mpz_class>
rounded_tenths_enclosure() {
  const Variable x(0), y(1);
  Octagonal_Shape<mpz_class> result(2);
  result.add_constraint(x >= 0);
  result.add_constraint(2 * x <= 1);
  result.add_constraint(y >= 0);
  result.add_constraint(y <= 1);
  result.add_constraint(x + y <= 1);
  return result;
}

/*!
  @verifies PPL-SPEC-001164
*/
Rational_Box
tenths_box() {
  const Variable x(0), y(1);
  Rational_Box result(2);
  result.add_constraint(x >= 0);
  result.add_constraint(10 * x <= 1);
  result.add_constraint(y >= 0);
  result.add_constraint(5 * y <= 3);
  return result;
}

/*! @verifies PPL-SPEC-001164 */
bool
original_box_endpoints_preserve_sum_and_cancellation_bounds() {
  const Variable x(0), y(1);
  const Rational_Box source(tenths_box());
  (void)source.is_empty();
  const std::string saved = record(source);
  const Octagonal_Shape<mpz_class> expected(rounded_tenths_enclosure());
  for (const Complexity_Class complexity : complexities) {
    Octagonal_Shape<mpz_class> result(source, complexity);
    // The original sum supremum is 1/10+3/5=7/10; its least integral
    // upper bound is 1, before either unary bound is rounded.
    if (!Octagonal_Shape_Status_Test_Access::closure_is_stable(result) ||
        result != expected || record(source) != saved) {
      return false;
    }
  }
  Rational_Box point(2);
  point.add_constraint(3 * x == 1);
  point.add_constraint(3 * y == 1);
  Octagonal_Shape<mpz_class> point_expected(2);
  point_expected.add_constraint(x >= 0);
  point_expected.add_constraint(2 * x <= 1);
  point_expected.add_constraint(y >= 0);
  point_expected.add_constraint(2 * y <= 1);
  point_expected.add_constraint(x - y == 0);
  Octagonal_Shape<mpz_class> result(point);
  return Octagonal_Shape_Status_Test_Access::closure_is_stable(result) &&
         result == point_expected;
}

/*! @verifies PPL-SPEC-001164 */
bool
doubled_unary_overflow_keeps_finite_difference_supports() {
  const Variable x(0), y(1);
  Rational_Box source(2);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 100);
  source.add_constraint(y >= 0);
  source.add_constraint(y <= 100);
  Octagonal_Shape<std::int8_t> expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(y >= 0);
  expected.add_constraint(x - y <= 100);
  expected.add_constraint(y - x <= 100);
  Octagonal_Shape<std::int8_t> result(source);
  // 2*100 and 100+100 exceed the receiving finite range, but each
  // difference supremum is exactly 100 and must survive.
  return Octagonal_Shape_Status_Test_Access::closure_is_stable(result) &&
         result == expected;
}

/*! @verifies PPL-SPEC-001164 */
bool
integral_endpoint_scratch_and_lossless_box_embeddings() {
  const Variable x(0), y(1);
  Box<Integer_Interval> integer(2);
  integer.add_constraint(x >= -2);
  integer.add_constraint(x <= 3);
  integer.add_constraint(y >= -1);
  integer.add_constraint(y <= 2);
  Octagonal_Shape<mpz_class> expected(2);
  expected.add_constraint(x >= -2);
  expected.add_constraint(x <= 3);
  expected.add_constraint(y >= -1);
  expected.add_constraint(y <= 2);
  Octagonal_Shape<std::int8_t> bounded(integer);
  if (Octagonal_Shape<mpz_class>(integer) != expected ||
      Octagonal_Shape<mpq_class>(integer) !=
        Octagonal_Shape<mpq_class>(expected) ||
      !Octagonal_Shape_Status_Test_Access::closure_is_stable(bounded) ||
      Octagonal_Shape<mpz_class>(bounded) != expected) {
    return false;
  }
  Rational_Box half(2);
  half.add_constraint(2 * x == 1);
  half.add_constraint(2 * y == -1);
  Octagonal_Shape<mpq_class> half_expected(2);
  half_expected.add_constraint(2 * x == 1);
  half_expected.add_constraint(2 * y == -1);
  return Octagonal_Shape<mpq_class>(half) == half_expected;
}

/*! @verifies PPL-SPEC-001166 */
bool
exact_bd_sources_preserve_difference_and_same_sign_supports() {
  const Variable x(0), y(1);
  BD_Shape<mpq_class> source(2);
  source.add_constraint(x >= 0);
  source.add_constraint(10 * x <= 1);
  source.add_constraint(y >= 0);
  source.add_constraint(5 * y <= 3);
  source.add_constraint(x - y <= 0);
  (void)source.is_empty();
  Octagonal_Shape<mpz_class> expected(rounded_tenths_enclosure());
  expected.add_constraint(x - y <= 0);
  for (const Complexity_Class complexity : complexities) {
    const bool ok =
      BD_Shape_Status_Test_Access::preserves_representation(source, [&]() {
        Octagonal_Shape<mpz_class> result(source, complexity);
        return Octagonal_Shape_Status_Test_Access::closure_is_stable(
                 result) &&
               result == expected;
      });
    if (!ok) {
      return false;
    }
  }
  // Opposite-sign supports are tight path distances; same-sign supports
  // combine unary extrema, without requiring independent coordinates.
  BD_Shape<mpz_class> integral(2);
  integral.add_constraint(x >= -1);
  integral.add_constraint(x <= 1);
  integral.add_constraint(y - x == 0);
  Octagonal_Shape<mpz_class> integral_expected(2);
  integral_expected.add_constraint(x >= -1);
  integral_expected.add_constraint(x <= 1);
  integral_expected.add_constraint(y - x == 0);
  Octagonal_Shape<mpq_class> rational_expected(2);
  rational_expected.add_constraint(x >= 0);
  rational_expected.add_constraint(10 * x <= 1);
  rational_expected.add_constraint(y >= 0);
  rational_expected.add_constraint(5 * y <= 3);
  rational_expected.add_constraint(x - y <= 0);
  if (Octagonal_Shape<mpz_class>(integral) != integral_expected ||
      Octagonal_Shape<mpq_class>(integral) !=
        Octagonal_Shape<mpq_class>(integral_expected) ||
      Octagonal_Shape<mpq_class>(source) != rational_expected) {
    return false;
  }
  // The source is logically empty, but that fact has not been cached.
  // Its exact closure, requested by conversion, must discover the conflict.
  BD_Shape<mpq_class> inconsistent(1);
  inconsistent.add_constraint(x <= 0);
  inconsistent.add_constraint(x >= 1);
  if (!BD_Shape_Status_Test_Access::is_cold(inconsistent)) {
    return false;
  }
  const Octagonal_Shape<mpz_class> empty(inconsistent);
  return empty.space_dimension() == 1 && empty.is_empty() && empty.OK();
}

/*! @verifies PPL-SPEC-001164
    @verifies PPL-SPEC-001166 */
bool
unbounded_empty_and_zero_dimensional_supports() {
  const Variable x(0), y(1);
  for (const dimension_type dimension : {0U, 2U}) {
    for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Rational_Box box(dimension, kind);
      const BD_Shape<mpq_class> bd(dimension, kind);
      Octagonal_Shape<mpz_class> from_box(box), from_bd(bd);
      const Octagonal_Shape<mpz_class> expected(dimension, kind);
      if (from_box != expected || from_bd != expected || !from_box.OK() ||
          !from_bd.OK()) {
        return false;
      }
      if (dimension && kind == UNIVERSE &&
          (!Octagonal_Shape_Status_Test_Access::closure_is_stable(from_box) ||
           !Octagonal_Shape_Status_Test_Access::closure_is_stable(from_bd))) {
        return false;
      }
    }
  }
  for (const bool mirror : {false, true}) {
    const Variable lower(mirror ? 1 : 0), upper(mirror ? 0 : 1);
    Rational_Box ray(2);
    ray.add_constraint(3 * lower >= 1);
    ray.add_constraint(3 * upper <= 2);
    const BD_Shape<mpq_class> bd_ray(ray);
    Octagonal_Shape<mpq_class> expected(2);
    expected.add_constraint(3 * lower >= 1);
    expected.add_constraint(3 * upper <= 2);
    if (Octagonal_Shape<mpq_class>(ray) != expected ||
        Octagonal_Shape<mpq_class>(bd_ray) != expected) {
      return false;
    }
    // Only -lower, upper and upper-lower have finite suprema. Their
    // exact bounds are -1/3, 2/3 and 1/3. Doubling the unary bounds
    // before integral rounding gives 0 and 2. Both orientations omit
    // each second operand of a same-sign support in turn.
    Octagonal_Shape<mpz_class> integer_expected(2);
    integer_expected.add_constraint(lower >= 0);
    integer_expected.add_constraint(upper <= 1);
    integer_expected.add_constraint(upper - lower <= 1);
    Octagonal_Shape<std::int8_t> bounded_expected(2);
    bounded_expected.add_constraint(lower >= 0);
    bounded_expected.add_constraint(upper <= 1);
    bounded_expected.add_constraint(upper - lower <= 1);
    Octagonal_Shape<mpz_class> box_integer(ray), bd_integer(bd_ray);
    Octagonal_Shape<std::int8_t> box_bounded(ray), bd_bounded(bd_ray);
    if (!Octagonal_Shape_Status_Test_Access::closure_is_stable(box_integer) ||
        !Octagonal_Shape_Status_Test_Access::closure_is_stable(bd_integer) ||
        !Octagonal_Shape_Status_Test_Access::closure_is_stable(box_bounded) ||
        !Octagonal_Shape_Status_Test_Access::closure_is_stable(bd_bounded) ||
        box_integer != integer_expected || bd_integer != integer_expected ||
        box_bounded != bounded_expected || bd_bounded != bounded_expected) {
      return false;
    }
    Box<Integer_Interval> integral_ray(2);
    integral_ray.add_constraint(lower >= 1);
    integral_ray.add_constraint(upper <= 2);
    Octagonal_Shape<std::int8_t> integral_expected(2);
    integral_expected.add_constraint(lower >= 1);
    integral_expected.add_constraint(upper <= 2);
    Octagonal_Shape<std::int8_t> integral_result(integral_ray);
    if (!Octagonal_Shape_Status_Test_Access::closure_is_stable(
          integral_result) ||
        integral_result != integral_expected) {
      return false;
    }
  }
  BD_Shape<std::int8_t> inconsistent(1);
  inconsistent.add_constraint(x <= 0);
  inconsistent.add_constraint(x >= 1);
  if (!BD_Shape_Status_Test_Access::is_cold(inconsistent)) {
    return false;
  }
  const Octagonal_Shape<std::int8_t> empty(inconsistent);
  return empty.space_dimension() == 1 && empty.is_empty() && empty.OK();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001163 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001163 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001163 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <typename F>
bool
exact_potential_for_separated_unit_pairs() {
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    // The source literal H is outside this configured input coefficient
    // range; small-input rounded paths remain exercised below.
    return true;
  } else {
    const Variable x(0), y(1), z(2);
    Coefficient huge = 1;
    mul_2exp_assign_r(huge, huge, std::numeric_limits<F>::digits + 2,
                      ROUND_NOT_NEEDED);
    BD_Shape<F> source(3);
    source.add_constraint(x - y == 1);
    source.add_constraint(y == huge);
    source.add_constraint(z == 1);
    Octagonal_Shape<mpz_class> expected(3);
    expected.add_constraint(x - y == 1);
    expected.add_constraint(y == huge);
    expected.add_constraint(z == 1);
    // Relative to the anchor, the four required potential values are
    // 0, 1, H, H+1. No common translation makes both separated unit
    // pairs representable at this scalar precision. Exact graph arithmetic
    // still proves the singleton x=H+1, y=H, z=1.
    return BD_Shape_Status_Test_Access::preserves_representation(
      source, [&]() {
        Octagonal_Shape<mpz_class> result(source);
        return Octagonal_Shape_Status_Test_Access::closure_is_stable(
                 result) &&
               result == expected;
      });
  }
}

/*!
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <typename F>
bool
rounded_bd_frame_and_supports() {
  const Variable x(0), y(1);
  for (const bool close_first : {false, true}) {
    BD_Shape<F> source(2);
    source.add_constraint(x >= 0);
    source.add_constraint(10 * x <= 1);
    source.add_constraint(y >= 0);
    source.add_constraint(5 * y <= 3);
    source.add_constraint(x - y <= 0);
    if (close_first) {
      (void)source.is_empty();
    }
    Octagonal_Shape<mpz_class> expected(rounded_tenths_enclosure());
    expected.add_constraint(x - y <= 0);
    for (const Complexity_Class complexity : complexities) {
      if (!BD_Shape_Status_Test_Access::preserves_representation(
            source, [&]() {
              Octagonal_Shape<mpz_class> result(source, complexity);
              return Octagonal_Shape_Status_Test_Access::closure_is_stable(
                       result) &&
                     result == expected;
            })) {
        return false;
      }
    }
  }
  BD_Shape<F> inconsistent(1);
  inconsistent.add_constraint(x <= 0);
  inconsistent.add_constraint(x >= 1);
  if (!BD_Shape_Status_Test_Access::is_cold(inconsistent) ||
      !BD_Shape_Status_Test_Access::preserves_representation(
        inconsistent, [&]() {
          const Octagonal_Shape<mpz_class> result(inconsistent);
          return result.space_dimension() == 1 && result.is_empty() &&
                 result.OK();
        })) {
    return false;
  }
  for (const bool mirror : {false, true}) {
    const Variable lower(mirror ? 1 : 0), upper(mirror ? 0 : 1);
    BD_Shape<F> ray(2);
    ray.add_constraint(3 * lower >= 1);
    ray.add_constraint(3 * upper <= 2);
    Octagonal_Shape<mpz_class> integer_expected(2);
    integer_expected.add_constraint(lower >= 0);
    integer_expected.add_constraint(upper <= 1);
    integer_expected.add_constraint(upper - lower <= 1);
    Octagonal_Shape<std::int8_t> bounded_expected(2);
    bounded_expected.add_constraint(lower >= 0);
    bounded_expected.add_constraint(upper <= 1);
    bounded_expected.add_constraint(upper - lower <= 1);
    if (!BD_Shape_Status_Test_Access::preserves_representation(ray, [&]() {
          Octagonal_Shape<mpz_class> integer(ray);
          Octagonal_Shape<std::int8_t> bounded(ray);
          return Octagonal_Shape_Status_Test_Access::closure_is_stable(
                   integer) &&
                 Octagonal_Shape_Status_Test_Access::closure_is_stable(
                   bounded) &&
                 integer == integer_expected && bounded == bounded_expected;
        })) {
      return false;
    }
  }
  return combined_grid_supports<F>() &&
         exact_potential_for_separated_unit_pairs<F>();
}
#endif

/*! @verifies PPL-SPEC-001165
    @verifies PPL-SPEC-001166 */
bool
admitted_floating_sources_preserve_geometry_and_cache_frames() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  result = rounded_bd_frame_and_supports<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = rounded_bd_frame_and_supports<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = rounded_bd_frame_and_supports<long double>() && result;
#endif
  result = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && result;
#endif
  return result;
}

} // namespace

BEGIN_MAIN
DO_TEST(grid_basis_combinations_and_signed_direction_annihilation);
DO_TEST(fractional_grid_points_round_signed_supports_once);
DO_TEST(full_affine_lattices_and_degenerate_grids);
DO_TEST(original_box_endpoints_preserve_sum_and_cancellation_bounds);
DO_TEST(doubled_unary_overflow_keeps_finite_difference_supports);
DO_TEST(integral_endpoint_scratch_and_lossless_box_embeddings);
DO_TEST(exact_bd_sources_preserve_difference_and_same_sign_supports);
DO_TEST(unbounded_empty_and_zero_dimensional_supports);
DO_TEST(admitted_floating_sources_preserve_geometry_and_cache_frames);
END_MAIN
