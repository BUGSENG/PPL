/* gridrelationoracle.hh checks for grid comparisons and relations.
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

#ifndef PPL_gridrelationoracle_hh
#define PPL_gridrelationoracle_hh 1

#include "gridvalueoracle.hh"
#include <array>

namespace Grid_Relation_Oracle {

using namespace Parma_Polyhedra_Library;
/*!
  \brief Exact rational reference data for grid relation checks.
  @verifies PPL-SPEC-001241
*/
using Q = mpq_class;
using Grid_Value_Oracle::fraction;

// Identical public generator records prove equal mathematical grids without
// converting either description. If the records differ, retain the native
// full equality check, allowing equivalent cache/normalization changes.
/*!
  @verifies PPL-SPEC-001256
*/
inline bool
same_value(const Grid& left, const Grid& right) {
  std::ostringstream x, y;
  left.grid_generators().ascii_dump(x);
  right.grid_generators().ascii_dump(y);
  return x.str() == y.str() || left == right;
}


#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
inline constexpr bool small_coefficients = true;
#else
/*!
  \brief Exact rational reference data for grid relation checks.
  @verifies PPL-SPEC-001241
*/
inline constexpr bool small_coefficients = false;
#endif

// The Cartesian factors are empty, R, {p}, or p + h Z, with h positive.
/*!
  @verifies PPL-SPEC-001305
*/
struct Factor {
  char kind;
  Q p, h;
};

/*!
  @verifies PPL-SPEC-001305
*/
struct Product {
  Factor first, second;

  /*! \brief
    Select one of the two Cartesian factors.

    \return
    A reference to the selected factor.

    \param i
    Zero selects the first factor; every nonzero value selects the second.

    @verifies PPL-SPEC-001305
  */
  const Factor&
  operator[](unsigned i) const {
    return i == 0 ? first : second;
  }
};

// Checked-int8 fixtures use smaller coefficients and a unimodular basis.
// Wider profiles retain the original products and determinant-7 basis.
/*!
  @verifies PPL-SPEC-001305
*/
inline std::vector<Product>
products() {
  const Factor e{'E', 0, 0}, r{'R', 0, 0}, z{'Z', 0, 1};
  if constexpr (small_coefficients) {
    // Keep fractional phases, distinct cosets and coprime integer periods.
    return {{r, r},
            {e, r},
            {{'P', fraction(1, 2), 0}, r},
            {{'Z', 0, 3}, r},
            {{'Z', 1, 2}, r},
            {{'Z', fraction(1, 2), 1}, {'P', 0, 0}},
            {{'Z', fraction(-1, 2), fraction(1, 2)}, {'Z', 0, 1}},
            {{'P', fraction(1, 2), 0}, {'P', 0, 0}},
            {r, {'Z', fraction(1, 2), 2}},
            {{'Z', 0, fraction(1, 2)}, {'Z', -1, 1}},
            {{'Z', fraction(1, 2), 1}, z},
            {{'P', 0, 0}, {'Z', 0, 2}}};
  }
  return {{r, r},
          {e, r},
          {{'P', fraction(1, 2), 0}, r},
          {{'Z', 0, 2}, r},
          {{'Z', 1, 2}, r},
          {{'Z', fraction(1, 2), fraction(3, 2)}, {'P', fraction(2, 3), 0}},
          {{'Z', fraction(-1, 2), fraction(1, 2)}, {'Z', 1, 3}},
          {{'P', fraction(1, 2), 0}, {'P', fraction(2, 3), 0}},
          {r, {'Z', fraction(2, 3), fraction(4, 3)}},
          {{'Z', 0, fraction(1, 3)}, {'Z', -1, fraction(2, 3)}},
          {{'Z', fraction(1, 2), 1}, z},
          {{'P', 0, 0}, {'Z', 0, 2}}};
}

/*!
  \brief Performs exact independent affine/coset arithmetic and denominator
    scaling used by the grid relation oracle.
  \param q Second exact reference value used by the independent model.
  \return Whether the exact rational value is integral.
  @verifies PPL-SPEC-001241
*/
inline bool
integral(Q q) {
  q.canonicalize();
  return q.get_den() == 1;
}

