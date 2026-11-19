/* Removing space dimensions from a polyhedron.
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


#include "advancedprojection_test.hh"
#include "throw_on_allocation.hh"
using namespace advanced_test;
namespace {
/*!
  @verifies PPL-SPEC-001356
  @verifies PPL-SPEC-001683
  @verifies PPL-SPEC-001685
  @verifies PPL-SPEC-001686
  @verifies PPL-SPEC-001687
*/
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
/*!
  @verifies PPL-SPEC-001356
  @verifies PPL-SPEC-001683
  @verifies PPL-SPEC-001685
  @verifies PPL-SPEC-001686
  @verifies PPL-SPEC-001687
*/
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
/*! @verifies PPL-SPEC-001687
    @verifies PPL-SPEC-001356
*/
bool interval_allocation_failures_and_rejection() {
#if PPL_COEFFICIENT_BITS == 0
  failures(C_Polyhedron(interval_rows()),Variables_Set(Variable(0),Variable(8)));
#endif
  no_allocation(C_Polyhedron(6),Variables_Set(Variable(0),Variable(4)),interval_attempt);
  return true;
}
#if PPL_COEFFICIENT_BITS == 0
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001679
   @verifies PPL-SPEC-001684 */
class Projection_Interrupted : public std::exception {
public:
  /* @verifies PPL-SPEC-001316
     @verifies PPL-SPEC-001679
     @verifies PPL-SPEC-001684 */
  const char* what() const noexcept override {
    return "projection solve interrupted";
  }
};
/*!
  @verifies PPL-SPEC-001316
  @verifies PPL-SPEC-001356
  @verifies PPL-SPEC-001687
*/
long checkpoint_visits = 0;
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001679
   @verifies PPL-SPEC-001684 */
long until_interrupt = -1;
/*!
  \brief Check visit checkpoint.
  @verifies PPL-SPEC-001316
  @verifies PPL-SPEC-001679
  @verifies PPL-SPEC-001684
*/
void visit_checkpoint() {
  ++checkpoint_visits;
  if (until_interrupt >= 0 && until_interrupt-- == 0)
    throw Projection_Interrupted();
}
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001679
   @verifies PPL-SPEC-001684 */
struct Checkpoint_Visits {
  void (*saved)();
  /* @verifies PPL-SPEC-001316
     @verifies PPL-SPEC-001679
     @verifies PPL-SPEC-001684 */
  explicit Checkpoint_Visits(long position)
    : saved(Weightwatch_Traits::check_function) {
    checkpoint_visits = 0;
    until_interrupt = position;
    Weightwatch_Traits::check_function = visit_checkpoint;
  }
  /* @verifies PPL-SPEC-001316
     @verifies PPL-SPEC-001679
     @verifies PPL-SPEC-001684 */
  ~Checkpoint_Visits() noexcept {
    Weightwatch_Traits::check_function = saved;
    until_interrupt = -1;
  }
};
#endif
/*! @verifies PPL-SPEC-001687
    @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001316
*/
bool interval_interruption_preserves_input_and_allows_retry() {
#if PPL_COEFFICIENT_BITS == 0
  const C_Polyhedron seed(interval_rows());
  const auto original = dump(seed);
  const Variables_Set vars(Variable(0), Variable(8));
  C_Polyhedron expected(1);
  expected.add_constraint(Variable(0) >= 0);
  expected.add_constraint(Variable(0) <= 18);
  long checkpoints;
  {
    C_Polyhedron p(seed);
    Checkpoint_Visits hook(-1);
    p.remove_space_dimensions(vars);
    checkpoints = checkpoint_visits;
  }
  require(checkpoints >= 2, "both continuous solves visit checkpoints");
  for (long position = 0; position != checkpoints; ++position) {
    bool interrupted = false;
    {
      C_Polyhedron p(seed);
      try {
        Checkpoint_Visits hook(position);
        p.remove_space_dimensions(vars);
      } catch (const Projection_Interrupted&) {
        interrupted = true;
      }
    }
    require(interrupted, "every observed solve checkpoint interrupts");
    C_Polyhedron retry(seed);
    retry.remove_space_dimensions(vars);
    require(retry == expected && retry.OK(), "fresh retry computes the exact interval");
    require(dump(seed) == original, "interruption seed remains H-only");
  }
  nout << "Interrupted projection checkpoints: " << checkpoints << '\n';
#endif
  return true;
}

}
BEGIN_MAIN
DO_TEST(rank_allocation_failures_and_rejection);
DO_TEST(pair_allocation_failures_and_rejection);
DO_TEST(interval_allocation_failures_and_rejection);
DO_TEST(interval_interruption_preserves_input_and_allows_retry);
END_MAIN
