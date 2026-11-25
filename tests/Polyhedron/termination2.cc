/* Test the termination analysis facilities of the PPL.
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
#include <initializer_list>

#include <array>

namespace {

/*!
  \brief Check universal transition has no termination proof.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
  @verifies PPL-SPEC-001511
*/
bool
universal_transition_has_no_termination_proof() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4);
  bool ok1 = !termination_test_MS(ph1) && !termination_test_PR(ph1);
  bool ok2 = !termination_test_MS_2(ph1, ph2)
    && !termination_test_PR_2(ph1, ph2);
  return ok1 && ok2;
}

/*!
  \brief Check empty transition terminates vacuously.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
  @verifies PPL-SPEC-001511
*/
bool
empty_transition_terminates_vacuously() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4, EMPTY);
  bool ok1 = termination_test_MS(ph1) && termination_test_PR(ph1);
  bool ok2 = termination_test_MS_2(ph1, ph2)
    && termination_test_PR_2(ph1, ph2);
  return ok1 && ok2;
}

/*!
  \brief Check empty post relation terminates vacuously.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
  @verifies PPL-SPEC-001511
*/
bool
empty_post_relation_terminates_vacuously() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4, EMPTY);
  bool ok = termination_test_MS_2(ph1, ph2)
              && termination_test_PR_2(ph1, ph2);
  return ok;
}

/*!
  \brief Check empty precondition terminates vacuously.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
  @verifies PPL-SPEC-001511
*/
bool
empty_precondition_terminates_vacuously() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4);
  bool ok = termination_test_PR_2(ph1, ph2);
  ok = ok && termination_test_MS_2(ph1, ph2);
  return ok;
}

/*!
  \brief Check universal transition has no ranking witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001508
  @verifies PPL-SPEC-001512
*/
bool
universal_transition_has_no_ranking_witness() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4);
  Generator witness(point());
  bool ok = !one_affine_ranking_function_MS(ph1, witness);
  ok = ok && !one_affine_ranking_function_PR(ph1, witness);
  ok = ok && !one_affine_ranking_function_MS_2(ph1, ph2, witness);
  ok = ok && !one_affine_ranking_function_PR_2(ph1, ph2, witness);
  return ok;
}

/*!
  \brief Check empty transition has ranking witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001508
  @verifies PPL-SPEC-001512
*/
bool
empty_transition_has_ranking_witness() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4, EMPTY);
  Generator witness(point());
  bool ok = one_affine_ranking_function_MS(ph1, witness);
  ok = ok && one_affine_ranking_function_PR(ph1, witness);
  ok = ok && one_affine_ranking_function_MS_2(ph1, ph2, witness);
  ok = ok && one_affine_ranking_function_PR_2(ph1, ph2, witness);
  return ok;
}

/*!
  \brief Check empty precondition has ranking witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001508
  @verifies PPL-SPEC-001512
*/
bool
empty_precondition_has_ranking_witness() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4);
  Generator witness(point());
  bool ok = one_affine_ranking_function_PR_2(ph1, ph2, witness);
  ok = ok && one_affine_ranking_function_MS_2(ph1, ph2, witness);
  return ok;
}

/*!
  \brief Check empty post relation has ranking witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001508
  @verifies PPL-SPEC-001512
*/
bool
empty_post_relation_has_ranking_witness() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4, EMPTY);
  Generator witness(point());
  bool ok = one_affine_ranking_function_PR_2(ph1, ph2, witness);
  ok = ok && one_affine_ranking_function_MS_2(ph1, ph2, witness);
  return ok;
}

/*!
  \brief Check universal transition has empty ranking space.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001513
*/
bool
universal_transition_has_empty_ranking_space() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4);
  C_Polyhedron c_mu_space;
  NNC_Polyhedron nnc_mu_space;
  all_affine_ranking_functions_MS(ph1, c_mu_space);
  all_affine_ranking_functions_MS_2(ph1, ph2, c_mu_space);
  all_affine_ranking_functions_PR(ph1, nnc_mu_space);
  all_affine_ranking_functions_PR_2(ph1, ph2, nnc_mu_space);

  C_Polyhedron c_known_result(3, EMPTY);
  NNC_Polyhedron nnc_known_result(3, EMPTY);

  print_constraints(ph1, "*** ph ***");
  print_constraints(c_mu_space, "*** c_mu_space ***");
  print_constraints(nnc_mu_space, "*** nnc_mu_space ***");
  return ph1.OK() && (nnc_mu_space == nnc_known_result);
}

/*!
  \brief Check empty transition has universal ranking space.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001513
*/
bool
empty_transition_has_universal_ranking_space() {
  C_Polyhedron ph_before(2, EMPTY);
  C_Polyhedron ph_after(4, EMPTY);
  C_Polyhedron c_mu_space;
  NNC_Polyhedron nnc_mu_space;
  C_Polyhedron c_known_result(3, UNIVERSE);
  NNC_Polyhedron nnc_known_result(3, UNIVERSE);
  bool ok = true;

  all_affine_ranking_functions_MS(ph_after, c_mu_space);
  ok &= (c_mu_space == c_known_result);

  all_affine_ranking_functions_MS_2(ph_before, ph_after, c_mu_space);
  ok &= (c_mu_space == c_known_result);

//   all_affine_ranking_functions_PR(ph_after, nnc_mu_space);
//   ok &= (nnc_mu_space == nnc_known_result);

  all_affine_ranking_functions_PR_2(ph_before, ph_after, nnc_mu_space);
  ok &= (nnc_mu_space == nnc_known_result);

  print_constraints(ph_after, "*** ph_after ***");

  print_generators(c_known_result.minimized_generators(),
                   "*** c_known_result ***");
  print_generators(nnc_known_result.minimized_generators(),
                   "*** nnc_known_result ***");

  print_generators(c_mu_space.minimized_generators(), "*** c_mu_space ***");
  print_generators(nnc_mu_space.minimized_generators(), "*** nnc_mu_space ***");

  return ok;
}

// The expected space is derived from lower boundedness and a uniformly
// positive decrease, not the unit decrease used to normalize the MS result.
// Its last coordinate is the arbitrary additive constant of the ranking.
/* @verifies PPL-SPEC-001506
   @verifies PPL-SPEC-001513 */
template <typename PH>
bool
check_pr_space(const PH& before, const PH& after,
               const NNC_Polyhedron& expected) {
  bool ok = true;
  for (unsigned form = 0; form != 2; ++form) {
    PH input_before(before);
    PH input_after(after);
    if (form != 0) {
      input_before = PH(before.minimized_generators());
      input_after = PH(after.minimized_generators());
    }

    NNC_Polyhedron result;
    all_affine_ranking_functions_PR_2(input_before, input_after, result);
    nout << "PR coefficient space, input form " << form << "\n";
    print_constraints(result, "*** computed coefficient space ***");
    print_constraints(expected, "*** expected coefficient space ***");
    ok &= result.OK() && result == expected;

    // Supplement the exact oracle with the single-input API.  That input
    // orders the new coordinates first, followed by the old coordinates.
    PH joint(before.space_dimension());
    joint.concatenate_assign(input_before);
    joint.intersection_assign(input_after);
    NNC_Polyhedron single_result;
    all_affine_ranking_functions_PR(joint, single_result);
    ok &= single_result == expected;

    Generator witness(point());
    const bool found
      = one_affine_ranking_function_PR_2(input_before, input_after, witness);
    ok &= termination_test_PR_2(input_before, input_after) && found;
    if (found) {
      ok &= expected.relation_with(witness)
        .implies(Poly_Gen_Relation::subsumes());
    }
  }
  return ok;
}

