/* Borrowed-scalar checks for Grid affine operations.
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

#include <ppl.hh>
#include <type_traits>
#include <cstdio>
#include <cstdlib>
#include <iostream>

namespace {

using namespace Parma_Polyhedra_Library;

/*!
  @verifies PPL-SPEC-001287
  @verifies PPL-SPEC-001288
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
  @verifies PPL-SPEC-001293
  @verifies PPL-SPEC-001294
*/
void
operation(Grid& g, const Coefficient& scalar, unsigned op) {
  const Variable x(0), y(1);
  const Linear_Expression e = 2 * x + y + 1, lhs = 2 * x + y,
                          rhs = x + 2 * y + 1;
  switch (op) {
  case 0:
    g.affine_image(x, e, scalar);
    break;
  case 1:
    g.affine_preimage(x, e, scalar);
    break;
  case 2:
    g.generalized_affine_image(x, EQUAL, e, scalar, 3);
    break;
  case 3:
    g.generalized_affine_preimage(x, EQUAL, e, scalar, 3);
    break;
  case 4:
    g.generalized_affine_image(x, EQUAL, e, 1, scalar);
    break;
  case 5:
    g.generalized_affine_preimage(x, EQUAL, e, 1, scalar);
    break;
  case 6:
    g.generalized_affine_image(lhs, EQUAL, rhs, scalar);
    break;
  case 7:
    g.generalized_affine_preimage(lhs, EQUAL, rhs, scalar);
    break;
  case 8:
    g.bounded_affine_image(x, y - 2, y + 3, scalar);
    break;
  case 9:
    g.bounded_affine_preimage(x, y - 2, y + 3, scalar);
    break;
  }
}

/*! Compare borrowed entry values with detached scalar controls for all affine
 * interfaces.
 * @verifies PPL-SPEC-001287
 * @verifies PPL-SPEC-001288
 * @verifies PPL-SPEC-001289
 * @verifies PPL-SPEC-001290
 * @verifies PPL-SPEC-001291
 * @verifies PPL-SPEC-001292
 * @verifies PPL-SPEC-001293
 * @verifies PPL-SPEC-001294
 */
template <typename Scalar>
bool
borrowed_case(unsigned op, unsigned owner, unsigned history) {
  if constexpr (!std::is_reference<Scalar>::value) {
    return true;
  } else {
    const Variable x(0), y(1);
    Grid_Generator_System rows;
    rows.insert(grid_point(x + 3 * y, 2));
    rows.insert(parameter(2 * x, 3));
    rows.insert(parameter(3 * y, 2));
    Grid actual(rows);
    if (history == 1) {
      actual.minimized_congruences();
    }
    if (history == 2) {
      actual.minimized_grid_generators();
    }
    const typename std::remove_reference<Scalar>::type* borrowed = nullptr;
    if (owner < 3) {
      for (const auto& row : actual.congruences()) {
        Scalar value = owner == 0   ? row.modulus()
                       : owner == 1 ? row.coefficient(x)
                                    : row.inhomogeneous_term();
        if (value != 0) {
          borrowed = &value;
          break;
        }
      }
    } else {
      for (const auto& row : actual.grid_generators()) {
        if (row.is_line()) {
          continue;
        }
        Scalar value = owner == 3   ? row.divisor()
                       : owner == 4 ? row.coefficient(x)
                                    : row.coefficient(y);
        if (value != 0) {
          borrowed = &value;
          break;
        }
      }
    }
    if (!borrowed) {
      return true;
    }
    const Coefficient snapshot(*borrowed);
    Grid expected(actual);
    operation(expected, snapshot, op);
    operation(actual, *borrowed, op);
    const bool ok = actual == expected && actual.OK();
    if (!ok) {
      std::cerr << "scalar " << snapshot << "\n";
      actual.ascii_dump(std::cerr);
      expected.ascii_dump(std::cerr);
    }
    return ok;
  }
}

/*! @verifies PPL-SPEC-001289
 * @verifies PPL-SPEC-001290 */
bool
zero_and_shared_borrowed_scalars() {
  if constexpr (std::is_reference<
                  Coefficient_traits::const_reference>::value) {
    const Variable x(0), y(1);
    for (bool inverse : {false, true}) {
      for (bool zero : {false, true}) {
        Grid_Generator_System rows;
        rows.insert(grid_point(x + 3 * y, 2));
        rows.insert(parameter(2 * x, 3));
        rows.insert(parameter(3 * y, 2));
        Grid actual(rows);
        const auto& cg = *actual.congruences().begin();
        const Coefficient& d = cg.modulus();
        // A zero coordinate coefficient tests the zero-modulus early-return
        // path.
        const Coefficient& m = zero ? cg.coefficient(y) : d;
        const Coefficient detached_d(d), detached_m(m);
        Grid wanted(actual);
        if (inverse) {
          wanted.generalized_affine_preimage(x, EQUAL, 3 * x + y + 1,
                                             detached_d, detached_m);
          actual.generalized_affine_preimage(x, EQUAL, 3 * x + y + 1, d, m);
        } else {
          wanted.generalized_affine_image(x, EQUAL, 3 * x + y + 1, detached_d,
                                          detached_m);
          actual.generalized_affine_image(x, EQUAL, 3 * x + y + 1, d, m);
        }
        if (actual != wanted) {
          return false;
        }
      }
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the gridaffineborrow1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001287
  @verifies PPL-SPEC-001288
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
  @verifies PPL-SPEC-001293
  @verifies PPL-SPEC-001294
*/
int
main() {
  for (unsigned op = 0; op < 10; ++op) {
    for (unsigned owner = 0; owner < 6; ++owner) {
      for (unsigned history = 0; history < 3; ++history) {
        if (!borrowed_case<Coefficient_traits::const_reference>(op, owner,
                                                                history)) {
          return 1;
        }
      }
    }
  }
  return zero_and_shared_borrowed_scalars() ? 0 : 1;
}
