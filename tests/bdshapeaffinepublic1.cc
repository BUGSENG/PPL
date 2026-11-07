/* Installed bounded-difference affine transfer interfaces.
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
#define PPL_BD_AFFINE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = BD_Shape<mpq_class>;

template <typename T>
bool
bound(const BD_Shape<T>& value, const Linear_Expression& expression,
      bool upper, const mpq_class& expected) {
  Coefficient numerator = 17, denominator = 19;
  bool attained = false;
  const bool finite =
    upper ? value.maximize(expression, numerator, denominator, attained)
          : value.minimize(expression, numerator, denominator, attained);
  if (!finite || !attained || denominator <= 0) {
    return false;
  }
  mpq_class observed;
  assign_r(observed.get_num(), numerator, ROUND_NOT_NEEDED);
  assign_r(observed.get_den(), denominator, ROUND_NOT_NEEDED);
  observed.canonicalize();
  return observed == expected;
}

template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

template <typename T>
bool
includes(const BD_Shape<T>& value, long x, long y, long z = 0) {
  return value
    .relation_with(point(x * Variable(0) + y * Variable(1) + z * Variable(2)))
    .implies(Poly_Gen_Relation::subsumes());
}

bool
z_frame(const Shape& value) {
  return bound(value, Variable(2), false, -1) &&
         bound(value, Variable(2), true, 1);
}

Shape
input() {
  const Variable x(0), y(1), z(2);
  Shape value(3);
  value.add_constraint(x - y == -1);
  value.add_constraint(y >= 2);
  value.add_constraint(y <= 4);
  value.add_constraint(z >= -1);
  value.add_constraint(z <= 1);
  return value;
}

bool
frame(const Shape& value) {
  return bound(value, Variable(1), false, 2) &&
         bound(value, Variable(1), true, 4) &&
         bound(value, Variable(2), false, -1) &&
         bound(value, Variable(2), true, 1);
}

/*! @verifies PPL-SPEC-001111 */
bool
forward_assignment() {
  const Variable x(0), y(1);
  const Linear_Expression expression = -2 * y - 2;
  const std::string saved = record(expression);
  const Coefficient denominator = -2;
  Shape value = input();
  value.affine_image(x, expression, denominator);
  if (!value.OK() || !frame(value) || !bound(value, x, false, 3) ||
      !bound(value, x, true, 5) || !bound(value, x - y, false, 1) ||
      !bound(value, x - y, true, 1) || record(expression) != saved ||
      denominator != -2) {
    return false;
  }
  Shape self = input();
  self.affine_image(x, x + 2);
  return self.OK() && frame(self) && bound(self, x, false, 3) &&
         bound(self, x, true, 5) && bound(self, x - y, false, 1) &&
         bound(self, x - y, true, 1);
}

/*! @verifies PPL-SPEC-001112 */
bool
backward_assignment() {
  const Variable x(0), y(1), z(2);
  Shape value(3);
  value.add_constraint(x >= 3);
  value.add_constraint(x <= 5);
  value.add_constraint(y >= 0);
  value.add_constraint(y <= 10);
  value.add_constraint(z == 0);
  const Linear_Expression expression = y + 1;
  const std::string saved = record(expression);
  value.affine_preimage(x, expression);
  if (!value.OK() || value.bounds_from_below(x) ||
      value.bounds_from_above(x) || !bound(value, y, false, 2) ||
      !bound(value, y, true, 4) || !bound(value, z, false, 0) ||
      !bound(value, z, true, 0) || record(expression) != saved) {
    return false;
  }
  Shape self = input();
  self.affine_preimage(x, x + 2);
  return self.OK() && frame(self) && bound(self, x, false, -1) &&
         bound(self, x, true, 1) && bound(self, x - y, false, -3) &&
         bound(self, x - y, true, -3);
}

/*! @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114 */
bool
variable_relations() {
  const Variable x(0), y(1), z(2);
  const Linear_Expression expression = -2 * y - 2;
  const std::string saved = record(expression);
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    Shape image = input();
    image.generalized_affine_image(x, relation, expression, -2);
    if (!image.OK() || !frame(image)) {
      return false;
    }
    if (relation == LESS_OR_EQUAL) {
      if (image.bounds_from_below(x) || !includes(image, 3, 2) ||
          !includes(image, 5, 4) || !includes(image, 0, 2, -1)) {
        return false;
      }
    } else if (image.bounds_from_above(x) || !includes(image, 3, 2) ||
               !includes(image, 5, 4) || !includes(image, 9, 2, 1)) {
      return false;
    }
    Shape preimage(3);
    preimage.add_constraint(x >= 3);
    preimage.add_constraint(x <= 5);
    preimage.add_constraint(y >= 0);
    preimage.add_constraint(y <= 10);
    preimage.add_constraint(z == 0);
    preimage.generalized_affine_preimage(x, relation, expression, -2);
    if (!preimage.OK() || preimage.bounds_from_above(x) ||
        preimage.bounds_from_below(x) ||
        !includes(preimage, -100, relation == LESS_OR_EQUAL ? 2 : 0) ||
        !includes(preimage, 100, relation == LESS_OR_EQUAL ? 10 : 4) ||
        !preimage.relation_with(y >= 0).implies(
          Poly_Con_Relation::is_included()) ||
        !preimage.relation_with(y <= 10).implies(
          Poly_Con_Relation::is_included()) ||
        !bound(preimage, z, false, 0) || !bound(preimage, z, true, 0)) {
      return false;
    }
  }
  return record(expression) == saved;
}

