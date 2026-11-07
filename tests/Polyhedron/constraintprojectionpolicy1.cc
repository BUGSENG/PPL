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
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(both),Variables_Set(x));
#else
  rejected_unchanged(C_Polyhedron(both),Variables_Set(x));
#endif
  return true;
}
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001683
*/
bool equality_policy_pivots_and_independence() {
  const Variable x(0),y(1),z(2);
  for(int a:{-2,-1,1,2}) {
    Constraint_System cs;cs.set_space_dimension(5);cs.insert(x+a*z==1);cs.insert(z+y>=0);
#if PPL_COEFFICIENT_BITS == 0
    accepted_exact(C_Polyhedron(cs),Variables_Set(z));
#else
    rejected_unchanged(C_Polyhedron(cs),Variables_Set(z));
#endif
  }
  Constraint_System unit;unit.set_space_dimension(5);unit.insert(x+2*z==0);unit.insert(y-z==1);unit.insert(z>=0);
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(unit),Variables_Set(z));
#else
  rejected_unchanged(C_Polyhedron(unit),Variables_Set(z));
#endif
  Constraint_System coupled;coupled.set_space_dimension(5);coupled.insert(x-y==0);
  rejected_unchanged(C_Polyhedron(coupled),Variables_Set(x,y));
  Constraint_System independent;independent.set_space_dimension(5);independent.insert(x-z==0);independent.insert(y-Variable(3)==1);
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(independent),Variables_Set(x,y));
#else
  rejected_unchanged(C_Polyhedron(independent),Variables_Set(x,y));
#endif
  // Equality elimination can be followed by a selected absent or one-sided
  // coordinate; those coordinates still need compaction in the algebraic path.
  for(int side:{-1,0,1}) {
    Constraint_System mixed;mixed.set_space_dimension(5);mixed.insert(x-z==0);mixed.insert(z>=0);
    if(side)mixed.insert(side*y>=0);
#if PPL_COEFFICIENT_BITS == 0
    accepted_exact(C_Polyhedron(mixed),Variables_Set(x,y));
#else
    rejected_unchanged(C_Polyhedron(mixed),Variables_Set(x,y));
#endif
  }
  Constraint_System contradictory;contradictory.set_space_dimension(5);
  contradictory.insert(x==0);contradictory.insert(x==1);contradictory.insert(y-z==0);
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(contradictory),Variables_Set(x,y));
#else
  rejected_unchanged(C_Polyhedron(contradictory),Variables_Set(x,y));
#endif
  return true;
}
/*! @verifies PPL-SPEC-001679 */
bool pair_policy_limits_and_predicted_rows() {
  const Variable x(0),y(1),z(2);
  Constraint_System pairs;pairs.set_space_dimension(5);
  for(int i=0;i<4;++i){pairs.insert(x+i*y>=-i);pairs.insert(-x+i*z>=-i);}
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(pairs),Variables_Set(x));
#else
  rejected_unchanged(C_Polyhedron(pairs),Variables_Set(x));
#endif
  Constraint_System too_many;too_many.set_space_dimension(5);too_many.insert(x>=0);
  for(int i=0;i<17;++i)too_many.insert(-x+i*y>=-i);
  rejected_unchanged(C_Polyhedron(too_many),Variables_Set(x));
  auto at_limit=pairs;for(int i=0;i<47;++i)at_limit.insert(Variable(3)>=-i);
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(at_limit),Variables_Set(x));
#else
  rejected_unchanged(C_Polyhedron(at_limit),Variables_Set(x));
#endif
  at_limit.insert(Variable(3)>=-47);rejected_unchanged(C_Polyhedron(at_limit),Variables_Set(x));
  Constraint_System coupled;coupled.set_space_dimension(5);coupled.insert(x-y>=0);coupled.insert(-x+y>=-1);
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(coupled),Variables_Set(x,y));
#else
  rejected_unchanged(C_Polyhedron(coupled),Variables_Set(x,y));
#endif
  Constraint_System independent;independent.set_space_dimension(5);
  independent.insert(x-z>=0);independent.insert(-x+z>=-1);independent.insert(y>=0);independent.insert(y<=2);
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(independent),Variables_Set(x,y));
#else
  rejected_unchanged(C_Polyhedron(independent),Variables_Set(x,y));
#endif
  // Exercise every open/closed pairing directly against the production helper.
  for(unsigned mask=0;mask<4;++mask) {
    Constraint_System open;open.set_space_dimension(5);
    open.insert(mask&1?Constraint(x>2*y):Constraint(x>=2*y));
    open.insert(mask&2?Constraint(3*x<z):Constraint(3*x<=z));
#if PPL_COEFFICIENT_BITS == 0
    accepted_exact(NNC_Polyhedron(open),Variables_Set(x));
#else
    rejected_unchanged(NNC_Polyhedron(open),Variables_Set(x));
#endif
  }
  Constraint_System contradictory;contradictory.set_space_dimension(5);
  contradictory.insert(x>=1);contradictory.insert(x<=0);
  contradictory.insert(y>=0);contradictory.insert(y<=1);
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(C_Polyhedron(contradictory),Variables_Set(x,y));
#else
  rejected_unchanged(C_Polyhedron(contradictory),Variables_Set(x,y));
#endif
  return true;
}
}
BEGIN_MAIN
DO_TEST(one_sided_policy_limits_and_rejection);
DO_TEST(equality_policy_pivots_and_independence);
DO_TEST(pair_policy_limits_and_predicted_rows);
END_MAIN
