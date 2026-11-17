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


#include "coupledprojection_test.hh"
#include "throw_on_allocation.hh"
using namespace coupled_test;
namespace {
/*!
  @verifies PPL-SPEC-001356
  @verifies PPL-SPEC-001683
  @verifies PPL-SPEC-001684
*/
template<class P>void failure_cases(const P& seed, const Variables_Set& vars) {
  const auto seed_state = dump(seed);
  P expected(seed);
  expected.remove_space_dimensions(vars);
  unsigned failures = 0;
  bool completed = false;
  Test_Allocation::Balance_Observations balances;
  for (long position = 0; position != 4096; ++position) {
    const long outstanding = Test_Allocation::observed_outstanding();
    bool failed = false;
    {
      P p(seed), oracle(expected);
      Test_Allocation::countdown = position;
      try {
        p.remove_space_dimensions(vars);
      } catch (const std::bad_alloc&) {
        const long remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        require(remaining == -1, "one-shot injected allocation failure");
        failed = true;
      } catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      Test_Allocation::countdown = -1;
      // PPL-SPEC-001316 permits only destruction after a resource exception.
      // Query the receiver only after normal completion; keep oracle cache
      // changes inside this scope so they do not affect the resource count.
      if (!failed) {
        require(p.OK() && p == oracle, "valid exact completed projection");
      }
    }
    // Retained temporary pools and incomplete new/delete interposition mean
    // this observer cannot certify a leak or require a zero raw delta.
    balances.record(outstanding, Test_Allocation::observed_outstanding());
    {
      P control(seed), oracle(expected);
      control.remove_space_dimensions(vars);
      require(control.OK() && control == oracle,
              "fresh exact projection after allocation failure");
    }
    require(dump(seed) == seed_state, "injection seed retains its H-only state");
    if (!failed) { completed = true; break; }
    ++failures;
  }
  if (balances.nonzero_count != 0) {
    nout << "projection replacement observer deltas: nonzero="
         << balances.nonzero_count << ", min=" << balances.minimum
         << ", max=" << balances.maximum
         << "; not complete ownership accounting\n";
  }
  nout << "Allocation failures: " << failures << "; completion: " << completed << '\n';
  require(completed && failures > 5, "failures injected and eventual completion");
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001684
*/
bool triangular_allocation_cleanup() {
  failure_cases(NNC_Polyhedron(triangular_rows()), first_coordinates(2));
  return true;
}
/*! @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001684
*/
bool triangular_rejection_allocates_nothing() {
  Constraint_System cycle;
  cycle.set_space_dimension(6);
  cycle.insert(Variable(0) - Variable(1) == Variable(4));
  cycle.insert(2*Variable(0) - 2*Variable(1) == Variable(5));
  for (unsigned kind = 0; kind != 3; ++kind) {
    auto cs = kind == 0 ? cycle : triangular_rows(4);
    auto vars = first_coordinates(kind == 1 ? 5 : 2);
    if (kind == 2) {
      for (int i = 0; i != 64; ++i) { cs.insert(Variable(4) >= -i); }
    }
    NNC_Polyhedron p(cs);
    const auto before = dump(p);
    Test_Allocation::countdown = 0;
    bool accepted;
    try { accepted = attempt(p, vars); }
    catch (...) { Test_Allocation::countdown = -1; throw; }
    Test_Allocation::countdown = -1;
    require(!accepted && dump(p) == before, "allocation-free unchanged rejection");
  }
  return true;
}

/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001683
    @verifies PPL-SPEC-001684
*/
bool residual_allocation_cleanup() {
  failure_cases(NNC_Polyhedron(residual_rows()), first_coordinates(3));
  return true;
}
}
BEGIN_MAIN
DO_TEST(triangular_allocation_cleanup);
DO_TEST(triangular_rejection_allocates_nothing);
DO_TEST(residual_allocation_cleanup);
END_MAIN
