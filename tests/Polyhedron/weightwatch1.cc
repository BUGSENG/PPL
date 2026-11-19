/* Test the weightwatch (i.e., deterministic timeout) facility of the library.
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

namespace {

/*!
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000862
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000870
*/
typedef
Parma_Polyhedra_Library::Threshold_Watcher<Weightwatch_Traits> Weightwatch;

/* @verifies PPL-SPEC-000853
   @verifies PPL-SPEC-000858
   @verifies PPL-SPEC-000862
   @verifies PPL-SPEC-000870 */
class Deterministic_Timeout
  : virtual public std::exception,
    public Parma_Polyhedra_Library::Throwable {
public:
  /* @verifies PPL-SPEC-000853
     @verifies PPL-SPEC-000858
     @verifies PPL-SPEC-000862
     @verifies PPL-SPEC-000870 */
  const char* what() const noexcept override {
    return "deterministic timeout in weightwatch1.cc";
  }

  /*!
    \brief Check throw me.
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000858
    @verifies PPL-SPEC-000862
    @verifies PPL-SPEC-000870
  */
  void throw_me() const override {
    throw *this;
  }
};

/*!
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000862
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000870
*/
void too_fat() {
  throw Deterministic_Timeout();
}

/*! @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000859
    @verifies PPL-SPEC-000862
    @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000870 Exercises computational-weight notification during the owning geometric operation. */
bool relaxed_integer_feasibility_finishes_before_weight_timeout() {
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

  Constraint_System cs;
  cs.insert(B + 8192*D - R == 0);
  cs.insert(Q == 1);
  cs.insert(B + 8192*D - P == 0);
  cs.insert(O == 1);
  cs.insert(B + 8192*D - I - 8192*N == 0);
  cs.insert(I - M == 0);
  cs.insert(L == 0);
  cs.insert(B + 8192*D - I - 8192*K == 0);
  cs.insert(J == 0);
  cs.insert(H == 0);
  cs.insert(D - G == 0);
  cs.insert(B - F == 0);
  cs.insert(E == 0);
  cs.insert(C == 0);
  cs.insert(A == 0);
  // Blind relaxation of strict constraint B - I > 0.
  cs.insert(B - I >= 0);
  cs.insert(-B - 8192*D + I >= -67100672);
  cs.insert(-B >= -8191);
  cs.insert(I >= 0);
  cs.insert(D >= 0);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(5000000, too_fat);
    // Thanks to the blind relaxation of the strict inequality constraint,
    // polyhedron ph is easily seen to contain an integer point.
    const bool contains = ph.contains_integer_point();
    nout << endl << "ph "
         << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return contains;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Unexpected timeout exception.
    nout << endl << e.what() << endl;
    return false;
  }
}

/*! @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000857
    @verifies PPL-SPEC-000858
    @verifies PPL-SPEC-000859
    @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000870 Exercises computational-weight notification during the owning geometric operation. */
bool strict_integer_infeasibility_reaches_weight_timeout() {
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

  Constraint_System cs;
  cs.insert(B + 8192*D - R == 0);
  cs.insert(Q == 1);
  cs.insert(B + 8192*D - P == 0);
  cs.insert(O == 1);
  cs.insert(B + 8192*D - I - 8192*N == 0);
  cs.insert(I - M == 0);
  cs.insert(L == 0);
  cs.insert(B + 8192*D - I - 8192*K == 0);
  cs.insert(J == 0);
  cs.insert(H == 0);
  cs.insert(D - G == 0);
  cs.insert(B - F == 0);
  cs.insert(E == 0);
  cs.insert(C == 0);
  cs.insert(A == 0);
  // Rewriting the strict constraint B - I > 0.
  cs.insert(B - I >= 1);
  cs.insert(-B - 8192*D + I >= -67100672);
  cs.insert(-B >= -8191);
  cs.insert(I >= 0);
  cs.insert(D >= 0);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(2500000, too_fat);
    // The branch-and-bound heuristics of the MIP solver behaves badly
    // on this particular example, causing timeout to expire.
    const bool contains = ph.contains_integer_point();
    nout << endl
         << "ph " << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return false;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Expected exception.
    nout << endl << e.what() << endl;
    return true;
  }
}

/*! @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000857
    @verifies PPL-SPEC-000858
    @verifies PPL-SPEC-000859
    @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000870 Exercises computational-weight notification during the owning geometric operation. */
bool projected_integer_infeasibility_reaches_weight_timeout() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(8192*A + B - 8192*C - D == 0);
  cs.insert(D >= 0);
  cs.insert(-B >= -8191);
  cs.insert(B -D >= 1);
  cs.insert(-B + 8192*C + D >= 0);
  cs.insert(-C >= -8191);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(1000000000, too_fat);
    // Polyhedron ph is the projection of the polyehdron of relaxed_integer_feasibility_finishes_before_weight_timeout
    // onto a lower dimensional space: the performance issue of previous
    // test does not depend on high dimension vector space.
    const bool contains = ph.contains_integer_point();
    nout << endl
         << "ph " << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return false;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Expected exception.
    nout << endl << e.what() << endl;
    return true;
  }
}

} // namespace

BEGIN_MAIN
  DO_TEST_F32(relaxed_integer_feasibility_finishes_before_weight_timeout);
  DO_TEST_F32(strict_integer_infeasibility_reaches_weight_timeout);
  DO_TEST_F32(projected_integer_infeasibility_reaches_weight_timeout);
END_MAIN
