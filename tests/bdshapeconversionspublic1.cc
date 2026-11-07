/* Installed bounded-difference geometric conversion interfaces.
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
#define PPL_BD_CONVERSIONS_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = BD_Shape<mpq_class>;
const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

bool
bound(const Shape& shape, const Linear_Expression& expression, bool upper,
      const mpq_class& expected) {
  Coefficient numerator = 17, denominator = 19;
  bool attained = false;
  const bool finite =
    upper ? shape.maximize(expression, numerator, denominator, attained)
          : shape.minimize(expression, numerator, denominator, attained);
  if (!finite || !attained || denominator <= 0) {
    return false;
  }
  mpq_class observed;
  assign_r(observed.get_num(), numerator, ROUND_NOT_NEEDED);
  assign_r(observed.get_den(), denominator, ROUND_NOT_NEEDED);
  observed.canonicalize();
  return observed == expected;
}

/*! @verifies PPL-SPEC-001072 */
bool
generator_support_hull() {
  const Variable x(0), y(1);
  Generator_System generators;
  generators.insert(point(0 * x + 0 * y));
  generators.insert(point(2 * x + y));
  generators.insert(closure_point(3 * x + 2 * y));
  const Shape shape(generators);
  if (shape.space_dimension() != 2 || !shape.OK() ||
      !bound(shape, x, false, 0) || !bound(shape, x, true, 3) ||
      !bound(shape, y, false, 0) || !bound(shape, y, true, 2) ||
      !bound(shape, x - y, false, 0) || !bound(shape, x - y, true, 1) ||
      !shape.relation_with(point(3 * x + 2 * y))
         .implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  Generator_System invalid;
  invalid.insert(ray(x));
  try {
    const Shape rejected(invalid);
    return false;
  } catch (const std::invalid_argument&) {
  }
  unsigned count = 0;
  for (Generator_System::const_iterator i = generators.begin(),
                                        end = generators.end();
       i != end; ++i) {
    ++count;
  }
  return count == 3;
}

/*! @verifies PPL-SPEC-001073 */
bool
polyhedral_complexity_choices() {
  const Variable x(0), y(1);
  NNC_Polyhedron source(2);
  source.add_constraint(x > 0);
  source.add_constraint(y > 0);
  source.add_constraint(x + y < 4);
  const NNC_Polyhedron original(source);
  const Polyhedron& interface = source;
  for (Complexity_Class complexity : complexities) {
    const Shape shape(interface, complexity);
    if (shape.space_dimension() != 2 || !shape.OK() || shape.is_empty() ||
        !shape.relation_with(point(x + y))
           .implies(Poly_Gen_Relation::subsumes()) ||
        !shape.relation_with(point(4 * x))
           .implies(Poly_Gen_Relation::subsumes()) ||
        !shape.relation_with(point(4 * y))
           .implies(Poly_Gen_Relation::subsumes())) {
      return false;
    }
    if (complexity == ANY_COMPLEXITY &&
        (!bound(shape, x, false, 0) || !bound(shape, x, true, 4) ||
         !bound(shape, y, false, 0) || !bound(shape, y, true, 4) ||
         !bound(shape, x - y, false, -4) || !bound(shape, x - y, true, 4))) {
      return false;
    }
  }
  return source == original;
}

/*! @verifies PPL-SPEC-001074 */
bool
closure_of_box_endpoints() {
  const Variable x(0), y(1);
  Rational_Box source(2);
  source.add_constraint(x > 0);
  source.add_constraint(x < 2);
  source.add_constraint(y >= 1);
  source.add_constraint(y < 4);
  for (Complexity_Class complexity : complexities) {
    const Shape shape(source, complexity);
    const Shape empty(Rational_Box(3, EMPTY), complexity);
    if (shape.space_dimension() != 2 || !shape.OK() ||
        !bound(shape, x, false, 0) || !bound(shape, x, true, 2) ||
        !bound(shape, y, false, 1) || !bound(shape, y, true, 4) ||
        !bound(shape, x - y, false, -4) || !bound(shape, x - y, true, 1) ||
        !shape.relation_with(point(4 * y))
           .implies(Poly_Gen_Relation::subsumes()) ||
        !shape.relation_with(point(2 * x + y))
           .implies(Poly_Gen_Relation::subsumes()) ||
        empty.space_dimension() != 3 || !empty.is_empty()) {
      return false;
    }
  }
  return !source.is_topologically_closed();
}

/*! @verifies PPL-SPEC-001075 */
bool
grid_affine_values_and_periodicity() {
  const Variable x(0), y(1);
  Grid fixed(2);
  fixed.add_congruence((x - y %= 1) / 0);
  fixed.add_congruence((3 * y %= 2) / 0);
  Grid periodic(2);
  periodic.add_congruence((x - y %= 1) / 2);
  for (Complexity_Class complexity : complexities) {
    const Shape shape(fixed, complexity), unbounded(periodic, complexity);
    if (shape.space_dimension() != 2 || !shape.OK() ||
        !bound(shape, x, false, mpq_class(5, 3)) ||
        !bound(shape, x, true, mpq_class(5, 3)) ||
        !bound(shape, y, false, mpq_class(2, 3)) ||
        !bound(shape, y, true, mpq_class(2, 3)) ||
        unbounded.space_dimension() != 2 || !unbounded.is_universe()) {
      return false;
    }
  }
  return fixed.affine_dimension() == 0 && periodic.affine_dimension() == 2;
}

/*! @verifies PPL-SPEC-001076 */
bool
supported_octagonal_extrema() {
  const Variable x(0), y(1);
  Octagonal_Shape<mpq_class> source(2);
  source.add_constraint(x >= 0);
  source.add_constraint(y >= 0);
  source.add_constraint(x + y <= 2);
  Octagonal_Shape<mpz_class> integral(2);
  integral.add_constraint(x >= 0);
  integral.add_constraint(y >= 0);
  integral.add_constraint(x + y <= 2);
  for (Complexity_Class complexity : complexities) {
    const Shape shape(source, complexity), converted(integral, complexity);
    for (const Shape* result : {&shape, &converted}) {
      if (result->space_dimension() != 2 || !result->OK() ||
          !bound(*result, x, false, 0) || !bound(*result, x, true, 2) ||
          !bound(*result, y, false, 0) || !bound(*result, y, true, 2) ||
          !bound(*result, x - y, false, -2) ||
          !bound(*result, x - y, true, 2) ||
          !result->relation_with(point(2 * x + 2 * y))
             .implies(Poly_Gen_Relation::subsumes())) {
        return false;
      }
    }
  }
  return source.OK() && integral.OK();
}
} // namespace

int
main() {
#ifdef PPL_BD_CONVERSIONS_MANUAL_INITIALIZATION
  initialize();
#endif
  bool ok;
  try {
    ok = generator_support_hull() && polyhedral_complexity_choices() &&
         closure_of_box_endpoints() && grid_affine_values_and_periodicity() &&
         supported_octagonal_extrema();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    ok = false;
  }
#ifdef PPL_BD_CONVERSIONS_MANUAL_INITIALIZATION
  finalize();
#endif
  return ok ? 0 : 1;
}
