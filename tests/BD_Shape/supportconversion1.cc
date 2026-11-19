/* Exact supports in bounded-difference conversions.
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

struct BD_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001074
    @verifies PPL-SPEC-001075
  */
  template <typename T>
  static bool
  closure_is_stable(BD_Shape<T>& value) {
    if (!value.marked_shortest_path_closed()) {
      return false;
    }
    const auto before = value.dbm;
    value.reset_shortest_path_closed();
    value.shortest_path_closure_assign();
    return value.marked_shortest_path_closed() && value.dbm == before &&
           value.OK();
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

/*!
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
*/
const Complexity_Class complexities[] = {
  ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY};

/*!
  @verifies PPL-SPEC-001074
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
*/
template <typename T>
bool
combined_grid_equalities() {
  const Variable z(0), w(1), x(2), y(3);
  Constraint_System equations;
  equations.insert(x - z - w == 0);
  equations.insert(y - z - w == 0);
  const Grid base(equations);
  BD_Shape<T> expected(4);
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
      BD_Shape<T> result(source, complexity);
      // Subtracting the two source equations gives x-y=0; z and w
      // remain independent, so no other supported normal is bounded.
      if (!BD_Shape_Status_Test_Access::closure_is_stable(result) ||
          result != expected || source != saved || !source.OK()) {
        return false;
      }
    }
  }
  Grid_Generator_System generators;
  generators.insert(grid_point(0 * z));
  generators.insert(parameter(2 * z + 3 * w + 3 * x));
  const Grid diagonal(generators);
  BD_Shape<T> diagonal_expected(3);
  diagonal_expected.add_constraint(w - x == 0);
  BD_Shape<T> converted(diagonal);
  return BD_Shape_Status_Test_Access::closure_is_stable(converted) &&
         converted == diagonal_expected;
}

/*! @verifies PPL-SPEC-001075 */
bool
grid_basis_combinations_preserve_supported_equalities() {
  return combined_grid_equalities<mpq_class>() &&
         combined_grid_equalities<mpz_class>() &&
         combined_grid_equalities<std::int8_t>();
}

/*! @verifies PPL-SPEC-001075 */
bool
fractional_grid_points_keep_every_rounded_difference() {
  const Variable x(0), y(1);
  Grid_Generator_System generators;
  generators.insert(grid_point(x + 2 * y, 3));
  const Grid source(generators), saved(source);
  BD_Shape<mpq_class> exact_expected(2);
  exact_expected.add_constraint(3 * x == 1);
  exact_expected.add_constraint(3 * y == 2);
  BD_Shape<mpz_class> integer_expected(2);
  integer_expected.add_constraint(x >= 0);
  integer_expected.add_constraint(x <= 1);
  integer_expected.add_constraint(y >= 0);
  integer_expected.add_constraint(y <= 1);
  integer_expected.add_constraint(x - y <= 0);
  integer_expected.add_constraint(y - x <= 1);
  for (const Complexity_Class complexity : complexities) {
    BD_Shape<mpq_class> exact(source, complexity);
    BD_Shape<mpz_class> integer(source, complexity);
    BD_Shape<std::int8_t> bounded(source, complexity);
    if (!BD_Shape_Status_Test_Access::closure_is_stable(exact) ||
        !BD_Shape_Status_Test_Access::closure_is_stable(integer) ||
        !BD_Shape_Status_Test_Access::closure_is_stable(bounded) ||
        exact != exact_expected || integer != integer_expected ||
        BD_Shape<mpz_class>(bounded) != integer_expected) {
      return false;
    }
  }
  // The parameter is unbounded in both directions; the other coordinate
  // is fixed at 1/2, independently of its discrete spacing.
  generators.clear();
  generators.insert(grid_point(2 * x + 3 * y, 6));
  generators.insert(parameter(x));
  const Grid periodic(generators);
  BD_Shape<mpq_class> periodic_expected(2);
  periodic_expected.add_constraint(2 * y == 1);
  BD_Shape<mpq_class> periodic_result(periodic);
  return BD_Shape_Status_Test_Access::closure_is_stable(periodic_result) &&
         periodic_result == periodic_expected && source == saved &&
         source.OK();
}

