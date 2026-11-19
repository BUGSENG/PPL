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

namespace {

/*!
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001509
*/
bool
ms_all_rankings_for_halving_loop() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(x1 >= 2);
  ph.add_constraint(2*xp1 + 1 >= x1);
  ph.add_constraint(2*xp1 <= x1);
  ph.add_constraint(xp2 == x2 + 1);
  ph.add_constraint(xp2 >= 1);

  C_Polyhedron mu_space;
  all_affine_ranking_functions_MS(ph, mu_space);

  print_constraints(mu_space, "*** mu_space ***");

  Variable mu1(0);
  Variable mu2(1);
  Variable mu0(2);
  C_Polyhedron known_result(3);
  known_result.add_constraint(mu1 - mu2 >= 1);
  known_result.add_constraint(mu0 + 2*mu1 >= 0);
  known_result.add_constraint(mu2 >= 0);

  print_constraints(known_result, "*** known_result ***");

  return known_result == mu_space;
}

/*!
  @verifies PPL-SPEC-001508
*/
bool
ms_ranking_witness_for_halving_loop() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(x1 >= 2);
  ph.add_constraint(2*xp1 + 1 >= x1);
  ph.add_constraint(2*xp1 <= x1);
  ph.add_constraint(xp2 == x2 + 1);
  ph.add_constraint(xp2 >= 1);

  Generator witness(point());
  one_affine_ranking_function_MS(ph, witness);

  print_generator(witness, "*** witness ***");

  Variable mu1(0);
  Variable mu2(1);
  Variable mu0(2);
  Generator known_result(point(0*mu0 + 1*mu1 + 0*mu2));

  print_generator(known_result, "*** known_result ***");

  return known_result == witness;
}

/*!
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_proves_halving_loop_termination() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(x1 >= 2);
  ph.add_constraint(2*xp1 + 1 >= x1);
  ph.add_constraint(2*xp1 <= x1);
  ph.add_constraint(xp2 == x2 + 1);
  ph.add_constraint(xp2 >= 1);

  return termination_test_MS(ph);
}

/*!
  @verifies PPL-SPEC-001513
*/
bool
pr_all_rankings_for_halving_loop() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(x1 >= 2);
  ph.add_constraint(2*xp1 + 1 >= x1);
  ph.add_constraint(2*xp1 <= x1);
  ph.add_constraint(xp2 == x2 + 1);
  ph.add_constraint(xp2 >= 1);

  NNC_Polyhedron mu_space;
  all_affine_ranking_functions_PR(ph, mu_space);

  print_constraints(mu_space, "*** mu_space ***");

  Variable mu1(0);
  Variable mu2(1);
  Variable mu0(2);
  NNC_Polyhedron known_result(3);
  known_result.add_constraint(mu1 - mu2 > 0);
  known_result.add_constraint(mu2 >= 0);

  print_constraints(known_result, "*** known_result ***");

  return known_result == mu_space;
}

/*!
  @verifies PPL-SPEC-001512
*/
bool
pr_ranking_witness_for_halving_loop() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(x1 >= 2);
  ph.add_constraint(2*xp1 + 1 >= x1);
  ph.add_constraint(2*xp1 <= x1);
  ph.add_constraint(xp2 == x2 + 1);
  ph.add_constraint(xp2 >= 1);

  Generator witness(point());
  one_affine_ranking_function_PR(ph, witness);

  print_generator(witness, "*** witness ***");

  Variable mu1(0);
  Variable mu2(1);
  Variable mu0(2);
  Generator known_result(point(0*mu0 + 2*mu1 + 0*mu2));

  print_generator(known_result, "*** known_result ***");

  return known_result == witness;
}

/*!
  @verifies PPL-SPEC-001511
*/
bool
pr_split_relation_proves_difference_decrease() {
  C_Polyhedron ph_before(2);
  {
    Variable x1(0);
    Variable x2(1);
    ph_before.add_constraint(-x1     <= -1);
    ph_before.add_constraint(x1 - x2 <=  0);
  }

  C_Polyhedron ph_after(4);
  {
    Variable xp1(0);
    Variable xp2(1);
    Variable x1(2);
    Variable x2(3);
    ph_after.add_constraint(x1 - x2 + xp2  <=  0);
    ph_after.add_constraint(-x1 + x2 - xp2 <=  0);
  }

  return termination_test_PR_2(ph_before, ph_after);
}

