/* Octagonal geometric conversions with independent rational models.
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
#include "octagonalshapeconversionoracle.hh"
#include <cstdint>

namespace {

namespace H = Octagonal_Shape_Conversion_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::CLOSURE;
using C::LINE;
using C::PARAMETER;
using C::POINT;
using C::RAY;
using C::Vector;
using O::Halfspaces;
using O::Linear;
/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
std::vector<std::vector<Vector>>
generators(unsigned n) {
  std::vector<std::vector<Vector>> result{{}, {{POINT, {}}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n), minus(n);
  x[0] = 1;
  minus[0] = -2;
  result.push_back({{POINT, x, 3}});
  result.push_back({{POINT, minus, 2}, {CLOSURE, x, 2}});
  result.push_back({{POINT, {}}, {RAY, x}});
  result.push_back({{POINT, x, 2}, {LINE, minus}});
  if (n > 1) {
    for (int sx : {-1, 1}) {
      for (int sy : {-1, 1}) {
        std::vector<int> direction(n), other(n);
        direction[0] = sx;
        direction[1] = 2 * sy;
        other[0] = 2 * sx;
        other[1] = -sy;
        result.push_back({{POINT, {}}, {RAY, direction}});
        result.push_back({{POINT, x, 2}, {LINE, direction}});
        result.push_back(
          {{POINT, {}}, {POINT, direction, 2}, {CLOSURE, other, 2}});
        result.push_back({{POINT, {}}, {RAY, direction}, {RAY, other}});
      }
    }
  }
  if (n > 1) {
    std::vector<int> diagonal(n);
    diagonal[0] = diagonal[1] = 1;
    result.push_back({{POINT, {}}, {RAY, diagonal}});
    diagonal[1] = -1;
    result.push_back({{POINT, {}}, {LINE, diagonal}});
  }
  if (n > 2) {
    result.push_back(
      {{POINT, {1, 0, -1}, 2}, {RAY, {1, 0, 2}}, {RAY, {-1, 0, 1}}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
std::vector<std::vector<Linear>>
polyhedra(unsigned n) {
  auto result = O::systems(n);
  if (n > 1) {
    std::vector<int> a(n), b(n), c(n);
    a[0] = 2;
    a[1] = 1;
    b[0] = -1;
    b[1] = 2;
    c[0] = -1;
    c[1] = -1;
    result.push_back({{a, 3, 1}, {b, 2, 1}, {c, 2, 1}});
    result.push_back({{a, 1, 2}, {b, 2, 2}, {c, 1, 2}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
std::vector<std::vector<Linear>>
boxes(unsigned n) {
  std::vector<std::vector<Linear>> result{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n), nx(n);
  x[0] = 1;
  nx[0] = -1;
  result.push_back({{x, 1, 2}, {nx, 2, 1}});
  auto twice = x;
  twice[0] = 2;
  result.push_back({{twice, -1, 0}});
  result.push_back({{x, -1, 2}, {nx, 1, 1}});
  if (n > 1) {
    std::vector<int> y(n), ny(n);
    y[1] = 1;
    ny[1] = -1;
    result.push_back({{x, 0, 1}, {nx, 2, 2}, {y, 1, 2}, {ny, 3, 1}});
    result.push_back({{twice, 1, 1}, {nx, 2, 1}, {y, 0, 1}, {ny, 2, 1}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
std::vector<std::vector<Vector>>
lattices(unsigned n) {
  std::vector<std::vector<Vector>> result{{}, {{POINT, {}}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  result.push_back({{POINT, x, 2}});
  result.push_back({{POINT, {}}, {PARAMETER, x, 2}});
  result.push_back({{POINT, x}, {LINE, x}});
  if (n > 1) {
    auto diagonal = x;
    diagonal[1] = -1;
    auto y = std::vector<int>(n);
    y[1] = 1;
    result.push_back({{POINT, x}, {PARAMETER, diagonal, 2}});
    result.push_back({{POINT, y}, {LINE, diagonal}});
    result.push_back({{POINT, x}, {POINT, y}});
    result.push_back({{POINT, {}}, {PARAMETER, x}, {LINE, y}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
std::vector<std::vector<Linear>>
differences(unsigned n) {
  auto result = boxes(n);
  if (n > 1) {
    std::vector<int> d(n), x(n), y(n);
    d[0] = 1;
    d[1] = -1;
    x[0] = -1;
    y[1] = 1;
    result.push_back({{d, -1, 0}, {x, 2, 1}, {y, 3, 1}});
    if (n > 2) {
      std::vector<int> e(n), z(n);
      e[1] = 1;
      e[2] = -1;
      z[2] = -1;
      result.push_back({{d, 1, 1}, {e, -2, 0}, {x, 2, 1}, {z, 3, 1}});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <class T>
bool
generated_cases() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& model : generators(n)) {
      const auto source = C::generators(n, model);
      const auto before = H::generator_source(source);
      const Octagonal_Shape<T> actual(source);
      if (!H::matches(actual, H::generated<T>(n, model)) || !source.OK() ||
          !O::same(n, before, H::generator_source(source))) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <class T>
bool
polyhedral_cases() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : polyhedra(n)) {
      for (unsigned history = 0; history < 3; ++history) {
        for (auto complexity : complexities) {
          std::optional<NNC_Polyhedron> owner(std::in_place,
                                              O::constraints(n, rows));
          try {
            if (history == 1) {
              (void)owner->generators();
            }
            if (history == 2) {
              (void)owner->minimized_constraints();
            }
          } catch (const std::overflow_error&) {
            if constexpr (!std::numeric_limits<Coefficient>::is_bounded) {
              throw;
            }
            owner.reset();
            owner.emplace(O::constraints(n, rows));
          }
          const auto& source = *owner;
          const auto expected_source = V::halfspaces(n, rows);
          const auto expected = H::hull<T>(n, expected_source);
          std::optional<Octagonal_Shape<T>> actual;
          try {
            actual.emplace(source, complexity);
          } catch (const std::overflow_error&) {
            if constexpr (!std::numeric_limits<Coefficient>::is_bounded) {
              throw;
            }
            if (source.space_dimension() != n) {
              return false;
            }
            continue;
          }
          if ((complexity != POLYNOMIAL_COMPLEXITY &&
               !H::matches(*actual, expected)) ||
              !H::encloses(*actual, n, expected_source) ||
              !H::polyhedron_preserved(source, n, expected_source)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <class T>
bool
box_cases() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : boxes(n)) {
      for (auto complexity : complexities) {
        const Rational_Box source(O::constraints(n, rows)), saved(source);
        const auto expected = H::hull<T>(n, V::halfspaces(n, rows));
        const Octagonal_Shape<T> actual(source, complexity);
        if (!H::matches(actual, expected) || source != saved ||
            !source.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <class T>
bool
grid_cases() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& model : lattices(n)) {
      for (unsigned history = 0; history < 3; ++history) {
        for (auto complexity : complexities) {
          const Grid source = C::grid(n, model), saved(source);
          if (history == 1) {
            (void)source.minimized_congruences();
          }
          if (history == 2) {
            (void)source.minimized_grid_generators();
          }
          const Octagonal_Shape<T> actual(source, complexity);
          if (!H::matches(actual, H::generated<T>(n, model, true)) ||
              source != saved || !source.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <class T, class U = mpq_class>
bool
difference_cases() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : differences(n)) {
      for (unsigned history = 0; history < 3; ++history) {
        for (auto complexity : complexities) {
          const auto entry = V::halfspaces(n, rows);
          // The source is closed; reject open model rows before constructing
          // its public bounded-difference descriptor.
          if (std::any_of(entry.begin(), entry.end(), [](const auto& h) {
                return h.strict;
              })) {
            continue;
          }
          const BD_Shape<U> source(O::constraints(n, rows));
          const auto before = H::difference_source(source);
          if (history == 1) {
            (void)source.is_empty();
          }
          if (history == 2) {
            (void)source.minimized_constraints();
          }
          const auto expected = H::hull<T>(n, before);
          const Octagonal_Shape<T> actual(source, complexity);
          if (!H::matches(actual, expected) || !source.OK() ||
              !O::same(n, before, H::difference_source(source))) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001162
    @verifies PPL-SPEC-001163
    @verifies PPL-SPEC-001164
    @verifies PPL-SPEC-001165
    @verifies PPL-SPEC-001166 Checks independently derived primitive normals,
    exact supports and the doubled-unary target representation. */
