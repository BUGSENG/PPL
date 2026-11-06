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
#include "throw_on_allocation.hh"
using namespace projection_test;
namespace {
template<class P>bool allocation_cases(const P& seed,const Variables_Set& vars) {
  const std::string seed_state=dump(seed);
  P expected(seed);expected.remove_space_dimensions(vars);
  unsigned failures=0;bool completed=false;
  for(long position=0;position<4096;++position) {
    // Equality may normalize logical caches; compare independent copies.
    P p(seed),entry(seed);bool failed=false;
    Test_Allocation::countdown=position;
    try{p.remove_space_dimensions(vars);}catch(const std::bad_alloc&){failed=true;}
    catch(...){Test_Allocation::countdown=-1;throw;}
    Test_Allocation::countdown=-1;
    require(p.OK(),"valid after allocation failure");
    require(failed?(p==entry||p==expected):p==expected,"entry or completed projection under allocation failure");
    require(dump(seed)==seed_state,"injection seed retains the H-only route");
    if(!failed){completed=true;break;}++failures;
  }
  nout << "Allocation failures: " << failures << "; completion: " << completed << '\n';
  require(completed&&failures>5,"injected failures and eventual completion");
  return true;
}
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001356
*/
bool one_sided_allocation_cleanup() {
  return allocation_cases(NNC_Polyhedron(one_sided_rows()),Variables_Set(Variable(0)));
}
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001683
*/
bool equality_allocation_cleanup() {
  return allocation_cases(NNC_Polyhedron(equality_rows()),Variables_Set(Variable(0)));
}
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001356
*/
bool pair_allocation_cleanup() {
  return allocation_cases(NNC_Polyhedron(pair_rows()),Variables_Set(Variable(0)));
}
}
BEGIN_MAIN
DO_TEST(one_sided_allocation_cleanup);
DO_TEST(equality_allocation_cleanup);
DO_TEST(pair_allocation_cleanup);
END_MAIN
