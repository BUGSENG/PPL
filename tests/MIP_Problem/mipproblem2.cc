/* Test the MIP_Problem class with instances that require a watchdog timer.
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

/* @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
class Timeout : virtual public std::exception,
                public Parma_Polyhedra_Library::Throwable {
public:
  /* @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  const char* what() const noexcept override {
    return "Timeout in mipproblem2.cc";
  }

  /*!
    \brief Check throw me.
    @verifies PPL-SPEC-000869
    @verifies PPL-SPEC-000870
  */
  void throw_me() const override {
    throw *this;
  }

  /* @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  int priority() const {
    return 0;
  }

  /* @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  Timeout() {
  }

};

/*!
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000870
  @verifies PPL-SPEC-001466
*/
Timeout t;

/*! \brief Checks exact witnesses and infeasibility after adding integrality.

    The equation \f$2C+2D=9\f$ becomes infeasible once both variables
    are constrained to be integers.

    @verifies PPL-SPEC-001466
    @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000870 */
bool incremental_integrality_detects_half_integral_equality_infeasibility() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression cost(10*A + 3*B);
  Constraint_System cs;
  cs.insert(A + B >= 0);
  cs.insert(B >= 0);
  cs.insert(B == 3);
  cs.insert(2*C + 2*D == 9);

  MIP_Problem mip = MIP_Problem(cs.space_dimension(), cs, cost, MINIMIZATION);
  Coefficient num_kr = -21;
  Coefficient den_kr = 1;
  Coefficient num;
  Coefficient den;
  Generator pg = mip.optimizing_point();
  mip.evaluate_objective_function(pg, num, den);
  nout << "Optimum value = " << num << "/" << den << endl;
  if (num != num_kr || den != den_kr)
    return false;
  nout << "Optimizing point = ";
  print_generator(pg);
  Generator pg_kr = point(-6*A + 6*B + 9*D, 2);
  if (pg != pg_kr)
    return false;

  // Set Variable A to be constrained to have an integer value.
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  pg = mip.optimizing_point();
  mip.evaluate_objective_function(pg, num, den);

  nout << "Optimum value = " << num << "/" << den << endl;
  if (num != num_kr || den != den_kr)
    return false;
  nout << "Optimizing point = ";
  print_generator(pg);
  if (pg != pg_kr)
    return false;

  // Set Variable B to be constrained to have an integer value.
  mip.add_to_integer_space_dimensions(Variables_Set(B));
  pg = mip.optimizing_point();
  mip.evaluate_objective_function(pg, num, den);

  nout << "Optimum value = " << num << "/" << den << endl;
  if (num != num_kr || den != den_kr)
    return false;
  nout << "Optimizing point = ";
  print_generator(pg);
  if (pg != pg_kr)
    return false;

  // Set Variable C to be constrained to have an integer value.
  mip.add_to_integer_space_dimensions(Variables_Set(C));
  pg = mip.optimizing_point();
  mip.evaluate_objective_function(pg, num, den);

  nout << "Optimum value = " << num << "/" << den << endl;
  if (num != num_kr || den != den_kr)
    return false;
  nout << "Optimizing point = ";
  print_generator(pg);
  if (pg != pg_kr)
    return false;

  // Set Variable D to be constrained to have an integer value.
  mip.add_to_integer_space_dimensions(Variables_Set(D));
  return mip.solve() == UNFEASIBLE_MIP_PROBLEM && mip.OK();
}

/*! \brief Checks cooperative interruption on a bounded integer problem.

    @verifies PPL-SPEC-001466
    @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000869
    @verifies PPL-SPEC-000870 */
bool bounded_integer_search_observes_weight_requests() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(2*A >= 1);
  cs.insert(A <= 2);
  MIP_Problem mip(cs.space_dimension(), cs, Linear_Expression(A), MINIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));

  try {
    // Stop at the next computational-weight checkpoint.
    Threshold_Watcher<Weightwatch_Traits>
      w(1, abandon_expensive_computations, t);

    (void) mip.solve();

    abandon_expensive_computations = nullptr;
    nout << "unexpected termination" << endl;
    return false;
  }
  catch (const Timeout&) {
    abandon_expensive_computations = nullptr;
    nout << "timeout, as expected" << endl;
    return true;
  }
  catch (...) {
    abandon_expensive_computations = nullptr;
    nout << "unexpected exception" << endl;
    return false;
  }
}

} // namespace

BEGIN_MAIN
  DO_TEST(incremental_integrality_detects_half_integral_equality_infeasibility);
  DO_TEST(bounded_integer_search_observes_weight_requests);
END_MAIN