/*! @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116 */
bool
simultaneous_relations() {
  const Variable x(0), y(1), z(2);
  const Linear_Expression left = x - y, right = 2 * y + 1;
  const std::string left_saved = record(left), right_saved = record(right);
  Shape image = input();
  image.generalized_affine_image(left, EQUAL, right);
  if (!image.OK() || !includes(image, 5, 0, -1) ||
      !includes(image, 9, 0, 1) || !includes(image, 15, 10) ||
      !includes(image, -1, -10) || image.bounds_from_above(x) ||
      image.bounds_from_below(x) || image.bounds_from_above(y) ||
      image.bounds_from_below(y) || !z_frame(image)) {
    return false;
  }
  Shape preimage(3);
  preimage.add_constraint(x - y >= 5);
  preimage.add_constraint(x - y <= 9);
  preimage.add_constraint(z >= -1);
  preimage.add_constraint(z <= 1);
  preimage.generalized_affine_preimage(left, EQUAL, right);
  return preimage.OK() && preimage.bounds_from_above(x) == false &&
         preimage.bounds_from_below(x) == false && z_frame(preimage) &&
         includes(preimage, -100, 2, -1) && includes(preimage, 100, 4, 1) &&
         record(left) == left_saved && record(right) == right_saved;
}

/*! @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
bounded_relations() {
  const Variable x(0);
  const Linear_Expression lower(-4), upper(-8);
  Shape image = input();
  image.bounded_affine_image(x, lower, upper, -2);
  if (!image.OK() || !frame(image)) {
    return false;
  }
  for (long new_x : {2L, 4L}) {
    for (long y : {2L, 4L}) {
      for (long z : {-1L, 1L}) {
        if (!includes(image, new_x, y, z)) {
          return false;
        }
      }
    }
  }
  Shape preimage(3);
  preimage.add_constraint(x >= 3);
  preimage.add_constraint(x <= 5);
  preimage.add_constraint(Variable(1) >= 2);
  preimage.add_constraint(Variable(1) <= 4);
  preimage.add_constraint(Variable(2) >= -1);
  preimage.add_constraint(Variable(2) <= 1);
  preimage.bounded_affine_preimage(x, lower, upper, -2);
  return preimage.OK() && frame(preimage) && !preimage.bounds_from_below(x) &&
         !preimage.bounds_from_above(x) &&
         record(lower) == record(Linear_Expression(-4)) &&
         record(upper) == record(Linear_Expression(-8));
}

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
rejected_transfers() {
  const Variable x(0), y(1);
  const Shape entry = input();
  const Linear_Expression expression = y + 1, left = x - y;
  for (unsigned operation = 0; operation != 8; ++operation) {
    Shape value(entry);
    bool rejected = false;
    try {
      switch (operation) {
      case 0:
        value.affine_image(x, expression, 0);
        break;
      case 1:
        value.affine_preimage(x, expression, 0);
        break;
      case 2:
        value.generalized_affine_image(x, LESS_OR_EQUAL, expression, 0);
        break;
      case 3:
        value.generalized_affine_preimage(x, LESS_OR_EQUAL, expression, 0);
        break;
      case 4:
        value.generalized_affine_image(left, LESS_THAN, expression);
        break;
      case 5:
        value.generalized_affine_preimage(left, LESS_THAN, expression);
        break;
      case 6:
        value.bounded_affine_image(x, expression, expression, 0);
        break;
      default:
        value.bounded_affine_preimage(x, expression, expression, 0);
        break;
      }
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected || !value.OK() || value != entry) {
      return false;
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE
using Native = double;
#elif PPL_SUPPORTED_FLOAT
using Native = float;
#else
using Native = long double;
#endif
struct Native_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

struct Upward_Scope {
  std::fenv_t saved;
  bool captured, ready;

  Upward_Scope()
    : captured(std::fegetenv(&saved) == 0),
      ready(captured && std::fesetround(FE_UPWARD) == 0) {
  }

  ~Upward_Scope() {
    if (captured) {
      std::fesetenv(&saved);
    }
  }
};

/*! @verifies PPL-SPEC-001119 */
bool
native_interval_form() {
  Upward_Scope rounding;
  if (!rounding.ready) {
    return false;
  }
  using I =
    Interval<Native, Interval_Info_Bitset<unsigned int, Native_Info_Policy>>;
  const Variable x(0), y(1);
  Generator_System points;
  points.insert(point(x + 2 * y));
  BD_Shape<Native> value(points);
  Linear_Form<I> form(x);
  form *= I(2);
  form += I(1);
  value.affine_form_image(x, form);
  return value.OK() &&
         value.relation_with(point(3 * x + 2 * y))
           .implies(Poly_Gen_Relation::subsumes()) &&
         bound(value, y, false, 2) && bound(value, y, true, 2) &&
         form.coefficient(x) == 2 && form.inhomogeneous_term() == 1 &&
         std::fegetround() == FE_UPWARD;
}
#endif
} // namespace

int
main() {
#ifdef PPL_BD_AFFINE_MANUAL_INITIALIZATION
  initialize();
#endif
  bool result = forward_assignment() && backward_assignment() &&
                variable_relations() && simultaneous_relations() &&
                bounded_relations() && rejected_transfers();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  result = native_interval_form() && result;
#endif
#ifdef PPL_BD_AFFINE_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!result) {
    std::cerr << "Installed bounded-difference affine interfaces failed.\n";
  }
  return result ? 0 : 1;
}
