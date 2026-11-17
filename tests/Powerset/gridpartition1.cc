/* Compound-domain mathematical value controls.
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

namespace {

/*!
  @verifies PPL-SPEC-001403
  @verifies PPL-SPEC-001411
  @verifies PPL-SPEC-001430
*/
const Variable x(0);

/*!
  @verifies PPL-SPEC-001430
*/
bool
member(const Grid& g, const Generator& p) {
  return g.relation_with(p).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001430
*/
bool
member(const Pointset_Powerset<Grid>& s, const Generator& p) {
  for (auto& element : s) {
    if (member(element.pointset(), p)) {
      return true;
    }
  }
  return false;
}

/*! Rational coset differences retain every residue and pairwise disjointness.
 * @verifies PPL-SPEC-001430
 */
bool
rational_residues() {
  unsigned cases = 0, bad = 0;
  for (int ps = 1; ps <= 3; ++ps) {
    for (int qs = 1; qs <= 3; ++qs) {
      for (int pm = 1; pm <= 4; ++pm) {
        for (int qm = 1; qm <= 4; ++qm) {
          for (int pv = -1; pv <= 1; ++pv) {
            for (int qv = -1; qv <= 1; ++qv) {
              Grid p(1), q(1);
              p.add_congruence((ps* x %= pv) / pm);
              q.add_congruence((qs* x %= qv) / qm);
              bool finite;
              auto part = approximate_partition(p, q, finite);
              bool ok = finite;
              for (int n = -24; n <= 24; ++n) {
                Generator a = point(n * x, 6);
                bool in_p = (ps * n - 6 * pv) % (6 * pm) == 0;
                bool in_q = (qs * n - 6 * qv) % (6 * qm) == 0;
                ok &= member(part.first, a) == (in_p && in_q);
                ok &= member(part.second, a) == (!in_p && in_q);
              }
              for (auto i = part.second.begin(); i != part.second.end();
                   ++i) {
                if (!i->pointset().is_disjoint_from(p)) {
                  ok = false;
                }
                auto j = i;
                for (++j; j != part.second.end(); ++j) {
                  if (!i->pointset().is_disjoint_from(j->pointset())) {
                    ok = false;
                  }
                }
              }
              ++cases;
              if (!ok) {
                ++bad;
              }
            }
          }
        }
      }
    }
  }
  nout << cases << " " << bad << "\n";
  return bad == 0;
}

/*! Difference and union coverage preserve odd half-integers.
 * @verifies PPL-SPEC-001411
 * @verifies PPL-SPEC-001403
 */
bool
half_integer_difference() {
  Grid integers(1), halves(1), odd_halves(1);
  integers.add_congruence((x %= 0) / 1);
  halves.add_congruence((2 * x %= 0) / 1);
  odd_halves.add_congruence((2 * x %= 1) / 2);
  Pointset_Powerset<Grid> whole(halves), removed(integers), residue(whole);
  residue.difference_assign(removed);
  if (!residue.geometrically_equals(Pointset_Powerset<Grid>(odd_halves)) ||
      removed.geometrically_covers(whole)) {
    return false;
  }
  removed.add_disjunct(odd_halves);
  removed.add_disjunct(Grid(1, EMPTY));
  return removed.geometrically_equals(whole);
}

} // namespace

BEGIN_MAIN
DO_TEST(rational_residues);
DO_TEST(half_integer_difference);
END_MAIN