/*!
  @verifies PPL-SPEC-001305
*/
inline bool
member(const Factor& f, const Q& q) {
  return f.kind == 'R' ||
         (f.kind == 'P' ? q == f.p
                        : f.kind == 'Z' && integral((q - f.p) / f.h));
}

/*!
  \brief Compute exact reference containment for rational factors or their
    product.
  \param a First exact reference factor, coordinate or vector.
  \param b Second exact reference factor, coordinate or vector.
  \return Whether the right reference set is contained in the left.
  @verifies PPL-SPEC-001253
*/
inline bool
contains(const Factor& a, const Factor& b) {
  if (b.kind == 'E' || a.kind == 'R') {
    return true;
  }
  if (a.kind == 'E' || b.kind == 'R') {
    return false;
  }
  if (a.kind == 'P') {
    return b.kind == 'P' && a.p == b.p;
  }
  return member(a, b.p) && (b.kind == 'P' || integral(b.h / a.h));
}

/*!
  \brief Compute whether the two independent reference sets intersect.
  \param a First exact reference factor, coordinate or vector.
  \param b Second exact reference factor, coordinate or vector.
  \return Whether the two reference sets have a common point.
  @verifies PPL-SPEC-001255
*/
inline bool
intersects(const Factor& a, const Factor& b) {
  if (a.kind == 'E' || b.kind == 'E') {
    return false;
  }
  if (a.kind == 'R' || b.kind == 'R') {
    return true;
  }
  if (a.kind == 'P') {
    return member(b, a.p);
  }
  if (b.kind == 'P') {
    return member(a, b.p);
  }
  mpz_class denominator;
  mpz_lcm(denominator.get_mpz_t(), a.h.get_den().get_mpz_t(),
          b.h.get_den().get_mpz_t());
  const Q qx = a.h * denominator, qy = b.h * denominator;
  const mpz_class x = qx.get_num(), y = qy.get_num();
  mpz_class gcd;
  mpz_gcd(gcd.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  Q step(gcd, denominator);
  step.canonicalize();
  return integral((a.p - b.p) / step);
}

/*!
  @verifies PPL-SPEC-001305
*/
inline bool
empty(const Product& a) {
  return a[0].kind == 'E' || a[1].kind == 'E';
}

/*!
  \brief Compute exact reference containment for rational factors or their
    product.
  \param a First exact reference factor, coordinate or vector.
  \param b Second exact reference factor, coordinate or vector.
  \return Whether the right reference set is contained in the left.
  @verifies PPL-SPEC-001253
*/
inline bool
contains(const Product& a, const Product& b) {
  return empty(b) ||
         (!empty(a) && contains(a[0], b[0]) && contains(a[1], b[1]));
}

/*!
  \brief Compute whether the two independent reference sets intersect.
  \param a First exact reference factor, coordinate or vector.
  \param b Second exact reference factor, coordinate or vector.
  \return Whether the two reference sets have a common point.
  @verifies PPL-SPEC-001255
*/
inline bool
intersects(const Product& a, const Product& b) {
  return intersects(a[0], b[0]) && intersects(a[1], b[1]);
}

/*!
  \brief Performs exact independent affine/coset arithmetic and denominator
    scaling used by the grid relation oracle.
  \param n Literal value or size used to construct this test input.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline Coefficient
coefficient(const mpz_class& n) {
  Coefficient c;
  assign_r(c, n, ROUND_NOT_NEEDED);
  return c;
}

/*!
  \brief Performs exact independent affine/coset arithmetic and denominator
    scaling used by the grid relation oracle.
  \param p Payload or position supplied to this lifetime control.
  \param denominator Nonzero divisor used by the independent quotient model.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline Linear_Expression
numerators(const std::array<Q, 2>& p, mpz_class& denominator) {
  mpz_lcm(denominator.get_mpz_t(), p[0].get_den().get_mpz_t(),
          p[1].get_den().get_mpz_t());
  Linear_Expression e(0 * Variable(1));
  for (unsigned i = 0; i < 2; ++i) {
    const Q q = p[i] * denominator;
    e += coefficient(q.get_num()) * Variable(i);
  }
  return e;
}

/*!
  \brief Performs exact independent affine/coset arithmetic and denominator
    scaling used by the grid relation oracle.
  \param u First exact reference factor, coordinate or vector.
  \param v Second exact reference factor, coordinate or vector.
  \param coupled Whether to exercise the coupled equality-projection case.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline std::array<Q, 2>
inverse(const Q& u, const Q& v, bool coupled) {
  if (!coupled) {
    return {u, v};
  }
  if constexpr (small_coefficients) {
    // Invert u = x, v = x + y; the u-direction remains oblique.
    return {u, v - u};
  }
  return {(u + 2 * v) / 7, (3 * u - v) / 7};
}

/*!
  \brief Converts an independently specified product coset to congruences and
    the corresponding test grid.
  \param a First exact reference factor, coordinate or vector.
  \param coupled Whether to exercise the coupled equality-projection case.
  \return Exact congruence description of the independent reference model.
  @verifies PPL-SPEC-001245
*/
inline Congruence_System
congruences(const Product& a, bool coupled) {
  Congruence_System rows;
  rows.set_space_dimension(2);
  if (empty(a)) {
    rows.insert((Linear_Expression(0) %= 1) / 0);
    return rows;
  }
  const Variable x(0), y(1);
  const std::array<Linear_Expression, 2> forms =
    !coupled ? std::array<Linear_Expression, 2>{Linear_Expression(x),
                                              Linear_Expression(y)}
    : small_coefficients
      ? std::array<Linear_Expression, 2>{Linear_Expression(x), x + y}
      : std::array<Linear_Expression, 2>{x + 2 * y, 3 * x - y};
  for (unsigned i = 0; i < 2; ++i) {
    const auto& f = a[i];
    if (f.kind == 'R') {
      continue;
    }
    mpz_class denominator;
    mpz_lcm(denominator.get_mpz_t(), f.p.get_den().get_mpz_t(),
            f.h.get_den().get_mpz_t());
    const Q rhs = f.p * denominator, modulus = f.h * denominator;
    rows.insert(
      (coefficient(denominator) * forms[i] %= coefficient(rhs.get_num())) /
      coefficient(modulus.get_num()));
  }
  return rows;
}

/*!
  @verifies PPL-SPEC-001305
*/
inline Grid_Generator_System
generators(const Product& a, bool coupled, bool redundant = false) {
  if (empty(a)) {
    const Grid empty_grid(2, EMPTY);
    return empty_grid.grid_generators();
  }
  Grid_Generator_System gs;
  mpz_class d;
  const auto p = inverse(a[0].p, a[1].p, coupled);
  const auto origin = numerators(p, d);
  gs.insert(grid_point(origin, coefficient(d)));
  for (unsigned i = 0; i < 2; ++i) {
    if (a[i].kind == 'P') {
      continue;
    }
    const Q step = a[i].kind == 'Z' ? a[i].h : Q(1);
    auto v = inverse(i == 0 ? step : Q(0), i == 1 ? step : Q(0), coupled);
    const auto e = numerators(v, d);
    if (a[i].kind == 'R') {
      gs.insert(grid_line(e));
    } else {
      gs.insert(parameter(e, coefficient(d)));
      if (redundant) {
        gs.insert(parameter(2 * e, coefficient(d)));
      }
    }
    if (redundant) {
      v[0] += p[0];
      v[1] += p[1];
      const auto q = numerators(v, d);
      gs.insert(grid_point(q, coefficient(d)));
    }
  }
  return gs;
}

/*!
  \brief Converts an independently specified product coset to congruences and
    the corresponding test grid.
  \param a First exact reference factor, coordinate or vector.
  \param coupled Whether to exercise the coupled equality-projection case.
  \param history Whether to exercise the repeated-call history.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001245
*/
inline Grid
value(const Product& a, bool coupled, unsigned history) {
  Grid result = history < 2 ? Grid(congruences(a, coupled))
                           : Grid(generators(a, coupled, history == 4));
  if (history == 1) {
    result.minimized_congruences();
  }
  if (history == 3) {
    result.minimized_grid_generators();
  }
  if (history == 5) {
    std::ostringstream out;
    result.ascii_dump(out);
    std::istringstream in(out.str());
    Grid loaded(0, EMPTY);
    if (!loaded.ascii_load(in)) {
      throw std::logic_error("Grid reload failed.");
    }
    result = loaded;
  }
  return result;
}
} // namespace Grid_Relation_Oracle
#endif // !defined(PPL_gridrelationoracle_hh)
