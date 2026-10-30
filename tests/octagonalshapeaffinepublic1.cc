/* Installed octagonal affine transfer interfaces.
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
#define PPL_OCTAGONAL_AFFINE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = Octagonal_Shape<mpq_class>;

template <class T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

Shape
singleton() {
  const Variable x(0), y(1), z(2);
  Shape value(3);
  value.add_constraint(x == 1);
  value.add_constraint(y == 2);
  value.add_constraint(z == 0);
  return value;
}

bool
includes_reference_point(const Shape& value) {
  return value.space_dimension() == 3 && value.OK() &&
         value.relation_with(point(Variable(0) + 2 * Variable(1)))
           .implies(Poly_Gen_Relation::subsumes()) &&
         value.relation_with(Variable(1) == 2)
           .implies(Poly_Con_Relation::is_included()) &&
         value.relation_with(Variable(2) == 0)
           .implies(Poly_Con_Relation::is_included());
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Exercises the installed affine signatures,
    negative divided bounds, borrowed denominators and unchanged frames. */
bool
affine_interfaces() {
  const Variable x(0), y(1);
  const Linear_Expression expression = -2 * y + 2;
  const Linear_Expression lhs = x;
  const Linear_Expression upper = -2 * y;
  const std::string saved = record(expression), saved_upper = record(upper);
  for (unsigned operation = 0; operation < 8; ++operation) {
    Shape value = singleton();
    const Coefficient& d = upper.coefficient(y);
    switch (operation) {
    case 0:
      value.affine_image(x, expression, d);
      break;
    case 1:
      value.affine_preimage(x, expression, d);
      break;
    case 2:
      value.generalized_affine_image(x, LESS_OR_EQUAL, expression, d);
      break;
    case 3:
      value.generalized_affine_preimage(x, GREATER_OR_EQUAL, expression, d);
      break;
    case 4:
      value.generalized_affine_image(lhs, EQUAL, x);
      break;
    case 5:
      value.generalized_affine_preimage(lhs, EQUAL, x);
      break;
    case 6:
      value.bounded_affine_image(x, expression, upper, d);
      break;
    case 7:
      value.bounded_affine_preimage(x, expression, upper, d);
      break;
    }
    if (!includes_reference_point(value) || record(expression) != saved ||
        record(upper) != saved_upper) {
      return false;
    }
  }
  Shape identity = singleton();
  identity.affine_image(x, x);
  identity.affine_preimage(x, x);
  identity.generalized_affine_image(x, EQUAL, x);
  identity.generalized_affine_preimage(x, EQUAL, x);
  identity.bounded_affine_image(x, x, x);
  identity.bounded_affine_preimage(x, x, x);
  return includes_reference_point(identity);
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Checks public argument rejection before
    receiver mutation, including empty receivers. */
bool
rejected_interfaces() {
  const Variable x(0), y(1);
  for (bool empty : {false, true}) {
    for (unsigned operation = 0; operation < 8; ++operation) {
      Shape value(2, empty ? EMPTY : UNIVERSE);
      const auto before = record(value);
      bool rejected = false;
      try {
        switch (operation) {
        case 0:
          value.affine_image(x, y, 0);
          break;
        case 1:
          value.affine_preimage(x, y, 0);
          break;
        case 2:
          value.generalized_affine_image(x, LESS_OR_EQUAL, y, 0);
          break;
        case 3:
          value.generalized_affine_preimage(x, LESS_OR_EQUAL, y, 0);
          break;
        case 4:
          value.generalized_affine_image(x + y, NOT_EQUAL, x);
          break;
        case 5:
          value.generalized_affine_preimage(x + y, LESS_THAN, x);
          break;
        case 6:
          value.bounded_affine_image(x, y, y, 0);
          break;
        default:
          value.bounded_affine_preimage(x, y, y, 0);
          break;
        }
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || record(value) != before) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

int
main() {
#ifdef PPL_OCTAGONAL_AFFINE_MANUAL_INITIALIZATION
  initialize();
#endif
  const bool okay = affine_interfaces() && rejected_interfaces();
#ifdef PPL_OCTAGONAL_AFFINE_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!okay) {
    std::cerr << "Installed octagonal affine interfaces failed.\n";
  }
  return okay ? 0 : 1;
}
