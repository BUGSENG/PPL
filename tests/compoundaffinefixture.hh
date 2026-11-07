/* Borrowed-scalar controls for compound affine operations.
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

#ifndef PPL_TESTS_COMPOUND_AFFINE_FIXTURE_HH
#define PPL_TESTS_COMPOUND_AFFINE_FIXTURE_HH

#include "ppl_test.hh"

namespace Compound_Affine_Fixture {

const Variable x(0);

template <typename Poly>
Poly
component(unsigned index) {
  Poly p(1);
  p.add_constraint(2 * x >= 1 + 10 * index);
  p.add_constraint(x <= 2 + 5 * index);
  return p;
}

// Borrow only after all representation queries have completed. The owned
// control must be constructed independently: a powerset copy shares its
// disjuncts and could keep an otherwise invalidated reference alive.
template <typename Poly>
Coefficient_traits::const_reference
scalar(const Poly& p, unsigned origin) {
  if (origin >= 2) {
    const Generator_System& gs = p.generators();
    for (auto i = gs.begin(); i != gs.end(); ++i) {
      if (i->is_point()) {
        if (origin == 2) {
          return i->divisor();
        }
        if (i->coefficient(x) != 0) {
          return i->coefficient(x);
        }
      }
    }
  } else {
    const Constraint_System& cs = p.constraints();
    for (auto i = cs.begin(); i != cs.end(); ++i) {
      if (origin == 0 && i->coefficient(x) == 2) {
        return i->coefficient(x);
      }
      if (origin == 1 && i->inhomogeneous_term() != 0) {
        return i->inhomogeneous_term();
      }
    }
  }
  throw std::logic_error("Missing borrowed scalar in compound fixture.");
}

template <typename Domain>
void
transform(Domain& p, unsigned operation,
          Coefficient_traits::const_reference d) {
  switch (operation) {
  case 0:
    p.affine_image(x, Linear_Expression(2), d);
    break;
  case 1:
    p.affine_preimage(x, Linear_Expression(2), d);
    break;
  case 2:
    p.generalized_affine_image(x, LESS_OR_EQUAL, Linear_Expression(2), d);
    break;
  case 3:
    p.generalized_affine_preimage(x, LESS_OR_EQUAL, Linear_Expression(2), d);
    break;
  case 4:
    p.bounded_affine_image(x, Linear_Expression(2), Linear_Expression(4), d);
    break;
  case 5:
    p.bounded_affine_preimage(x, Linear_Expression(2), Linear_Expression(4),
                              d);
    break;
  default:
    throw std::logic_error("Invalid fixture operation.");
  }
}
} // namespace Compound_Affine_Fixture
#endif // !defined(PPL_TESTS_COMPOUND_AFFINE_FIXTURE_HH)
