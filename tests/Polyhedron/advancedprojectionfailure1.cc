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
#include "throw_on_allocation.hh"
using namespace advanced_test;
namespace {
template<class P>void failures(const P& seed,const Variables_Set& vars) {
  const auto original=dump(seed); P expected(seed); expected.remove_space_dimensions(vars);
  bool completed=false; unsigned injected=0;
  for(long position=0;position<8192;++position) {
    bool failed=false;
    {
      P p(seed), oracle(expected);
      Test_Allocation::countdown=position;
      try { p.remove_space_dimensions(vars); }
      catch(const std::bad_alloc&) {
        Test_Allocation::countdown=-1;
        failed=true;
      }
      catch(...) { Test_Allocation::countdown=-1; throw; }
      Test_Allocation::countdown=-1;
      if(!failed) require(p.OK()&&p==oracle,"valid exact completed projection");
    }
    P retry(seed), oracle(expected);
    retry.remove_space_dimensions(vars);
    require(retry.OK()&&retry==oracle,"fresh exact projection after failure");
    require(dump(seed)==original,"allocation seed remains H-only");
    if(!failed) { completed=true; break; } ++injected;
  }
  nout<<"Injected allocation failures: "<<injected<<'\n';
  require(completed&&injected>5,"allocation failures and eventual completion");
}
template<class P,class Attempt>void no_allocation(P p,const Variables_Set& vars,Attempt attempt) {
  const auto before=dump(p); Test_Allocation::countdown=0; bool accepted;
  try { accepted=attempt(p,vars); }
  catch(...) { Test_Allocation::countdown=-1; throw; }
  Test_Allocation::countdown=-1;
  require(!accepted&&dump(p)==before,"allocation-free unchanged rejection");
}
/*! @verifies PPL-SPEC-001685
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001356
*/
bool rank_allocation_failures_and_rejection() {
  failures(NNC_Polyhedron(rank_rows()),selected());
  Constraint_System cs; cs.set_space_dimension(6);
  cs.insert(Variable(0)-Variable(1)==Variable(2));
  cs.insert(2*Variable(0)-2*Variable(1)==Variable(3));
  no_allocation(NNC_Polyhedron(cs),selected(),rank_attempt);
  return true;
}
/*! @verifies PPL-SPEC-001686
    @verifies PPL-SPEC-001356
*/
bool pair_allocation_failures_and_rejection() {
  failures(NNC_Polyhedron(pair_rows(5)),selected());
  Constraint_System cs; cs.set_space_dimension(6); cs.insert(Variable(2)==0);
  no_allocation(NNC_Polyhedron(cs),selected(),pair_attempt);
  return true;
}
}
BEGIN_MAIN
DO_TEST(rank_allocation_failures_and_rejection);
DO_TEST(pair_allocation_failures_and_rejection);
END_MAIN
