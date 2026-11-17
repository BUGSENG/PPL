/* Polyhedral affine entry values and exact rational controls.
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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001348
  @verifies PPL-SPEC-001349
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
void
operation(Polyhedron& p, const Coefficient& d, int op) {
  const Variable x(0), y(1);
  switch (op) {
  case 0:
    p.affine_image(x, 2 * x + y + 1, d);
    break;
  case 1:
    p.affine_preimage(x, 2 * x + y + 1, d);
    break;
  case 2:
    p.generalized_affine_image(x, LESS_OR_EQUAL, 2 * x + y + 1, d);
    break;
  case 3:
    p.generalized_affine_preimage(x, LESS_OR_EQUAL, 2 * x + y + 1, d);
    break;
  case 4:
    p.bounded_affine_image(x, y - 2, y + 3, d);
    break;
  case 5:
    p.bounded_affine_preimage(x, x + y - 2, y + 3, d);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001348
  @verifies PPL-SPEC-001349
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
template <class P>
int
test(int op, int owner, int history, int fixture) {
  if constexpr (!std::is_reference<
                  Coefficient_traits::const_reference>::value) {
    return 0;
  } else {
    const Variable x(0), y(1);
    Generator_System gs;
    gs.insert(point(x + 3 * y, 2));
    gs.insert(point(7 * x - 2 * y, 3));
    gs.insert(point(-x + 5 * y, 2));
    if (fixture) {
      gs.insert(ray(x + 2 * y));
    }
    P actual(gs);
    if (history == 1) {
      actual.minimized_constraints();
    }
    if (history == 2) {
      actual.minimized_generators();
    }
    if (history == 3) {
      actual.minimized_generators();
      actual.add_constraint(x <= 10);
    }
    if (history == 4) {
      actual.minimized_constraints();
      actual.add_generator(point(3 * x + 2 * y));
    }
    const Coefficient* borrowed = nullptr;
    if (owner < 3) {
      for (const auto& c : actual.constraints()) {
        const Coefficient& q = owner == 0   ? c.coefficient(x)
                               : owner == 1 ? c.coefficient(y)
                                            : c.inhomogeneous_term();
        if (q != 0) {
          borrowed = &q;
          break;
        }
      }
    } else {
      for (const auto& g : actual.generators()) {
        if (!g.is_point()) {
          continue;
        }
        const Coefficient& q = owner == 3   ? g.divisor()
                               : owner == 4 ? g.coefficient(x)
                                            : g.coefficient(y);
        if (q != 0) {
          borrowed = &q;
          break;
        }
      }
    }
    if (!borrowed) {
      return 3;
    }
    const Coefficient saved(*borrowed);
    P expected(actual);
    operation(expected, saved, op);
    operation(actual, *borrowed, op);
    if (!actual.OK() || actual != expected) {
      std::cerr << "denominator=" << saved << "\n";
      actual.ascii_dump(std::cerr);
      expected.ascii_dump(std::cerr);
      return 1;
    }
    return 0;
  }
}

/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
template <class P>
Coefficient_traits::const_reference
minimal_scalar(const P& value, int op) {
  if (op == 3) {
    const Variable x(0);
    for (const auto& c : value.constraints()) {
      if (c.coefficient(x) != 0) {
        return c.coefficient(x);
      }
    }
    throw std::logic_error("Missing constraint scalar in affine fixture.");
  }
  return value.generators().begin()->divisor();
}

/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
template <class P>
int
minimal_test(int op) {
  const Variable x(0), y(1);
  P actual(2), expected(2);
  if (op == 1) {
    actual.add_constraint(2 * x + 3 * y >= 6);
    const Coefficient& d = actual.constraints().begin()->coefficient(x);
    actual.affine_preimage(x, x, d);
    expected.add_constraint(x + 3 * y >= 6);
  } else {
    actual = P(Generator_System(point(x + 3 * y, 2)));
    // Preserve a real borrow for reference-returning profiles and extend
    // the returned value's lifetime for value-returning profiles.
    const Coefficient& d = minimal_scalar(actual, op);
    if (op == 0) {
      actual.affine_image(x, x, d);
      expected = P(Generator_System(point(x + 6 * y, 4)));
    }
    if (op == 2) {
      actual.bounded_affine_image(x, y - 2, y + 3, d);
      expected.add_constraint(4 * x >= -1);
      expected.add_constraint(4 * x <= 9);
      expected.add_constraint(2 * y == 3);
    }
    if (op == 3) {
      actual.bounded_affine_preimage(x, x + y - 2, y + 3, d);
      expected.add_constraint(2 * x <= 3);
      expected.add_constraint(2 * y == 3);
    }
  }
  if (actual.OK() && actual == expected) {
    return 0;
  }
  actual.ascii_dump(std::cerr);
  expected.ascii_dump(std::cerr);
  return 1;
}

/*! Rational point/substitution controls, independent of the borrowed-value
 * comparison.
 * @verifies PPL-SPEC-001346
 * @verifies PPL-SPEC-001347
 * @verifies PPL-SPEC-001352
 * @verifies PPL-SPEC-001353
 */
