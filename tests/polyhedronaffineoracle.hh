/* Independent rational elimination for polyhedral affine contracts.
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

#ifndef PPL_TEST_POLYHEDRON_AFFINE_ORACLE_HH
#define PPL_TEST_POLYHEDRON_AFFINE_ORACLE_HH 1

#include "boxaffinetransferoracle.hh"
#include "bdshapeconversionoracle.hh"

namespace Polyhedron_Affine_Oracle {

using namespace Box_Affine_Oracle;

/* @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
inline Coefficient
coefficient(const mpz_class& n) {
  Coefficient result;
  assign_r(result, n, ROUND_NOT_NEEDED);
  return result;
}

/* @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
inline Constraint
halfspace(const Halfspace& h, unsigned n, unsigned offset) {
  mpz_class scale = h.b.get_den();
  for (const auto& a : h.a) {
    mpz_lcm(scale.get_mpz_t(), scale.get_mpz_t(), a.get_den_mpz_t());
  }
  const mpq_class b = h.b * scale;
  Linear_Expression e(coefficient(b.get_num()));
  e.set_space_dimension(n);
  for (unsigned j = 0; j < n; ++j) {
    const mpq_class a = -h.a[offset + j] * scale;
    e.set_coefficient(Variable(j), coefficient(a.get_num()));
  }
  return h.strict ? e > 0 : e >= 0;
}

/* @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
inline std::vector<Halfspace>
bounds(const Product& p, unsigned full, unsigned offset) {
  std::vector<Halfspace> hs;
  for (unsigned j = 0; j < p.axes.size(); ++j) {
    const Axis& a = p.axes[j];
    if (!a.lower_infinite) {
      Halfspace h{std::vector<mpq_class>(full), -a.lower, a.lower_open};
      h.a[offset + j] = -1;
      hs.push_back(h);
    }
    if (!a.upper_infinite) {
      Halfspace h{std::vector<mpq_class>(full), a.upper, a.upper_open};
      h.a[offset + j] = 1;
      hs.push_back(h);
    }
  }
  return hs;
}

/* @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
inline bool
closed(const Product& p) {
  for (const Axis& a : p.axes) {
    if ((!a.lower_infinite && a.lower_open) ||
        (!a.upper_infinite && a.upper_open)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
template <class P>
P
value(const Product& p, unsigned history = 0) {
  const unsigned n = unsigned(p.axes.size());
  P result(n, empty(p) ? EMPTY : UNIVERSE);
  if (!empty(p)) {
    for (const auto& h : bounds(p, n, 0)) {
      result.add_constraint(halfspace(h, n, 0));
    }
  }
  if (history == 1) {
    result.minimized_constraints();
    result.minimized_generators();
  }
  if (history == 2) {
    result = P(result.generators());
  }
  return result;
}

// Keep the projection and comparison in GMP rationals. Reconstructing a PPL
// polyhedron as the expected value makes its generator conversions part of
// the oracle, with the same bounded Coefficient arithmetic as the SUT.
/* @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
inline std::vector<Halfspace>
project_halfspaces(const Product& p, const std::vector<Linear>& relation,
                   bool backward) {
  const unsigned n = unsigned(p.axes.size());
  if (empty(p)) {
    return {{std::vector<mpq_class>(n), -1, false}};
  }
  std::vector<Halfspace> hs = bounds(p, 2 * n, backward ? n : 0);
  for (const auto& c : relation) {
    Halfspace h{std::vector<mpq_class>(2 * n), mpq_class(c.b),
                c.relation == 2};
    for (unsigned j = 0; j < 2 * n; ++j) {
      h.a[j] = -c.a[j];
    }
    hs.push_back(h);
    if (c.relation == 0) {
      for (auto& a : h.a) {
        a = -a;
      }
      h.b = -h.b;
      hs.push_back(h);
    }
  }
  for (unsigned j = 0; j < n; ++j) {
    hs = eliminate(hs, backward ? n + j : j);
  }
  std::vector<Halfspace> result;
  for (const auto& h : hs) {
    Halfspace row{std::vector<mpq_class>(n), h.b, h.strict};
    for (unsigned j = 0; j < n; ++j) {
      row.a[j] = h.a[(backward ? 0 : n) + j];
    }
    result.push_back(row);
  }
  return BD_Shape_Conversion_Oracle::parallel_tighten(result);
}

/* @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
template <class P>
bool
matches(const P& actual, unsigned n,
        const std::vector<Halfspace>& expected) {
  if (actual.space_dimension() != n) {
    return false;
  }
  const auto rows = BD_Shape_Conversion_Oracle::observe(actual.constraints());
  return BD_Shape_Conversion_Oracle::subset(n, rows, expected)
    && BD_Shape_Conversion_Oracle::subset(n, expected, rows);
}

/* @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
inline std::vector<Linear>
compact_expressions(unsigned n) {
  const auto all = expressions(n);
  std::vector<Linear> out;
  for (unsigned i : {0U, 1U, 3U, unsigned(all.size() - 1)}) {
    out.push_back(all[i]);
  }
  return out;
}
} // namespace Polyhedron_Affine_Oracle
#endif // !defined(PPL_TEST_POLYHEDRON_AFFINE_ORACLE_HH)
