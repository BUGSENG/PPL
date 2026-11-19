/* Test Pointset_Powerset<Grid>.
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

#include "ppl_test.hh"
#include <utility>

#if defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS) \
    && PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Partitions the grid \p qq according to the congruence \p c.
/*! \relates Parma_Polyhedra_Library::Pointset_Powerset
  On exit, the intersection of \p qq and congruence \p c is stored
  in \p qq, whereas the intersection of \p qq with the negation of \p c
  is added, as a set of new disjuncts, to the powerset \p r.
*/
#endif // PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/* @verifies PPL-SPEC-001430 */
static void
partition_aux(const Congruence& c,
              Grid& qq,
              Pointset_Powerset<Grid>& r) {
  const Coefficient& c_modulus = c.modulus();
  const Coefficient& c_inhomogeneous_term = c.inhomogeneous_term();
  Linear_Expression le(c.expression());
  le -= c_inhomogeneous_term;
  PPL_DIRTY_TEMP_COEFFICIENT(n);
  rem_assign(n, c_inhomogeneous_term, c_modulus);
  PPL_DIRTY_TEMP_COEFFICIENT(i);
  for (i = c_modulus; i-- > 0; )
    if (i != n) {
      Grid qqq(qq);
      qqq.add_congruence((le+i %= 0) / c_modulus);
      if (qqq.is_empty())
        r.add_disjunct(qqq);
    }
  qq.add_congruence(c);
}

/*! \relates Pointset_Powerset */
/* @verifies PPL-SPEC-001430 */
static std::pair<Grid, Pointset_Powerset<Grid> >
partition(const Grid& p, const Grid& q) {
  Pointset_Powerset<Grid> r(p.space_dimension(), EMPTY);
  Grid qq = q;
  const Congruence_System& pcs = p.congruences();
  for (const auto& congruence : std::as_const(pcs))
    partition_aux(congruence, qq, r);
  return std::pair<Grid, Pointset_Powerset<Grid> >(qq, r);
}

/*!
  \brief Check display partition of integer grid by shifted periodic subgrid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001430
*/
static bool
display_partition_of_integer_grid_by_shifted_periodic_subgrid() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(x %= 0);

  using namespace IO_Operators;
  nout << "p = " << p << endl;

  Grid q(2);
  q.add_congruence((x %= 4) / 9);

  nout << "q = " << q << endl;

  std::pair<Grid, Pointset_Powerset<Grid> >
    result = partition(p, q);

  nout << "*** q partition ***" << endl;
  nout << "  +++ p inters q +++" << endl << "  " << result.first << endl;
  nout << "  +++    rest    +++" << endl << "  " << result.second << endl;

  result = partition(q, p);

  nout << "*** p partition ***" << endl;
  nout << "  +++ q inters p +++" << endl << "  " << result.first << endl;
  nout << "  +++    rest    +++" << endl << "  " << result.second << endl;

  return true;
}

BEGIN_MAIN
  DO_TEST(display_partition_of_integer_grid_by_shifted_periodic_subgrid);
END_MAIN