/*!
  \brief Check bd shape decrement loop terminates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
  @verifies PPL-SPEC-001511
*/
bool
bd_shape_decrement_loop_terminates() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  BD_Shape<int> bds(4);
  bds.add_constraint(x1 >= 2);
  bds.add_constraint(xp1 >= x1 - 2);
  bds.add_constraint(xp1 <= x1 - 1);
  bds.add_constraint(xp2 == x2 + 1);
  bds.add_constraint(xp2 >= 1);

  return termination_test_MS(bds) &&  termination_test_PR(bds);
}

/*!
  \brief Check ms proves decrement with fixed parameter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_proves_decrement_with_fixed_parameter() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(xp1 - x1 >= 0);
  ph.add_constraint(-xp1 + x1 >= 0);
  ph.add_constraint(-xp2 + x2 >= 1);
  ph.add_constraint(xp2 >= 0);
  ph.add_constraint(xp1 >= 1);

  return termination_test_MS(ph);
}

/*!
  \brief Check pr proves decrement with fixed parameter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
*/
bool
pr_proves_decrement_with_fixed_parameter() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(xp1 - x1 >= 0);
  ph.add_constraint(-xp1 + x1 >= 0);
  ph.add_constraint(-xp2 + x2 >= 1);
  ph.add_constraint(xp2 >= 0);
  ph.add_constraint(xp1 >= 1);

  return termination_test_PR(ph);
}

/*!
  \brief Check ms proves difference bound despite increment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_proves_difference_bound_despite_increment() {
  C_Polyhedron ph(10);
  {
    Variable x1(5);
    Variable x2(6);
    Variable x3(7);
    Variable x4(8);
    Variable x5(9);
    ph.add_constraint(x4 >= 0);
    ph.add_constraint(x2 - x3 - x4 >= 1);
  }

  {
    Variable x1(5);
    Variable x2(6);
    Variable x3(7);
    Variable x4(8);
    Variable x5(9);

    Variable xp1(0);
    Variable xp2(1);
    Variable xp3(2);
    Variable xp4(3);
    Variable xp5(4);

    ph.add_constraint(x4 - xp4 <= -1);
    ph.add_constraint(x3 == xp3);
    ph.add_constraint(x2 == xp2);
    ph.add_constraint(x1 == xp1);
  }

  return termination_test_MS(ph);
}

/*!
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_split_relation_proves_difference_bound() {
  C_Polyhedron ph_before(5);
  {
    Variable x1(0);
    Variable x2(1);
    Variable x3(2);
    Variable x4(3);
    Variable x5(4);
    ph_before.add_constraint(x4 >= 0);
    ph_before.add_constraint(x2 - x3 - x4 >= 1);
  }

  C_Polyhedron ph_after(10);
  {
    Variable x1(5);
    Variable x2(6);
    Variable x3(7);
    Variable x4(8);
    Variable x5(9);

    Variable xp1(0);
    Variable xp2(1);
    Variable xp3(2);
    Variable xp4(3);
    Variable xp5(4);

    ph_after.add_constraint(x4 - xp4 <= -1);
    ph_after.add_constraint(x3 == xp3);
    ph_after.add_constraint(x2 == xp2);
    ph_after.add_constraint(x1 == xp1);
  }

  return termination_test_MS_2(ph_before, ph_after);
}

/*!
  \brief Check ms split relation handles reset coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_split_relation_handles_reset_coordinate() {
  C_Polyhedron ph_before(2);
  {
    Variable x1(0);
    Variable x2(1);
    ph_before.add_constraint(x1 >= 1);
    ph_before.add_constraint(x2 <= 0);
  }

  C_Polyhedron ph_after(4);
  {
    Variable x1(2);
    Variable x2(3);

    Variable xp1(0);
    Variable xp2(1);

    ph_after.add_constraint(xp2 == 1);
    ph_after.add_constraint(x1 - xp1 >= 1);
  }

  return termination_test_MS_2(ph_before, ph_after);
}

/*!
  \brief Check pr split relation handles reset coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
*/
bool
pr_split_relation_handles_reset_coordinate() {
  C_Polyhedron ph_before(2);
  {
    Variable x1(0);
    Variable x2(1);
    ph_before.add_constraint(x1 >= 1);
    ph_before.add_constraint(x2 <= 0);
  }

  C_Polyhedron ph_after(4);
  {
    Variable x1(2);
    Variable x2(3);

    Variable xp1(0);
    Variable xp2(1);

    ph_after.add_constraint(xp2 == 1);
    ph_after.add_constraint(x1 - xp1 >= 1);
  }

  return termination_test_PR_2(ph_before, ph_after);
}

