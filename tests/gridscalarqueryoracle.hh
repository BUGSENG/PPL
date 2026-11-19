/* Affine scalar-query checks for rational grids.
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

#ifndef PPL_gridscalarqueryoracle_hh
#define PPL_gridscalarqueryoracle_hh 1

#include "gridvalueoracle.hh"

namespace Grid_Scalar_Query_Oracle {

namespace V = Grid_Value_Oracle;
using V::Q;

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
struct Image {
  bool empty, continuous;
  Q origin, period;
};

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
inline Q
rational_gcd(const std::vector<Q>& values) {
  mpz_class denominator = 1, numerator = 0;
  for (const Q& q : values) {
    mpz_lcm(denominator.get_mpz_t(), denominator.get_mpz_t(),
            q.get_den_mpz_t());
  }
  for (const Q& q : values) {
    mpz_class scaled = q.get_num() * (denominator / q.get_den());
    mpz_gcd(numerator.get_mpz_t(), numerator.get_mpz_t(), scaled.get_mpz_t());
  }
  Q result(numerator, denominator);
  result.canonicalize();
  return result;
}

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
inline Image
image(const V::Model& model, const std::vector<int>& a, int constant) {
  Image result{model.empty, false, Q(constant), 0};
  if (model.empty) {
    return result;
  }
  V::Vector origin;
  for (const auto& g : model.generators) {
    if (g.kind == 'P') {
      for (int c : g.a) {
        origin.push_back(V::fraction(c, g.divisor));
      }
      break;
    }
  }
  result.origin += V::dot(a, origin);
  std::vector<Q> steps;
  for (const auto& g : model.generators) {
    V::Vector vector;
    for (unsigned i = 0; i < model.n; ++i) {
      vector.push_back(V::fraction(g.a[i], g.divisor) -
                       (g.kind == 'P' ? origin[i] : Q(0)));
    }
    const Q step = V::dot(a, vector);
    if (g.kind == 'L') {
      if (step != 0) {
        result.continuous = true;
      }
    } else {
      steps.push_back(step);
    }
  }
  result.period = rational_gcd(steps);
  return result;
}

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
inline std::vector<std::vector<int>>
objectives(unsigned n) {
  std::vector<std::vector<int>> result{std::vector<int>(n, 0),
                                       std::vector<int>(n, 1)};
  for (unsigned i = 0; i < n; ++i) {
    std::vector<int> v(n);
    v[i] = 1;
    result.push_back(v);
    v[i] = -3;
    result.push_back(v);
  }
  std::vector<int> difference(n);
  for (unsigned i = 0; i < n; ++i) {
    difference[i] = (i % 2) ? -2 : 2;
  }
  result.push_back(difference);
  return result;
}

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
inline bool
fraction(const Coefficient& n, const Coefficient& d, Q& result) {
  const Q a = V::rational(n), b = V::rational(d);
  if (b <= 0) {
    return false;
  }
  result = a / b;
  result.canonicalize();
  return result.get_num() == a && result.get_den() == b;
}

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
inline bool
frequency(const Image& image, const Coefficient& n, const Coefficient& d,
          const Coefficient& vn, const Coefficient& vd) {
  Q period, value;
  if (!fraction(n, d, period) || !fraction(vn, vd, value) ||
      period != image.period) {
    return false;
  }
  if (period == 0) {
    return value == image.origin;
  }
  Q quotient = (value - image.origin) / period;
  quotient.canonicalize();
  const Q magnitude = value < 0 ? Q(-value) : value;
  return quotient.get_den() == 1 && 2 * magnitude <= period;
}

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
inline bool
witness(const V::Model& model, const std::vector<int>& a, int constant,
        const Generator& p, const Q& extremum) {
  if (!p.is_point() || p.space_dimension() > model.n) {
    return false;
  }
  V::Vector v(model.n);
  for (unsigned i = 0; i < p.space_dimension(); ++i) {
    v[i] = V::rational(p.coefficient(Variable(i))) / V::rational(p.divisor());
  }
  return V::satisfies(model, v) && V::dot(a, v) + constant == extremum;
}
} // namespace Grid_Scalar_Query_Oracle
#endif // !defined(PPL_gridscalarqueryoracle_hh)