bool
oracle_controls() {
  const Halfspaces point{{{2, 0}, 1, false},
                         {{-2, 0}, -1, false},
                         {{0, 1}, 0, false},
                         {{0, -1}, 0, false}};
  const auto h = H::hull<mpz_class>(2, point);
  return O::normals(2).size() == 8 && O::normals(3).size() == 18 &&
         O::member(H::denotation(h), {O::q(1, 2), 0}) &&
         !O::member(H::denotation(h), {1, 0}) &&
         C::project(2, H::denotation(h), {1, 1}).axis.upper == O::q(1, 2) &&
         !O::bounded_integer_point(2, H::denotation(h));
}

/*! @verifies PPL-SPEC-001162 Checks signed supports of points, closure
    limits, one-sided rays, lines and mixed recession directions. */
bool
generator_conversion() {
  return generated_cases<mpq_class>();
}

/*! @verifies PPL-SPEC-001163 Checks exact supports and conservative
    polynomial enclosures across valid public representation histories. */
bool
polyhedral_conversion() {
  return polyhedral_cases<mpq_class>();
}

/*! @verifies PPL-SPEC-001164 Checks Cartesian extrema, open limits, whole
    product emptiness and discarded coordinates. */
bool
box_conversion() {
  return box_cases<mpq_class>();
}

