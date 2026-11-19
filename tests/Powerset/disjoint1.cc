/* Test Pointset_Powerset<PH>::is_disjoint_from().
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

namespace {

// Powerset of C polyhedra: is_disjoint_from().
/*!
  \brief Check powerset disjointness against literal empty, universal or
    endpoint-contact sets.
  \return True exactly when the specified predicate holds.
  @verifies PPL-SPEC-001402
*/
bool
zero_dimensional_disjointness_is_symmetric() {
  Pointset_Powerset<C_Polyhedron> ps1(0, EMPTY);

  Pointset_Powerset<C_Polyhedron> ps2(0, EMPTY);
  bool b = ps1.is_disjoint_from(ps2);
  bool c = ps2.is_disjoint_from(ps1);

  ps1.add_disjunct(C_Polyhedron(0));
  bool b1 = ps1.is_disjoint_from(ps2);
  bool c1 = ps2.is_disjoint_from(ps1);

  ps2.add_disjunct(C_Polyhedron(0));
  bool b2 = !ps1.is_disjoint_from(ps2);
  bool c2 = !ps2.is_disjoint_from(ps1);

  return b && c && b1 && c1 && b2 && c2;
}

// Powerset of NNC polyhedra: is_disjoint_from().
/*!
  \brief Check powerset disjointness against literal empty, universal or
    endpoint-contact sets.
  \return True exactly when the specified predicate holds.
  @verifies PPL-SPEC-001402
*/
bool
nnc_disjunction_endpoint_contacts_control_disjointness() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<NNC_Polyhedron> ps1(1, EMPTY);

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x <= 1);
  ps1.add_disjunct(NNC_Polyhedron(cs));

  cs.clear();
  cs.insert(x == 2);
  ps1.add_disjunct(NNC_Polyhedron(cs));

  Pointset_Powerset<NNC_Polyhedron> ps2(1, EMPTY);

  cs.clear();
  cs.insert(x > 2);
  cs.insert(x <= 6);
  ps2.add_disjunct(NNC_Polyhedron(cs));

  bool b = ps1.is_disjoint_from(ps2);
  bool c = ps2.is_disjoint_from(ps1);

  cs.clear();
  cs.insert(x >= 2);
  ps2.add_disjunct(NNC_Polyhedron(cs));

  bool b1 = !ps1.is_disjoint_from(ps2);
  bool c1 = !ps2.is_disjoint_from(ps1);

  return b && c && b1 && c1;
}

// Powerset of C polyhedra: is_disjoint_from().
/*!
  \brief Check powerset disjointness against literal empty, universal or
    endpoint-contact sets.
  \return True exactly when the specified predicate holds.
  @verifies PPL-SPEC-001402
*/
bool
positive_dimensional_empty_and_universal_disjointness() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<C_Polyhedron> ps1(1, EMPTY);

  Pointset_Powerset<C_Polyhedron> ps2(1, EMPTY);
  bool b = ps1.is_disjoint_from(ps2);
  bool c = ps2.is_disjoint_from(ps1);

  ps1.add_disjunct(C_Polyhedron(1));

  bool b1 = ps1.is_disjoint_from(ps2);
  bool c1 = ps2.is_disjoint_from(ps1);

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  ps2.add_disjunct(C_Polyhedron(cs));

  bool b2 = !ps1.is_disjoint_from(ps2);
  bool c2 = !ps2.is_disjoint_from(ps1);

  return b && c && b1 && c1 && b2 && c2;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_disjointness_is_symmetric);
  DO_TEST(nnc_disjunction_endpoint_contacts_control_disjointness);
  DO_TEST(positive_dimensional_empty_and_universal_disjointness);
END_MAIN
