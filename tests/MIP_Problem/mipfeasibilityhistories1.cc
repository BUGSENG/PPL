/* Test the MIP_Problem class.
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
#include <algorithm>
#include <array>
#include <iterator>
#include <sstream>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001470
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001478
  @verifies PPL-SPEC-001479
*/
const MIP_Problem::Control_Parameter_Value pricings[] = {
  MIP_Problem::PRICING_TEXTBOOK, MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
  MIP_Problem::PRICING_STEEPEST_EDGE_EXACT};

/*!
  @verifies PPL-SPEC-001470
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
literal_pair(const MIP_Problem& problem, Variable a, Variable b, int a_value,
             int b_value) {
  const Generator& p = problem.feasible_point();
  return p.OK() && p.is_point() && p.divisor() > 0 &&
         p.coefficient(a) == a_value * p.divisor() &&
         p.coefficient(b) == b_value * p.divisor();
}

/*!
  @verifies PPL-SPEC-001470
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001478
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001482
*/
bool
literal_optimum(const MIP_Problem& problem, int expected) {
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()) {
    return false;
  }
  Coefficient numerator;
  Coefficient denominator;
  problem.optimal_value(numerator, denominator);
  return denominator > 0 && numerator == expected * denominator;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
feasibility_does_not_store_branch_constraints() {
  const Variable x(0);
  const Variables_Set integers(x);
  for (const bool feasible : {false, true}) {
    // The real interval is either [1/3, 2/3] or [1/2, 3/2].
    const std::array<Constraint, 2> rows = feasible
      ? std::array<Constraint, 2>{2*x >= 1, 2*x <= 3}
      : std::array<Constraint, 2>{3*x >= 1, 3*x <= 2};
    const auto check_rows = [&](const MIP_Problem& model) {
      return std::equal(rows.begin(), rows.end(), model.constraints_begin(),
                        model.constraints_end(),
                        [](const Constraint& a, const Constraint& b) {
                          return a.is_equal_to(b);
                        })
        && model.integer_space_dimensions() == integers
        && model.objective_function().is_equal_to(x);
    };
    for (const auto pricing : pricings) {
      MIP_Problem problem(1);
      for (const Constraint& row : rows) {
        problem.add_constraint(row);
      }
      problem.add_to_integer_space_dimensions(integers);
      problem.set_objective_function(x);
      problem.set_control_parameter(pricing);

      const MIP_Problem& model = problem;
      if (model.is_satisfiable() != feasible || !model.OK()
          || !check_rows(model) || model.is_satisfiable() != feasible) {
        return false;
      }
      std::stringstream snapshot;
      model.ascii_dump(snapshot);
      MIP_Problem reloaded;
      if (!reloaded.ascii_load(snapshot) || !reloaded.OK()
          || !check_rows(reloaded) || reloaded.is_satisfiable() != feasible) {
        return false;
      }
      if (feasible
          ? !literal_optimum(model, 1) || !literal_optimum(reloaded, 1)
          : model.solve() != UNFEASIBLE_MIP_PROBLEM
            || reloaded.solve() != UNFEASIBLE_MIP_PROBLEM) {
        return false;
      }
      if (!check_rows(model) || !check_rows(reloaded)) {
        return false;
      }
    }
  }
  return true;
}

