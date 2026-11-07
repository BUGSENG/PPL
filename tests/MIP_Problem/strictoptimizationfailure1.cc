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
/*! @verifies PPL-SPEC-001682
    @verifies PPL-SPEC-001681
    @verifies PPL-SPEC-001680
*/
bool strict_optimization_allocation_cleanup() {
  const Variable z(0),y(1);const Variables_Set integers(z);
  for(unsigned kind:{0U,1U,3U})for(bool constant:{false,true}) {
    auto cs=fixture(kind);const Linear_Expression f=constant?Linear_Expression(1):Linear_Expression(y-2*z);const auto input=dump(cs),objective=dump(f);
    auto expected=reference_optimization(cs,integers,f,MAXIMIZATION);
    Coefficient warm_n,warm_d;Generator warm(point());(void)optimize_mixed_integer(cs,integers,f,MAXIMIZATION,warm_n,warm_d,warm);
    bool completed=false;unsigned failures=0;
    for(long position=0;position<8192;++position){Coefficient n=53,d=7;Generator p(point(3*z));const auto entry=dump(p);bool failed=false;Status status=Status::INFEASIBLE;
      Test_Allocation::countdown=position;
      try{status=optimize_mixed_integer(cs,integers,f,MAXIMIZATION,n,d,p);}catch(const std::bad_alloc&){failed=true;}
      catch(...){Test_Allocation::countdown=-1;throw;}
      Test_Allocation::countdown=-1;require(p.OK()&&dump(cs)==input&&dump(f)==objective,"valid output and preserved inputs after failure");
      if(!failed){require(status==expected.status,"completed allocation-case outcome");if(status==Status::ATTAINED||status==Status::UNATTAINED)validate_extremum(cs,integers,f,status,n,d,p);else require(n==53&&d==7&&dump(p)==entry,"completed terminal status preserves outputs");completed=true;break;}++failures;
    }
    nout<<"Optimization allocation failures: "<<failures<<'\n';require(completed&&failures>5,"optimizer failures and eventual completion");
  }
  return true;
}
}
BEGIN_MAIN
DO_TEST(strict_optimization_allocation_cleanup);
END_MAIN
