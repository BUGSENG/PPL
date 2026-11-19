/* Independent box closure, time-cone and integer-hull models.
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

#ifndef PPL_TEST_BOX_NORMALIZATION_ORACLE_HH
#define PPL_TEST_BOX_NORMALIZATION_ORACLE_HH 1

#include "boxqueryoracle.hh"

namespace Box_Normalization_Oracle {

using namespace Box_Query_Oracle;

/*!
  \brief Compute independent exact box normalization and progression models.
  \param p Reference point, product or borrowed storage address.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001038
*/
inline Product
closure(Product p) {
  if (empty(p)) {
    p.forced_empty = true;
    return p;
  }
  for (Axis& a : p.axes) {
    a.lower_open = false;
    a.upper_open = false;
  }
  return p;
}

/*!
  \brief Compute independent exact box normalization and progression models.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001039
*/
inline Axis
hull(Axis a, const Axis& b) {
  if (empty(a)) {
    return b;
  }
  if (empty(b)) {
    return a;
  }
  if (b.lower_infinite) {
    a.lower_infinite = true;
  } else if (!a.lower_infinite) {
    if (b.lower < a.lower) {
      a.lower = b.lower;
      a.lower_open = b.lower_open;
    } else if (b.lower == a.lower) {
      a.lower_open &= b.lower_open;
    }
  }
  if (b.upper_infinite) {
    a.upper_infinite = true;
  } else if (!a.upper_infinite) {
    if (b.upper > a.upper) {
      a.upper = b.upper;
      a.upper_open = b.upper_open;
    } else if (b.upper == a.upper) {
      a.upper_open &= b.upper_open;
    }
  }
  return a;
}

/*!
  \brief Compute independent exact box normalization and progression models.
  \param states Independent state intervals for the progression model.
  \param rates Independent rate intervals for nonnegative-time progression.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001039
*/
inline Product
progression(const Product& states, const Product& rates) {
  const std::size_t n = states.axes.size();
  Product result{std::vector<Axis>(n), empty(states) || empty(rates)};
  if (result.forced_empty) {
    return result;
  }
  // Positive time: displacement v = t*y; homogenize rate constraints at t>0.
  // Coordinates are entry state u, displacement v, time t and one result z.
  const std::size_t t = 2 * n, z = t + 1, width = z + 1;
  std::vector<Halfspace> base;
  Halfspace time{std::vector<mpq_class>(width), 0, true};
  time.a[t] = -1;
  base.push_back(time);
  for (std::size_t i = 0; i < n; ++i) {
    for (bool upper : {false, true}) {
      const Axis &a = states.axes[i], &b = rates.axes[i];
      if (upper ? !a.upper_infinite : !a.lower_infinite) {
        Halfspace h{std::vector<mpq_class>(width), upper ? a.upper : -a.lower,
                    upper ? a.upper_open : a.lower_open};
        h.a[i] = upper ? 1 : -1;
        base.push_back(h);
      }
      if (upper ? !b.upper_infinite : !b.lower_infinite) {
        Halfspace h{std::vector<mpq_class>(width), 0,
                    upper ? b.upper_open : b.lower_open};
        h.a[n + i] = upper ? 1 : -1;
        h.a[t] = upper ? -b.upper : b.lower;
        base.push_back(h);
      }
    }
  }
  for (std::size_t target = 0; target < n; ++target) {
    std::vector<Halfspace> hs = base;
    Halfspace equality{std::vector<mpq_class>(width), 0, false};
    equality.a[z] = 1;
    equality.a[target] = -1;
    equality.a[n + target] = -1;
    hs.push_back(equality);
    for (mpq_class& a : equality.a) {
      a = -a;
    }
    hs.push_back(equality);
    for (std::size_t i = 0; i <= t; ++i) {
      hs = eliminate(hs, i);
    }
    Axis positive;
    for (const Halfspace& h : hs) {
      if (impossible(h)) {
        positive = bounded(1, 0);
        break;
      }
      if (h.a[z] == 0) {
        continue;
      }
      Axis bound;
      const mpq_class q = h.b / h.a[z];
      if (h.a[z] > 0) {
        bound.upper_infinite = false;
        bound.upper = q;
        bound.upper_open = h.strict;
      } else {
        bound.lower_infinite = false;
        bound.lower = q;
        bound.lower_open = h.strict;
      }
      positive = intersect(positive, bound);
    }
    result.axes[target] = hull(states.axes[target], positive);
  }
  return result;
}

/*!
  \brief Compute independent exact box normalization and progression models.
  \param p Reference point, product or borrowed storage address.
  \param mask Selected coordinate or bit-position mask.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001040
*/
inline Product
lattice_hull(Product p, unsigned mask) {
  if (empty(p)) {
    p.forced_empty = true;
    return p;
  }
  for (unsigned i = 0; i < p.axes.size(); ++i) {
    if (mask & (1U << i)) {
      // Every finite corpus bound lies inside [-3,3], so this window
      // includes all finite extremal integer candidates and points on both
      // tails.
      const Axis entry = p.axes[i];
      bool found = false;
      int first = 0, last = 0;
      for (int k = -8; k <= 8; ++k) {
        if (member(Product{{entry}, false}, {mpq_class(k)})) {
          if (!found) {
            first = k;
          }
          last = k;
          found = true;
        }
      }
      if (!found) {
        p.forced_empty = true;
        return p;
      }
      Axis& a = p.axes[i];
      if (!a.lower_infinite) {
        a.lower = first;
        a.lower_open = false;
      }
      if (!a.upper_infinite) {
        a.upper = last;
        a.upper_open = false;
      }
    }
  }
  return p;
}

/*!
  \brief Compute independent exact box normalization and progression models.
  \param n Independent integer input or reference-case size.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001038
  @verifies PPL-SPEC-001039
  @verifies PPL-SPEC-001040
*/
inline std::vector<Product>
normalization_models(unsigned n) {
  std::vector<Product> result = query_models(n);
  if (n) {
    for (const Axis& a : std::vector<Axis>{
           bounded(q(1, 3), q(2, 3)), bounded(-1, 1, true, true),
           bounded(0, 1, true, true),
           bounded(q(-7, 3), q(-2, 3), true, false),
           bounded(0, 0, true, false), ray(0, true, true),
           ray(0, false, true), bounded(0, 0)}) {
      Product p{std::vector<Axis>(n, bounded(q(-3, 2), q(5, 2))), false};
      p.axes[n - 1] = a;
      result.push_back(p);
    }
  }
  return result;
}
} // namespace Box_Normalization_Oracle
#endif // !defined(PPL_TEST_BOX_NORMALIZATION_ORACLE_HH)