/*! @verifies PPL-SPEC-001165 Checks fixed and unbounded affine-lattice
    supports independently of the source congruence basis. */
bool
grid_conversion() {
  return grid_cases<mpq_class>();
}

/*! @verifies PPL-SPEC-001166 Checks exact real difference conjunctions and
    independently projected signed-sum consequences. */
bool
difference_conversion() {
  return difference_cases<mpq_class>();
}

/*! @verifies PPL-SPEC-001162 Checks point-free nonempty rejection with
    independent source ownership. */
bool
point_free_rejection() {
  for (const auto& model : std::vector<std::vector<Vector>>{
         {{RAY, {1, 0}}}, {{LINE, {0, 1}}}, {{CLOSURE, {1, 1}, 2}}}) {
    const auto source = C::generators(2, model);
    std::ostringstream before;
    source.ascii_dump(before);
    try {
      const Octagonal_Shape<mpq_class> rejected(source);
      return false;
    } catch (const std::invalid_argument&) {
    }
    std::ostringstream after;
    source.ascii_dump(after);
    if (before.str() != after.str() || !source.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001162
    @verifies PPL-SPEC-001163
    @verifies PPL-SPEC-001164
    @verifies PPL-SPEC-001165
    @verifies PPL-SPEC-001166 Checks finite integral storage with real
    half-integral points and outward-rounded binary primitives. */
bool
integral_profiles() {
  return generated_cases<mpz_class>() && polyhedral_cases<mpz_class>() &&
         box_cases<mpz_class>() && grid_cases<mpz_class>() &&
         difference_cases<mpz_class>() && generated_cases<std::int8_t>() &&
         polyhedral_cases<std::int8_t>() && box_cases<std::int8_t>() &&
         grid_cases<std::int8_t>() && difference_cases<std::int8_t>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001162
   @verifies PPL-SPEC-001163
   @verifies PPL-SPEC-001164
   @verifies PPL-SPEC-001165
   @verifies PPL-SPEC-001166 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001162
     @verifies PPL-SPEC-001163
     @verifies PPL-SPEC-001164
     @verifies PPL-SPEC-001165
     @verifies PPL-SPEC-001166 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001162
     @verifies PPL-SPEC-001163
     @verifies PPL-SPEC-001164
     @verifies PPL-SPEC-001165
     @verifies PPL-SPEC-001166 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <class F>
bool
native_degenerate_values() {
  Variable x(0), y(1);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const Rational_Box box(2, kind);
    const BD_Shape<mpq_class> bd(2, kind);
    const Grid grid(2, kind);
    const NNC_Polyhedron ph(2, kind);
    const auto gs =
      kind == EMPTY
        ? C::generators(2, {})
        : C::generators(2, {{POINT, {}}, {LINE, {1, 0}}, {LINE, {0, 1}}});
    for (const auto& value : std::vector<Octagonal_Shape<F>>{
           Octagonal_Shape<F>(box), Octagonal_Shape<F>(bd),
           Octagonal_Shape<F>(grid), Octagonal_Shape<F>(ph),
           Octagonal_Shape<F>(gs)}) {
      if (value.affine_dimension() != (kind == EMPTY ? 0U : 2U)) {
        return false;
      }
    }
  }
  const auto cs = O::constraints(2, {{{2, 0}, -1, 0}, {{0, 1}, 0, 0}});
  const Rational_Box box(cs);
  const BD_Shape<mpq_class> bd(cs);
  const Grid grid = C::grid(2, {{POINT, {1, 0}, 2}});
  const NNC_Polyhedron ph(cs);
  const auto gs = C::generators(2, {{POINT, {1, 0}, 2}});
  for (const auto& value : std::vector<Octagonal_Shape<F>>{
         Octagonal_Shape<F>(box), Octagonal_Shape<F>(bd),
         Octagonal_Shape<F>(grid), Octagonal_Shape<F>(ph),
         Octagonal_Shape<F>(gs)}) {
    if (value.affine_dimension() != 0 ||
        !H::matches(
          value, H::hull<F>(
                   2, V::halfspaces(2, {{{2, 0}, -1, 0}, {{0, 1}, 0, 0}})))) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <class F>
bool
native_profile() {
  Rounding_Scope rounding;
  return native_degenerate_values<F>() && generated_cases<F>() &&
         polyhedral_cases<F>() && box_cases<F>() && grid_cases<F>() &&
         difference_cases<F>() && difference_cases<mpq_class, F>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001162
    @verifies PPL-SPEC-001163
    @verifies PPL-SPEC-001164
    @verifies PPL-SPEC-001165
    @verifies PPL-SPEC-001166 Checks configured native profiles under saved
    caller-owned upward FPU rounding. */
bool
native_profiles() {
#if PPL_SUPPORTED_FLOAT
  if (!native_profile<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_profile<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_profile<long double>()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001163 Checks minimized and redundant constraint
    histories without requiring precision from polynomial conversion. */
bool
cache_and_redundant_rows() {
  const Variable x(0);
  const auto half_interval = V::halfspaces(1, {{{2}, -1, 1}, {{-1}, 1, 1}});
  for (auto complexity : {SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    NNC_Polyhedron source(1);
    source.add_constraint(2 * x >= 1);
    source.add_constraint(x <= 1);
    source.add_constraint(x > 0);
    (void)source.minimized_constraints();
    const Octagonal_Shape<mpq_class> actual(source, complexity);
    if (!H::encloses(actual, 1, half_interval) ||
        (complexity == SIMPLEX_COMPLEXITY &&
         !H::matches(actual, H::hull<mpq_class>(1, half_interval))) ||
        !H::polyhedron_preserved(source, 1, half_interval)) {
      return false;
    }
  }
  NNC_Polyhedron source(1);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 1);
  source.add_constraint(x <= 2);
  const auto unit_interval = V::halfspaces(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
  const Octagonal_Shape<mpq_class> actual(source, POLYNOMIAL_COMPLEXITY);
  if (!H::encloses(actual, 1, unit_interval) ||
      !H::polyhedron_preserved(source, 1, unit_interval)) {
    return false;
  }
  const auto point_model = V::halfspaces(1, {{{1}, -1, 0}});
  NNC_Polyhedron repeated(1);
  repeated.add_constraint(x == 1);
  repeated.add_constraint(x == 1);
  const Octagonal_Shape<mpq_class> repeated_result(repeated,
                                                   POLYNOMIAL_COMPLEXITY);
  if (!H::encloses(repeated_result, 1, point_model) ||
      !H::polyhedron_preserved(repeated, 1, point_model)) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001163 Checks public pending and minimized NNC
    histories, finite strict limits and permitted closed-relaxation results.
 */
bool
polyhedral_histories() {
  Variable x(0);
  for (auto complexity : complexities) {
    NNC_Polyhedron pending(1);
    pending.add_constraint(x >= 0);
    pending.add_constraint(x <= 3);
    (void)pending.generators();
    pending.add_constraint(x < 2);
    const auto model = V::halfspaces(1, {{{1}, 0, 1}, {{-1}, 2, 2}});
    const Octagonal_Shape<mpq_class> result(pending, complexity);
    if (!H::encloses(result, 1, model) ||
        (complexity != POLYNOMIAL_COMPLEXITY &&
         !H::matches(result, H::hull<mpq_class>(1, model))) ||
        !H::polyhedron_preserved(pending, 1, model)) {
      return false;
    }
    NNC_Polyhedron minimized(1);
    minimized.add_constraint(2 * x > 1);
    minimized.add_constraint(x <= 1);
    (void)minimized.minimized_constraints();
    const auto strict = V::halfspaces(1, {{{2}, -1, 2}, {{-1}, 1, 1}});
    const Octagonal_Shape<mpq_class> projected(minimized, complexity);
    if (!H::encloses(projected, 1, strict) ||
        (complexity != POLYNOMIAL_COMPLEXITY &&
         !H::matches(projected, H::hull<mpq_class>(1, strict)))) {
      return false;
    }
    NNC_Polyhedron contradictory(1);
    contradictory.add_constraint(x > 0);
    contradictory.add_constraint(x <= 0);
    const Octagonal_Shape<mpq_class> relaxed(contradictory, complexity);
    if (!relaxed.OK() || relaxed.space_dimension() != 1 ||
        (complexity == ANY_COMPLEXITY && !relaxed.is_empty())) {
      return false;
    }
  }
  if (!cache_and_redundant_rows()) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001162
    @verifies PPL-SPEC-001163
    @verifies PPL-SPEC-001164
    @verifies PPL-SPEC-001165
    @verifies PPL-SPEC-001166 Checks independent result ownership after each
    source is mutated and destroyed. */
bool
source_lifetime() {
  Variable x(0), y(1);
  const auto model = V::halfspaces(2, {{{1, 0}, -1, 0}, {{0, 1}, -2, 0}});
  std::vector<Octagonal_Shape<mpq_class>> results;
  {
    auto gs = C::generators(2, {{POINT, {1, 2}}});
    NNC_Polyhedron ph(O::constraints(2, {{{1, 0}, -1, 0}, {{0, 1}, -2, 0}}));
    Rational_Box box(ph.constraints());
    Grid grid = C::grid(2, {{POINT, {1, 2}}});
    BD_Shape<mpq_class> bd(ph.constraints());
    results.emplace_back(gs);
    results.emplace_back(ph);
    results.emplace_back(box);
    results.emplace_back(grid);
    results.emplace_back(bd);
    gs.clear();
    ph.add_space_dimensions_and_embed(1);
    box.unconstrain(x);
    grid.add_grid_generator(parameter(x));
    bd.add_constraint(y <= 1);
  }
  for (const auto& result : results) {
    if (!H::matches(result, H::hull<mpq_class>(2, model))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001166 Checks integral source storage as a real
    difference conjunction, including fractional defining inputs. */
bool
integral_source_profiles() {
  return difference_cases<mpq_class, mpz_class>() &&
         difference_cases<mpq_class, std::int8_t>() &&
         difference_cases<mpz_class, mpz_class>() &&
         difference_cases<std::int8_t, std::int8_t>();
}
} // namespace

BEGIN_MAIN
DO_TEST(oracle_controls);
DO_TEST(generator_conversion);
DO_TEST(polyhedral_conversion);
DO_TEST(box_conversion);
DO_TEST(grid_conversion);
DO_TEST(difference_conversion);
DO_TEST(point_free_rejection);
DO_TEST(integral_profiles);
DO_TEST(native_profiles);
DO_TEST(polyhedral_histories);
DO_TEST(source_lifetime);
DO_TEST(integral_source_profiles);
END_MAIN
