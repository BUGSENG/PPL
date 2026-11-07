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
/*! @verifies PPL-SPEC-001687
    @verifies PPL-SPEC-001684
*/
bool interval_eligibility_and_outcomes() {
  const Variables_Set vars(Variable(0),Variable(8));
  for(unsigned kind=0;kind<6;++kind) {
    Constraint_System cs; cs.set_space_dimension(10); Linear_Expression sum;
    for(dimension_type j=0;j<9;++j) { cs.insert(Variable(j)>=0); cs.insert(Variable(j)<=(j<3?kind%2:0)); sum+=Variable(j); }
    if(kind==0) { cs.insert(sum<=Variable(9)); cs.insert(2*sum>=Variable(9)); }
    if(kind==1) { cs.insert(sum<=Variable(9)); cs.insert(sum<=9); }
    if(kind==2) { cs.insert(sum>=Variable(9)); cs.insert(sum>=-1); }
    if(kind==3) { cs.insert(sum>=0); cs.insert(sum<=9); }
    if(kind==4) { cs.insert(sum>=1); cs.insert(sum<=9); }
    if(kind==5) { cs.insert(sum<=Variable(9)); cs.insert(2*sum>=Variable(9)); cs.insert(Variable(9)<=0); }
    C_Polyhedron p(cs),ref(cs); (void)ref.minimized_generators(); ref.remove_space_dimensions(vars);
#if PPL_COEFFICIENT_BITS == 0
    require(interval_attempt(p,vars)&&p==ref&&p.OK(),"closed LP outcome");
#else
    const auto before=dump(p); require(!interval_attempt(p,vars)&&dump(p)==before,"bounded LP rejection");
#endif
  }
  for(unsigned kind=0;kind<6;++kind) {
    const dimension_type n=kind==0?9:kind==1?17:10;
    auto cs=interval_rows(n,n-1);
    if(kind==2) { cs.clear(); cs.set_space_dimension(n); cs.insert(Variable(0)+Variable(1)>=0); }
    if(kind==3) for(int i=0;i<64;++i) cs.insert(Variable(0)>=-i);
    if(kind==4) cs.insert(Variable(0)-Variable(1)==0);
    if(kind==5) cs.insert(Variable(0)+Variable(1)>0);
    NNC_Polyhedron p(cs); Variables_Set v(Variable(0),Variable(n-2)); const auto before=dump(p);
    require(!interval_attempt(p,v)&&dump(p)==before,"LP eligibility rejection");
  }
  NNC_Polyhedron p(interval_rows()); const auto before=dump(p);
  require(!interval_attempt(p,selected())&&dump(p)==before,"more than one retained coordinate");
  // NNC receivers keep the generator fallback even for weak logical rows.
  rejected_unchanged(NNC_Polyhedron(interval_rows()),vars);
  return true;
}
}
BEGIN_MAIN
DO_TEST(rank_policy_and_profile_selection);
DO_TEST(rank_pivot_scan_preserves_extra_equalities);
DO_TEST(pair_preflight_limits_and_signs);
DO_TEST(interval_eligibility_and_outcomes);
END_MAIN
