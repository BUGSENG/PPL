/* Installed octagonal geometric conversion constructors.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_OCTAGONAL_CONVERSIONS_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <exception>
#include <iostream>
#include <stdexcept>

namespace PPL = Parma_Polyhedra_Library;

namespace {

using Shape = PPL::Octagonal_Shape<mpq_class>;
using Integer_Shape = PPL::Octagonal_Shape<mpz_class>;
const PPL::Complexity_Class complexities[] = {
  PPL::ANY_COMPLEXITY, PPL::SIMPLEX_COMPLEXITY, PPL::POLYNOMIAL_COMPLEXITY};

struct Initialization {
  Initialization() {
#ifdef PPL_OCTAGONAL_CONVERSIONS_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  ~Initialization() {
#ifdef PPL_OCTAGONAL_CONVERSIONS_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

mpq_class
observed_ratio(const PPL::Coefficient& numerator,
               const PPL::Coefficient& denominator) {
  mpq_class n, d;
  PPL::assign_r(n, numerator, PPL::ROUND_NOT_NEEDED);
  PPL::assign_r(d, denominator, PPL::ROUND_NOT_NEEDED);
  if (d <= 0) {
    throw std::logic_error("Nonpositive rational output denominator.");
  }
  mpq_class value = n / d;
  value.canonicalize();
  return value;
}

template <class T>
bool
extremum(const PPL::Octagonal_Shape<T>& value,
         const PPL::Linear_Expression& expression, bool upper,
         const mpq_class& expected) {
  PPL::Coefficient n = 17, d = 19;
  bool attained = false;
  const bool bounded = upper ? value.maximize(expression, n, d, attained)
                             : value.minimize(expression, n, d, attained);
  return bounded && attained && observed_ratio(n, d) == expected;
}

Shape
triangle() {
  const PPL::Variable x(0), y(1);
  Shape result(2);
  result.add_constraint(x >= 0);
  result.add_constraint(y >= 0);
  result.add_constraint(x + y <= 2);
  return result;
}

/*! @verifies PPL-SPEC-001162 */
bool
generator_supports_and_ownership() {
  const PPL::Variable x(0), y(1);
  const Shape expected = triangle();
  Shape survivor;
  {
    PPL::Generator_System source;
    source.set_space_dimension(2);
    source.insert(PPL::point());
    source.insert(PPL::closure_point(2 * x));
    source.insert(PPL::closure_point(2 * y));
    const PPL::Generator_System original(source);
    Shape value(source);
    if (value != expected || !value.OK() || source != original ||
        !extremum(value, x + y, true, 2) ||
        !value.relation_with(PPL::point(2 * x))
           .implies(PPL::Poly_Gen_Relation::subsumes())) {
      return false;
    }
    survivor = value;
    value.add_constraint(x <= 0);
    if (source != original) {
      return false;
    }
    source.clear();
    if (survivor != expected) {
      return false;
    }
  }
  PPL::Generator_System thirds;
  thirds.insert(PPL::point(x, 3));
  const Integer_Shape integer(thirds);
  Integer_Shape half_interval(1);
  half_interval.add_constraint(x >= 0);
  half_interval.add_constraint(2 * x <= 1);
  if (integer != half_interval || !extremum(integer, x, false, 0) ||
      !extremum(integer, x, true, mpq_class(1, 2)) ||
      !integer.relation_with(PPL::point(x, 2))
         .implies(PPL::Poly_Gen_Relation::subsumes())) {
    return false;
  }
  PPL::Generator_System directions;
  directions.insert(PPL::point(x + y));
  directions.insert(PPL::ray(x - y));
  const Shape directed(directions);
  Shape ray_hull(2);
  ray_hull.add_constraint(x + y == 2);
  ray_hull.add_constraint(x >= 1);
  if (directed != ray_hull || !directed.OK()) {
    return false;
  }
  PPL::Generator_System invalid;
  invalid.insert(PPL::ray(x));
  try {
    const Shape rejected(invalid);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return survivor == expected && survivor.OK();
}

/*! @verifies PPL-SPEC-001163 */
bool
polyhedral_complexity_and_topology() {
  const PPL::Variable x(0), y(1);
  const Shape expected = triangle();
  Shape survivor;
  {
    PPL::NNC_Polyhedron source(2);
    source.add_constraint(x > 0);
    source.add_constraint(y > 0);
    source.add_constraint(x + y < 2);
    const PPL::NNC_Polyhedron original(source);
    const PPL::Polyhedron& interface = source;
    for (auto complexity : complexities) {
      Shape value(interface, complexity);
      if (value.space_dimension() != 2 || !value.OK() ||
          !value.contains(expected) || source != original) {
        return false;
      }
      if (complexity != PPL::POLYNOMIAL_COMPLEXITY && value != expected) {
        return false;
      }
      if (complexity == PPL::ANY_COMPLEXITY) {
        survivor = value;
      }
      value.add_constraint(x <= 0);
      if (source != original) {
        return false;
      }
    }
    source.add_constraint(x >= 1);
    if (survivor != expected) {
      return false;
    }
  }
  PPL::NNC_Polyhedron inconsistent(1);
  inconsistent.add_constraint(x > 0);
  inconsistent.add_constraint(x < 0);
  const Shape exact_empty(inconsistent, PPL::ANY_COMPLEXITY);
  return exact_empty.space_dimension() == 1 && exact_empty.is_empty() &&
         survivor == expected && survivor.OK();
}

/*! @verifies PPL-SPEC-001164 */
bool
boxes_and_closed_limits() {
  const PPL::Variable x(0), y(1);
  Shape expected(2);
  expected.add_constraint(x >= -1);
  expected.add_constraint(x <= 2);
  expected.add_constraint(y >= 3);
  expected.add_constraint(y <= 4);
  Shape survivor;
  {
    PPL::Rational_Box source(2);
    source.add_constraint(x > -1);
    source.add_constraint(x < 2);
    source.add_constraint(y >= 3);
    source.add_constraint(y < 4);
    const PPL::Rational_Box original(source);
    for (auto complexity : complexities) {
      Shape value(source, complexity);
      if (value != expected || !value.OK() || source != original ||
          !extremum(value, x + y, false, 2) ||
          !extremum(value, x + y, true, 6) ||
          !extremum(value, x - y, false, -5) ||
          !extremum(value, x - y, true, -1) ||
          !value.relation_with(PPL::point(-x + 4 * y))
             .implies(PPL::Poly_Gen_Relation::subsumes())) {
        return false;
      }
      survivor = value;
      value.add_constraint(x <= 0);
      if (source != original) {
        return false;
      }
    }
    source.add_constraint(x <= 0);
  }
  PPL::Rational_Box third(1);
  third.add_constraint(3 * x == 1);
  for (auto complexity : complexities) {
    const Integer_Shape rounded(third, complexity);
    if (!extremum(rounded, x, false, 0) ||
        !extremum(rounded, x, true, mpq_class(1, 2))) {
      return false;
    }
  }
  return survivor == expected && survivor.OK();
}

/*! @verifies PPL-SPEC-001165 */
bool
grids_and_signed_constants() {
  const PPL::Variable x(0), y(1);
  Shape expected(2);
  expected.add_constraint(x + y == 1);
  Shape survivor;
  {
    PPL::Grid source(2);
    source.add_congruence((x + y %= 1) / 0);
    source.add_congruence((2 * x %= 0) / 1);
    const PPL::Grid original(source);
    for (auto complexity : complexities) {
      Shape value(source, complexity);
      if (value != expected || !value.OK() || source != original ||
          !extremum(value, x + y, true, 1) ||
          !extremum(value, x + y, false, 1) || value.bounds_from_above(x) ||
          value.bounds_from_below(x) ||
          !value.relation_with(PPL::point(x + y, 2))
             .implies(PPL::Poly_Gen_Relation::subsumes())) {
        return false;
      }
      survivor = value;
      value.add_constraint(x <= 0);
      if (source != original) {
        return false;
      }
    }
    source.add_congruence((x %= 0) / 0);
  }
  return survivor == expected && survivor.OK();
}

/*! @verifies PPL-SPEC-001166 */
bool
bounded_differences_and_cross_profile() {
  const PPL::Variable x(0), y(1);
  Shape expected(2);
  expected.add_constraint(x - y == 1);
  expected.add_constraint(y >= 0);
  expected.add_constraint(y <= 2);
  Shape survivor;
  {
    PPL::BD_Shape<mpz_class> source(2);
    source.add_constraint(x - y == 1);
    source.add_constraint(y >= 0);
    source.add_constraint(y <= 2);
    const PPL::BD_Shape<mpz_class> original(source);
    for (auto complexity : complexities) {
      Shape value(source, complexity);
      if (value != expected || !value.OK() || source != original ||
          !extremum(value, x + y, false, 1) ||
          !extremum(value, x + y, true, 5)) {
        return false;
      }
      survivor = value;
      value.add_constraint(x <= 1);
      if (source != original) {
        return false;
      }
    }
    source.add_constraint(y <= 0);
  }
  PPL::BD_Shape<mpq_class> fractional(2);
  fractional.add_constraint(x - y == 1);
  fractional.add_constraint(2 * y == 1);
  for (auto complexity : complexities) {
    const Integer_Shape half(fractional, complexity);
    if (!half.OK() || !extremum(half, x, false, mpq_class(3, 2)) ||
        !extremum(half, x, true, mpq_class(3, 2)) ||
        !extremum(half, y, true, mpq_class(1, 2)) ||
        half.contains_integer_point()) {
      return false;
    }
  }
  return survivor == expected && survivor.OK();
}

/*! @verifies PPL-SPEC-001162
 * @verifies PPL-SPEC-001163
 * @verifies PPL-SPEC-001164
 * @verifies PPL-SPEC-001165
 * @verifies PPL-SPEC-001166 */
bool
empty_and_zero_dimensions() {
  PPL::Generator_System empty_generators;
  if (!Shape(empty_generators).is_empty() ||
      Shape(empty_generators).space_dimension() != 0) {
    return false;
  }
  empty_generators.set_space_dimension(3);
  if (!Shape(empty_generators).is_empty() ||
      Shape(empty_generators).space_dimension() != 3) {
    return false;
  }
  PPL::Generator_System zero_generators;
  zero_generators.insert(PPL::point());
  if (!Shape(zero_generators).is_universe() ||
      Shape(zero_generators).space_dimension() != 0) {
    return false;
  }
  for (auto complexity : complexities) {
    const Shape poly_zero(PPL::C_Polyhedron(), complexity);
    const Shape box_zero(PPL::Rational_Box(), complexity);
    const Shape grid_zero(PPL::Grid(), complexity);
    const Shape bd_zero(PPL::BD_Shape<mpq_class>(), complexity);
    if (poly_zero.space_dimension() != 0 || !poly_zero.is_universe() ||
        box_zero.space_dimension() != 0 || !box_zero.is_universe() ||
        grid_zero.space_dimension() != 0 || !grid_zero.is_universe() ||
        bd_zero.space_dimension() != 0 || !bd_zero.is_universe()) {
      return false;
    }
    const Shape poly_empty(PPL::C_Polyhedron(3, PPL::EMPTY), complexity);
    const Shape box_empty(PPL::Rational_Box(3, PPL::EMPTY), complexity);
    const Shape grid_empty(PPL::Grid(3, PPL::EMPTY), complexity);
    const Shape bd_empty(PPL::BD_Shape<mpq_class>(3, PPL::EMPTY), complexity);
    if (!poly_empty.is_empty() || poly_empty.space_dimension() != 3 ||
        !box_empty.is_empty() || box_empty.space_dimension() != 3 ||
        !grid_empty.is_empty() || grid_empty.space_dimension() != 3 ||
        !bd_empty.is_empty() || bd_empty.space_dimension() != 3) {
      return false;
    }
    const Shape poly_zero_empty(PPL::C_Polyhedron(0, PPL::EMPTY), complexity);
    const Shape box_zero_empty(PPL::Rational_Box(0, PPL::EMPTY), complexity);
    const Shape grid_zero_empty(PPL::Grid(0, PPL::EMPTY), complexity);
    const Shape bd_zero_empty(PPL::BD_Shape<mpq_class>(0, PPL::EMPTY),
                              complexity);
    if (!poly_zero_empty.is_empty() || !box_zero_empty.is_empty() ||
        !grid_zero_empty.is_empty() || !bd_zero_empty.is_empty()) {
      return false;
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
struct Floating_Environment {
  std::fenv_t environment;
  PPL::fpu_rounding_control_word_type rounding;
  bool valid;

  Floating_Environment() : valid(std::feholdexcept(&environment) == 0) {
    if (valid) {
      rounding =
        PPL::fpu_save_rounding_direction(PPL::round_fpu_dir(PPL::ROUND_UP));
    }
  }

  ~Floating_Environment() {
    if (valid) {
      PPL::fpu_restore_rounding_direction(rounding);
      std::fesetenv(&environment);
    }
  }
};

template <class T>
bool
native_type() {
  const PPL::Variable x(0), y(1);
  PPL::Generator_System generators;
  generators.insert(PPL::point(x, 2));
  const PPL::Octagonal_Shape<T> generated(generators);
  PPL::C_Polyhedron polyhedron(2);
  polyhedron.add_constraint(x + y == 1);
  polyhedron.add_constraint(y >= 0);
  polyhedron.add_constraint(y <= 1);
  PPL::Rational_Box box(2);
  box.add_constraint(2 * x == 1);
  box.add_constraint(y == 0);
  PPL::Grid grid(2);
  grid.add_congruence((x + y %= 1) / 0);
  PPL::BD_Shape<mpq_class> bd(2);
  bd.add_constraint(x - y == 1);
  bd.add_constraint(2 * y == 1);
  if (!extremum(generated, x, true, mpq_class(1, 2))) {
    return false;
  }
  for (auto complexity : complexities) {
    const PPL::Octagonal_Shape<T> from_polyhedron(polyhedron, complexity);
    const PPL::Octagonal_Shape<T> from_box(box, complexity);
    const PPL::Octagonal_Shape<T> from_grid(grid, complexity);
    const PPL::Octagonal_Shape<T> from_bd(bd, complexity);
    if (!from_polyhedron.OK() || !from_box.OK() || !from_grid.OK() ||
        !from_bd.OK() ||
        !from_polyhedron.relation_with(PPL::point(x))
           .implies(PPL::Poly_Gen_Relation::subsumes()) ||
        !extremum(from_box, x, true, mpq_class(1, 2)) ||
        !extremum(from_grid, x + y, true, 1) ||
        !extremum(from_bd, x, true, mpq_class(3, 2))) {
      return false;
    }
  }
  return PPL::fpu_get_rounding_direction() ==
         PPL::round_fpu_dir(PPL::ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001162
 * @verifies PPL-SPEC-001163
 * @verifies PPL-SPEC-001164
 * @verifies PPL-SPEC-001165
 * @verifies PPL-SPEC-001166 */
bool
native_runtime() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
  if (!environment.valid) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!native_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_type<long double>()) {
    return false;
  }
#endif
#endif
  return true;
}
} // namespace

int
main() {
  Initialization initialization;
  bool result = false;
  try {
    result = generator_supports_and_ownership() &&
             polyhedral_complexity_and_topology() &&
             boxes_and_closed_limits() && grids_and_signed_constants() &&
             bounded_differences_and_cross_profile() &&
             empty_and_zero_dimensions() && native_runtime();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  if (!result) {
    std::cerr << "Installed octagonal conversion interfaces failed.\n";
  }
  return result ? 0 : 1;
}
