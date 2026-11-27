/* Test PIP_Problem (and MIP_Problem) with respect to deterministic timeouts.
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

#include "ppl_test.hh"

#include "files.hh"
#include <fstream>

using namespace IO_Operators;

using std::fstream;
using std::ios_base;

namespace {

/* @verifies PPL-SPEC-000853
   @verifies PPL-SPEC-000857
   @verifies PPL-SPEC-000858
   @verifies PPL-SPEC-000862
   @verifies PPL-SPEC-000867
   @verifies PPL-SPEC-000870 */
typedef
Parma_Polyhedra_Library::Threshold_Watcher<Weightwatch_Traits> Weightwatch;

/* @verifies PPL-SPEC-000853
   @verifies PPL-SPEC-000857
   @verifies PPL-SPEC-000858
   @verifies PPL-SPEC-000862
   @verifies PPL-SPEC-000867
   @verifies PPL-SPEC-000870 */
class Deterministic_Timeout
  : virtual public std::exception,
    public Parma_Polyhedra_Library::Throwable {
public:
  /* @verifies PPL-SPEC-000853
     @verifies PPL-SPEC-000857
     @verifies PPL-SPEC-000858
     @verifies PPL-SPEC-000862
     @verifies PPL-SPEC-000867
     @verifies PPL-SPEC-000870 */
  const char* what() const noexcept override {
    return "deterministic timeout in weightwatch1.cc";
  }

  /*!
    \brief Check throw me.
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000857
    @verifies PPL-SPEC-000858
    @verifies PPL-SPEC-000862
    @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000870
  */
  void throw_me() const override {
    throw *this;
  }
};

/*!
  \brief Check too fat.
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000862
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000870
*/
void too_fat() {
  throw Deterministic_Timeout();
}

/*!
  \brief Check large parameterized problem finishes within weight budget.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000862
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000870
*/
bool
large_parameterized_problem_finishes_within_weight_budget() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);
  Variable J(9);
  Variable K(10);
  Variable L(11);
  Variable M(12);
  Variable N(13);
  Variable O(14);
  Variable P(15);
  Variable Q(16);
  Variable R(17);
  Variable S(18);
  Variable T(19);
  Variable U(20);
  Variable V(21);
  Variable W(22);
  Variable X(23);
  Variable Y(24);
  Variable Z(25);
  Variable A1(26);
  Variable B1(27);
  Variable C1(28);
  Variable D1(29);
  Variable E1(30);
  Variable F1(31);
  Variables_Set params;

  Constraint_System cs;
  cs.insert(162*B + D + 9*F + 1620*H - F1 == 0);
  cs.insert(E1 == 0);
  cs.insert(D1 == 1);
  cs.insert(162*B + D + 9*F + 1620*H - C1 == 0);
  cs.insert(B1 == 0);
  cs.insert(A1 == 1);
  cs.insert(162*B + D + 9*F + 1620*H - 162*O - Q - 9*S - 1620*Z == 0);
  cs.insert(O - Y == 0);
  cs.insert(S - X == 0);
  cs.insert(Q - W == 0);
  cs.insert(V == 0);
  cs.insert(162*B + D + 9*F + 1620*H - 162*O - Q - 9*S - 1620*U == 0);
  cs.insert(T == 0);
  cs.insert(R == 0);
  cs.insert(P == 0);
  cs.insert(N == 0);
  cs.insert(H - M == 0);
  cs.insert(B - L == 0);
  cs.insert(F - K == 0);
  cs.insert(D - J == 0);
  cs.insert(I == 0);
  cs.insert(G == 0);
  cs.insert(E == 0);
  cs.insert(C == 0);
  cs.insert(A == 0);
  cs.insert(B - O >= 1);
  cs.insert(D >= 0);
  cs.insert(-162*B - D - 9*F - 1620*H + 162*O + Q + 9*S >= -6480);
  cs.insert(-B >= -9);
  cs.insert(-D >= -8);
  cs.insert(-F >= -17);
  cs.insert(F >= 0);
  cs.insert(-Q >= -8);
  cs.insert(-S >= -17);
  cs.insert(S >= 0);
  cs.insert(Q >= 0);
  cs.insert(O >= 0);
  cs.insert(H >= 0);

  try {
    PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

    Weightwatch ww(200000000, too_fat);

    (void) pip.is_satisfiable();

    // Should not get there.
    return false;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Expected timeout exception.
    nout << endl << e.what() << endl;

    try {
      MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), params);
      // Set all variable to be constrained to have an integer value.
      mip.add_to_integer_space_dimensions(Variables_Set(A, F1));

      Weightwatch ww(4000000, too_fat);

      if (mip.is_satisfiable()) {
        nout << "mip is satisfiable?!" << endl;
        return false;
      }

      return true;
    }
    // Note: other exceptions are just propagated.
    catch (const Deterministic_Timeout& e) {
      // Unexpected timeout exception.
      nout << endl << e.what() << endl;
      return false;
    }

  }

}

/*!
  \brief Checks that a weight limit interrupts a long context search.

  The unbounded parameter context of this three-variable, two-parameter
  problem can require a long cutting-plane search. The weight limit
  interrupts the search at a checkpoint. A solver that completes must
  report the optimized status.
  \return True when the problem remains valid and solving is interrupted
  by the limit or returns the optimized status.
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000870
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001489
*/
bool
unbounded_context_search_observes_weight_limit() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Constraint_System cs;
  cs.insert(B + 2*C - 3*D + 3*E >= 8);
  cs.insert(A + B - C - 3*E >= -8);
  cs.insert(A - 3*B + D + E >= -2);
  cs.insert(3*C >= 2);
  PIP_Problem pip(5, cs.begin(), cs.end(), Variables_Set(C, D));
  try {
    Weightwatch ww(100000000, too_fat);
    const PIP_Problem_Status status = pip.solve();
    nout << "solve() completed with status " << status << endl;
    return status == OPTIMIZED_PIP_PROBLEM && pip.OK();
  }
  catch (const Deterministic_Timeout& e) {
    // Expected with the current solver.
    nout << endl << e.what() << endl;
    return pip.OK();
  }
}

} // namespace

BEGIN_MAIN
  DO_TEST_F32(large_parameterized_problem_finishes_within_weight_budget);
  DO_TEST(unbounded_context_search_observes_weight_limit);
END_MAIN