/*!
  \brief Check strict half step loop has positive ranking slope.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
  @verifies PPL-SPEC-001512
  @verifies PPL-SPEC-001513
*/
bool
strict_half_step_loop_has_positive_ranking_slope() {
  const Variable x(0);
  const Variable old_x(1);

  // x > 1, x' = x - 1/2.  For a*x+c, the decrease is a/2,
  // so precisely a > 0 works; c has no effect on either requirement.
  NNC_Polyhedron before(1);
  before.add_constraint(x > 1);
  NNC_Polyhedron after(2);
  after.add_constraint(2*x == 2*old_x - 1);
  NNC_Polyhedron expected(2);
  expected.add_constraint(x > 0);
  return check_pr_space(before, after, expected);
}

/*!
  \brief Check two counter updates have exact decrease inequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
  @verifies PPL-SPEC-001512
  @verifies PPL-SPEC-001513
*/
bool
two_counter_updates_have_exact_decrease_inequality() {
  const Variable x(0);
  const Variable y(1);
  const Variable old_x(2);
  const Variable old_y(3);
  bool ok = true;

  // x,y >= 1, x' = x-1, y' = y+delta.  Lower boundedness of
  // a*x+b*y+c is equivalent to a,b >= 0, and its decrease is a-delta*b.
  const std::array<int, 3> deltas = {{-2, 0, 2}};
  for (const int delta : deltas) {
    C_Polyhedron before(2);
    before.add_constraint(x >= 1);
    before.add_constraint(y >= 1);
    C_Polyhedron after(4);
    after.add_constraint(x == old_x - 1);
    after.add_constraint(y == old_y + delta);
    NNC_Polyhedron expected(3);
    expected.add_constraint(x >= 0);
    expected.add_constraint(y >= 0);
    expected.add_constraint(x - delta*y > 0);
    nout << "second counter increment " << delta << "\n";
    ok &= check_pr_space(before, after, expected);
  }
  return ok;
}

/*!
  \brief Check unchanged free or fixed coordinate controls ranking
  coefficient.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
  @verifies PPL-SPEC-001512
  @verifies PPL-SPEC-001513
*/
bool
unchanged_free_or_fixed_coordinate_controls_ranking_coefficient() {
  const Variable x(0);
  const Variable y(1);
  const Variable old_x(2);
  const Variable old_y(3);
  bool ok = true;

  // An unchanged coordinate contributes nothing to the decrease.  Its
  // coefficient must be zero if it is free, but is unrestricted if fixed.
  for (unsigned fixed = 0; fixed != 2; ++fixed) {
    C_Polyhedron before(2);
    before.add_constraint(x >= 1);
    if (fixed != 0) {
      before.add_constraint(y == 3);
    }
    C_Polyhedron after(4);
    after.add_constraint(x == old_x - 1);
    after.add_constraint(y == old_y);
    NNC_Polyhedron expected(3);
    expected.add_constraint(x > 0);
    if (fixed == 0) {
      expected.add_constraint(y == 0);
    }
    nout << "unchanged coordinate fixed " << fixed << "\n";
    ok &= check_pr_space(before, after, expected);
  }
  return ok;
}

/*!
  \brief Check affine dependency allows negative ranking coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
  @verifies PPL-SPEC-001512
  @verifies PPL-SPEC-001513
*/
bool
affine_dependency_allows_negative_ranking_coefficients() {
  const Variable x(0);
  const Variable y(1);
  const Variable old_x(2);
  const Variable old_y(3);

  // On x >= 1, y = 2*x+3, a*x+b*y+c = (a+2*b)*x+3*b+c.
  // The update (x',y') = (x-1,y-2) decreases this by a+2*b.
  // Thus a+2*b > 0 is necessary and sufficient, even with negative a or b.
  C_Polyhedron before(2);
  before.add_constraint(x >= 1);
  before.add_constraint(y == 2*x + 3);
  C_Polyhedron after(4);
  after.add_constraint(x == old_x - 1);
  after.add_constraint(y == old_y - 2);
  NNC_Polyhedron expected(3);
  expected.add_constraint(x + 2*y > 0);
  return check_pr_space(before, after, expected);
}