/*!
  \brief Check pr single relation handles reset coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
*/
bool
pr_single_relation_handles_reset_coordinate() {
  C_Polyhedron ph(4);
  {
    Variable x1(2);
    Variable x2(3);

    Variable xp1(0);
    Variable xp2(1);

    ph.add_constraint(xp2 == 1);
    ph.add_constraint(x1 >= 1);
    ph.add_constraint(x1 - xp1 >= 1);
    ph.add_constraint(x2 <= 0);
  }

  return termination_test_PR(ph);
}


/*!
  \brief Check ms rejects transition without guaranteed decrease.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_rejects_transition_without_guaranteed_decrease() {
  Variable xp1(0);
  Variable x1(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x1 >= 3);
  ph.add_constraint(xp1 >= 1);

  return !termination_test_MS(ph);
}

/*!
  @verifies PPL-SPEC-001511
*/
bool
pr_rejects_transition_without_guaranteed_decrease() {
  Variable xp1(0);
  Variable x1(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x1 >= 3);
  ph.add_constraint(xp1 >= 1);

  return !termination_test_PR(ph);
}

/*!
  \brief Check ms rejects fixed coordinate transition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001507
*/
bool
ms_rejects_fixed_coordinate_transition() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(x1 >= 1);
  ph.add_constraint(x2 >= 1);
  ph.add_constraint(x1 - x2 <= -1);
  ph.add_constraint(xp1 >= 1);
  ph.add_constraint(xp2 >= 1);
  ph.add_constraint(x1 == xp1);

  return !termination_test_MS(ph);
}

/*!
  \brief Check pr rejects fixed coordinate transition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
*/
bool
pr_rejects_fixed_coordinate_transition() {
  Variable xp1(0);
  Variable xp2(1);
  Variable x1(2);
  Variable x2(3);
  C_Polyhedron ph(4);
  ph.add_constraint(x1 >= 1);
  ph.add_constraint(x2 >= 1);
  ph.add_constraint(x1 - x2 <= -1);
  ph.add_constraint(xp1 >= 1);
  ph.add_constraint(xp2 >= 1);
  ph.add_constraint(x1 == xp1);

  return !termination_test_PR(ph);
}

/*!
  @verifies PPL-SPEC-001512
*/
bool
pr_witness_uses_difference_of_coordinates() {
  Variable D(0);
  Variable E(1);
  Variable F(2);
  Variable A(3);
  Variable B(4);
  Variable C(5);
  C_Polyhedron ph(6);

  ph.add_constraint(A == D);
  ph.add_constraint(B == E);
  ph.add_constraint(B - F >= 0);
  ph.add_constraint(A - F >= 0);
  ph.add_constraint(C >=0);
  ph.add_constraint(C - F <= -1);

  Generator witness(point());
  one_affine_ranking_function_PR(ph, witness);

  print_generator(witness, "*** witness ***");

  Variable mu1(0);
  Variable mu2(1);
  Variable mu3(2);
  Variable mu0(3);
  Generator known_result(point(0*mu0 + 1*mu1 - 1*mu3));

  print_generator(known_result, "*** known_result ***");

  return known_result == witness;
}