bool
exact_minimal_transforms() {
  for (int op = 0; op < 4; ++op) {
    if (minimal_test<C_Polyhedron>(op) || minimal_test<NNC_Polyhedron>(op)) {
      return false;
    }
  }
  return true;
}

/*! Entry denominators survive every representation route and owned scalar
 * origin.
 * @verifies PPL-SPEC-001346
 * @verifies PPL-SPEC-001347
 * @verifies PPL-SPEC-001348
 * @verifies PPL-SPEC-001349
 * @verifies PPL-SPEC-001352
 * @verifies PPL-SPEC-001353
 */
bool
borrowed_denominators() {
  for (int op = 0; op < 6; ++op) {
    for (int owner = 0; owner < 6; ++owner) {
      for (int history = 0; history < 5; ++history) {
        for (int fixture = 0; fixture < 2; ++fixture) {
          if (test<C_Polyhedron>(op, owner, history, fixture) ||
              test<NNC_Polyhedron>(op, owner, history, fixture)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! Simultaneously updated coordinates obey one old-to-new relation.
 * @verifies PPL-SPEC-001350
 * @verifies PPL-SPEC-001351
 */
bool
expression_relations() {
  const Variable x(0), y(1);
  for (bool nnc : {false, true}) {
    if (nnc) {
      NNC_Polyhedron image(Generator_System(point(x + 2 * y)));
      image.generalized_affine_image(x + y, EQUAL, 2 * x + y);
      NNC_Polyhedron wanted(2);
      wanted.add_constraint(x + y == 4);
      if (image != wanted) {
        return false;
      }
      NNC_Polyhedron pre(Generator_System(point(x + 2 * y)));
      pre.generalized_affine_preimage(x + y, EQUAL, 2 * x + y);
      wanted = NNC_Polyhedron(2);
      wanted.add_constraint(2 * x + y == 3);
      if (pre != wanted) {
        return false;
      }
    } else {
      C_Polyhedron image(Generator_System(point(x + 2 * y)));
      image.generalized_affine_image(x + y, EQUAL, 2 * x + y);
      C_Polyhedron wanted(2);
      wanted.add_constraint(x + y == 4);
      if (image != wanted) {
        return false;
      }
      C_Polyhedron pre(Generator_System(point(x + 2 * y)));
      pre.generalized_affine_preimage(x + y, EQUAL, 2 * x + y);
      wanted = C_Polyhedron(2);
      wanted.add_constraint(2 * x + y == 3);
      if (pre != wanted) {
        return false;
      }
    }
  }
  return true;
}

/*! Rejected affine arguments preserve the entry value, including empty
 * receivers.
 * @verifies PPL-SPEC-001346
 * @verifies PPL-SPEC-001347
 * @verifies PPL-SPEC-001348
 * @verifies PPL-SPEC-001349
 * @verifies PPL-SPEC-001352
 * @verifies PPL-SPEC-001353
 */
bool
invalid_affine_arguments() {
  for (bool empty : {false, true}) {
    for (int op = 0; op < 6; ++op) {
      C_Polyhedron p(2, empty ? EMPTY : UNIVERSE), before(p);
      try {
        operation(p, Coefficient(0), op);
        return false;
      } catch (const std::invalid_argument&) {
      }
      if (p != before) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(exact_minimal_transforms);
DO_TEST(borrowed_denominators);
DO_TEST(expression_relations);
DO_TEST(invalid_affine_arguments);
END_MAIN