// For f(x) = mu*x+c, MS returns D: f(x)-f(x') >= 1 and B: f(x) >= 0
// independently.  Expected spaces below follow by substitution and by the
// endpoints and unbounded directions of the guard, without another API oracle.
/*!
  @verifies PPL-SPEC-001510
*/
template <typename PH>
bool
check_ms_quasi_spaces(const char* name, const PH& before, const PH& after,
                      const C_Polyhedron& expected_d,
                      const C_Polyhedron& expected_b,
                      const C_Polyhedron* expected_ranking = nullptr) {
  const PH saved_before(before);
  const PH saved_after(after);
  PH joint(before.space_dimension());
  joint.concatenate_assign(before);
  joint.intersection_assign(after);
  const PH saved_joint(joint);
  bool ok = true;
  for (unsigned single = 0; single != 2; ++single) {
    // Both outputs must replace their previous dimensions and contents.
    C_Polyhedron decreasing(0, EMPTY);
    C_Polyhedron bounded(expected_b.space_dimension() + 1, EMPTY);
    if (single != 0) {
      all_affine_quasi_ranking_functions_MS(joint, decreasing, bounded);
    }
    else {
      all_affine_quasi_ranking_functions_MS_2(before, after,
                                             decreasing, bounded);
    }
    nout << name << (single != 0 ? ", single\n" : ", split\n");
    print_constraints(decreasing, "*** decreasing coefficients ***");
    print_constraints(bounded, "*** nonnegative coefficients ***");
    ok &= decreasing.OK() && bounded.OK()
      && decreasing.space_dimension() == expected_d.space_dimension()
      && bounded.space_dimension() == expected_b.space_dimension()
      && decreasing == expected_d && bounded == expected_b;

    if (expected_ranking != nullptr) {
      C_Polyhedron intersection(decreasing);
      intersection.intersection_assign(bounded);
      C_Polyhedron ranking(0, EMPTY);
      if (single != 0) {
        all_affine_ranking_functions_MS(joint, ranking);
      }
      else {
        all_affine_ranking_functions_MS_2(before, after, ranking);
      }
      ok &= intersection == *expected_ranking
        && ranking.OK()
        && ranking.space_dimension() == expected_ranking->space_dimension()
        && ranking == *expected_ranking;
    }
    ok &= before.OK() && after.OK() && joint.OK()
      && before == saved_before && after == saved_after && joint == saved_joint;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_closed_spaces() {
  const Variable a(0);
  const Variable b(1);
  const Variable c(2);
  const Variable old_x(1);
  bool ok = true;

  // x >= 1, x' = x-1: decrease = a; minimum value = a+c.
  C_Polyhedron before(1);
  before.add_constraint(a >= 1);
  C_Polyhedron after(2);
  after.add_constraint(a == old_x - 1);
  C_Polyhedron decreasing(2);
  decreasing.add_constraint(a >= 1);
  C_Polyhedron bounded(2);
  bounded.add_constraint(a >= 0);
  bounded.add_constraint(a + b >= 0);
  C_Polyhedron ranking(2);
  ranking.add_constraint(a >= 1);
  ranking.add_constraint(a + b >= 0);
  ok &= check_ms_quasi_spaces<C_Polyhedron>("guarded countdown",
           before, after, decreasing, bounded, &ranking);

  // Without a guard, B requires a=0.  D and B are nonempty but disjoint.
  before = C_Polyhedron(1);
  bounded = C_Polyhedron(2);
  bounded.add_constraint(a == 0);
  bounded.add_constraint(b >= 0);
  ranking = C_Polyhedron(2, EMPTY);
  ok &= check_ms_quasi_spaces<C_Polyhedron>("unguarded countdown",
           before, after, decreasing, bounded, &ranking);

  // x >= 0, x'=x: no unit decrease is possible, but zero belongs to B.
  before.add_constraint(a >= 0);
  after = C_Polyhedron(2);
  after.add_constraint(a == old_x);
  decreasing = C_Polyhedron(2, EMPTY);
  bounded = C_Polyhedron(2);
  bounded.add_constraint(a >= 0);
  bounded.add_constraint(b >= 0);
  ok &= check_ms_quasi_spaces<C_Polyhedron>("guarded identity",
           before, after, decreasing, bounded);

  // x <= -1, x'=x+1: decrease = -a; nonnegative values require
  // a <= 0 and endpoint value -a+c >= 0.
  before = C_Polyhedron(1);
  before.add_constraint(a <= -1);
  after = C_Polyhedron(2);
  after.add_constraint(a == old_x + 1);
  decreasing = C_Polyhedron(2);
  decreasing.add_constraint(a <= -1);
  bounded = C_Polyhedron(2);
  bounded.add_constraint(a <= 0);
  bounded.add_constraint(-a + b >= 0);
  ok &= check_ms_quasi_spaces<C_Polyhedron>("reversed countdown",
           before, after, decreasing, bounded);

  // x >= 1, y=2*x+3; (x',y')=(x-1,y-2).
  // f=(a+2*b)*x+3*b+c, so its minimum is a+5*b+c.
  before = C_Polyhedron(2);
  before.add_constraint(a >= 1);
  before.add_constraint(b == 2*a + 3);
  after = C_Polyhedron(4);
  after.add_constraint(a == Variable(2) - 1);
  after.add_constraint(b == Variable(3) - 2);
  decreasing = C_Polyhedron(3);
  decreasing.add_constraint(a + 2*b >= 1);
  bounded = C_Polyhedron(3);
  bounded.add_constraint(a + 2*b >= 0);
  bounded.add_constraint(a + 5*b + c >= 0);
  ok &= check_ms_quasi_spaces<C_Polyhedron>("coupled coordinates",
           before, after, decreasing, bounded);

  // x >= 0, y free; x'=x+y, y'=y-1.  The decrease is b-a*y,
  // while nonnegative values require b=0, a>=0, c>=0.
  // Yet x_k=x_0+k*y_0-k*(k-1)/2 eventually becomes negative: absence
  // of an affine ranking certificate does not establish nontermination.
  before = C_Polyhedron(2);
  before.add_constraint(a >= 0);
  after = C_Polyhedron(4);
  after.add_constraint(a == Variable(2) + Variable(3));
  after.add_constraint(b == Variable(3) - 1);
  decreasing = C_Polyhedron(3);
  decreasing.add_constraint(a == 0);
  decreasing.add_constraint(b >= 1);
  bounded = C_Polyhedron(3);
  bounded.add_constraint(a >= 0);
  bounded.add_constraint(b == 0);
  bounded.add_constraint(c >= 0);
  ranking = C_Polyhedron(3, EMPTY);
  ok &= check_ms_quasi_spaces<C_Polyhedron>("terminating triangular loop",
           before, after, decreasing, bounded, &ranking);
  return ok;
}

/* @verifies PPL-SPEC-001510 */
template <typename PH>
bool
check_ms_quasi_generator_directions() {
  const Variable a(0);
  const Variable b(1);
  const Variable c(2);

  // x<=-1, x'=x+1, old x<=-2: the actual guard is x<=-2.
  // For f(x)=a*x+b, decrease=-a and the minimum value is -2*a+b.
  PH before(1);
  before.add_constraint(a <= -1);
  PH after(2);
  after.add_constraint(a == b + 1);
  after.add_constraint(b <= -2);
  C_Polyhedron decreasing(2);
  decreasing.add_constraint(a <= -1);
  C_Polyhedron bounded(2);
  bounded.add_constraint(a <= 0);
  bounded.add_constraint(-2*a + b >= 0);
  C_Polyhedron ranking(2);
  ranking.add_constraint(a <= -1);
  ranking.add_constraint(-2*a + b >= 0);
  bool ok = check_ms_quasi_spaces<PH>("reversed countdown with old guard",
             before, after, decreasing, bounded, &ranking);

  // x>=1, y free; x'=x-1, y'=y-1, old x>=2.
  // Decrease=a+b.  Nonnegative values for every y require b=0;
  // their minimum is 2*a+c.  D has slope lineality direction (1,-1).
  before = PH(2);
  before.add_constraint(a >= 1);
  after = PH(4);
  after.add_constraint(a == Variable(2) - 1);
  after.add_constraint(b == Variable(3) - 1);
  after.add_constraint(Variable(2) >= 2);
  decreasing = C_Polyhedron(3);
  decreasing.add_constraint(a + b >= 1);
  bounded = C_Polyhedron(3);
  bounded.add_constraint(b == 0);
  bounded.add_constraint(a >= 0);
  bounded.add_constraint(2*a + c >= 0);
  ranking = C_Polyhedron(3);
  ranking.add_constraint(b == 0);
  ranking.add_constraint(a >= 1);
  ranking.add_constraint(2*a + c >= 0);
  ok &= check_ms_quasi_spaces<PH>("simultaneous decrement with old guard",
           before, after, decreasing, bounded, &ranking);

  // Keeping y fixed changes decrease to a.  D has lineality direction
  // (0,1); the guard and the nonnegative and full spaces are unchanged.
  after = PH(4);
  after.add_constraint(a == Variable(2) - 1);
  after.add_constraint(b == Variable(3));
  after.add_constraint(Variable(2) >= 2);
  decreasing = C_Polyhedron(3);
  decreasing.add_constraint(a >= 1);
  ok &= check_ms_quasi_spaces<PH>("stationary second coordinate with old guard",
           before, after, decreasing, bounded, &ranking);
  return ok;
}

/*!
  \brief Check ms quasi generator directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_generator_directions() {
  bool ok = check_ms_quasi_generator_directions<C_Polyhedron>();
  ok &= check_ms_quasi_generator_directions<NNC_Polyhedron>();
  return ok;
}

/*!
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_open_half_step() {
  const Variable a(0);
  const Variable c(1);
  // x > 1, x'=x-1/2: decrease = a/2.  Continuity requires the
  // nonnegative infimum a+c at the excluded endpoint x=1 too.
  NNC_Polyhedron before(1);
  before.add_constraint(a > 1);
  NNC_Polyhedron after(2);
  after.add_constraint(2*a == 2*c - 1);
  C_Polyhedron decreasing(2);
  decreasing.add_constraint(a >= 2);
  C_Polyhedron bounded(2);
  bounded.add_constraint(a >= 0);
  bounded.add_constraint(a + c >= 0);
  return check_ms_quasi_spaces<NNC_Polyhedron>("open half step",
           before, after, decreasing, bounded);
}

/*!
  \brief Check ms quasi strict bounded step.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_strict_bounded_step() {
  const Variable a(0);
  const Variable c(1);
  // 0 < x < 1/2, x'=x-1/4.  Its exact decrease is a/4, while
  // nonnegative values require c>=0 and the endpoint value a/2+c>=0.
  // The old-coordinate upper bound prevents the surjectivity shortcut;
  // strict feasibility must allow arbitrarily small positive margins.
  NNC_Polyhedron before(1);
  before.add_constraint(a > 0);
  NNC_Polyhedron after(2);
  after.add_constraint(2*c < 1);
  after.add_constraint(4*a == 4*c - 1);
  C_Polyhedron decreasing(2);
  decreasing.add_constraint(a >= 4);
  C_Polyhedron bounded(2);
  bounded.add_constraint(c >= 0);
  bounded.add_constraint(a + 2*c >= 0);
  C_Polyhedron ranking(2);
  ranking.add_constraint(a >= 4);
  ranking.add_constraint(c >= 0);
  return check_ms_quasi_spaces<NNC_Polyhedron>("strict bounded step",
           before, after, decreasing, bounded, &ranking);
}

/*!
  \brief Check ms quasi strict two sided step.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_strict_two_sided_step() {
  const Variable a(0);
  const Variable c(1);
  // x>=1, x-1<x'<x-1/2: positive decrease has infimum a/2.
  // Both strict rows use x', so their feasible positive margins must
  // be established together, without imposing a fixed unit margin.
  NNC_Polyhedron before(1);
  before.add_constraint(a >= 1);
  NNC_Polyhedron after(2);
  after.add_constraint(a > c - 1);
  after.add_constraint(2*a < 2*c - 1);
  C_Polyhedron decreasing(2);
  decreasing.add_constraint(a >= 2);
  C_Polyhedron bounded(2);
  bounded.add_constraint(a >= 0);
  bounded.add_constraint(a + c >= 0);
  C_Polyhedron ranking(2);
  ranking.add_constraint(a >= 2);
  ranking.add_constraint(a + c >= 0);
  return check_ms_quasi_spaces<NNC_Polyhedron>("strict two-sided step",
           before, after, decreasing, bounded, &ranking);
}

/*!
  @verifies PPL-SPEC-001510
*/
template <typename PH>
bool
check_ms_quasi_empty_transitions() {
  const C_Polyhedron universe(2);
  PH before(1, EMPTY);
  PH after(2);
  bool ok = check_ms_quasi_spaces<PH>("empty before", before, after,
                                      universe, universe, &universe);
  before = PH(1);
  after = PH(2, EMPTY);
  ok &= check_ms_quasi_spaces<PH>("empty after", before, after,
                                  universe, universe, &universe);

  // Each operand is nonempty, but their combined transition is empty.
  before.add_constraint(Variable(0) >= 1);
  after = PH(2);
  after.add_constraint(Variable(1) <= 0);
  ok &= !before.is_empty() && !after.is_empty();
  ok &= check_ms_quasi_spaces<PH>("incompatible operands", before, after,
                                  universe, universe, &universe);

  // Projected D may contain zero through combinations of rays even when
  // its generator system does not contain a point at zero.
  after.add_constraint(Variable(0) == Variable(1));
  ok &= !after.is_empty();
  ok &= check_ms_quasi_spaces<PH>("incompatible identity", before, after,
                                  universe, universe, &universe);

  // Both bounds use the same new coordinate; each admits every old x
  // separately, but together they contradict x>=1.  The free y also
  // detects a spurious bounded-space restriction from the empty input.
  before = PH(2);
  before.add_constraint(Variable(0) >= 1);
  after = PH(4);
  after.add_constraint(Variable(0) >= Variable(2));
  after.add_constraint(Variable(0) <= 0);
  after.add_constraint(Variable(1) == Variable(3));
  const C_Polyhedron universe3(3);
  ok &= check_ms_quasi_spaces<PH>("incompatible repeated new coordinate",
           before, after, universe3, universe3, &universe3);
  return ok;
}

/*!
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_empty_transitions() {
  bool ok = check_ms_quasi_empty_transitions<C_Polyhedron>();
  ok &= check_ms_quasi_empty_transitions<NNC_Polyhedron>();

  // The strict constraint makes the joint relation empty even though
  // closing the operands separately would admit old x=0.
  NNC_Polyhedron before(1);
  before.add_constraint(Variable(0) > 0);
  NNC_Polyhedron after(2);
  after.add_constraint(Variable(1) <= 0);
  const C_Polyhedron universe(2);
  ok &= check_ms_quasi_spaces<NNC_Polyhedron>("strictly incompatible operands",
           before, after, universe, universe, &universe);

  // Here even the weak relaxation is infeasible, as opposed to the
  // preceding strict boundary whose closure admitted old x=0.
  before.add_constraint(Variable(0) > 1);
  ok &= check_ms_quasi_spaces<NNC_Polyhedron>("strict incompatible closure",
           before, after, universe, universe, &universe);
  // Strictness can also come solely from the second operand.
  before = NNC_Polyhedron(1);
  before.add_constraint(Variable(0) <= 0);
  after = NNC_Polyhedron(2);
  after.add_constraint(Variable(1) > 0);
  ok &= check_ms_quasi_spaces<NNC_Polyhedron>("strict after operand",
           before, after, universe, universe, &universe);
  return ok;
}

/* @verifies PPL-SPEC-001510 */
template <typename PH>
bool
check_ms_quasi_zero_dimensions() {
  PH before(0);
  PH after(0);
  const C_Polyhedron decreasing(1, EMPTY);
  C_Polyhedron bounded(1);
  bounded.add_constraint(Variable(0) >= 0);
  bool ok = check_ms_quasi_spaces<PH>("nonempty zero dimensions",
                                      before, after, decreasing, bounded);
  after = PH(0, EMPTY);
  const C_Polyhedron universe(1);
  ok &= check_ms_quasi_spaces<PH>("empty zero dimensions", before, after,
                                  universe, universe, &universe);
  return ok;
}

/*!
  \brief Check ms quasi zero dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_zero_dimensions() {
  bool ok = check_ms_quasi_zero_dimensions<C_Polyhedron>();
  ok &= check_ms_quasi_zero_dimensions<NNC_Polyhedron>();
  return ok;
}

/*!
  @verifies PPL-SPEC-001510
*/
template <typename PH>
bool
check_ms_quasi_dimension_error(const PH& before, const PH& after,
                               bool single) {
  const PH saved_before(before);
  const PH saved_after(after);
  C_Polyhedron decreasing(2);
  decreasing.add_constraint(Variable(0) == 17);
  C_Polyhedron bounded(3, EMPTY);
  const C_Polyhedron saved_d(decreasing);
  const C_Polyhedron saved_b(bounded);
  bool caught = false;
  try {
    if (single) {
      all_affine_quasi_ranking_functions_MS(before, decreasing, bounded);
    }
    else {
      all_affine_quasi_ranking_functions_MS_2(before, after,
                                             decreasing, bounded);
    }
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << "\n";
    caught = true;
  }
  return caught && decreasing.OK() && bounded.OK()
    && decreasing == saved_d && bounded == saved_b
    && before.OK() && after.OK()
    && before == saved_before && after == saved_after;
}

/*!
  @verifies PPL-SPEC-001510
*/
template <typename PH>
bool
check_ms_quasi_dimension_errors() {
  // Validation must precede either empty shortcut and retain both outputs.
  bool ok = check_ms_quasi_dimension_error(PH(1), PH(0), true);
  ok &= check_ms_quasi_dimension_error(PH(3, EMPTY), PH(0), true);
  ok &= check_ms_quasi_dimension_error(PH(1), PH(3), false);
  ok &= check_ms_quasi_dimension_error(PH(2, EMPTY), PH(2), false);
  return ok;
}

/*!
  @verifies PPL-SPEC-001510
*/
bool
ms_quasi_dimension_errors() {
  bool ok = check_ms_quasi_dimension_errors<C_Polyhedron>();
  ok &= check_ms_quasi_dimension_errors<NNC_Polyhedron>();
  return ok;
}

/* @verifies PPL-SPEC-001506
   @verifies PPL-SPEC-001513 */
template <typename PH>
bool
check_appended_transition(bool strict) {
  const Variable x(0), y(1), old_x(3), old_y(4);
  PH before(3);
  before.add_constraint(strict ? x > 1 : x >= 1);
  before.add_constraint(y == 0);
  PH after(6);
  after.add_constraint(x == old_x - 1);
  after.add_constraint(y == old_y);

  C_Polyhedron expected(6);
  expected.add_constraint(old_x >= 1);
  expected.add_constraint(old_y == 0);
  expected.add_constraint(x == old_x - 1);
  expected.add_constraint(y == old_y);
  Constraint_System ordinary;
  Termination_Helpers::assign_all_inequalities_approximation
    (before, after, ordinary);
  Constraint_System preserving;
  const bool known_nonempty = Termination_Helpers
    ::assign_all_inequalities_approximation_preserving_emptiness
      (before, after, preserving);
  if (!known_nonempty || ordinary.space_dimension() != 6
      || preserving.space_dimension() != 6
      || ordinary.has_strict_inequalities() || ordinary.has_equalities()
      || preserving.has_strict_inequalities() || preserving.has_equalities()
      || C_Polyhedron(ordinary) != expected
      || C_Polyhedron(preserving) != expected) {
    return false;
  }

  // Tautological after systems must retain the shifted before dimensions,
  // and an inconsistent before system must still make the joint relation empty.
  const PH unconstrained_after(6);
  const PH empty_before(3, EMPTY);
  Constraint_System inconsistent;
  Termination_Helpers::assign_all_inequalities_approximation
    (empty_before, unconstrained_after, inconsistent);
  if (inconsistent.space_dimension() != 6
      || !C_Polyhedron(inconsistent).is_empty()) {
    return false;
  }

  // Relaxing a strict before guard rebuilds a closed constraint system;
  // copying a non-strict NNC after guard retains its epsilon dimension.
  // Bulk insertion must reconcile these two internal representations.
  PH guarded_after(6);
  guarded_after.add_constraint(x >= 0);
  Constraint_System mixed_topology;
  Termination_Helpers::assign_all_inequalities_approximation
    (before, guarded_after, mixed_topology);
  C_Polyhedron mixed_expected(6);
  mixed_expected.add_constraint(old_x >= 1);
  mixed_expected.add_constraint(old_y == 0);
  mixed_expected.add_constraint(x >= 0);
  if (mixed_topology.space_dimension() != 6
      || C_Polyhedron(mixed_topology) != mixed_expected) {
    return false;
  }
  Constraint_System mixed_preserving;
  const bool mixed_nonempty = Termination_Helpers
    ::assign_all_inequalities_approximation_preserving_emptiness
      (before, guarded_after, mixed_preserving);
  if (!mixed_nonempty || mixed_preserving.space_dimension() != 6
      || C_Polyhedron(mixed_preserving) != mixed_expected) {
    return false;
  }

  const PH zero_before(0), zero_after(0);
  Constraint_System zero;
  Termination_Helpers::assign_all_inequalities_approximation
    (zero_before, zero_after, zero);
  return zero.space_dimension() == 0 && C_Polyhedron(zero).is_universe();
}

/*!
  \brief Check appended transition systems.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001513
*/
bool
appended_transition_systems() {
  return check_appended_transition<C_Polyhedron>(false)
    && check_appended_transition<NNC_Polyhedron>(true);
}


// These declared Constraint_System entry points are exercised directly: the
// pointset wrappers can select different overloads. Variables are ordered as
// (new x, old x), while the result coordinates are (slope, constant).
/* @verifies PPL-SPEC-001506
   @verifies PPL-SPEC-001509 */
Constraint_System
closed_countdown_constraints(int guard, int decrement) {
  const Variable new_x(0), old_x(1);
  Constraint_System relation;
  relation.insert(old_x >= guard);
  relation.insert(new_x - old_x + decrement >= 0);
  relation.insert(old_x - new_x - decrement >= 0);
  return relation;
}

/*!
  \brief Check direct ms ranking countdown spaces.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
*/
bool
direct_ms_ranking_countdown_spaces() {
  const Variable a(0), c(1);
  for (int decrement : {1, 2}) {
    const Constraint_System relation = closed_countdown_constraints(3, decrement);
    const Constraint_System saved(relation);
    C_Polyhedron actual(5, EMPTY), expected(2);
    // f(x)-f(x-d)=a*d, and min_{x>=3}(a*x+c)=3*a+c
    // when a>=0. Unit decrease already entails positive slope.
    expected.add_constraint(decrement*a >= 1);
    expected.add_constraint(3*a + c >= 0);
    Implementation::Termination::all_affine_ranking_functions_MS(relation,
                                                                actual);
    if (actual != expected || actual.space_dimension() != 2 || !actual.OK()
        || C_Polyhedron(relation) != C_Polyhedron(saved)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check direct ms quasi countdown spaces.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001510
*/
bool
direct_ms_quasi_countdown_spaces() {
  const Variable a(0), c(1);
  for (int guard : {-2, 1}) {
    const Constraint_System relation = closed_countdown_constraints(guard, 2);
    C_Polyhedron decreasing(4, EMPTY), bounded(5, EMPTY);
    C_Polyhedron expected_decreasing(2), expected_bounded(2);
    // Decrease and boundedness are separate universal obligations: D has
    // 2*a>=1, whereas B permits slope zero and requires guard*a+c>=0.
    expected_decreasing.add_constraint(2*a >= 1);
    expected_bounded.add_constraint(a >= 0);
    expected_bounded.add_constraint(guard*a + c >= 0);
    Implementation::Termination::all_affine_quasi_ranking_functions_MS(
      relation, decreasing, bounded);
    if (decreasing != expected_decreasing || bounded != expected_bounded
        || decreasing.space_dimension() != 2 || bounded.space_dimension() != 2
        || !decreasing.OK() || !bounded.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check direct ms identity has no decreasing affine function.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001510
*/
bool
direct_ms_identity_has_no_decreasing_affine_function() {
  const Variable a(0), c(1);
  const Constraint_System relation = closed_countdown_constraints(1, 0);
  C_Polyhedron ranking(4), decreasing(3), bounded(5, EMPTY);
  C_Polyhedron expected_bounded(2);
  expected_bounded.add_constraint(a >= 0);
  expected_bounded.add_constraint(a + c >= 0);
  // An identity transition gives f(x)-f(x')=0 for every affine function,
  // so unit decrease is impossible, even though bounded functions exist.
  Implementation::Termination::all_affine_ranking_functions_MS(relation,
                                                              ranking);
  Implementation::Termination::all_affine_quasi_ranking_functions_MS(
    relation, decreasing, bounded);
  return ranking.space_dimension() == 2 && ranking.is_empty()
    && decreasing.space_dimension() == 2 && decreasing.is_empty()
    && bounded == expected_bounded
    && ranking.OK() && decreasing.OK() && bounded.OK();
}

/*!
  \brief Check direct ms empty constraints make both obligations vacuous.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001510
*/
bool
direct_ms_empty_constraints_make_both_obligations_vacuous() {
  const Variable old_x(1);
  for (bool constant_contradiction : {false, true}) {
    Constraint_System relation = closed_countdown_constraints(1, 1);
    if (constant_contradiction) {
      relation.insert(Linear_Expression(0) >= 1);
    }
    else {
      relation.insert(old_x <= 0);
    }
    C_Polyhedron ranking(5, EMPTY), decreasing(4, EMPTY), bounded(3, EMPTY);
    Implementation::Termination::all_affine_ranking_functions_MS(relation,
                                                                ranking);
    Implementation::Termination::all_affine_quasi_ranking_functions_MS(
      relation, decreasing, bounded);
    // There are no transitions: both universally quantified conditions
    // hold for every (a,c), including negative slopes and constants.
    if (ranking.space_dimension() != 2 || !ranking.is_universe()
        || decreasing.space_dimension() != 2 || !decreasing.is_universe()
        || bounded.space_dimension() != 2 || !bounded.is_universe()
        || !ranking.OK() || !decreasing.OK() || !bounded.OK()) {
      return false;
    }
  }
  return true;
}


// An odd-dimensional relation cannot be partitioned into equally many
// primed and unprimed coordinates. Rejection must preserve sets and outputs.
/* @verifies PPL-SPEC-001506 */
template <typename PSET, typename Operation, typename Untouched>
bool
ranking_rejects_odd_dimensions_for(Operation operation, Untouched untouched) {
  for (dimension_type dim : {1U, 3U, 5U}) {
    for (unsigned state = 0; state != 3; ++state) {
      PSET input(dim, state == 0 ? EMPTY : UNIVERSE);
      if (state == 2) {
        input.add_constraint(Variable(0) >= 0);
        input.add_constraint(Variable(0) <= 2);
      }
      const C_Polyhedron literal(input);
      bool caught = false;
      try { operation(input); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !untouched() || input.space_dimension() != dim
          || !input.OK() || C_Polyhedron(input) != literal)
        return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001506 */
template <typename Operation, typename Untouched>
bool
ranking_rejects_odd_dimensions(Operation operation, Untouched untouched) {
  return ranking_rejects_odd_dimensions_for<C_Polyhedron>(operation, untouched)
    && ranking_rejects_odd_dimensions_for<NNC_Polyhedron>(operation, untouched);
}

// The split representation requires after_dim=2*before_dim, including when
// either set is empty. The (0,1) and (1,0) cases test both zero-dimension sides.
/* @verifies PPL-SPEC-001506 */
template <typename PSET, typename Operation, typename Untouched>
bool
ranking_rejects_split_dimensions_for(Operation operation, Untouched untouched) {
  struct Dimensions {
    dimension_type before;
    dimension_type after;
  };
  const Dimensions dimensions[] = {
    {0, 1}, {1, 0}, {1, 1}, {1, 3}, {2, 3}, {2, 5}
  };
  for (const auto& pair : dimensions) {
    for (Degenerate_Element before_kind : {EMPTY, UNIVERSE}) {
      for (Degenerate_Element after_kind : {EMPTY, UNIVERSE}) {
        const PSET before(pair.before, before_kind), after(pair.after, after_kind);
        const C_Polyhedron saved_before(before), saved_after(after);
        bool caught = false;
        try { operation(before, after); }
        catch (const std::invalid_argument&) { caught = true; }
        if (!caught || !untouched() || before.space_dimension() != pair.before
            || after.space_dimension() != pair.after || !before.OK() || !after.OK()
            || C_Polyhedron(before) != saved_before
            || C_Polyhedron(after) != saved_after)
          return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001506 */
template <typename Operation, typename Untouched>
bool
ranking_rejects_split_dimensions(Operation operation, Untouched untouched) {
  return ranking_rejects_split_dimensions_for<C_Polyhedron>(operation, untouched)
    && ranking_rejects_split_dimensions_for<NNC_Polyhedron>(operation, untouched);
}

/*! \brief Builds a countdown transition with its before-state guard.
  @satisfies PPL-SPEC-001739 Constructs the complete guarded transition.
*/
C_Polyhedron
ranking_valid_countdown_relation() {
  const Variable next(0), old(1);
  C_Polyhedron relation(2);
  relation.add_constraint(old >= 0);
  relation.add_constraint(next == old-1);
  return relation;
}

/*! \brief Builds the before-state guard for the countdown transition.
  @satisfies PPL-SPEC-001739 Constructs the guard for the paired input.
*/
C_Polyhedron
ranking_valid_countdown_before() {
  C_Polyhedron before(1);
  before.add_constraint(Variable(0) >= 0);
  return before;
}

/*! \brief Builds the countdown update relation for the paired encoding.
  @satisfies PPL-SPEC-001739 Constructs the update for the paired input.
*/
C_Polyhedron
ranking_valid_countdown_after() {
  C_Polyhedron after(2);
  after.add_constraint(Variable(0) == Variable(1)-1);
  return after;
}

/*!
  \brief Check ms decision rejects odd dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_decision_rejects_odd_dimensions() {
  const bool rejected = ranking_rejects_odd_dimensions(
    [](const auto& input) { termination_test_MS(input); },
    []() { return true; });
  return rejected && termination_test_MS(ranking_valid_countdown_relation());
}

/*!
  \brief Check ms witness rejection preserves output odd.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001508
*/
bool
ms_witness_rejection_preserves_output_odd() {
  Generator witness = point(3*Variable(0)+5*Variable(1)+7*Variable(2));
  const Generator saved(witness);
  const bool rejected = ranking_rejects_odd_dimensions(
    [&witness](const auto& input) { one_affine_ranking_function_MS(input, witness); },
    [&witness, &saved]() { return witness == saved; });
  C_Polyhedron expected(2);
  expected.add_constraint(Variable(0) >= 1);
  expected.add_constraint(Variable(1) >= 0);
  return rejected && one_affine_ranking_function_MS(ranking_valid_countdown_relation(), witness)
    && witness.is_point() && witness.space_dimension() == 2
    && expected.relation_with(witness).implies(Poly_Gen_Relation::subsumes());
}

/*!
  \brief Check ms space rejection preserves output odd.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
*/
bool
ms_space_rejection_preserves_output_odd() {
  C_Polyhedron space(3);
  space.add_constraint(Variable(0) == 7);
  const C_Polyhedron saved(space);
  const bool rejected = ranking_rejects_odd_dimensions(
    [&space](const auto& input) { all_affine_ranking_functions_MS(input, space); },
    [&space, &saved]() { return space == saved; });
  C_Polyhedron expected(2);
  expected.add_constraint(Variable(0) >= 1);
  expected.add_constraint(Variable(1) >= 0);
  all_affine_ranking_functions_MS(ranking_valid_countdown_relation(), space);
  return rejected && space.OK() && space.space_dimension() == 2
    && space == expected;
}

/*!
  \brief Check ms decision rejects split dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_decision_rejects_split_dimensions() {
  const bool rejected = ranking_rejects_split_dimensions(
    [](const auto& before, const auto& after) { termination_test_MS_2(before, after); },
    []() { return true; });
  return rejected && termination_test_MS_2(ranking_valid_countdown_before(), ranking_valid_countdown_after());
}

/*!
  \brief Check ms witness rejection preserves output split.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001508
*/
bool
ms_witness_rejection_preserves_output_split() {
  Generator witness = point(3*Variable(0)+5*Variable(1)+7*Variable(2));
  const Generator saved(witness);
  const bool rejected = ranking_rejects_split_dimensions(
    [&witness](const auto& before, const auto& after) { one_affine_ranking_function_MS_2(before, after, witness); },
    [&witness, &saved]() { return witness == saved; });
  C_Polyhedron expected(2);
  expected.add_constraint(Variable(0) >= 1);
  expected.add_constraint(Variable(1) >= 0);
  return rejected && one_affine_ranking_function_MS_2(ranking_valid_countdown_before(), ranking_valid_countdown_after(), witness)
    && witness.is_point() && witness.space_dimension() == 2
    && expected.relation_with(witness).implies(Poly_Gen_Relation::subsumes());
}

/*!
  \brief Check ms space rejection preserves output split.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
*/
bool
ms_space_rejection_preserves_output_split() {
  C_Polyhedron space(3);
  space.add_constraint(Variable(0) == 7);
  const C_Polyhedron saved(space);
  const bool rejected = ranking_rejects_split_dimensions(
    [&space](const auto& before, const auto& after) { all_affine_ranking_functions_MS_2(before, after, space); },
    [&space, &saved]() { return space == saved; });
  C_Polyhedron expected(2);
  expected.add_constraint(Variable(0) >= 1);
  expected.add_constraint(Variable(1) >= 0);
  all_affine_ranking_functions_MS_2(ranking_valid_countdown_before(), ranking_valid_countdown_after(), space);
  return rejected && space.OK() && space.space_dimension() == 2
    && space == expected;
}


// Complete coefficient-space oracle for a rational guarded translation.
// Direction -1: x>=b, x'=x-step. Direction +1: x<=b, x'=x+step.
/* @verifies PPL-SPEC-001506
   @verifies PPL-SPEC-001507
   @verifies PPL-SPEC-001508
   @verifies PPL-SPEC-001509 */
template <typename PSET>
bool
ranking_guarded_ray_coefficients_for(int direction) {
  const Variable next(0), old(1), slope(0), constant(1);
  struct Rational_Step {
    int numerator;
    int denominator;
  };
  const Rational_Step steps[] = {{1, 1}, {2, 1}, {1, 2}};
  for (const auto& step : steps) {
    const int n = step.numerator, d = step.denominator;
    for (int b : {-2, 0, 3}) {
      Constraint_System before_cs, after_cs, relation_cs;
      before_cs.insert(direction < 0 ? next >= b : next <= b);
      after_cs.insert(d*next == d*old+direction*n);
      relation_cs.insert(direction < 0 ? old >= b : old <= b);
      relation_cs.insert(d*next == d*old+direction*n);
      const PSET before(before_cs), after(after_cs), relation(relation_cs);
      const C_Polyhedron saved_before(before), saved_after(after),
        saved_relation(relation);
      C_Polyhedron expected(2);
      expected.add_constraint(-direction*n*slope >= d);
      expected.add_constraint(b*slope+constant >= 0);
      for (bool split : {false, true}) {
        C_Polyhedron actual(5, EMPTY);
        Generator witness = point(3*Variable(0)+5*Variable(1)+7*Variable(2));
        if (split) {
          all_affine_ranking_functions_MS_2(before, after, actual);
        }
        else {
          all_affine_ranking_functions_MS(relation, actual);
        }
        const bool decision = split ? termination_test_MS_2(before, after)
                                    : termination_test_MS(relation);
        const bool found = split ? one_affine_ranking_function_MS_2(before, after, witness)
                                 : one_affine_ranking_function_MS(relation, witness);
        if (!decision || !found || actual.space_dimension() != 2
            || actual != expected || !actual.OK() || !witness.is_point()
            || witness.space_dimension() != 2
            || !expected.relation_with(witness)
                 .implies(Poly_Gen_Relation::subsumes())
            || !before.OK() || !after.OK() || !relation.OK()
            || C_Polyhedron(before) != saved_before
            || C_Polyhedron(after) != saved_after
            || C_Polyhedron(relation) != saved_relation)
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check ms descending ray coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
  @verifies PPL-SPEC-001508
  @verifies PPL-SPEC-001509
*/
bool
ms_descending_ray_coefficients() {
  return ranking_guarded_ray_coefficients_for<C_Polyhedron>(-1)
    && ranking_guarded_ray_coefficients_for<NNC_Polyhedron>(-1)
    && ranking_guarded_ray_coefficients_for<BD_Shape<mpq_class>>(-1)
    && ranking_guarded_ray_coefficients_for<Octagonal_Shape<mpq_class>>(-1);
}

/*!
  \brief Check ms ascending ray coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
  @verifies PPL-SPEC-001508
  @verifies PPL-SPEC-001509
*/
bool
ms_ascending_ray_coefficients() {
  return ranking_guarded_ray_coefficients_for<C_Polyhedron>(1)
    && ranking_guarded_ray_coefficients_for<NNC_Polyhedron>(1)
    && ranking_guarded_ray_coefficients_for<BD_Shape<mpq_class>>(1)
    && ranking_guarded_ray_coefficients_for<Octagonal_Shape<mpq_class>>(1);
}

// The two inequalities sum to 0>=1, so the relation is empty.
// Its Farkas image can have lines: cancellation of the opposite rows
// gives every slope along the selected coordinate, including zero.
// All ranking obligations are vacuous on an empty transition relation.
/*!
  \brief Check direct ms empty relation with line of slopes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
  @verifies PPL-SPEC-001510
*/
bool
direct_ms_empty_relation_with_line_of_slopes() {
  for (dimension_type n : {1U, 2U}) {
    for (dimension_type selected = 0; selected != n; ++selected) {
      const Variable next(selected), old(n + selected);
      for (int direction : {-1, 1}) {
        Constraint_System relation;
        relation.set_space_dimension(2*n);
        relation.insert(direction*(next - old) >= 1);
        relation.insert(direction*(next - old) <= 0);
        if (!C_Polyhedron(relation).is_empty())
          return false;
        C_Polyhedron ranking(5, EMPTY), decreasing(4, EMPTY), bounded(3, EMPTY);
        Implementation::Termination::all_affine_ranking_functions_MS(
          relation, ranking);
        Implementation::Termination::all_affine_quasi_ranking_functions_MS(
          relation, decreasing, bounded);
        for (const C_Polyhedron* result : {&ranking, &decreasing, &bounded}) {
          if (result->space_dimension() != n + 1 || !result->is_universe()
              || !result->OK())
            return false;
        }
      }
    }
  }
  return true;
}

} // namespace

/*! @verifies PPL-SPEC-001509
    @verifies PPL-SPEC-001510 */
static bool direct_ms_helper_preserves_vacuity_on_empty_transitions() {
  const Variable after(0);
  Constraint_System transition;
  transition.insert(after>=1);transition.insert(after<=0);
  transition.set_space_dimension(2);
  const Constraint_System saved(transition);
  C_Polyhedron decreasing(3,EMPTY),bounded(3,EMPTY);
  Implementation::Termination::all_affine_quasi_ranking_functions_MS(
    transition,decreasing,bounded);
  if (decreasing.space_dimension()!=2 || bounded.space_dimension()!=2
      || !decreasing.is_universe() || !bounded.is_universe() || transition!=saved)
    return false;
  // A decreasing first coordinate and a stuttering second coordinate leave
  // the second slope free in the decreasing space, while no state is bounded.
  const Variable next_a(0),next_b(1),before_a(2),before_b(3);
  Constraint_System nonempty;
  nonempty.insert(before_a-next_a>=1);
  nonempty.insert(next_b-before_b>=0);
  nonempty.insert(before_b-next_b>=0);
  const Constraint_System saved_nonempty(nonempty);
  Implementation::Termination::all_affine_quasi_ranking_functions_MS(
    nonempty,decreasing,bounded);
  C_Polyhedron expected_decreasing(3);
  expected_decreasing.add_constraint(Variable(0)>=1);
  C_Polyhedron expected_bounded(3);
  expected_bounded.add_constraint(Variable(0)==0);
  expected_bounded.add_constraint(Variable(1)==0);
  expected_bounded.add_constraint(Variable(2)>=0);
  return decreasing==expected_decreasing && bounded==expected_bounded
    && nonempty==saved_nonempty;
}

BEGIN_MAIN
  DO_TEST(direct_ms_helper_preserves_vacuity_on_empty_transitions);
  DO_TEST(universal_transition_has_no_termination_proof);
  DO_TEST(empty_transition_terminates_vacuously);
  DO_TEST(empty_post_relation_terminates_vacuously);
  DO_TEST(empty_precondition_terminates_vacuously);
  DO_TEST(universal_transition_has_no_ranking_witness);
  DO_TEST(empty_transition_has_ranking_witness);
  DO_TEST(empty_precondition_has_ranking_witness);
  DO_TEST(empty_post_relation_has_ranking_witness);
  DO_TEST(universal_transition_has_empty_ranking_space);
  DO_TEST(empty_transition_has_universal_ranking_space);
  DO_TEST(strict_half_step_loop_has_positive_ranking_slope);
  DO_TEST(two_counter_updates_have_exact_decrease_inequality);
  DO_TEST(unchanged_free_or_fixed_coordinate_controls_ranking_coefficient);
  DO_TEST(affine_dependency_allows_negative_ranking_coefficients);
  DO_TEST(ms_quasi_closed_spaces);
  DO_TEST(ms_quasi_generator_directions);
  DO_TEST(ms_quasi_open_half_step);
  DO_TEST(ms_quasi_strict_bounded_step);
  DO_TEST(ms_quasi_strict_two_sided_step);
  DO_TEST(ms_quasi_empty_transitions);
  DO_TEST(ms_quasi_zero_dimensions);
  DO_TEST(ms_quasi_dimension_errors);
  DO_TEST(appended_transition_systems);
  DO_TEST(direct_ms_ranking_countdown_spaces);
  DO_TEST(direct_ms_quasi_countdown_spaces);
  DO_TEST(direct_ms_identity_has_no_decreasing_affine_function);
  DO_TEST(direct_ms_empty_constraints_make_both_obligations_vacuous);
  DO_TEST(ms_decision_rejects_odd_dimensions);
  DO_TEST(ms_witness_rejection_preserves_output_odd);
  DO_TEST(ms_space_rejection_preserves_output_odd);
  DO_TEST(ms_decision_rejects_split_dimensions);
  DO_TEST(ms_witness_rejection_preserves_output_split);
  DO_TEST(ms_space_rejection_preserves_output_split);
  DO_TEST(ms_descending_ray_coefficients);
  DO_TEST(ms_ascending_ray_coefficients);
  DO_TEST(direct_ms_empty_relation_with_line_of_slopes);
END_MAIN