/*!
  @verifies PPL-SPEC-001508
*/
bool
ms_witness_uses_affine_offset_and_coordinate_difference() {
  Variable D(0);
  Variable E(1);
  Variable F(2);
  Variable A(3);
  Variable B(4);
  Variable C(5);
  C_Polyhedron ph(6);

  ph.add_constraint(A == D);
  ph.add_constraint(B == E);
  ph.add_constraint(B - F >= 0);
  ph.add_constraint(A - F >= 0);
  ph.add_constraint(C >=0);
  ph.add_constraint(C - F <= -1);

  Generator witness(point());
  if (!one_affine_ranking_function_MS(ph, witness)) {
    return false;
  }

  print_generator(witness, "*** witness ***");

  Variable mu1(0);
  Variable mu2(1);
  Variable mu3(2);
  Variable mu0(3);
  Generator known_result(point(-1*mu0 + 1*mu1 - 1*mu3));

  print_generator(known_result, "*** another valid witness ***");

  const auto satisfies_ranking_obligations = [&ph](const Generator& candidate) {
    if (!candidate.is_point() || candidate.space_dimension() != 4
        || candidate.divisor() <= 0) {
      return false;
    }
    Linear_Expression before(candidate.coefficient(Variable(3)));
    Linear_Expression after(before);
    for (dimension_type i = 0; i < 3; ++i) {
      before += candidate.coefficient(Variable(i))*Variable(i + 3);
      after += candidate.coefficient(Variable(i))*Variable(i);
    }
    // A positive divisor makes these integer inequalities equivalent to
    // nonnegativity and unit decrease of the rational affine function.
    return ph.relation_with(before >= 0)
      .implies(Poly_Con_Relation::is_included())
      && ph.relation_with(before - after >= candidate.divisor())
      .implies(Poly_Con_Relation::is_included());
  };

  return satisfies_ranking_obligations(witness)
    && satisfies_ranking_obligations(known_result)
    && !satisfies_ranking_obligations(point(0*mu0))
    && !satisfies_ranking_obligations(point(mu1 - mu3 - 2*mu0))
    && !satisfies_ranking_obligations(point(-mu1 + mu3 + 0*mu0));
}

/*!
  \brief Check pr rejects unconstrained transition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
*/
bool
pr_rejects_unconstrained_transition() {
  C_Polyhedron ph(2);
  return !termination_test_PR(ph);
}

