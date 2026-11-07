/* Exact strict mixed-integer queries.
 Test exact feasibility of strict mixed-integer systems.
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





#include "strict_mip_test.hh"
#include "throw_on_allocation.hh"
using namespace strict_mip_test;
namespace {
/*! @verifies PPL-SPEC-001680 */
bool witness_allocation_cleanup() {
  for(unsigned kind:{0U,1U,3U}) {
    auto cs=fixture(kind);const auto original=dump(cs);Variables_Set integers(Variable(0));
    Generator warm(point());const bool expected=is_mixed_integer_satisfiable(cs,integers,warm);
    bool completed=false;unsigned failures=0;
    for(long position=0;position<4096;++position) {
      Generator p(point(3*Variable(0)));const auto entry=dump(p);bool failed=false,result=false;
      Test_Allocation::countdown=position;
      try{result=is_mixed_integer_satisfiable(cs,integers,p);}catch(const std::bad_alloc&){failed=true;}
      catch(...){Test_Allocation::countdown=-1;throw;}
      Test_Allocation::countdown=-1;require(p.OK()&&dump(cs)==original,"valid witness and preserved input after allocation failure");
      if(!failed){require(result==expected,"completed witness answer");if(result)validate_point(cs,integers,p);else require(dump(p)==entry,"completed false preserves witness");completed=true;break;}
      ++failures;
    }
    nout<<"Witness allocation failures: "<<failures<<'\n';require(completed&&failures>5,"witness failures and eventual completion");
  }
  return true;
}
}
BEGIN_MAIN
DO_TEST(witness_allocation_cleanup);
END_MAIN
