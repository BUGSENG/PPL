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


#include "advancedprojection_test.hh"
using namespace advanced_test;
namespace {
/*! @verifies PPL-SPEC-001685
    @verifies PPL-SPEC-001684
*/
bool rank_policy_and_profile_selection() {
  NNC_Polyhedron p(rank_rows()), reference(p);
  (void)reference.minimized_generators(); reference.remove_space_dimensions(selected());
#if PPL_COEFFICIENT_BITS == 0
  require(rank_attempt(p,selected())&&p==reference,"full-rank equality acceptance");
#else
  const auto entry_state=dump(p); require(!rank_attempt(p,selected())&&dump(p)==entry_state,"bounded rank rejection");
#endif
  for(unsigned kind=0;kind<4;++kind) {
    Constraint_System cs; cs.set_space_dimension(6);
    if(kind==0) { cs.insert(Variable(1)==Variable(2)); cs.insert(Variable(0)==Variable(3)); }
    if(kind==1) { cs.insert(Variable(2)==Variable(3)); cs.insert(Variable(1)>=0); }
    if(kind==2) { cs.insert(Variable(0)-Variable(1)==0); cs.insert(2*Variable(0)-2*Variable(1)==1); }
    if(kind==3) { cs.insert(Variable(0)+Variable(1)>=0); }
    NNC_Polyhedron q(cs); const auto before=dump(q);
    require(!rank_attempt(q,selected())&&dump(q)==before,"opportunistic or singular rejection");
  }
  NNC_Polyhedron q(rank_rows()); const auto before=dump(q);
  require(!rank_attempt(q,Variables_Set(Variable(0)))&&dump(q)==before,"rank selection size");
  return true;
}
/*! @verifies PPL-SPEC-001685
    @verifies PPL-SPEC-001683
*/
bool rank_pivot_scan_preserves_extra_equalities() {
  Constraint_System cs; cs.set_space_dimension(6);
  cs.insert(Variable(4)>=0);
  cs.insert(Variable(4)==Variable(5));
  cs.insert(2*Variable(0)-2*Variable(1)==Variable(2));
  cs.insert(2*Variable(0)-2*Variable(1)==Variable(3));
  cs.insert(Variable(4)<=1);
  cs.insert(2*Variable(0)+Variable(1)==Variable(5));
  cs.insert(Variable(1)==Variable(4));
  public_case<NNC_Polyhedron>(cs,selected());
  Constraint_System noncontiguous; noncontiguous.set_space_dimension(8);
  noncontiguous.insert(Variable(3)==Variable(4));
  noncontiguous.insert(Variable(1)-Variable(6)==Variable(2));
  noncontiguous.insert(Variable(0)-Variable(6)==0);
  Variables_Set vars; vars.insert(1); vars.insert(6);
  NNC_Polyhedron p(noncontiguous);
#if PPL_COEFFICIENT_BITS == 0
  NNC_Polyhedron ref(p); (void)ref.minimized_generators(); ref.remove_space_dimensions(vars);
  require(rank_attempt(p,vars)&&p==ref,"negative unit and zero-column pivot scan");
#else
  require(!rank_attempt(p,vars),"bounded noncontiguous rejection");
#endif
  return true;
}
/*! @verifies PPL-SPEC-001686 */
bool pair_preflight_limits_and_signs() {
  for(unsigned kind=0;kind<4;++kind) {
    Constraint_System cs; cs.set_space_dimension(6);
    if(kind==0) {
      for(int i=0;i<5;++i) { cs.insert(Variable(0)+i*Variable(1)>=-i); cs.insert(-Variable(0)+i*Variable(1)>=-i); }
    } else {
      for(int i=0;i<4;++i) {
        const int a=kind==2?(i<2?-4+i:1+i):(i<2?-1:1);
        const int b=kind==2?(i<2?-2+i:i-1):(i<2?-1:1);
        cs.insert(Variable(0)+a*Variable(1)>=-10);
        cs.insert(-Variable(0)+b*Variable(1)>=-10);
      }
      for(int i=0;i<(kind==1?49:kind==3?48:0);++i) cs.insert(Variable(2)>=-i);
    }
    NNC_Polyhedron p(cs); const auto before=dump(p);
    require(!pair_attempt(p,selected())&&dump(p)==before,"pair/row budget rejection");
  }
  for(int sign:{-1,0,1}) {
    Constraint_System cs; cs.set_space_dimension(6);
    if(sign) cs.insert(sign*(Variable(0)+Variable(1))>=0);
    NNC_Polyhedron p(cs),ref(4);
#if PPL_COEFFICIENT_BITS == 0
    require(pair_attempt(p,selected())&&p==ref,"one-sided or absent pair pass");
#else
    const auto before=dump(p); require(!pair_attempt(p,selected())&&dump(p)==before,"bounded pair rejection");
#endif
  }
  Constraint_System cs; cs.set_space_dimension(6); cs.insert(Variable(2)==0);
  NNC_Polyhedron p(cs); const auto before=dump(p);
  require(!pair_attempt(p,selected())&&dump(p)==before,"equality rejection");
  require(!pair_attempt(p,Variables_Set(Variable(0))),"selection size rejection");
  return true;
}
}
BEGIN_MAIN
DO_TEST(rank_policy_and_profile_selection);
DO_TEST(rank_pivot_scan_preserves_extra_equalities);
DO_TEST(pair_preflight_limits_and_signs);
END_MAIN
