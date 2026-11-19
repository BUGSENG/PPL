/* Bounded-difference foundations with independent rational models.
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
#include "bdshapeconversionoracle.hh"
#include "boxallocationfixture.hh"
#include <cstdint>

namespace {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::CLOSURE;
using C::LINE;
using C::Linear;
using C::PARAMETER;
using C::POINT;
using C::RAY;
using C::Vector;
/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
using B = BD_Shape<mpq_class>;
/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
std::vector<std::vector<Vector>>
generated(unsigned n) {
  std::vector<std::vector<Vector>> result{{}, {{POINT, {}}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  auto minus = x;
  minus[0] = -2;
  auto twice = x;
  twice[0] = 2;
  result.push_back({{POINT, x, 3}});
  result.push_back({{POINT, minus, 2}, {CLOSURE, twice, 1}});
  result.push_back({{POINT, {}}, {RAY, x}});
  result.push_back({{POINT, x, 2}, {RAY, minus}});
  result.push_back({{POINT, x, 2}, {LINE, x}});
  if (n > 1) {
    auto y = std::vector<int>(n);
    y[1] = 1;
    auto diagonal = x;
    diagonal[1] = 1;
    result.push_back({{POINT, {}}, {POINT, twice}, {POINT, y, 2}});
    result.push_back({{POINT, x}, {CLOSURE, y}, {RAY, diagonal}});
    result.push_back({{POINT, x}, {LINE, diagonal}});
    auto opposite = x;
    opposite[1] = -1;
    result.push_back({{POINT, y}, {LINE, opposite}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
std::vector<std::vector<Linear>>
polyhedra(unsigned n) {
  std::vector<std::vector<Linear>> result{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  auto negative = x;
  negative[0] = -1;
  result.push_back({{x, 1, 2}, {negative, 2, 2}});
  result.push_back({{x, -1, 1}, {negative, 0, 1}});
  auto triple = x;
  triple[0] = 3;
  result.push_back({{triple, -1, 0}});
  if (n > 1) {
    auto y = std::vector<int>(n);
    y[1] = 1;
    auto sum = x;
    sum[1] = 1;
    auto minus_sum = sum;
    for (auto& a : minus_sum) {
      a = -a;
    }
    result.push_back({{x, 0, 1}, {y, 0, 1}, {minus_sum, 3, 1}});
    result.push_back({{x, 0, 2}, {y, 0, 2}, {minus_sum, 3, 2}});
    auto difference = x;
    difference[1] = -1;
    result.push_back({{difference, -1, 0}, {sum, 2, 1}, {negative, 1, 1}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename T>
bool
check_generators() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& vectors : generated(n)) {
      const Generator_System source = C::generators(n, vectors);
      const auto saved = record(source);
      const auto expected = C::converted<T>(C::generator_hull(n, vectors));
      if (!C::constraint_coefficients_fit(expected)) {
        continue;
      }
      const BD_Shape<T> result(source);
      if (!C::matches(result, expected) || record(source) != saved) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename T>
bool
check_polyhedra() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& raw : polyhedra(n)) {
      for (unsigned history = 0; history < 3; ++history) {
        for (Complexity_Class complexity : complexities) {
          NNC_Polyhedron source(V::constraints(n, raw));
          if (history == 1) {
            (void)source.generators();
          }
          if (history == 2) {
            (void)source.minimized_constraints();
          }
          const NNC_Polyhedron saved(source);
          const auto expected = C::converted<T>(C::projected_hull(n, raw));
          if (!C::constraint_coefficients_fit(expected)) {
            continue;
          }
          const BD_Shape<T> result(source, complexity);
          if (complexity == ANY_COMPLEXITY ||
              complexity == SIMPLEX_COMPLEXITY) {
            if (!C::matches(result, expected)) {
              return false;
            }
          } else if (!C::encloses(result, expected)) {
            return false;
          }
          if (source != saved || !source.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename T>
bool
check_boxes() {
  for (unsigned n = 0; n <= 3; ++n) {
    std::vector<std::vector<Linear>> cases{{},
                                           {{std::vector<int>(n), -1, 1}}};
    if (n) {
      std::vector<int> x(n);
      x[0] = 1;
      auto negative = x;
      negative[0] = -1;
      cases.push_back({{x, 1, 2}, {negative, 2, 2}});
      cases.push_back({{x, -1, 0}});
    }
    if (n == 1) {
      cases.push_back({{{3}, -1, 0}});
    }
    if (n > 1) {
      std::vector<int> x(n), negative(n), y(n), negative_y(n);
      x[0] = 1;
      negative[0] = -1;
      y[1] = 1;
      negative_y[1] = -1;
      cases.push_back(
        {{x, 0, 1}, {negative, 2, 1}, {y, -1, 2}, {negative_y, 4, 2}});
    }
    for (const auto& raw : cases) {
      const Rational_Box source(V::constraints(n, raw)), saved(source);
      const auto expected = C::converted<T>(C::projected_hull(n, raw));
      if (!C::constraint_coefficients_fit(expected)) {
        continue;
      }
      for (Complexity_Class complexity : complexities) {
        const BD_Shape<T> result(source, complexity);
        if (!C::matches(result, expected) || source != saved ||
            !source.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
std::vector<std::vector<Vector>>
lattices(unsigned n) {
  std::vector<std::vector<Vector>> result{{}, {{POINT, {}}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  result.push_back({{POINT, {}}, {PARAMETER, x, 2}});
  result.push_back({{POINT, {}}, {LINE, x}});
  if (n == 1) {
    result.push_back({{POINT, x, 3}});
  }
  if (n > 1) {
    auto diagonal = x;
    diagonal[1] = 1;
    auto y = std::vector<int>(n);
    y[1] = 1;
    result.push_back({{POINT, x}, {PARAMETER, diagonal, 2}});
    result.push_back({{POINT, y}, {LINE, diagonal}});
    result.push_back({{POINT, x}, {POINT, y}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename T>
bool
check_grids() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& vectors : lattices(n)) {
      for (unsigned history = 0; history < 3; ++history) {
        const Grid source = C::grid(n, vectors);
        if (history == 1) {
          (void)source.minimized_congruences();
        }
        if (history == 2) {
          (void)source.minimized_grid_generators();
        }
        const Grid saved(source);
        const auto expected =
          C::converted<T>(C::generator_hull(n, vectors, true));
        if (!C::constraint_coefficients_fit(expected)) {
          continue;
        }
        for (Complexity_Class complexity : complexities) {
          const BD_Shape<T> result(source, complexity);
          if (!C::matches(result, expected) || source != saved ||
              !source.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
std::vector<std::vector<Linear>>
octagons(unsigned n) {
  std::vector<std::vector<Linear>> result{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  auto negative = x;
  negative[0] = -1;
  result.push_back({{x, 2, 1}, {negative, 3, 1}});
  result.push_back({{x, -1, 0}});
  if (n == 1) {
    result.push_back({{{2}, -1, 0}});
  }
  if (n > 1) {
    for (int sx : {-1, 1}) {
      for (int sy : {-1, 1}) {
        std::vector<int> a(n), b(n), sum(n);
        a[0] = sx;
        b[1] = sy;
        sum[0] = -sx;
        sum[1] = -sy;
        result.push_back({{a, 0, 1}, {b, 0, 1}, {sum, 2, 1}});
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename T>
bool
check_octagons() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& raw : octagons(n)) {
      for (unsigned history = 0; history < 3; ++history) {
        const Octagonal_Shape<mpq_class> source(V::constraints(n, raw));
        if (history == 1) {
          (void)source.minimized_constraints();
        }
        if (history == 2) {
          (void)source.minimized_congruences();
        }
        const Octagonal_Shape<mpq_class> saved(source);
        const auto expected = C::converted<T>(C::projected_hull(n, raw));
        if (!C::constraint_coefficients_fit(expected)) {
          continue;
        }
        for (Complexity_Class complexity : complexities) {
          const BD_Shape<T> result(source, complexity);
          if (!C::matches(result, expected) || source != saved ||
              !source.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072 Checks all primitive support normals from raw
 * geometric generators. */
