/* Test constraint-description polyhedral approximations.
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

#include "joins_test.hh"
#include "throw_on_allocation.hh"

namespace {
using namespace joins_test;
/*!
  @verifies PPL-SPEC-001672
  @verifies PPL-SPEC-001674
  @verifies PPL-SPEC-001677
*/
template<class Action> bool allocation_failures(Action action) {
  // Five dimensions and pending H rows select the reusable LP backend.
  const Variable x(0);
  NNC_Polyhedron seed(5), source_seed(5);
  seed.add_constraint(x>0);seed.add_constraint(x<2);
  source_seed.add_constraint(x>1);source_seed.add_constraint(x<=3);
  // Materialize the borrowed descriptions before injecting failures.
  (void)seed.constraints();(void)source_seed.constraints();
  NNC_Polyhedron expected(seed);action(expected,source_seed);
  unsigned failures=0;bool completed=false;
  for(long position=0;position!=2048;++position) {
    NNC_Polyhedron result(seed),source(source_seed);
    bool failed=false;
    Test_Allocation::countdown=position;
    try { action(result,source); }
    catch(const std::bad_alloc&) { failed=true; }
    catch(...) { Test_Allocation::countdown=-1;throw; }
    Test_Allocation::countdown=-1;
    require(result.OK()&&source.OK(),"valid after allocation failure");
    require(source==source_seed,"borrowed source survives allocation failure");
    // A debug invariant check may allocate after the completed swap.
    require(failed?(result==seed||result==expected):result==expected,
            "entry value or completed result after allocation failure");
    if(!failed) {completed=true;break;}
    ++failures;
  }
  require(failures>10&&completed,"allocation positions and completion exercised");
  return true;
}
/*! @verifies PPL-SPEC-001672
    @verifies PPL-SPEC-001674
*/
bool envelope_allocation_failures() {return allocation_failures(Envelope{});}
/*! @verifies PPL-SPEC-001677
    @verifies PPL-SPEC-001674
*/
bool weak_join_allocation_failures() {return allocation_failures(Weak_Join{});}
}
BEGIN_MAIN
DO_TEST(envelope_allocation_failures);
DO_TEST(weak_join_allocation_failures);
END_MAIN