// 2*A-B=1 and 0<=B<=1 imply 1/2<=A<=1. Integral A forces (1,1).
/*!
  \brief Check first integer feasibility has literal positive witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
first_integer_feasibility_has_literal_positive_witness() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(2 * A - B == 1);
  constraints.insert(B >= 0);
  constraints.insert(B <= 1);
  for (const auto pricing : pricings) {
    MIP_Problem problem(2, constraints, B, MAXIMIZATION);
    problem.add_to_integer_space_dimensions(Variables_Set(A));
    problem.set_control_parameter(pricing);
    if (!problem.is_satisfiable() || !problem.is_satisfiable() ||
        !literal_pair(problem, A, B, 1, 1) || !literal_optimum(problem, 1) ||
        !literal_pair(problem, A, B, 1, 1)) {
      return false;
    }
  }
  return true;
}

// Reflecting A gives -1<=A<=-1/2 and the unique integral point (-1,1).
/*!
  \brief Check first integer feasibility has literal negative witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
first_integer_feasibility_has_literal_negative_witness() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(2 * A + B == -1);
  constraints.insert(B >= 0);
  constraints.insert(B <= 1);
  for (const auto pricing : pricings) {
    MIP_Problem problem(2, constraints, A, MINIMIZATION);
    problem.add_to_integer_space_dimensions(Variables_Set(A));
    problem.set_control_parameter(pricing);
    if (!problem.is_satisfiable() || !literal_pair(problem, A, B, -1, 1) ||
        !literal_optimum(problem, -1)) {
      return false;
    }
    problem.set_objective_function(-A + B);
    problem.set_optimization_mode(MAXIMIZATION);
    if (!literal_optimum(problem, 2) || !literal_pair(problem, A, B, -1, 1)) {
      return false;
    }
  }
  return true;
}

// Renumbering the constrained coordinates leaves unused dimensions free.
/*!
  \brief Check first integer feasibility survives sparse coordinate
  numbering.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
first_integer_feasibility_survives_sparse_coordinate_numbering() {
  const Variable A(5);
  const Variable B(2);
  Constraint_System constraints;
  constraints.insert(2 * A - B == 1);
  constraints.insert(B >= 0);
  constraints.insert(B <= 1);
  for (const auto pricing : pricings) {
    MIP_Problem problem(6, constraints, B - A, MAXIMIZATION);
    problem.add_to_integer_space_dimensions(Variables_Set(A));
    problem.set_control_parameter(pricing);
    if (!problem.is_satisfiable() || problem.space_dimension() != 6 ||
        !literal_pair(problem, A, B, 1, 1) || !literal_optimum(problem, 0)) {
      return false;
    }
  }
  return true;
}

// The initial integer points are (1,1),(2,3). B<=2 leaves only (1,1),
// and B<=0 then makes the equation require the noninteger value A=1/2.
/*!
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
pending_cuts_recheck_the_first_feasibility_witness() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(2 * A - B == 1);
  constraints.insert(B >= 0);
  constraints.insert(B <= 3);
  for (const auto pricing : pricings) {
    MIP_Problem problem(2, constraints, B, MAXIMIZATION);
    problem.add_to_integer_space_dimensions(Variables_Set(A));
    problem.set_control_parameter(pricing);
    if (!problem.is_satisfiable() || !problem.OK()) {
      return false;
    }
    const Generator& p = problem.feasible_point();
    if (!(p == point(A + B) || p == point(2 * A + 3 * B))) {
      return false;
    }
    problem.add_constraint(B <= 2);
    if (!problem.is_satisfiable() || !literal_pair(problem, A, B, 1, 1)) {
      return false;
    }
    problem.add_constraint(B <= 0);
    if (problem.is_satisfiable() || !problem.OK() ||
        problem.solve() != UNFEASIBLE_MIP_PROBLEM) {
      return false;
    }
  }
  return true;
}

// A real feasibility witness need not be integral. Adding integrality
// changes the admissible set to the singleton (1,1), before optimization.
/*!
  \brief Check pending integrality rechecks a real feasibility history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
pending_integrality_rechecks_a_real_feasibility_history() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(2 * A - B == 1);
  constraints.insert(B >= 0);
  constraints.insert(B <= 1);
  for (const auto pricing : pricings) {
    MIP_Problem problem(2, constraints, A, MINIMIZATION);
    problem.set_control_parameter(pricing);
    if (!problem.is_satisfiable() || !problem.OK()) {
      return false;
    }
    problem.add_to_integer_space_dimensions(Variables_Set(A));
    if (!problem.is_satisfiable() || !literal_pair(problem, A, B, 1, 1) ||
        !literal_optimum(problem, 1)) {
      return false;
    }
  }
  return true;
}

// Copy, assignment and swap must preserve the cached feasible integer point,
// while pending constraints subsequently added to the source stay local.
/*!
  @verifies PPL-SPEC-001470
  @verifies PPL-SPEC-001478
*/
bool
first_integer_witness_is_preserved_by_owned_copy_histories() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(2 * A - B == 1);
  constraints.insert(B >= 0);
  constraints.insert(B <= 1);
  for (const auto pricing : pricings) {
    MIP_Problem source(2, constraints, B, MAXIMIZATION);
    source.add_to_integer_space_dimensions(Variables_Set(A));
    source.set_control_parameter(pricing);
    if (!source.is_satisfiable()) {
      return false;
    }
    MIP_Problem copied(source);
    MIP_Problem assigned;
    assigned = source;
    MIP_Problem swapped;
    swap(swapped, copied);
    source.add_constraint(B <= 0);
    if (source.is_satisfiable() || copied.space_dimension() != 0 ||
        !assigned.is_satisfiable() || !swapped.is_satisfiable() ||
        !literal_pair(assigned, A, B, 1, 1) ||
        !literal_pair(swapped, A, B, 1, 1) || !literal_optimum(assigned, 1) ||
        !literal_optimum(swapped, 1)) {
      return false;
    }
  }
  return true;
}