bool
generator_conversion() {
  return check_generators<mpq_class>();
}

/*! @verifies PPL-SPEC-001073 Checks exact closed support hulls and
 * conservative complexity choices from raw rational halfspaces. */
bool
polyhedral_conversion() {
  return check_polyhedra<mpq_class>();
}

/*! @verifies PPL-SPEC-001074 Checks closed difference support of
 * independently specified Cartesian intervals. */
bool
box_conversion() {
  return check_boxes<mpq_class>();
}

/*! @verifies PPL-SPEC-001075 Checks fixed/unbounded support of raw affine
 * lattice generators. */
bool
grid_conversion() {
  return check_grids<mpq_class>();
}

/*! @verifies PPL-SPEC-001076 Checks support implied by each signed octagonal
 * form and cache history. */
bool
octagonal_conversion() {
  return check_octagons<mpq_class>();
}

/*! @verifies PPL-SPEC-001072 Checks rejection of nonempty point-free
 * generator systems. */
bool
point_free_generator_rejection() {
  for (unsigned n : {1U, 2U}) {
    std::vector<int> x(n);
    x[0] = 1;
    for (const auto& vectors : std::vector<std::vector<Vector>>{
           {{RAY, x}}, {{LINE, x}}, {{CLOSURE, x, 2}}}) {
      const Generator_System source = C::generators(n, vectors);
      const auto saved = record(source);
      try {
        const B rejected(source);
        return false;
      } catch (const std::invalid_argument&) {
      }
      if (record(source) != saved) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072
    @verifies PPL-SPEC-001073
    @verifies PPL-SPEC-001074
    @verifies PPL-SPEC-001075
    @verifies PPL-SPEC-001076 Checks outward support on admitted finite
   integral profiles. */
bool
integral_profiles() {
  return check_generators<mpz_class>() && check_polyhedra<mpz_class>() &&
         check_boxes<mpz_class>() && check_grids<mpz_class>() &&
         check_octagons<mpz_class>() && check_generators<std::int32_t>() &&
         check_polyhedra<std::int32_t>() && check_boxes<std::int32_t>() &&
         check_grids<std::int32_t>() && check_octagons<std::int32_t>() &&
         check_generators<std::int64_t>() &&
         check_polyhedra<std::int64_t>() && check_boxes<std::int64_t>() &&
         check_grids<std::int64_t>() && check_octagons<std::int64_t>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001076
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001076
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001076
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename F>
bool
floating_profile() {
  Rounding_Scope rounding;
  return check_generators<F>() && check_polyhedra<F>() && check_boxes<F>() &&
         check_grids<F>() && check_octagons<F>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}

/* @verifies PPL-SPEC-001072 */
template <typename F>
bool
binary_oracle_admission() {
  const mpq_class minimum =
    C::power_of_two(std::numeric_limits<F>::min_exponent - 1);
  const mpq_class maximum =
    (2 - C::power_of_two(1 - std::numeric_limits<F>::digits)) *
    C::power_of_two(std::numeric_limits<F>::max_exponent - 1);
  if (C::upper_bound<F>(minimum) != minimum ||
      C::upper_bound<F>(-minimum) != -minimum ||
      C::upper_bound<F>(maximum) != maximum ||
      C::upper_bound<F>(-maximum) != -maximum) {
    return false;
  }
  for (mpq_class q : std::vector<mpq_class>{minimum / 2, -minimum / 2,
                                            maximum * 2, -maximum * 2}) {
    try {
      (void)C::upper_bound<F>(q);
      return false;
    } catch (const std::range_error&) {
    }
  }
  for (const mpq_class& q :
       std::vector<mpq_class>{mpq_class(1, 3), mpq_class(-1, 3),
                              mpq_class(2, 3), mpq_class(-2, 3)}) {
    const mpq_class up = C::upper_bound<F>(q);
    const mpq_class step =
      C::power_of_two(-std::numeric_limits<F>::digits -
                      (q < mpq_class(1, 2) && q > mpq_class(-1, 2) ? 1 : 0));
    if (up < q || up - step >= q) {
      return false;
    }
  }
  return true;
}
#endif
/*! @verifies PPL-SPEC-001072
    @verifies PPL-SPEC-001073
    @verifies PPL-SPEC-001074
    @verifies PPL-SPEC-001075
    @verifies PPL-SPEC-001076 Checks supported native boundary profiles and
   required FPU mode. */
bool
floating_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_profile<long double>() && ok;
#endif
  return ok;
}

// Controls the domain and one-sided tightness of the independent support
// model.
/*!
  \brief Check support oracle admission.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001073
*/
bool
support_oracle_admission() {
  if (!C::constraint_coefficients_fit({1, false, {{{1}, 0, false}}})) {
    return false;
  }
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    const mpz_class maximum =
      C::integer(std::numeric_limits<Coefficient>::max());
    if (C::constraint_coefficients_fit(
          {1, false, {{{1}, mpq_class(1, maximum + 1), false}}})) {
      return false;
    }
  }
  const mpz_class minimum = C::finite_integer_minimum<std::int32_t>();
  const mpz_class maximum = C::finite_integer_maximum<std::int32_t>();
  if (C::upper_bound<std::int32_t>(mpq_class(minimum) - mpq_class(1, 2)) !=
        minimum ||
      C::upper_bound<std::int32_t>(mpq_class(maximum) - mpq_class(1, 2)) !=
        maximum) {
    return false;
  }
  for (mpq_class q : std::vector<mpq_class>{
         mpq_class(minimum) - 1, mpq_class(maximum) + mpq_class(1, 2)}) {
    try {
      (void)C::upper_bound<std::int32_t>(q);
      return false;
    } catch (const std::range_error&) {
    }
  }
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = binary_oracle_admission<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = binary_oracle_admission<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = binary_oracle_admission<long double>() && ok;
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001073 Checks closed and strict-only infeasible sources
 * and a pending constraint after generator caching. */
bool
closed_relaxation_and_pending_histories() {
  const Variable x(0), y(1);
  const auto rows =
    std::vector<Linear>{{{1, 1}, 0, 1}, {{-1, 0}, 2, 1}, {{0, -1}, 3, 1}};
  const auto expected = C::projected_hull(2, rows);
  for (Complexity_Class complexity : complexities) {
    const C_Polyhedron closed(V::constraints(2, rows)), saved(closed);
    const B converted(closed, complexity);
    if ((complexity != POLYNOMIAL_COMPLEXITY
           ? !C::matches(converted, expected)
           : !C::encloses(converted, expected)) ||
        closed != saved || !closed.OK()) {
      return false;
    }
    NNC_Polyhedron pending(2);
    pending.add_constraint(x >= 0);
    pending.add_constraint(x <= 3);
    pending.add_constraint(y == 1);
    (void)pending.generators();
    pending.add_constraint(x < 2);
    const NNC_Polyhedron original(pending);
    const auto hull = C::projected_hull(
      2,
      std::vector<Linear>{{{1, 0}, 0, 1}, {{-1, 0}, 2, 2}, {{0, 1}, -1, 0}});
    const B result(pending, complexity);
    if ((complexity != POLYNOMIAL_COMPLEXITY ? !C::matches(result, hull)
                                             : !C::encloses(result, hull)) ||
        pending != original || !pending.OK()) {
      return false;
    }
    NNC_Polyhedron inconsistent(1);
    inconsistent.add_constraint(x > 0);
    inconsistent.add_constraint(x <= 0);
    const B relaxed(inconsistent, complexity);
    if (!relaxed.OK() || relaxed.space_dimension() != 1 ||
        (complexity == ANY_COMPLEXITY && !relaxed.is_empty()) ||
        !inconsistent.OK() || !inconsistent.is_empty()) {
      return false;
    }
  }
  for (Complexity_Class complexity :
       {SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    NNC_Polyhedron source(1);
    source.add_constraint(2 * x >= 1);
    source.add_constraint(x <= 1);
    source.add_constraint(x > 0);
    (void)source.minimized_constraints();
    const NNC_Polyhedron saved(source);
    const B result(source, complexity);
    const auto source_hull =
      C::projected_hull(1, std::vector<Linear>{{{2}, -1, 1}, {{-1}, 1, 1}});
    if ((complexity == SIMPLEX_COMPLEXITY
           ? !C::matches(result, source_hull)
           : !C::encloses(result, source_hull)) ||
        source != saved || !source.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001072
    @verifies PPL-SPEC-001073
    @verifies PPL-SPEC-001074
    @verifies PPL-SPEC-001075
    @verifies PPL-SPEC-001076 Checks independent result ownership after each
   source is changed and destroyed. */
bool
source_storage_independence() {
  const std::vector<Vector> points{{POINT, {1, 2}}, {POINT, {3, 4}}};
  const auto generated_hull = C::generator_hull(2, points);
  const B generated = [&] {
    auto source = C::generators(2, points);
    B result(source);
    source.clear();
    return result;
  }();
  if (!C::matches(generated, generated_hull)) {
    return false;
  }
  const std::vector<Linear> box_rows{
    {{1, 0}, 0, 1}, {{-1, 0}, 2, 2}, {{0, 1}, -1, 0}};
  const auto expected = C::projected_hull(2, box_rows);
  const B polyhedral = [&] {
    NNC_Polyhedron source(V::constraints(2, box_rows));
    B result(source);
    source = NNC_Polyhedron(2, EMPTY);
    return result;
  }();
  const B boxed = [&] {
    Rational_Box source(V::constraints(2, box_rows));
    B result(source);
    source = Rational_Box(2, EMPTY);
    return result;
  }();
  const std::vector<Vector> affine{{POINT, {1, 2}}, {LINE, {1, 1}}};
  const B gridded = [&] {
    Grid source = C::grid(2, affine);
    B result(source);
    source = Grid(2, EMPTY);
    return result;
  }();
  const std::vector<Linear> oct_rows{
    {{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 2, 1}};
  const B octagonal = [&] {
    Octagonal_Shape<mpq_class> source(V::constraints(2, oct_rows));
    B result(source);
    source = Octagonal_Shape<mpq_class>(2, EMPTY);
    return result;
  }();
  return C::matches(polyhedral, expected) && C::matches(boxed, expected) &&
         C::matches(gridded, C::generator_hull(2, affine, true)) &&
         C::matches(octagonal, C::projected_hull(2, oct_rows));
}

/*!
  @verifies PPL-SPEC-001076
*/
template <typename U>
bool
octagonal_source_profile() {
  for (unsigned n : {0U, 2U, 3U}) {
    std::vector<std::vector<Linear>> cases{{},
                                           {{std::vector<int>(n), -1, 1}}};
    if (n) {
      std::vector<int> x(n), y(n), sum(n);
      x[0] = 1;
      y[1] = 1;
      sum[0] = sum[1] = -1;
      cases.push_back({{x, 0, 1}, {y, 0, 1}, {sum, 2, 1}});
      auto difference = x;
      difference[1] = -1;
      cases.push_back({{difference, -1, 0}, {y, 2, 1}, {sum, 4, 1}});
    }
    for (const auto& rows : cases) {
      for (Complexity_Class complexity : complexities) {
        const Octagonal_Shape<U> source(V::constraints(n, rows)),
          saved(source);
        const B result(source, complexity);
        if (!C::matches(result, C::projected_hull(n, rows)) ||
            source != saved || !source.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001076 Checks exact octagonal geometry supplied through
 * integral and supported floating source profiles. */
bool
different_octagonal_source_profiles() {
  bool ok = octagonal_source_profile<mpz_class>() &&
            octagonal_source_profile<std::int32_t>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  ok = octagonal_source_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = octagonal_source_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = octagonal_source_profile<long double>() && ok;
#endif
  ok = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && ok;
#endif
  return ok;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001074
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001076
*/
template <typename Construct>
bool
construction_cleanup(Construct construct) {
  {
    B warm = construct();
    if (!warm.OK()) {
      return false;
    }
  }
  const long limit = std::numeric_limits<long>::max();
  long allocations = 0;
  {
    Box_Allocation::Observe observation;
    Box_Allocation::fail_after = limit;
    {
      B value = construct();
      allocations = limit - Box_Allocation::fail_after;
      Box_Allocation::fail_after = -1;
      if (!value.OK()) {
        return false;
      }
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
  }
  for (long position = 0; position <= allocations; ++position) {
    bool completed = false;
    {
      Box_Allocation::Observe observation;
      Box_Allocation::fail_after = position;
      try {
        {
          B value = construct();
          Box_Allocation::fail_after = -1;
          completed = value.OK();
        }
      } catch (const std::bad_alloc&) {
      }
      Box_Allocation::fail_after = -1;
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        return false;
      }
    }
    if (completed) {
      return true;
    }
  }
  return false;
}

/*! @verifies PPL-SPEC-001072
    @verifies PPL-SPEC-001073
    @verifies PPL-SPEC-001074
    @verifies PPL-SPEC-001075
    @verifies PPL-SPEC-001076 Sweeps observed C++ allocation failures,
   incomplete-result cleanup and successful retry with valid unchanged source
   values. */
bool
allocation_cleanup_and_retry() {
  const auto gs =
    C::generators(2, {{POINT, {1, 2}}, {POINT, {3, 4}}, {RAY, {0, 1}}});
  const Rational_Box box(
    V::constraints(2, {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, -1, 0}}));
  const Grid grid = C::grid(2, {{POINT, {1, 2}}, {LINE, {1, 1}}});
  const Octagonal_Shape<mpq_class> octagon(
    V::constraints(2, {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}, {{-1, -1}, 2, 1}}));
  const NNC_Polyhedron poly(
    V::constraints(2, {{{1, 1}, 0, 2}, {{-1, 0}, 2, 1}, {{0, -1}, 3, 1}}));
  const auto gs_saved = record(gs);
  const Rational_Box box_saved(box);
  const Grid grid_saved(grid);
  const Octagonal_Shape<mpq_class> oct_saved(octagon);
  const NNC_Polyhedron poly_saved(poly);
  bool ok = construction_cleanup([&] {
              return B(gs);
            }) &&
            construction_cleanup([&] {
              return B(box);
            }) &&
            construction_cleanup([&] {
              return B(grid);
            }) &&
            construction_cleanup([&] {
              return B(octagon);
            });
  for (Complexity_Class complexity : complexities) {
    ok = construction_cleanup([&] {
           return B(poly, complexity);
         }) &&
         ok;
  }
  return ok && record(gs) == gs_saved && box == box_saved &&
         grid == grid_saved && octagon == oct_saved && poly == poly_saved &&
         gs.OK() && box.OK() && grid.OK() && octagon.OK() && poly.OK();
}

/*! @verifies PPL-SPEC-001073 Checks cleanup and valid const-source values
 * when optimization and propagation start from uncached constraints. */
bool
fresh_constraint_path_allocation_cleanup() {
  const NNC_Polyhedron seed(
    V::constraints(2, {{{1, 1}, -1, 2}, {{-1, 0}, 3, 1}, {{0, -1}, 2, 1}}));
  const long limit = std::numeric_limits<long>::max();
  for (Complexity_Class complexity :
       {SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    {
      const NNC_Polyhedron warm_source(seed);
      B warm(warm_source, complexity);
      if (!warm.OK()) {
        return false;
      }
    }
    long allocations = 0;
    {
      const NNC_Polyhedron source(seed);
      {
        Box_Allocation::Observe observation;
        Box_Allocation::fail_after = limit;
        {
          B result(source, complexity);
          allocations = limit - Box_Allocation::fail_after;
          Box_Allocation::fail_after = -1;
          if (!result.OK()) {
            return false;
          }
        }
      }
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
    bool reached_success = false;
    for (long position = 0; position <= allocations; ++position) {
      bool completed = false;
      {
        const NNC_Polyhedron source(seed), saved(source);
        {
          Box_Allocation::Observe observation;
          Box_Allocation::fail_after = position;
          try {
            {
              B result(source, complexity);
              Box_Allocation::fail_after = -1;
              completed = result.OK();
            }
          } catch (const std::bad_alloc&) {
          }
          Box_Allocation::fail_after = -1;
        }
        if (!source.OK() || source != saved) {
          return false;
        }
      }
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        return false;
      }
      if (completed) {
        reached_success = true;
        break;
      }
    }
    if (!reached_success) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(generator_conversion);
DO_TEST(polyhedral_conversion);
DO_TEST(box_conversion);
DO_TEST(grid_conversion);
DO_TEST(octagonal_conversion);
DO_TEST(point_free_generator_rejection);
DO_TEST(integral_profiles);
DO_TEST(floating_profiles);
DO_TEST(support_oracle_admission);
DO_TEST(closed_relaxation_and_pending_histories);
DO_TEST(source_storage_independence);
DO_TEST(different_octagonal_source_profiles);
DO_TEST(allocation_cleanup_and_retry);
DO_TEST(fresh_constraint_path_allocation_cleanup);
END_MAIN
