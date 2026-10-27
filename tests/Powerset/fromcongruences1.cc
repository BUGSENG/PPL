/* Test Pointset_Powerset<PH>::
          Pointset_Powerset(Congruence_System).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

/*!
 * @verifies PPL-SPEC-001394
 */
bool
empty_congruence_system_constructs_zero_dimensional_universe() {
  Congruence_System cs;
  Pointset_Powerset<C_Polyhedron> ps(cs);

  bool ok = (ps.OK() && ps.is_universe() && ps.space_dimension() == 0);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001394
 */
bool
equality_congruences_construct_singleton_disjunct() {
  Variable A(0);
  Variable B(1);

  Congruence_System cs;
  cs.insert((A %= -1) / 0);
  cs.insert((B %= 1) / 0);
  Pointset_Powerset<C_Polyhedron> ps(cs);

  bool ok = (ps.OK() && !ps.is_universe() && ps.space_dimension() == 2);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001394
 */
bool
inconsistent_equality_congruences_construct_empty_union() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cs;
  cs.insert((A %= -1) / 0);
  cs.insert((B %= 1)/ 0);
  cs.insert((C %= 2) / 0);
  cs.insert((C %= 1) / 0);
  Pointset_Powerset<C_Polyhedron> ps(cs);

  bool ok = (ps.OK() && ps.is_empty() && ps.space_dimension() == 3);

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_congruence_system_constructs_zero_dimensional_universe);
  DO_TEST(equality_congruences_construct_singleton_disjunct);
  DO_TEST(inconsistent_equality_congruences_construct_empty_union);
END_MAIN