/*! @verifies PPL-SPEC-001075 */
bool
full_affine_lattices_empty_and_zero_dimensional_grids() {
  const Variable x(0), y(1);
  Grid_Generator_System generators;
  generators.insert(grid_point(0 * x));
  generators.insert(parameter(2 * x));
  generators.insert(parameter(3 * y));
  const Grid lattice(generators);
  // A full-rank lattice is discrete, but each nonzero linear normal is
  // unbounded in both directions. Its BD enclosure is universe.
  for (const Complexity_Class complexity : complexities) {
    BD_Shape<mpz_class> result(lattice, complexity);
    if (!BD_Shape_Status_Test_Access::closure_is_stable(result) ||
        !result.is_universe()) {
      return false;
    }
  }
  for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    for (const dimension_type dimension : {0U, 2U}) {
      const Grid source(dimension, kind);
      const BD_Shape<mpz_class> result(source);
      if (result != BD_Shape<mpz_class>(dimension, kind) || !result.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001074 */
bool
fractional_box_supports_precede_integer_rounding() {
  const Variable x(0), y(1);
  for (const int sign : {-1, 1}) {
    Rational_Box source(2);
    source.add_constraint(2 * x == sign);
    source.add_constraint(2 * y == sign);
    (void)source.is_empty();
    const std::string saved = record(source);
    BD_Shape<mpz_class> expected(2);
    expected.add_constraint(x >= (sign < 0 ? -1 : 0));
    expected.add_constraint(x <= (sign < 0 ? 0 : 1));
    expected.add_constraint(y >= (sign < 0 ? -1 : 0));
    expected.add_constraint(y <= (sign < 0 ? 0 : 1));
    expected.add_constraint(x - y == 0);
    for (const Complexity_Class complexity : complexities) {
      BD_Shape<mpz_class> result(source, complexity);
      if (!BD_Shape_Status_Test_Access::closure_is_stable(result) ||
          result != expected || record(source) != saved) {
        return false;
      }
    }
  }
  // Closure of the open box (0,1/2) x (1/2,1) has differences in [-1,0].
  Rational_Box open(2);
  open.add_constraint(x > 0);
  open.add_constraint(2 * x < 1);
  open.add_constraint(2 * y > 1);
  open.add_constraint(y < 1);
  BD_Shape<mpz_class> expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 1);
  expected.add_constraint(y >= 0);
  expected.add_constraint(y <= 1);
  expected.add_constraint(x - y <= 0);
  expected.add_constraint(y - x <= 1);
  BD_Shape<mpz_class> result(open);
  return BD_Shape_Status_Test_Access::closure_is_stable(result) &&
         result == expected;
}

/*! @verifies PPL-SPEC-001074 */
bool
integer_endpoint_scratch_and_lossless_box_embeddings() {
  const Variable x(0), y(1);
  Box<Integer_Interval> integer(2);
  integer.add_constraint(x >= -2);
  integer.add_constraint(x <= 3);
  integer.add_constraint(y >= -1);
  integer.add_constraint(y <= 2);
  BD_Shape<mpz_class> expected(2);
  expected.add_constraint(x >= -2);
  expected.add_constraint(x <= 3);
  expected.add_constraint(y >= -1);
  expected.add_constraint(y <= 2);
  const BD_Shape<mpz_class> exact_integer(integer);
  const BD_Shape<mpq_class> exact_rational(integer);
  BD_Shape<std::int8_t> bounded(integer);
  if (exact_integer != expected ||
      exact_rational != BD_Shape<mpq_class>(expected) ||
      !BD_Shape_Status_Test_Access::closure_is_stable(bounded) ||
      BD_Shape<mpz_class>(bounded) != expected) {
    return false;
  }
  Rational_Box half(2);
  half.add_constraint(2 * x == 1);
  half.add_constraint(2 * y == -1);
  BD_Shape<mpq_class> half_expected(2);
  half_expected.add_constraint(2 * x == 1);
  half_expected.add_constraint(2 * y == -1);
  return BD_Shape<mpq_class>(half) == half_expected;
}

/*! @verifies PPL-SPEC-001074 */
bool
unbounded_empty_and_zero_dimensional_box_supports() {
  const Variable x(0), y(1);
  for (const dimension_type dimension : {0U, 2U}) {
    for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Rational_Box source(dimension, kind);
      BD_Shape<mpz_class> result(source);
      if (result != BD_Shape<mpz_class>(dimension, kind) || !result.OK()) {
        return false;
      }
      if (dimension && kind == UNIVERSE &&
          !BD_Shape_Status_Test_Access::closure_is_stable(result)) {
        return false;
      }
    }
  }
  Rational_Box ray(2);
  ray.add_constraint(3 * x >= 1);
  ray.add_constraint(3 * y <= 2);
  BD_Shape<mpz_class> expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(y <= 1);
  expected.add_constraint(y - x <= 1);
  BD_Shape<mpz_class> result(ray);
  return BD_Shape_Status_Test_Access::closure_is_stable(result) &&
         result == expected;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001073 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001073 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001073 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
*/
template <typename F>
bool
floating_box_embeddings() {
  const Variable x(0), y(1);
  using Source = Box<Interval<F, Floating_Real_Open_Interval_Info>>;
  Source source(2);
  source.add_constraint(2 * x == 1);
  source.add_constraint(2 * y == -1);
  BD_Shape<F> expected(2);
  expected.add_constraint(2 * x == 1);
  expected.add_constraint(2 * y == -1);
  return BD_Shape<F>(source) == expected &&
         BD_Shape<mpq_class>(source) == BD_Shape<mpq_class>(expected) &&
         combined_grid_equalities<F>();
}
#endif

/*! @verifies PPL-SPEC-001074
    @verifies PPL-SPEC-001075 */
bool
admitted_floating_grid_and_lossless_box_profiles() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  result = floating_box_embeddings<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = floating_box_embeddings<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = floating_box_embeddings<long double>() && result;
#endif
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  const Variable x(0);
  Box<Interval<float, Floating_Real_Open_Interval_Info>> narrow(1);
  narrow.add_constraint(2 * x == 1);
  BD_Shape<double> expected(1);
  expected.add_constraint(2 * x == 1);
  result = BD_Shape<double>(narrow) == expected && result;
#endif
  result = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && result;
#endif
  return result;
}

} // namespace

BEGIN_MAIN
DO_TEST(grid_basis_combinations_preserve_supported_equalities);
DO_TEST(fractional_grid_points_keep_every_rounded_difference);
DO_TEST(full_affine_lattices_empty_and_zero_dimensional_grids);
DO_TEST(fractional_box_supports_precede_integer_rounding);
DO_TEST(integer_endpoint_scratch_and_lossless_box_embeddings);
DO_TEST(unbounded_empty_and_zero_dimensional_box_supports);
DO_TEST(admitted_floating_grid_and_lossless_box_profiles);
END_MAIN
