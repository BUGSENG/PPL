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
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001356
*/
bool rank_projection_preserves_exact_relations() {
  for(unsigned kind=0;kind<3;++kind) {
    auto cs=rank_rows(); cs.clear(); cs.set_space_dimension(6);
    const Variable x(0),y(1);
    cs.insert(x-y==Variable(2)); cs.insert(x+y==Variable(3));
    cs.insert(kind==0?Constraint(x+y==Variable(4))
                      :kind==1?Constraint(x+y>=Variable(4)):Constraint(x+y>Variable(4)));
    NNC_Polyhedron expected(4);
    expected.add_constraint(kind==0?Constraint(Variable(1)==Variable(2))
                            :kind==1?Constraint(Variable(1)>=Variable(2)):Constraint(Variable(1)>Variable(2)));
    public_case<NNC_Polyhedron>(cs,selected(),&expected);
    if(kind!=2) public_case<C_Polyhedron>(cs,selected());
  }
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  random_cases<NNC_Polyhedron>(400,true);
#endif
  return true;
}
/*! @verifies PPL-SPEC-001685
    @verifies PPL-SPEC-001356
*/
bool rank_projection_noncontiguous_and_cache_histories() {
  Constraint_System cs; cs.set_space_dimension(8);
  cs.insert(2*Variable(1)-3*Variable(6)==Variable(0));
  cs.insert(3*Variable(1)+2*Variable(6)==Variable(2));
  cs.insert(Variable(1)+Variable(6)<Variable(4));
  Variables_Set vars; vars.insert(1); vars.insert(6);
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  public_case<NNC_Polyhedron>(cs,vars);
#endif
  NNC_Polyhedron p(rank_rows()); check_seed(p,selected());
  (void)p.minimized_generators(); check_seed(p,selected());
  p.add_constraint(Variable(2)>=0); check_seed(p,selected());
  p.add_generator(point()); check_seed(p,selected());
  return true;
}
/*! @verifies PPL-SPEC-001686
    @verifies PPL-SPEC-001356
*/
bool pair_projection_preserves_open_boundaries() {
  for(unsigned mask=0;mask<16;++mask) {
    auto cs=pair_rows(mask); NNC_Polyhedron expected(4);
    expected.add_constraint(mask&3?Constraint(Variable(0)+Variable(1)<0):Constraint(Variable(0)+Variable(1)<=0));
    expected.add_constraint(mask&12?Constraint(Variable(2)+Variable(3)<0):Constraint(Variable(2)+Variable(3)<=0));
    public_case<NNC_Polyhedron>(cs,selected(),&expected);
    if(!mask) public_case<C_Polyhedron>(cs,selected());
  }
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  random_cases<NNC_Polyhedron>(400,false);
#endif
  return true;
}
}
BEGIN_MAIN
DO_TEST(rank_projection_preserves_exact_relations);
DO_TEST(rank_projection_noncontiguous_and_cache_histories);
DO_TEST(pair_projection_preserves_open_boundaries);
END_MAIN
