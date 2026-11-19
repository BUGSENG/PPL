/* Bulk generator-insertion checks for rational grids.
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

#ifndef PPL_gridinsertionoracle_hh
#define PPL_gridinsertionoracle_hh 1

#include "gridrelationoracle.hh"

namespace Grid_Insertion_Oracle {

namespace R = Grid_Relation_Oracle;
namespace V = Grid_Value_Oracle;
using R::Q;
using R::Factor;

/*!
  \brief Independent input generator for rational-grid insertion checks.
  @verifies PPL-SPEC-001273
*/
struct Input {
  char kind;
  Q value;
};

/*!
  \brief Computes and compares the exact updated coset when adding a single
    point, parameter or line; uses independent rational gcd and lattice
    arithmetic.
  \param values Independent literal values used to form the expected result.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001273
*/
inline Q
rational_gcd(const std::vector<Q>& values) {
  mpz_class denominator = 1, numerator = 0;
  for (const Q& q : values) {
    mpz_lcm(denominator.get_mpz_t(), denominator.get_mpz_t(),
            q.get_den_mpz_t());
  }
  for (const Q& q : values) {
    mpz_class n = q.get_num() * (denominator / q.get_den());
    mpz_gcd(numerator.get_mpz_t(), numerator.get_mpz_t(), n.get_mpz_t());
  }
  Q result(numerator, denominator);
  result.canonicalize();
  return result;
}

/*!
  \brief Computes and compares the exact updated coset when adding a single
    point, parameter or line; uses independent rational gcd and lattice
    arithmetic.
  \param base Reference input used to build the independent expected value.
  \param input Source value or description supplied to the operation under
    test.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001273
*/
inline Factor
inserted(Factor base, const std::vector<Input>& input) {
  if (input.empty()) {
    return base;
  }
  bool anchored = base.kind != 'E', continuous = base.kind == 'R';
  Q origin = base.p;
  std::vector<Q> periods;
  if (base.kind == 'Z') {
    periods.push_back(base.h);
  }
  for (const auto& g : input) {
    if (g.kind == 'L') {
      continuous = true;
    } else if (g.kind == 'Q') {
      periods.push_back(g.value);
    } else if (anchored) {
      periods.push_back(g.value - origin);
    } else {
      origin = g.value;
      anchored = true;
    }
  }
  if (!anchored) {
    throw std::invalid_argument("No supporting point.");
  }
  const Q period = rational_gcd(periods);
  return continuous    ? Factor{'R', 0, 0}
         : period == 0 ? Factor{'P', origin, 0}
                       : Factor{'Z', origin, period};
}

/*!
  \brief Computes and compares the exact updated coset when adding a single
    point, parameter or line; uses independent rational gcd and lattice
    arithmetic.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001273
*/
inline Q
fixed_ordinate() {
  // Both profiles retain a fractional supporting hyperplane.
  return R::small_coefficients ? V::fraction(1, 2) : V::fraction(2, 3);
}

/*!
  \brief Computes and compares the exact updated coset when adding a single
    point, parameter or line; uses independent rational gcd and lattice
    arithmetic.
  \param input Source value or description supplied to the operation under
    test.
  \param coupled Whether to exercise the coupled equality-projection case.
  \param storage Destination storage inspected by the reference comparison.
  \return Independent point/parameter/line description of the reference grid.
  @verifies PPL-SPEC-001273
*/
inline Grid_Generator_System
generators(const std::vector<Input>& input, bool coupled,
           Representation storage) {
  Grid_Generator_System gs(dimension_type(2), storage);
  mpz_class denominator;
  for (const auto& g : input) {
    const auto coordinates =
      R::inverse(g.value, g.kind == 'P' ? fixed_ordinate() : Q(0), coupled);
    const auto e = R::numerators(coordinates, denominator);
    if (g.kind == 'P') {
      gs.insert(grid_point(e, R::coefficient(denominator)));
    } else if (g.kind == 'Q') {
      gs.insert(parameter(e, R::coefficient(denominator)));
    } else {
      gs.insert(grid_line(e));
    }
  }
  return gs;
}

/*!
  \brief Computes and compares the exact updated coset when adding a single
    point, parameter or line; uses independent rational gcd and lattice
    arithmetic.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001273
*/
inline std::vector<std::vector<Input>>
inputs() {
  return {{},
          {{'P', V::fraction(-1, 3)}},
          {{'Q', V::fraction(2, 3)}},
          {{'L', 1}},
          {{'P', V::fraction(1, 2)}, {'Q', V::fraction(3, 4)}},
          {{'Q', V::fraction(2, 3)}, {'P', V::fraction(-1, 3)}},
          {{'P', 0}, {'P', V::fraction(1, 3)}},
          {{'P', V::fraction(1, 2)}, {'Q', V::fraction(2, 3)}, {'L', 1}},
          {{'P', 0}, {'Q', V::fraction(1, 2)}, {'Q', 1}, {'P', 1}}};
}

/*!
  \brief Computes and compares the exact updated coset when adding a single
    point, parameter or line; uses independent rational gcd and lattice
    arithmetic.
  \param value Value supplied to this contract check.
  \param expected Independent expected value used for comparison.
  \param coupled Whether to exercise the coupled equality-projection case.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001273
*/
inline bool
observes(const Grid& value, const Factor& expected, bool coupled) {
  const R::Product product{expected, {'P', fixed_ordinate(), 0}};
  const auto observed = value.congruences();
  for (int u = -5; u <= 5; ++u) {
    for (int d : {2, 3, 4}) {
      // Include a witness on the supporting hyperplane in each profile.
      for (const Q& second :
           {V::fraction(-1, 3), Q(0), fixed_ordinate(), Q(1)}) {
        const Q first = V::fraction(u, d);
        const auto coordinates = R::inverse(first, second, coupled);
        if (V::satisfies(observed,
                         V::Vector{coordinates[0], coordinates[1]}) !=
            (R::member(product[0], first) && R::member(product[1], second))) {
          return false;
        }
      }
    }
  }
  return value.space_dimension() == 2 &&
         value == Grid(R::congruences(product, coupled)) && value.OK();
}
} // namespace Grid_Insertion_Oracle
#endif // !defined(PPL_gridinsertionoracle_hh)