// With B>=0 and free A, the rays (t,0) prove all four nonzero A
// objectives unbounded. Asking feasibility first must not cache an optimum.
/*!
  \brief Check first feasibility preserves both free objective directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
first_feasibility_preserves_both_free_objective_directions() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(B >= 0);
  for (const auto pricing : pricings) {
    for (const int sign : {-1, 1}) {
      for (const auto mode : {MINIMIZATION, MAXIMIZATION}) {
        MIP_Problem problem(2, constraints, sign * A, mode);
        problem.set_control_parameter(pricing);
        if (!problem.is_satisfiable() ||
            problem.solve() != UNBOUNDED_MIP_PROBLEM || !problem.OK() ||
            !problem.is_satisfiable()) {
          return false;
        }
        const Generator& p = problem.feasible_point();
        if (!p.OK() || p.coefficient(B) < 0) {
          return false;
        }
      }
    }
  }
  return true;
}

// Adding a free coordinate C creates a ray. Constraining C=3 changes that
// objective to the constant 3; a copy retains its original unbounded ray.
/*!
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
new_free_objective_coordinate_can_later_be_fixed() {
  const Variable B(1);
  const Variable C(2);
  Constraint_System constraints;
  constraints.insert(B >= 0);
  for (const auto pricing : pricings) {
    MIP_Problem problem(2, constraints, Linear_Expression(0), MAXIMIZATION);
    problem.set_control_parameter(pricing);
    if (!problem.is_satisfiable()) {
      return false;
    }
    problem.add_space_dimensions_and_embed(1);
    problem.set_objective_function(C);
    if (!problem.is_satisfiable() ||
        problem.solve() != UNBOUNDED_MIP_PROBLEM) {
      return false;
    }
    MIP_Problem copied(problem);
    problem.add_constraint(C == 3);
    if (!problem.is_satisfiable() || !literal_optimum(problem, 3) ||
        copied.solve() != UNBOUNDED_MIP_PROBLEM || !copied.OK()) {
      return false;
    }
    const Generator& p = problem.feasible_point();
    if (p.coefficient(C) != 3 * p.divisor() || p.coefficient(B) < 0) {
      return false;
    }
  }
  return true;
}

// Retain the input rows in a vector: 0=0 and 2*A+2*B=4 add no restriction
// to the segment A+B=2, A>=0, B>=0, whose A extrema are 0 and 2.
/*!
  \brief Check explicit constant tautologies and dependent equalities
  preserve a segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
explicit_constant_tautologies_and_dependent_equalities_preserve_a_segment() {
  const Variable A(0);
  const Variable B(1);
  std::vector<Constraint> constraints;
  constraints.push_back(Linear_Expression(0) == 0);
  constraints.push_back(A >= 0);
  constraints.push_back(B >= 0);
  constraints.push_back(A + B == 2);
  constraints.push_back(2 * A + 2 * B == 4);
  for (const auto pricing : pricings) {
    MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                        MINIMIZATION);
    problem.set_control_parameter(pricing);
    if (!problem.is_satisfiable() || !literal_optimum(problem, 0) ||
        !literal_pair(problem, A, B, 0, 2)) {
      return false;
    }
    problem.set_optimization_mode(MAXIMIZATION);
    if (!literal_optimum(problem, 2) || !literal_pair(problem, A, B, 2, 0)) {
      return false;
    }
  }
  return true;
}

// The equation 0=1 is false independently of all coordinates, whether
// present initially or added after a valid cached feasibility witness.
/*!
  \brief Check explicit constant false equality invalidates feasibility.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
explicit_constant_false_equality_invalidates_feasibility() {
  const Variable A(0);
  const Constraint contradiction = Linear_Expression(0) == 1;
  std::vector<Constraint> constraints;
  constraints.push_back(A >= 0);
  constraints.push_back(contradiction);
  for (const auto pricing : pricings) {
    MIP_Problem initial(1, constraints.begin(), constraints.end(), A,
                        MAXIMIZATION);
    initial.set_control_parameter(pricing);
    if (initial.is_satisfiable() || !initial.OK() ||
        initial.solve() != UNFEASIBLE_MIP_PROBLEM) {
      return false;
    }
    MIP_Problem pending(1);
    pending.set_control_parameter(pricing);
    if (!pending.is_satisfiable()) {
      return false;
    }
    pending.add_constraint(contradiction);
    if (pending.is_satisfiable() || !pending.OK() ||
        pending.solve() != UNFEASIBLE_MIP_PROBLEM) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001478 */