/*!
  \brief Check pr all rankings handles unconstrained transition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001513
*/
bool
pr_all_rankings_handles_unconstrained_transition() {
  C_Polyhedron ph(2);
  NNC_Polyhedron mu_space;
  all_affine_ranking_functions_PR(ph, mu_space);

  print_constraints(ph, "*** ph ***");
  return ph.OK();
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

/* @verifies PPL-SPEC-001506 */
C_Polyhedron
ranking_valid_countdown_relation() {
  const Variable next(0), old(1);
  C_Polyhedron relation(2);
  relation.add_constraint(old >= 0);
  relation.add_constraint(next == old-1);
  return relation;
}

/* @verifies PPL-SPEC-001506 */
C_Polyhedron
ranking_valid_countdown_before() {
  C_Polyhedron before(1);
  before.add_constraint(Variable(0) >= 0);
  return before;
}

/* @verifies PPL-SPEC-001506 */
C_Polyhedron
ranking_valid_countdown_after() {
  C_Polyhedron after(2);
  after.add_constraint(Variable(0) == Variable(1)-1);
  return after;
}

/*!
  \brief Check pr decision rejects odd dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
*/
bool
pr_decision_rejects_odd_dimensions() {
  const bool rejected = ranking_rejects_odd_dimensions(
    [](const auto& input) { termination_test_PR(input); },
    []() { return true; });
  return rejected && termination_test_PR(ranking_valid_countdown_relation());
}

/*!
  \brief Check pr witness rejection preserves output odd.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001512
*/
bool
pr_witness_rejection_preserves_output_odd() {
  Generator witness = point(3*Variable(0)+5*Variable(1)+7*Variable(2));
  const Generator saved(witness);
  const bool rejected = ranking_rejects_odd_dimensions(
    [&witness](const auto& input) { one_affine_ranking_function_PR(input, witness); },
    [&witness, &saved]() { return witness == saved; });
  NNC_Polyhedron expected(2);
  expected.add_constraint(Variable(0) > 0);
  return rejected && one_affine_ranking_function_PR(ranking_valid_countdown_relation(), witness)
    && witness.is_point() && witness.space_dimension() == 2
    && expected.relation_with(witness).implies(Poly_Gen_Relation::subsumes());
}

/*!
  \brief Check pr space rejection preserves output odd.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001513
*/
bool
pr_space_rejection_preserves_output_odd() {
  NNC_Polyhedron space(3);
  space.add_constraint(Variable(0) > 7);
  const NNC_Polyhedron saved(space);
  const bool rejected = ranking_rejects_odd_dimensions(
    [&space](const auto& input) { all_affine_ranking_functions_PR(input, space); },
    [&space, &saved]() { return space == saved; });
  NNC_Polyhedron expected(2);
  expected.add_constraint(Variable(0) > 0);
  all_affine_ranking_functions_PR(ranking_valid_countdown_relation(), space);
  return rejected && space.OK() && space.space_dimension() == 2
    && space == expected;
}

/*!
  \brief Check pr decision rejects split dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
*/
bool
pr_decision_rejects_split_dimensions() {
  const bool rejected = ranking_rejects_split_dimensions(
    [](const auto& before, const auto& after) { termination_test_PR_2(before, after); },
    []() { return true; });
  return rejected && termination_test_PR_2(ranking_valid_countdown_before(), ranking_valid_countdown_after());
}

/*!
  \brief Check pr witness rejection preserves output split.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001512
*/
bool
pr_witness_rejection_preserves_output_split() {
  Generator witness = point(3*Variable(0)+5*Variable(1)+7*Variable(2));
  const Generator saved(witness);
  const bool rejected = ranking_rejects_split_dimensions(
    [&witness](const auto& before, const auto& after) { one_affine_ranking_function_PR_2(before, after, witness); },
    [&witness, &saved]() { return witness == saved; });
  NNC_Polyhedron expected(2);
  expected.add_constraint(Variable(0) > 0);
  return rejected && one_affine_ranking_function_PR_2(ranking_valid_countdown_before(), ranking_valid_countdown_after(), witness)
    && witness.is_point() && witness.space_dimension() == 2
    && expected.relation_with(witness).implies(Poly_Gen_Relation::subsumes());
}

/*!
  \brief Check pr space rejection preserves output split.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001513
*/
bool
pr_space_rejection_preserves_output_split() {
  NNC_Polyhedron space(3);
  space.add_constraint(Variable(0) > 7);
  const NNC_Polyhedron saved(space);
  const bool rejected = ranking_rejects_split_dimensions(
    [&space](const auto& before, const auto& after) { all_affine_ranking_functions_PR_2(before, after, space); },
    [&space, &saved]() { return space == saved; });
  NNC_Polyhedron expected(2);
  expected.add_constraint(Variable(0) > 0);
  all_affine_ranking_functions_PR_2(ranking_valid_countdown_before(), ranking_valid_countdown_after(), space);
  return rejected && space.OK() && space.space_dimension() == 2
    && space == expected;
}


// Complete coefficient-space oracle for a rational guarded translation.
// Direction -1: x>=b, x'=x-step. Direction +1: x<=b, x'=x+step.
/*!
  @verifies PPL-SPEC-001513
*/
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
      NNC_Polyhedron expected(2);
      expected.add_constraint(-direction*slope > 0);
      for (bool split : {false, true}) {
        NNC_Polyhedron actual(5, EMPTY);
        Generator witness = point(3*Variable(0)+5*Variable(1)+7*Variable(2));
        if (split) {
          all_affine_ranking_functions_PR_2(before, after, actual);
        }
        else {
          all_affine_ranking_functions_PR(relation, actual);
        }
        const bool decision = split ? termination_test_PR_2(before, after)
                                    : termination_test_PR(relation);
        const bool found = split ? one_affine_ranking_function_PR_2(before, after, witness)
                                 : one_affine_ranking_function_PR(relation, witness);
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
  @verifies PPL-SPEC-001513
*/
bool
pr_descending_ray_coefficients() {
  return ranking_guarded_ray_coefficients_for<C_Polyhedron>(-1)
    && ranking_guarded_ray_coefficients_for<NNC_Polyhedron>(-1)
    && ranking_guarded_ray_coefficients_for<BD_Shape<mpq_class>>(-1)
    && ranking_guarded_ray_coefficients_for<Octagonal_Shape<mpq_class>>(-1);
}

/*!
  \brief Check pr ascending ray coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
  @verifies PPL-SPEC-001512
  @verifies PPL-SPEC-001513
*/
bool
pr_ascending_ray_coefficients() {
  return ranking_guarded_ray_coefficients_for<C_Polyhedron>(1)
    && ranking_guarded_ray_coefficients_for<NNC_Polyhedron>(1)
    && ranking_guarded_ray_coefficients_for<BD_Shape<mpq_class>>(1)
    && ranking_guarded_ray_coefficients_for<Octagonal_Shape<mpq_class>>(1);
}

// Every nonempty relation here contains a stuttering transition (x,x).
// Any affine f has f(x)-f(x)=0, excluding the strict decrease required
// by a Podelski--Rybalchenko ranking certificate, independently of its slope.
/* @verifies PPL-SPEC-001506
   @verifies PPL-SPEC-001511
   @verifies PPL-SPEC-001512
   @verifies PPL-SPEC-001513 */
template <typename PSET>
bool
pr_no_ranking_for_stuttering_relation(const PSET& relation,
                                      const PSET& before,
                                      const PSET& after) {
  const C_Polyhedron saved_relation(relation), saved_before(before),
    saved_after(after);
  if (relation.is_empty() || before.is_empty() || after.is_empty())
    return false;
  for (bool split : {false, true}) {
    NNC_Polyhedron result(5);
    result.add_constraint(Variable(0) == 7);
    Generator witness = point(3*Variable(0) + 5*Variable(1));
    bool found;
    bool decision;
    if (split) {
      all_affine_ranking_functions_PR_2(before, after, result);
      decision = termination_test_PR_2(before, after);
      found = one_affine_ranking_function_PR_2(before, after, witness);
    }
    else {
      all_affine_ranking_functions_PR(relation, result);
      decision = termination_test_PR(relation);
      found = one_affine_ranking_function_PR(relation, witness);
    }
    if (decision || found || !result.is_empty() || !result.OK()
        || result.space_dimension() != before.space_dimension() + 1
        || C_Polyhedron(relation) != saved_relation
        || C_Polyhedron(before) != saved_before
        || C_Polyhedron(after) != saved_after
        || !relation.OK() || !before.OK() || !after.OK())
      return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001511
   @verifies PPL-SPEC-001512
   @verifies PPL-SPEC-001513 */
template <typename PSET>
bool
pr_identity_has_no_ranking_for() {
  const Variable next(0), old(1);
  Constraint_System after_cs;
  after_cs.insert(next == old);
  const PSET after(after_cs);
  for (int guard : {-2, 0, 3}) {
    for (bool bounded : {false, true}) {
      Constraint_System before_cs, relation_cs(after_cs);
      before_cs.insert(next >= guard);
      relation_cs.insert(old >= guard);
      if (bounded) {
        before_cs.insert(next <= guard + 2);
        relation_cs.insert(old <= guard + 2);
      }
      if (!pr_no_ranking_for_stuttering_relation(
            PSET(relation_cs), PSET(before_cs), after))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check pr guarded identity has no ranking.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
  @verifies PPL-SPEC-001512
  @verifies PPL-SPEC-001513
*/
bool
pr_guarded_identity_has_no_ranking() {
  return pr_identity_has_no_ranking_for<C_Polyhedron>()
    && pr_identity_has_no_ranking_for<NNC_Polyhedron>()
    && pr_identity_has_no_ranking_for<BD_Shape<mpq_class>>()
    && pr_identity_has_no_ranking_for<Octagonal_Shape<mpq_class>>();
}

// A nondeterministic step may decrease, but also permits zero decrease.
// One possible stuttering transition rules out strict affine ranking;
// a descending execution chosen from the relation is insufficient.
/* @verifies PPL-SPEC-001511
   @verifies PPL-SPEC-001512
   @verifies PPL-SPEC-001513 */
template <typename PSET>
bool
pr_optional_step_has_no_ranking_for() {
  const Variable next(0), old(1);
  for (int direction : {-1, 1}) {
    Constraint_System before_cs, after_cs, relation_cs;
    before_cs.insert(direction < 0 ? next >= 0 : next <= 0);
    after_cs.insert(direction*(next - old) >= 0);
    after_cs.insert(direction*(next - old) <= 1);
    relation_cs = after_cs;
    relation_cs.insert(direction < 0 ? old >= 0 : old <= 0);
    if (!pr_no_ranking_for_stuttering_relation(
          PSET(relation_cs), PSET(before_cs), PSET(after_cs)))
      return false;
  }
  return true;
}

/*!
  \brief Check pr optional step has no ranking.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001506
  @verifies PPL-SPEC-001511
  @verifies PPL-SPEC-001512
  @verifies PPL-SPEC-001513
*/
bool
pr_optional_step_has_no_ranking() {
  return pr_optional_step_has_no_ranking_for<C_Polyhedron>()
    && pr_optional_step_has_no_ranking_for<NNC_Polyhedron>()
    && pr_optional_step_has_no_ranking_for<BD_Shape<mpq_class>>()
    && pr_optional_step_has_no_ranking_for<Octagonal_Shape<mpq_class>>();
}


// An empty transition relation has no ranking obligations. Every affine
// coefficient tuple is allowed, including the constant at dimension zero.
/*!
  @verifies PPL-SPEC-001513
*/
template <typename PSET>
bool
pr_empty_relation_space_for(bool latent) {
  for (dimension_type n : {0U, 1U, 2U, 3U}) {
    if (latent && n == 0)
      continue;
    PSET input(2*n, latent ? UNIVERSE : EMPTY);
    if (latent) {
      input.add_constraint(Variable(0) >= 1);
      input.add_constraint(Variable(0) <= 0);
    }
    // Do not query input emptiness before calling the public operation.
    const PSET saved(input);
    NNC_Polyhedron actual(5, EMPTY);
    all_affine_ranking_functions_PR(input, actual);
    const NNC_Polyhedron expected(n + 1, UNIVERSE);
    Generator witness(point(7*Variable(4)));
    if (actual.space_dimension() != n + 1 || actual != expected
        || !actual.OK() || !termination_test_PR(input)
        || !one_affine_ranking_function_PR(input, witness)
        || !witness.is_point() || witness.space_dimension() != n + 1
        || !input.OK() || input != saved)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001513
*/
bool
pr_explicit_empty_relation_spaces() {
  return pr_empty_relation_space_for<C_Polyhedron>(false)
    && pr_empty_relation_space_for<NNC_Polyhedron>(false)
    && pr_empty_relation_space_for<BD_Shape<mpq_class>>(false)
    && pr_empty_relation_space_for<Octagonal_Shape<mpq_class>>(false);
}

/*!
  @verifies PPL-SPEC-001513
*/
bool
pr_latent_empty_relation_spaces() {
  return pr_empty_relation_space_for<C_Polyhedron>(true)
    && pr_empty_relation_space_for<NNC_Polyhedron>(true)
    && pr_empty_relation_space_for<BD_Shape<mpq_class>>(true)
    && pr_empty_relation_space_for<Octagonal_Shape<mpq_class>>(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(ms_all_rankings_for_halving_loop);
  DO_TEST(ms_ranking_witness_for_halving_loop);
  DO_TEST(ms_proves_halving_loop_termination);
  DO_TEST(pr_all_rankings_for_halving_loop);
  DO_TEST(pr_ranking_witness_for_halving_loop);
  DO_TEST(pr_split_relation_proves_difference_decrease);
  DO_TEST(bd_shape_decrement_loop_terminates);
  DO_TEST(ms_proves_decrement_with_fixed_parameter);
  DO_TEST(pr_proves_decrement_with_fixed_parameter);
  DO_TEST(ms_proves_difference_bound_despite_increment);
  DO_TEST(ms_split_relation_proves_difference_bound);
  DO_TEST(ms_split_relation_handles_reset_coordinate);
  DO_TEST(pr_split_relation_handles_reset_coordinate);
  DO_TEST(pr_single_relation_handles_reset_coordinate);
  DO_TEST(ms_rejects_transition_without_guaranteed_decrease);
  DO_TEST(pr_rejects_transition_without_guaranteed_decrease);
  DO_TEST(ms_rejects_fixed_coordinate_transition);
  DO_TEST(pr_rejects_fixed_coordinate_transition);
  DO_TEST(pr_witness_uses_difference_of_coordinates);
  DO_TEST(ms_witness_uses_affine_offset_and_coordinate_difference);
  DO_TEST(pr_rejects_unconstrained_transition);
  DO_TEST(pr_all_rankings_handles_unconstrained_transition);
  DO_TEST(pr_decision_rejects_odd_dimensions);
  DO_TEST(pr_witness_rejection_preserves_output_odd);
  DO_TEST(pr_space_rejection_preserves_output_odd);
  DO_TEST(pr_decision_rejects_split_dimensions);
  DO_TEST(pr_witness_rejection_preserves_output_split);
  DO_TEST(pr_space_rejection_preserves_output_split);
  DO_TEST(pr_descending_ray_coefficients);
  DO_TEST(pr_ascending_ray_coefficients);
  DO_TEST(pr_guarded_identity_has_no_ranking);
  DO_TEST(pr_optional_step_has_no_ranking);
  DO_TEST(pr_explicit_empty_relation_spaces);
  DO_TEST(pr_latent_empty_relation_spaces);
END_MAIN
