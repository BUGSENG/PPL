/* Independent endpoint-tuple norms for Box distance operations.
   Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#ifndef PPL_TEST_BOX_DISTANCE_ORACLE_HH
#define PPL_TEST_BOX_DISTANCE_ORACLE_HH 1

#include "boxqueryoracle.hh"

namespace Box_Distance_Oracle {

using namespace Box_Query_Oracle;

/*!
  \brief Compute independent exact endpoint-distance norm expectations.
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
struct Norms {
  bool compatible = true, infinite = false;
  mpq_class sum = 0, squares = 0, maximum = 0;
};

/*!
  \brief Compute independent exact endpoint-distance norm expectations.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
inline Norms
norms(const Product& x, const Product& y) {
  Norms r;
  if (x.axes.size() != y.axes.size()) {
    r.compatible = false;
    return r;
  }
  const bool xe = empty(x), ye = empty(y);
  if (xe || ye) {
    r.infinite = xe != ye;
    return r;
  }
  std::vector<mpq_class> differences;
  for (std::size_t i = 0; i < x.axes.size(); ++i) {
    const Axis &a = x.axes[i], &b = y.axes[i];
    const bool ai[] = {a.lower_infinite, a.upper_infinite};
    const bool bi[] = {b.lower_infinite, b.upper_infinite};
    const mpq_class av[] = {a.lower, a.upper}, bv[] = {b.lower, b.upper};
    for (unsigned side = 0; side != 2; ++side) {
      if (ai[side] != bi[side]) {
        r.infinite = true;
        return r;
      }
      if (!ai[side]) {
        mpq_class delta = av[side] - bv[side];
        if (delta < 0) {
          delta = -delta;
        }
        differences.push_back(delta);
      }
    }
  }
  for (const mpq_class& d : differences) {
    r.sum += d;
    r.squares += d * d;
    if (d > r.maximum) {
      r.maximum = d;
    }
  }
  return r;
}

/*!
  \brief Compute independent exact endpoint-distance norm expectations.
  \param value Input value inspected or supplied by this control.
  \param r Numerical result code being inspected.
  \param metric Selected endpoint norm or distance operation.
  \param upward Select the upward rather than downward reference bound.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
inline bool
bound(const mpq_class& value, const Norms& r, unsigned metric, bool upward) {
  if (metric == 1) {
    return upward ? (value >= 0 && value * value >= r.squares)
                  : (value <= 0 || value * value <= r.squares);
  }
  const mpq_class exact = metric == 0 ? r.sum : r.maximum;
  return upward ? value >= exact : value <= exact;
}

/*!
  \brief Compute independent exact endpoint-distance norm expectations.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \param r Numerical result code being inspected.
  \param metric Selected endpoint norm or distance operation.
  \param dir Rounding request passed to the numerical operation.
  \param exact_linear Independent exact affine relation used by the oracle.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
template <typename T>
bool
result_bound(const Checked_Number<T, Extended_Number_Policy>& value,
             const Norms& r, unsigned metric, Rounding_Dir dir,
             bool exact_linear = false) {
  if (r.infinite) {
    return is_plus_infinity(value);
  }
  if (is_not_a_number(value) || is_plus_infinity(value) ||
      is_minus_infinity(value)) {
    return false;
  }
  mpq_class observed;
  assign_r(observed, value, ROUND_NOT_NEEDED);
  if (exact_linear && metric != 1) {
    return observed == (metric == 0 ? r.sum : r.maximum);
  }
  return bound(observed, r, metric, round_up(dir));
}

/*!
  \brief Compute independent exact endpoint-distance norm expectations.
  \param n Independent integer input or reference-case size.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
inline std::vector<Product>
distance_models(unsigned n) {
  std::vector<Product> result = models(n);
  if (n) {
    Product p{std::vector<Axis>(n), false};
    for (unsigned i = 0; i < n; ++i) {
      p.axes[i] =
        bounded(q(int(i) - 2, 3), q(int(i) + 3, 2), i % 2 != 0, i % 2 == 0);
    }
    result.push_back(p);
    for (unsigned i = 0; i < n; ++i) {
      p.axes[i] = bounded(int(i), int(i));
    }
    result.push_back(p);
    for (unsigned i = 0; i < n; ++i) {
      p.axes[i] = bounded(int(i) + 1, int(i) + 1);
    }
    result.push_back(p);
    p.axes.back() = ray(-1, false, false);
    result.push_back(p);
  }
  return result;
}
} // namespace Box_Distance_Oracle
#endif // !defined(PPL_TEST_BOX_DISTANCE_ORACLE_HH)