bool
remerge_literal_optimum(MIP_Problem& mip) {
  if (mip.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  Coefficient numer, denom;
  mip.optimal_value(numer, denom);
  const Generator& g = mip.optimizing_point();
  return numer == 0 && denom > 0 && g.coefficient(Variable(0)) == 0 &&
         g.coefficient(Variable(1)) >= g.divisor();
}

/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001478 */
bool
remerge_public_history(MIP_Problem::Control_Parameter_Value pricing,
                       int lower_magnitude, bool reverse, bool staged,
                       bool fresh) {
  Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(A >= -lower_magnitude);
  if (fresh) {
    cs.insert(A >= 0);
    cs.insert(B - A >= 1);
  }
  MIP_Problem mip(2, cs, -A, MAXIMIZATION);
  mip.set_control_parameter(pricing);
  if (fresh) {
    return remerge_literal_optimum(mip);
  }
  if (mip.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  Coefficient numer, denom;
  mip.optimal_value(numer, denom);
  const Generator& old = mip.optimizing_point();
  if (numer != lower_magnitude * denom ||
      old.coefficient(A) != -lower_magnitude * old.divisor()) {
    return false;
  }
  if (staged) {
    mip.add_constraint(A >= 0);
    if (mip.solve() != OPTIMIZED_MIP_PROBLEM) {
      return false;
    }
    mip.add_constraint(B - A >= 1);
  } else if (reverse) {
    mip.add_constraint(B - A >= 1);
    mip.add_constraint(A >= 0);
  } else {
    mip.add_constraint(A >= 0);
    mip.add_constraint(B - A >= 1);
  }
  return remerge_literal_optimum(mip);
}

/*!
  \brief Check pending cross row after negative optimum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
pending_cross_row_after_negative_optimum() {
  const std::array<MIP_Problem::Control_Parameter_Value, 3> pricing = {
    {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
     MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
     MIP_Problem::PRICING_TEXTBOOK}};
  const std::array<int, 2> lower_magnitudes = {{1, 3}};
  for (const auto p : pricing) {
    // Independent construction and staged insertion have the same region:
    // A>=0 and B>=A+1; max(-A)<=0, attained at the literal witness (0,1).
    if (!remerge_public_history(p, 1, false, false, true) ||
        !remerge_public_history(p, 1, false, true, false)) {
      return false;
    }
    for (const int k : lower_magnitudes) {
      if (!remerge_public_history(p, k, false, false, false) ||
          !remerge_public_history(p, k, true, false, false)) {
        return false;
      }
    }
  }
  return true;
}

// The retained relaxation has A=3/2, but the integer incumbent has A=1.
// For the integer region 0<=A<=3/2, max(A)=1, attained at (A,B)=(1,0).
/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001478 */
bool
incumbent_basis_literal_optimum(MIP_Problem& problem) {
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  Coefficient numerator, denominator;
  problem.optimal_value(numerator, denominator);
  const Generator& point = problem.optimizing_point();
  const Coefficient& divisor = point.divisor();
  return denominator > 0 && numerator == denominator &&
         point.coefficient(Variable(0)) == divisor &&
         point.coefficient(Variable(1)) >= 0 &&
         point.coefficient(Variable(1)) - point.coefficient(Variable(0)) >=
           -divisor;
}

/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001478 */
bool
incumbent_basis_history(MIP_Problem::Control_Parameter_Value pricing,
                        bool feasibility_entry, unsigned history) {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(2 * A <= 3);
  if (history == 0) {
    constraints.insert(B - A >= -1);
  }
  MIP_Problem problem(2, constraints, A, MAXIMIZATION);
  problem.set_control_parameter(pricing);
  Variables_Set integral;
  integral.insert(A);
  problem.add_to_integer_space_dimensions(integral);
  if (history != 0) {
    if (!incumbent_basis_literal_optimum(problem)) {
      return false;
    }
    if (history == 1) {
      // A<=1 is implied by integrality and 2*A<=3.  Solving after this
      // valid strengthening aligns the relaxation with the incumbent.
      problem.add_constraint(A <= 1);
      if (!incumbent_basis_literal_optimum(problem)) {
        return false;
      }
    }
    problem.add_constraint(B - A >= -1);
  }
  if (feasibility_entry) {
    if (!problem.is_satisfiable()) {
      return false;
    }
    const Generator& point = problem.feasible_point();
    const Coefficient& divisor = point.divisor();
    const Coefficient& a = point.coefficient(A);
    const Coefficient& b = point.coefficient(B);
    if (a < 0 || 2 * a > 3 * divisor || b < 0 || b - a < -divisor ||
        a % divisor != 0) {
      return false;
    }
  }
  return incumbent_basis_literal_optimum(problem);
}

/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001478 */
bool
incumbent_basis_entry(bool feasibility_entry) {
  const std::array<MIP_Problem::Control_Parameter_Value, 3> pricing = {
    {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
     MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
     MIP_Problem::PRICING_TEXTBOOK}};
  for (const auto p : pricing) {
    for (unsigned history = 0; history != 3; ++history) {
      if (!incumbent_basis_history(p, feasibility_entry, history)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check pending cross row after integer incumbent optimization.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
pending_cross_row_after_integer_incumbent_optimization() {
  return incumbent_basis_entry(false);
}

/*!
  \brief Check pending cross row after integer incumbent feasibility.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001478
*/
bool
pending_cross_row_after_integer_incumbent_feasibility() {
  return incumbent_basis_entry(true);
}


/*! Checks integral witnesses with both positive and negative coordinates.
    @verifies PPL-SPEC-001475 Checks feasibility with all coordinates integral.
    @verifies PPL-SPEC-001476 Checks zero-objective optimization.
    @verifies PPL-SPEC-001478 Checks literal integer coordinates.
    @verifies PPL-SPEC-001482 Checks cached integer-feasibility invariants.
*/
bool
unit_denominator_integer_witnesses() {
  for (Representation r : {DENSE, SPARSE}) {
    Constraint_System constraints(r);
    Variables_Set integers;
    for (dimension_type i = 0; i < 8; ++i) {
      constraints.insert(Variable(i) == (i % 2 == 0 ? -1 : 1));
      integers.insert(Variable(i));
    }
    MIP_Problem problem(8, constraints, Linear_Expression(0), MINIMIZATION);
    problem.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
    problem.add_to_integer_space_dimensions(integers);
    if (!problem.is_satisfiable() || !literal_optimum(problem, 0) ||
        !problem.OK()) {
      return false;
    }
    const Generator& witness = problem.feasible_point();
    if (witness.divisor() != 1) {
      return false;
    }
    for (dimension_type i = 0; i < 8; ++i) {
      if (witness.coefficient(Variable(i)) != (i % 2 == 0 ? -1 : 1)) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks fractional points against selected integer coordinates.
    @verifies PPL-SPEC-001475 Checks infeasible fixed fractions, permitted
    fractional real coordinates and feasible integer branching.
    @verifies PPL-SPEC-001476 Checks the literal optimum after branching.
    @verifies PPL-SPEC-001478 Checks witnesses with unit and nonunit divisors.
    @verifies PPL-SPEC-001482 Checks cached selected-coordinate integrality.
*/
bool
fractional_integer_selection_and_branching() {
  const Variable x(0), y(1);
  for (Representation r : {DENSE, SPARSE}) {
    for (int fractional_y : {0, 1}) {
      Constraint_System constraints(r);
      constraints.insert(2*x >= 1);
      constraints.insert(x <= 2);
      constraints.insert(2*y == fractional_y);
      MIP_Problem problem(2, constraints, x, MINIMIZATION);
      problem.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
      problem.add_to_integer_space_dimensions(Variables_Set(x));
      if (!problem.is_satisfiable() || !literal_optimum(problem, 1) ||
          !problem.OK()) {
        return false;
      }
      const Generator& witness = problem.feasible_point();
      if (witness.coefficient(x) != witness.divisor() ||
          2*witness.coefficient(y) != fractional_y*witness.divisor()) {
        return false;
      }
    }
    Constraint_System fixed(r);
    fixed.insert(x == 1);
    fixed.insert(2*y == 1);
    MIP_Problem feasible(2, fixed, Linear_Expression(0), MINIMIZATION);
    feasible.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
    feasible.add_to_integer_space_dimensions(Variables_Set(x));
    if (!feasible.is_satisfiable() || !literal_optimum(feasible, 0) ||
        !feasible.OK()) {
      return false;
    }
    const Generator& witness = feasible.feasible_point();
    if (witness.coefficient(x) != witness.divisor() ||
        2*witness.coefficient(y) != witness.divisor()) {
      return false;
    }
    MIP_Problem infeasible(2, fixed, Linear_Expression(0), MINIMIZATION);
    infeasible.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
    infeasible.add_to_integer_space_dimensions(Variables_Set(y));
    if (infeasible.is_satisfiable() ||
        infeasible.solve() != UNFEASIBLE_MIP_PROBLEM || !infeasible.OK()) {
      return false;
    }
  }
  return true;
}

// The old optimum makes every negative part basic in the negative-objective
// histories. Noncontiguous nonnegativity cuts and a cross-row cut must agree
// with fresh construction, including when several cached hints become invalid.
/*! @verifies PPL-SPEC-001475
    @verifies PPL-SPEC-001476 */
bool
batched_remerges_preserve_literal_optima() {
  const Variable x(0), y(1), z(2), t(3), u(4), v(5), w(6), q(7);
  for (auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                       MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                       MIP_Problem::PRICING_TEXTBOOK}) {
    for (int sign : {-1, 1}) {
      for (unsigned history = 0; history != 4; ++history) {
        Constraint_System constraints;
        Linear_Expression objective;
        for (dimension_type i = 0; i != 8; ++i) {
          constraints.insert(Variable(i) >= -1);
          constraints.insert(Variable(i) <= 1);
          objective += sign*Variable(i);
        }
        MIP_Problem problem(8, constraints, objective, MAXIMIZATION);
        problem.set_control_parameter(pricing);
        if (history != 0) {
          if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()) {
            return false;
          }
          Coefficient numerator, denominator;
          problem.optimal_value(numerator, denominator);
          if (numerator != 8*denominator) {
            return false;
          }
          const auto& old = problem.optimizing_point();
          for (dimension_type i = 0; i != 8; ++i) {
            if (old.coefficient(Variable(i)) != sign*old.divisor()) {
              return false;
            }
          }
        }
        if (history == 2) {
          problem.add_constraint(y - x >= 1);
        }
        problem.add_constraint(q >= 0);
        problem.add_constraint(v >= 0);
        problem.add_constraint(t >= 0);
        problem.add_constraint(z >= 0);
        problem.add_constraint(x >= 0);
        if (history == 3 && !problem.is_satisfiable()) {
          return false;
        }
        if (history != 2) {
          problem.add_constraint(y - x >= 1);
        }
        if (!problem.is_satisfiable() || !problem.OK()
            || problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()) {
          return false;
        }
        Coefficient numerator, denominator;
        problem.optimal_value(numerator, denominator);
        // For sign=-1, lower bounds and y>=x+1 give -sum <= 1,
        // attained uniquely at (0,1,0,0,-1,0,-1,0).
        // For sign=+1, upper bounds and y>=x+1 force x=0 and sum<=7,
        // attained uniquely at (0,1,1,1,1,1,1,1).
        const int optimum = sign < 0 ? 1 : 7;
        const Generator expected = sign < 0 ? point(y - u - w + 0*q)
                                            : point(y + z + t + u + v + w + q);
        if (numerator != optimum*denominator
            || problem.optimizing_point() != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! \brief Checks bulk additions after cached infeasibility.

  Adding constraints intersects an empty feasible set with another set,
  so it cannot restore feasibility. Both empty and nonempty additions must
  preserve that result and retain the supplied constraint descriptors.

  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
infeasibility_survives_bulk_additions() {
  const Variable x(0);
  for (const auto pricing : pricings) {
    MIP_Problem problem(1);
    problem.set_control_parameter(pricing);
    problem.add_constraint(x >= 1);
    problem.add_constraint(x <= 0);
    if (problem.solve() != UNFEASIBLE_MIP_PROBLEM) {
      return false;
    }
    const Constraint_System empty;
    problem.add_constraints(empty);
    if (problem.solve() != UNFEASIBLE_MIP_PROBLEM || problem.is_satisfiable()
        || !problem.OK()
        || std::distance(problem.constraints_begin(), problem.constraints_end())
             != 2) {
      return false;
    }
    Constraint_System more;
    more.insert(x >= 2);
    problem.add_constraints(more);
    if (problem.solve() != UNFEASIBLE_MIP_PROBLEM || problem.is_satisfiable()
        || !problem.OK()
        || std::distance(problem.constraints_begin(), problem.constraints_end())
             != 3) {
      return false;
    }
  }
  return true;
}

/*! \brief Checks direction changes from a cached unbounded state.

  On x >= 0, maximizing x is unbounded, whereas minimizing x gives zero,
  attained at x = 0. Changing direction back restores unboundedness.

  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
*/
bool
unbounded_cache_is_invalidated_by_mode_changes() {
  const Variable x(0);
  for (const auto pricing : pricings) {
    MIP_Problem problem(1);
    problem.set_control_parameter(pricing);
    problem.add_constraint(x >= 0);
    problem.set_objective_function(x);
    if (problem.solve() != UNBOUNDED_MIP_PROBLEM) {
      return false;
    }
    problem.set_optimization_mode(MINIMIZATION);
    if (!literal_optimum(problem, 0)
        || problem.optimizing_point().coefficient(x) != 0) {
      return false;
    }
    problem.set_optimization_mode(MAXIMIZATION);
    if (problem.solve() != UNBOUNDED_MIP_PROBLEM || !problem.OK()) {
      return false;
    }
  }
  return true;
}

/*! \brief Checks objective changes after cached unboundedness.

  On x >= 0, maximizing x is unbounded. The constant objective 7 has optimum
  7, while maximizing -x gives zero, attained at x = 0. The feasible set stays
  unchanged, but its cached objective-unboundedness conclusion becomes invalid.

  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
*/
bool
unbounded_cache_is_invalidated_by_objective_changes() {
  const Variable x(0);
  for (const auto pricing : pricings) {
    MIP_Problem problem(1);
    problem.set_control_parameter(pricing);
    problem.add_constraint(x >= 0);
    problem.set_objective_function(x);
    if (problem.solve() != UNBOUNDED_MIP_PROBLEM) {
      return false;
    }
    problem.set_objective_function(Linear_Expression(7));
    if (!literal_optimum(problem, 7) || !problem.is_satisfiable()) {
      return false;
    }
    problem.set_objective_function(-x);
    if (!literal_optimum(problem, 0)
        || problem.optimizing_point().coefficient(x) != 0) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(feasibility_does_not_store_branch_constraints);
DO_TEST(infeasibility_survives_bulk_additions);
DO_TEST(unbounded_cache_is_invalidated_by_mode_changes);
DO_TEST(unbounded_cache_is_invalidated_by_objective_changes);
DO_TEST(batched_remerges_preserve_literal_optima);
DO_TEST(first_integer_feasibility_has_literal_positive_witness);
DO_TEST(first_integer_feasibility_has_literal_negative_witness);
DO_TEST(first_integer_feasibility_survives_sparse_coordinate_numbering);
DO_TEST(pending_cuts_recheck_the_first_feasibility_witness);
DO_TEST(pending_integrality_rechecks_a_real_feasibility_history);
DO_TEST(first_integer_witness_is_preserved_by_owned_copy_histories);
DO_TEST(first_feasibility_preserves_both_free_objective_directions);
DO_TEST(new_free_objective_coordinate_can_later_be_fixed);
DO_TEST(
  explicit_constant_tautologies_and_dependent_equalities_preserve_a_segment);
DO_TEST(explicit_constant_false_equality_invalidates_feasibility);
DO_TEST(pending_cross_row_after_negative_optimum);
DO_TEST(pending_cross_row_after_integer_incumbent_optimization);
DO_TEST(pending_cross_row_after_integer_incumbent_feasibility);
DO_TEST(unit_denominator_integer_witnesses);
DO_TEST(fractional_integer_selection_and_branching);
END_MAIN
