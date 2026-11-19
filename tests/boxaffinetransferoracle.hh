/* Independent old/new-coordinate relations for Box affine transfers.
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

#ifndef PPL_TEST_BOX_AFFINE_ORACLE_HH
#define PPL_TEST_BOX_AFFINE_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "boxrefinementoracle.hh"
#include <array>
#include <iostream>

namespace Box_Affine_Oracle {

using namespace Box_Refinement_Oracle;

/*!
  \brief Build exact affine relation and projection oracles for box
    transfers.
  \param r Numerical result code being inspected.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline Relation_Symbol
reverse(Relation_Symbol r) {
  return r == LESS_THAN          ? GREATER_THAN
         : r == LESS_OR_EQUAL    ? GREATER_OR_EQUAL
         : r == GREATER_THAN     ? LESS_THAN
         : r == GREATER_OR_EQUAL ? LESS_OR_EQUAL
                                 : r;
}

/*!
  \brief Build exact affine relation and projection oracles for box
    transfers.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \param rel Independently specified relation token.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline Linear
compare(std::vector<int> a, int b, Relation_Symbol rel) {
  const bool negate = rel == LESS_THAN || rel == LESS_OR_EQUAL;
  if (negate) {
    for (int& x : a) {
      x = -x;
    }
    b = -b;
  }
  return {a, b,
          rel == EQUAL                              ? 0U
          : rel == GREATER_THAN || rel == LESS_THAN ? 2U
                                                    : 1U};
}

/*!
  \brief Build exact affine relation and projection oracles for box
    transfers.
  \param n Independent integer input or reference-case size.
  \param k Selected exact reference-case index.
  \param e Expression, element or boundary descriptor used by this control.
  \param denominator Source divisor in the independent quotient comparison.
  \param rel Independently specified relation token.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline Linear
variable_relation(unsigned n, unsigned k, const Linear& e, int denominator,
                  Relation_Symbol rel) {
  std::vector<int> a(2 * n);
  a[n + k] = denominator;
  for (unsigned j = 0; j < n; ++j) {
    a[j] -= e.a[j];
  }
  return compare(a, -e.b, denominator < 0 ? reverse(rel) : rel);
}

/*!
  \brief Build exact affine relation and projection oracles for box
    transfers.
  \param n Independent integer input or reference-case size.
  \param changed Expected changed coefficient or coordinate.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline std::vector<Linear>
frame(unsigned n, const std::vector<bool>& changed) {
  std::vector<Linear> result;
  for (unsigned j = 0; j < n; ++j) {
    if (!changed[j]) {
      std::vector<int> a(2 * n);
      a[j] = -1;
      a[n + j] = 1;
      result.push_back({a, 0, 0});
    }
  }
  return result;
}

/*!
  \brief Build exact affine relation and projection oracles for box
    transfers.
  \param entry Original independently retained value or allocation record.
  \param relation Independently expected ordering relation.
  \param backward Whether to traverse the selected range in reverse.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline Product
project(const Product& entry, const std::vector<Linear>& relation,
        bool backward) {
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(entry.axes.size());
  Product joined{std::vector<Axis>(2 * n), empty(entry)};
  for (unsigned j = 0; j < n; ++j) {
    joined.axes[(backward ? n : 0) + j] = entry.axes[j];
  }
  const Product full = exact_hull(joined, relation);
  Product out{std::vector<Axis>(n), full.forced_empty};
  for (unsigned j = 0; j < n; ++j) {
    out.axes[j] = full.axes[(backward ? 0 : n) + j];
  }
  return out;
}

/*!
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
*/
inline Product
single(const Product& entry, unsigned k, const Linear& e, int d,
       Relation_Symbol rel, bool backward) {
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(entry.axes.size());
  std::vector<bool> changed(n);
  changed[k] = true;
  auto hs = frame(n, changed);
  hs.push_back(variable_relation(n, k, e, d, rel));
  return project(entry, hs, backward);
}

/*!
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline Product
bounded_image(const Product& entry, unsigned k, const Linear& lower,
              const Linear& upper, int d, bool backward) {
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(entry.axes.size());
  std::vector<bool> changed(n);
  changed[k] = true;
  auto hs = frame(n, changed);
  hs.push_back(variable_relation(n, k, lower, d, GREATER_OR_EQUAL));
  hs.push_back(variable_relation(n, k, upper, d, LESS_OR_EQUAL));
  return project(entry, hs, backward);
}

/*!
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
*/
inline Product
multiple(const Product& entry, const Linear& left, Relation_Symbol rel,
         const Linear& right, bool backward) {
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(entry.axes.size());
  std::vector<bool> changed(n);
  std::vector<int> a(2 * n);
  for (unsigned j = 0; j < n; ++j) {
    changed[j] = left.a[j] != 0;
    a[j] = -right.a[j];
    a[n + j] = left.a[j];
  }
  auto hs = frame(n, changed);
  hs.push_back(compare(a, left.b - right.b, rel));
  return project(entry, hs, backward);
}

/*!
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline std::vector<Linear>
expressions(unsigned n) {
  std::vector<Linear> out;
  for (int b : {-2, 0, 3}) {
    out.push_back({std::vector<int>(n), b, 0});
  }
  if (n) {
    for (int coefficient : {-2, -1, 1, 3}) {
      Linear e{std::vector<int>(n), 1, 0};
      e.a[0] = coefficient;
      out.push_back(e);
    }
  }
  if (n > 1) {
    out.push_back({{0, -2}, 1, 0});
    out.push_back({{2, -3}, -1, 0});
    out.push_back({{-1, 2}, 3, 0});
  }
  return out;
}

/*!
  \brief Build exact affine relation and projection oracles for box
    transfers.
  \param p Reference point, product or borrowed storage address.
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
inline void
print(const Product& p) {
  std::cerr << (empty(p) ? "EMPTY " : "PRODUCT ");
  for (const auto& a : p.axes) {
    std::cerr << (a.lower_open ? '(' : '[');
    if (a.lower_infinite) {
      std::cerr << "-inf";
    } else {
      std::cerr << a.lower;
    }
    std::cerr << ",";
    if (a.upper_infinite) {
      std::cerr << "+inf";
    } else {
      std::cerr << a.upper;
    }
    std::cerr << (a.upper_open ? ')' : ']');
  }
  std::cerr << "\n";
}
} // namespace Box_Affine_Oracle
#endif // !defined(PPL_TEST_BOX_AFFINE_ORACLE_HH)
