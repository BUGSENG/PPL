/* Removing space dimensions from a polyhedron.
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

#include "projection_test.hh"
using namespace projection_test;
namespace {
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001356
*/
bool one_sided_policy_limits_and_rejection() {
  const Variable x(0),y(1);
  Constraint_System small;small.set_space_dimension(4);small.insert(y>=0);
  rejected_unchanged(C_Polyhedron(small),Variables_Set(x));
  Constraint_System at_limit;at_limit.set_space_dimension(5);
  for(int i=0;i<63;++i)at_limit.insert(y>=-i);
  accepted_exact(C_Polyhedron(at_limit),Variables_Set(x));
  at_limit.insert(y>=-63);rejected_unchanged(C_Polyhedron(at_limit),Variables_Set(x));
  Constraint_System upper;upper.set_space_dimension(5);upper.insert(x<=y);
  accepted_exact(C_Polyhedron(upper),Variables_Set(x));
  Constraint_System both;both.set_space_dimension(5);both.insert(x>=0);both.insert(x<=1);
  rejected_unchanged(C_Polyhedron(both),Variables_Set(x));
  return true;
}
}
BEGIN_MAIN
DO_TEST(one_sided_policy_limits_and_rejection);
END_MAIN
