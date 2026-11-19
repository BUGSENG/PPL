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
#include <ranges>
#include "coefficient_test.hh"
#include <memory>
#include <climits>
#include <sstream>
#include <vector>
#include <array>

namespace {

/*!
  \brief Check zero dimensional satisfiability then mode change.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001476
*/
bool
zero_dimensional_satisfiability_then_mode_change() {
  MIP_Problem mip(0);
  mip.is_satisfiable();
  mip.set_optimization_mode(MINIMIZATION);
  mip.solve();
  return true;
}

/*!
  \brief Check embedded free dimension extends cached optimizing point.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001479
*/
bool
embedded_free_dimension_extends_cached_optimizing_point() {
  Variable A(0);
  Variable B(1);
  MIP_Problem mip(1);
  Generator p1 = mip.optimizing_point();
  bool ok1 = (p1 == point(0*A));
  mip.add_space_dimensions_and_embed(1);
  Generator p2 = mip.optimizing_point();
  bool ok2 = (p2 == point(0*A + 0*B));
  return ok1 && ok2;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
check_copy_metadata(const MIP_Problem& problem,
                    const Constraint_System& constraints,
                    const Variables_Set& integers) {
  const Variable A(0);
  if (!problem.OK() || problem.space_dimension() != 1
      || problem.objective_function().space_dimension() != 1
      || !problem.objective_function().is_equal_to(3*A + 1)
      || problem.optimization_mode() != MAXIMIZATION
      || problem.integer_space_dimensions() != integers) {
    return false;
  }
  MIP_Problem::const_iterator actual = problem.constraints_begin();
  for (Constraint_System::const_iterator expected = constraints.begin(),
         end = constraints.end(); expected != end; ++expected, ++actual) {
    if (actual == problem.constraints_end()
        || !actual->is_equal_to(*expected)) {
      return false;
    }
  }
  return actual == problem.constraints_end();
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
check_copy_optimum(const MIP_Problem& problem, int numerator, int denominator,
                   const Generator& witness) {
  const Generator& actual = problem.optimizing_point();
  Coefficient num;
  Coefficient den;
  problem.optimal_value(num, den);
  nout << "Optimum = " << num << "/" << den << endl;
  return problem.OK() && actual.OK() && actual.space_dimension() == 1
    && actual == witness && den > 0 && denominator*num == numerator*den;
}

// The increasing objective reaches 17/2 at 5/2 before independent bounds.
/*!
  @verifies PPL-SPEC-001476
*/
bool
copy_pending_continuous() {
  const Variable A(0);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(2*A <= 5);
  const Variables_Set continuous;
  MIP_Problem source(1, constraints, 3*A + 1, MAXIMIZATION);
  MIP_Problem copy(source);
  bool ok = check_copy_metadata(source, constraints, continuous)
    && check_copy_metadata(copy, constraints, continuous);

  source.add_constraint(A <= 1);
  Constraint_System source_constraints(constraints);
  source_constraints.insert(A <= 1);
  ok &= check_copy_metadata(source, source_constraints, continuous)
    && check_copy_metadata(copy, constraints, continuous);
  ok &= source.solve() == OPTIMIZED_MIP_PROBLEM
    && check_copy_optimum(source, 4, 1, point(A));
  ok &= copy.solve() == OPTIMIZED_MIP_PROBLEM
    && check_copy_optimum(copy, 17, 2, point(5*A, 2));

  copy.add_constraint(A <= 2);
  Constraint_System copy_constraints(constraints);
  copy_constraints.insert(A <= 2);
  ok &= copy.solve() == OPTIMIZED_MIP_PROBLEM
    && check_copy_optimum(copy, 7, 1, point(2*A));
  ok &= check_copy_optimum(source, 4, 1, point(A))
    && check_copy_metadata(source, source_constraints, continuous)
    && check_copy_metadata(copy, copy_constraints, continuous);
  return ok;
}

// The integer optimum is 7 at 2; source destruction leaves the copy owning it.
/*!
  @verifies PPL-SPEC-001476
*/
bool
copy_solved_integer() {
  const Variable A(0);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(2*A <= 5);
  const Variables_Set integers(A);
  std::unique_ptr<MIP_Problem> owner(
    new MIP_Problem(1, constraints, 3*A + 1, MAXIMIZATION));
  MIP_Problem& source = *owner;
  source.add_to_integer_space_dimensions(integers);
  if (!check_copy_metadata(source, constraints, integers)
      || source.solve() != OPTIMIZED_MIP_PROBLEM
      || !check_copy_optimum(source, 7, 1, point(2*A))) {
    return false;
  }
  MIP_Problem copy(source);
  owner.reset();
  // Check the copied solved state before an explicit copy.solve() call.
  bool ok = check_copy_metadata(copy, constraints, integers)
    && check_copy_optimum(copy, 7, 1, point(2*A));

  copy.add_constraint(A <= 1);
  constraints.insert(A <= 1);
  ok &= copy.solve() == OPTIMIZED_MIP_PROBLEM
    && check_copy_optimum(copy, 4, 1, point(A))
    && check_copy_metadata(copy, constraints, integers);
  return ok;
}

// Contradictory bounds stay infeasible after the named source is destroyed.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
copy_infeasible_continuous() {
  const Variable A(0);
  Constraint_System constraints;
  constraints.insert(A >= 1);
  constraints.insert(A <= 0);
  const Variables_Set continuous;
  std::unique_ptr<MIP_Problem> owner(
    new MIP_Problem(1, constraints, 3*A + 1, MAXIMIZATION));
  MIP_Problem& source = *owner;
  if (source.solve() != UNFEASIBLE_MIP_PROBLEM
      || !check_copy_metadata(source, constraints, continuous)) {
    return false;
  }
  MIP_Problem copy(source);
  owner.reset();
  return check_copy_metadata(copy, constraints, continuous)
    && !copy.is_satisfiable()
    && copy.solve() == UNFEASIBLE_MIP_PROBLEM
    && check_copy_metadata(copy, constraints, continuous);
}

// Invalid or repeated integer declarations preserve the literal cached optimum.
/*!
  @verifies PPL-SPEC-001476
*/
bool
integer_dimensions_preserve_solved_problem() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(2*A <= 5);
  const Variables_Set continuous;
  const Variables_Set integers(A);
  MIP_Problem mip(1, constraints, 3*A + 1, MAXIMIZATION);
  if (mip.solve() != OPTIMIZED_MIP_PROBLEM
      || !check_copy_optimum(mip, 17, 2, point(5*A, 2))) {
    return false;
  }

  mip.add_to_integer_space_dimensions(continuous);
  bool rejected = false;
  try {
    mip.add_to_integer_space_dimensions(Variables_Set(B));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    rejected = true;
  }
  if (!rejected || !check_copy_metadata(mip, constraints, continuous)
      || !check_copy_optimum(mip, 17, 2, point(5*A, 2))) {
    return false;
  }

  mip.add_to_integer_space_dimensions(integers);
  if (mip.solve() != OPTIMIZED_MIP_PROBLEM
      || !check_copy_metadata(mip, constraints, integers)
      || !check_copy_optimum(mip, 7, 1, point(2*A))) {
    return false;
  }

  mip.add_to_integer_space_dimensions(integers);
  mip.add_to_integer_space_dimensions(continuous);
  return check_copy_metadata(mip, constraints, integers)
    && check_copy_optimum(mip, 7, 1, point(2*A));
}

// Adding integral variables or unconstrained dimensions cannot undo A>=1,A<=0.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
integer_dimensions_preserve_infeasibility() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 1);
  constraints.insert(A <= 0);
  MIP_Problem mip(1, constraints, 3*A + 1, MAXIMIZATION);
  if (mip.solve() != UNFEASIBLE_MIP_PROBLEM || !mip.OK()) {
    return false;
  }

  const Variables_Set integers(A);
  mip.add_to_integer_space_dimensions(integers);
  if (mip.integer_space_dimensions() != integers || !mip.OK()
      || mip.is_satisfiable() || mip.solve() != UNFEASIBLE_MIP_PROBLEM) {
    return false;
  }

  mip.add_space_dimensions_and_embed(1);
  Variables_Set both_integers(A);
  both_integers.insert(B);
  mip.add_to_integer_space_dimensions(both_integers);
  return mip.space_dimension() == 2
    && mip.integer_space_dimensions() == both_integers
    && mip.objective_function().is_equal_to(3*A + 1)
    && mip.optimization_mode() == MAXIMIZATION && mip.OK()
    && !mip.is_satisfiable() && mip.solve() == UNFEASIBLE_MIP_PROBLEM;
}

// Fixing the integral coordinate leaves the literal ray (1, t), t >= 0.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
unbounded_integral_anchor() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A == 1);
  constraints.insert(B >= 0);
  MIP_Problem mip(2, constraints, B, MAXIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  const MIP_Problem_Status status = mip.solve();
  nout << "Integral anchor status = " << status << endl;
  if (status != UNBOUNDED_MIP_PROBLEM || !mip.OK()) {
    return false;
  }
  const Generator& p = mip.feasible_point();
  print_generator(p, "Integral unbounded witness");
  return p.OK() && p.coefficient(A) == p.divisor()
    && p.coefficient(B) >= 0 && mip.is_satisfiable();
}

// Bounding the same slab by B <= 3 gives the unique optimum (1, 3).
/*!
  @verifies PPL-SPEC-001476
*/
bool
bounded_fractional_anchor() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(2*A >= 1);
  constraints.insert(2*A <= 3);
  constraints.insert(B >= 0);
  constraints.insert(B <= 3);
  MIP_Problem mip(2, constraints, B, MAXIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  const MIP_Problem_Status status = mip.solve();
  nout << "Bounded fractional anchor status = " << status << endl;
  if (status != OPTIMIZED_MIP_PROBLEM || !mip.OK()) {
    return false;
  }
  Coefficient numerator;
  Coefficient denominator;
  mip.optimal_value(numerator, denominator);
  const Generator& p = mip.optimizing_point();
  print_generator(p, "Bounded fractional-root optimum");
  nout << "Bounded optimum = " << numerator << "/" << denominator << endl;
  return p.OK() && p == point(A + 3*B)
    && denominator > 0 && numerator == 3*denominator;
}

// An unbounded real relaxation does not make the equation 2*A == 1 integral.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
infeasible_unbounded_relaxation() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(2*A == 1);
  constraints.insert(B >= 0);
  MIP_Problem mip(2, constraints, B, MAXIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  const MIP_Problem_Status status = mip.solve();
  nout << "Integer-infeasible relaxation status = " << status << endl;
  return status == UNFEASIBLE_MIP_PROBLEM && mip.OK()
    && !mip.is_satisfiable();
}

// Compare a literal optimum using distinct outputs and a geometric point oracle.
/*!
  @verifies PPL-SPEC-001476
*/
bool
check_branch_optimum(const MIP_Problem& mip, int expected_numerator,
                     int expected_denominator, const Generator& expected) {
  const MIP_Problem_Status status = mip.solve();
  nout << "Branching status = " << status << endl;
  if (status != OPTIMIZED_MIP_PROBLEM || !mip.OK()) {
    return false;
  }
  Coefficient numerator;
  Coefficient denominator;
  mip.optimal_value(numerator, denominator);
  const Generator& actual = mip.optimizing_point();
  print_generator(actual, "Branching optimum");
  nout << "Objective = " << numerator << "/" << denominator << endl;
  return actual.OK() && actual.space_dimension() == mip.space_dimension()
    && actual == expected && denominator > 0
    && expected_denominator*numerator == expected_numerator*denominator;
}

// For A in {0,1,2}, 3*A+B <= 7/2+3*A/2; the maximum is 13/2.
/*!
  @verifies PPL-SPEC-001476
*/
bool
mixed_rational_pricing() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(3*A + 2*B <= 7);
  const MIP_Problem::Control_Parameter_Value pricings[] = {
    MIP_Problem::PRICING_TEXTBOOK,
    MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
    MIP_Problem::PRICING_STEEPEST_EDGE_EXACT
  };
  bool ok = true;
  for (const auto pricing : pricings) {
    MIP_Problem mip(2, constraints, 3*A + B, MAXIMIZATION);
    mip.add_to_integer_space_dimensions(Variables_Set(A));
    mip.set_control_parameter(pricing);
    ok &= mip.get_control_parameter(MIP_Problem::PRICING) == pricing
      && check_branch_optimum(mip, 13, 2, point(4*A + B, 2));
  }
  return ok;
}

// Negating the integral coordinate gives a minimum -13/2 at (-2,1/2).
/*!
  @verifies PPL-SPEC-001476
*/
bool
negative_mixed_minimization() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A <= 0);
  constraints.insert(B >= 0);
  constraints.insert(-3*A + 2*B <= 7);
  MIP_Problem mip(2, constraints, 3*A - B, MINIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  return check_branch_optimum(mip, -13, 2, point(-4*A + B, 2));
}

// A=0..2 and B=0..1 give objective maxima 3,5,9,11,13,17 respectively.
/*!
  @verifies PPL-SPEC-001476
*/
bool
two_integer_branch_levels() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(C >= 0);
  constraints.insert(2*A + C <= 5);
  constraints.insert(2*B + C <= 3);
  MIP_Problem mip(3, constraints, 6*A + 4*B + C, MAXIMIZATION);
  Variables_Set integers(A);
  integers.insert(B);
  mip.add_to_integer_space_dimensions(integers);
  return check_branch_optimum(mip, 17, 1, point(2*A + B + C));
}

// The real segment A+B=1/2 has no point with both coordinates integral.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
integer_coupled_equality_infeasible() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(2*A + 2*B == 1);
  MIP_Problem mip(2, constraints, A + B, MAXIMIZATION);
  Variables_Set integers(A);
  integers.insert(B);
  mip.add_to_integer_space_dimensions(integers);
  return mip.solve() == UNFEASIBLE_MIP_PROBLEM && mip.OK()
    && !mip.is_satisfiable();
}

// Reusing the same mixed feasible set changes the selected vertex and value.
/*!
  @verifies PPL-SPEC-001476
*/
bool
mixed_objective_and_mode_history() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(3*A + 2*B <= 7);
  MIP_Problem mip(2, constraints, 3*A + B, MAXIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  bool ok = check_branch_optimum(mip, 13, 2, point(4*A + B, 2));
  mip.set_optimization_mode(MINIMIZATION);
  ok &= check_branch_optimum(mip, 0, 1, point(0*A + 0*B));
  mip.set_objective_function(B - A);
  ok &= check_branch_optimum(mip, -2, 1, point(2*A + 0*B));
  mip.set_optimization_mode(MAXIMIZATION);
  ok &= check_branch_optimum(mip, 7, 2, point(7*B, 2));
  mip.set_objective_function(3*A + B + 5);
  return ok && check_branch_optimum(mip, 23, 2, point(4*A + B, 2));
}

// Tightening bounds and then declaring B integral changes 13/2,5,9/2 to4.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
mixed_incremental_bounds_and_integrality() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(3*A + 2*B <= 7);
  MIP_Problem mip(2, constraints, 3*A + B, MAXIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  bool ok = check_branch_optimum(mip, 13, 2, point(4*A + B, 2));
  mip.add_constraint(A <= 1);
  ok &= check_branch_optimum(mip, 5, 1, point(A + 2*B));
  mip.add_constraint(2*B <= 3);
  ok &= check_branch_optimum(mip, 9, 2, point(2*A + 3*B, 2));
  mip.add_to_integer_space_dimensions(Variables_Set(B));
  ok &= check_branch_optimum(mip, 4, 1, point(A + B));
  mip.add_constraint(B >= 2);
  return ok && mip.solve() == UNFEASIBLE_MIP_PROBLEM && mip.OK()
    && !mip.is_satisfiable();
}

// The copied mixed optimum survives owner destruction and independent changes.
/*!
  @verifies PPL-SPEC-001476
*/
bool
copy_solved_mixed_rational() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(3*A + 2*B <= 7);
  std::unique_ptr<MIP_Problem> owner(
    new MIP_Problem(2, constraints, 3*A + B, MAXIMIZATION));
  owner->add_to_integer_space_dimensions(Variables_Set(A));
  if (!check_branch_optimum(*owner, 13, 2, point(4*A + B, 2))) {
    return false;
  }
  MIP_Problem copy(*owner);
  owner->add_constraint(A <= 1);
  bool ok = check_branch_optimum(*owner, 5, 1, point(A + 2*B));
  owner.reset();
  ok &= copy.integer_space_dimensions() == Variables_Set(A)
    && check_branch_optimum(copy, 13, 2, point(4*A + B, 2));
  copy.add_to_integer_space_dimensions(Variables_Set(B));
  ok &= check_branch_optimum(copy, 6, 1, point(2*A + 0*B));
  MIP_Problem second(copy);
  second.add_constraint(A <= 1);
  return ok && check_branch_optimum(second, 5, 1, point(A + 2*B))
    && check_branch_optimum(copy, 6, 1, point(2*A + 0*B));
}

// Swapping two named problems transfers bounded and unbounded cached states.
/*!
  @verifies PPL-SPEC-001476
*/
bool
mixed_bounded_unbounded_swap() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System bounded_constraints;
  bounded_constraints.insert(A >= 0);
  bounded_constraints.insert(B >= 0);
  bounded_constraints.insert(3*A + 2*B <= 7);
  MIP_Problem bounded(2, bounded_constraints, 3*A + B, MAXIMIZATION);
  bounded.add_to_integer_space_dimensions(Variables_Set(A));
  Constraint_System unbounded_constraints;
  unbounded_constraints.insert(A == 1);
  unbounded_constraints.insert(B >= 0);
  MIP_Problem unbounded(2, unbounded_constraints, B, MAXIMIZATION);
  unbounded.add_to_integer_space_dimensions(Variables_Set(A));
  if (!check_branch_optimum(bounded, 13, 2, point(4*A + B, 2))
      || unbounded.solve() != UNBOUNDED_MIP_PROBLEM || !unbounded.OK()) {
    return false;
  }
  bounded.m_swap(unbounded);
  bool ok = bounded.objective_function().is_equal_to(B)
    && unbounded.objective_function().is_equal_to(3*A + B)
    && bounded.integer_space_dimensions() == Variables_Set(A)
    && unbounded.integer_space_dimensions() == Variables_Set(A)
    && bounded.solve() == UNBOUNDED_MIP_PROBLEM && bounded.OK()
    && check_branch_optimum(unbounded, 13, 2, point(4*A + B, 2));
  bounded.add_constraint(B <= 2);
  return ok && check_branch_optimum(bounded, 2, 1, point(A + 2*B))
    && check_branch_optimum(unbounded, 13, 2, point(4*A + B, 2));
}

// The integer coordinate is sign, so (sign, t), t >= 0 is an unbounded
// feasible ray for maximizing B or minimizing -B. Reflect the slab so both
// recursive sides can discover an integer feasible unbounded child.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
unbounded_fractional_anchor() {
  const Variable A(0);
  const Variable B(1);
  const int signs[] = {-1, 1};
  const Optimization_Mode modes[] = {MAXIMIZATION, MINIMIZATION};
  for (const int sign : signs) {
    for (const Optimization_Mode mode : modes) {
      Constraint_System constraints;
      constraints.insert(2*sign*A >= 1);
      constraints.insert(2*sign*A <= 3);
      constraints.insert(B >= 0);
      const Linear_Expression objective
        = mode == MAXIMIZATION ? Linear_Expression(B) : -B;
      MIP_Problem mip(2, constraints, objective, mode);
      mip.add_to_integer_space_dimensions(Variables_Set(A));
      const MIP_Problem_Status status = mip.solve();
      nout << "Fractional anchor sign " << sign << ", mode " << mode
           << ": status " << status << endl;
      if (status != UNBOUNDED_MIP_PROBLEM || !mip.OK()) {
        return false;
      }
      const Generator& point = mip.feasible_point();
      print_generator(point, "Fractional-root unbounded witness");
      if (!point.OK() || !point.is_point()
          || point.coefficient(A) != sign*point.divisor()
          || point.coefficient(B) < 0 || !mip.is_satisfiable()) {
        return false;
      }
    }
  }
  return true;
}


// New embedded coordinates have independent maxima B=1 and C=2/3, then C=0.
/*!
  @verifies PPL-SPEC-001476
*/
bool
mixed_dimension_extension() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(2*A <= 5);
  MIP_Problem mip(1, constraints, 3*A + 1, MAXIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  bool ok = check_branch_optimum(mip, 7, 1, point(2*A));
  mip.add_space_dimensions_and_embed(2);
  mip.add_constraint(B >= 0);
  mip.add_constraint(2*B <= 3);
  mip.add_constraint(C >= 0);
  mip.add_constraint(3*C <= 2);
  mip.add_to_integer_space_dimensions(Variables_Set(B));
  if (!mip.OK()) {
    return false;
  }
  mip.set_objective_function(3*A + 2*B + C);
  ok &= mip.space_dimension() == 3
    && check_branch_optimum(mip, 26, 3, point(6*A + 3*B + 2*C, 3));
  mip.add_to_integer_space_dimensions(Variables_Set(C));
  return ok && check_branch_optimum(mip, 8, 1, point(2*A + B + 0*C));
}


// A cached real optimum 3/2 is pending when A is then declared integral.
/*!
  @verifies PPL-SPEC-001476
*/
bool
pending_existing_integer_objective() {
  const Variable A(0);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(2*A <= 3);
  MIP_Problem mip(1, constraints, A, MAXIMIZATION);
  if (!check_branch_optimum(mip, 3, 2, point(3*A, 2))) {
    return false;
  }
  mip.add_to_integer_space_dimensions(Variables_Set(A));
  if (!mip.OK()) {
    return false;
  }
  mip.set_objective_function(A + 1);
  return check_branch_optimum(mip, 2, 1, point(A));
}

// In coordinates X,Y,Z,W, put U=X+Y and V=X-Y.  The rectangle
// 0<=U<=2, 0<=V<=3 has four literal vertices; Z=U+1 and W=V+2.
// The third equality is the sum of the first two, irrespective of row order.
/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001476
   @verifies PPL-SPEC-001479
   @verifies PPL-SPEC-001480 */
struct Dependent_MIP_Model {
  int sign[4] = {1, 1, 1, 1};
  int shift[4] = {0, 0, 0, 0};
  unsigned index[4] = {0, 1, 2, 3};
  dimension_type dimension = 4;
  unsigned integer_mask = 0;
  int u_lower = 0, u_upper = 2, v_lower = 0, v_upper = 3;
};

/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001476
   @verifies PPL-SPEC-001479
   @verifies PPL-SPEC-001480 */
struct Dependent_MIP_Objective {
  int x, y, z, w, constant;
};

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
Linear_Expression dependent_coordinate(const Dependent_MIP_Model& m,
                                        unsigned i) {
  return Linear_Expression(m.sign[i]*(Variable(m.index[i])-m.shift[i]));
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
Linear_Expression dependent_objective(const Dependent_MIP_Model& m,
                                       Dependent_MIP_Objective o) {
  return o.x*dependent_coordinate(m, 0)+o.y*dependent_coordinate(m, 1)
    +o.z*dependent_coordinate(m, 2)+o.w*dependent_coordinate(m, 3)
    +o.constant;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
void dependent_set_objective(MIP_Problem& mip, const Dependent_MIP_Model& m,
                             Dependent_MIP_Objective o,
                             Optimization_Mode mode) {
  mip.set_objective_function(dependent_objective(m, o));
  mip.set_optimization_mode(mode);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
void dependent_add_bounds(MIP_Problem& mip, const Dependent_MIP_Model& m) {
  const auto x = dependent_coordinate(m, 0);
  const auto y = dependent_coordinate(m, 1);
  mip.add_constraint(x+y >= m.u_lower);
  mip.add_constraint(x+y <= m.u_upper);
  mip.add_constraint(x-y >= m.v_lower);
  mip.add_constraint(x-y <= m.v_upper);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
void dependent_add_row(MIP_Problem& mip, const Dependent_MIP_Model& m,
                       unsigned row, int scale = 1) {
  const auto x = dependent_coordinate(m, 0);
  const auto y = dependent_coordinate(m, 1);
  const auto z = dependent_coordinate(m, 2);
  const auto w = dependent_coordinate(m, 3);
  switch (row) {
  case 0: mip.add_constraint(scale*(z-x-y) == scale); break;
  case 1: mip.add_constraint(scale*(w-x+y) == 2*scale); break;
  case 2: mip.add_constraint(scale*(z+w-2*x) == 3*scale); break;
  case 3: mip.add_constraint(scale*(2*z+w-3*x-y) == 4*scale); break;
  case 4: mip.add_constraint(scale*(z+2*w-3*x+y) == 5*scale); break;
  case 5: mip.add_constraint(scale*(3*z-2*w-x-5*y) == -scale); break;
  }
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
void dependent_add_integers(MIP_Problem& mip,
                            const Dependent_MIP_Model& m) {
  Variables_Set variables;
  for (unsigned i = 0; i != 4; ++i) {
    if ((m.integer_mask & (1u << i)) != 0) variables.insert(m.index[i]);
  }
  mip.add_to_integer_space_dimensions(variables);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
void dependent_build(MIP_Problem& mip, const Dependent_MIP_Model& m,
                      int scale = 1) {
  dependent_add_bounds(mip, m);
  for (unsigned row = 0; row != 3; ++row)
    dependent_add_row(mip, m, row, scale);
  dependent_add_integers(mip, m);
}

// This numerical oracle evaluates only the literal rectangle corners or the
// five endpoints of its coordinate-integer slices.  It uses no solver/domain.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
int dependent_expected_twice(const Dependent_MIP_Model& m,
                              Dependent_MIP_Objective o,
                              Optimization_Mode mode) {
  int best = 0;
  bool first = true;
  if (m.integer_mask == 0) {
    for (int u : {m.u_lower, m.u_upper}) {
      for (int v : {m.v_lower, m.v_upper}) {
        const int value = (o.x+o.y+2*o.z)*u+(o.x-o.y+2*o.w)*v
          +2*(o.z+2*o.w+o.constant);
        if (first || (mode == MAXIMIZATION ? value > best : value < best))
          best = value;
        first = false;
      }
    }
  }
  else {
    // Every integer lane uses the full original rectangle.  Requiring X
    // integral, Y integral, or both gives the same five-point convex hull.
    const int endpoints[][2] = {{0,0}, {0,2}, {2,0}, {2,2}, {1,3}};
    for (const auto& endpoint : endpoints) {
      const int u = endpoint[0], v = endpoint[1];
      const int value = (o.x+o.y+2*o.z)*u+(o.x-o.y+2*o.w)*v
        +2*(o.z+2*o.w+o.constant);
      if (first || (mode == MAXIMIZATION ? value > best : value < best))
        best = value;
      first = false;
    }
  }
  return best;
}

// Check an actual witness using integer dot products against the stored public
// constraints, then the literal expected value.  A tied optimum may use any
// feasible point; no basis, pivot sequence or canonical point is prescribed.
/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_check(const MIP_Problem& mip, const Dependent_MIP_Model& m,
                      Dependent_MIP_Objective o, Optimization_Mode mode) {
  if (m.dimension != mip.space_dimension()
      || mip.optimization_mode() != mode
      || !mip.objective_function().is_equal_to(dependent_objective(m, o))
      || mip.solve() != OPTIMIZED_MIP_PROBLEM || !mip.OK()
      || !mip.is_satisfiable()) return false;
  Coefficient numerator, denominator;
  mip.optimal_value(numerator, denominator);
  const Generator& point = mip.optimizing_point();
  if (!point.OK() || !point.is_point()
      || point.space_dimension() != m.dimension || point.divisor() <= 0)
    return false;
  const auto& divisor = MIP_Coefficient_Test::integer(point.divisor());
  for (auto& constraint :
       std::ranges::subrange(mip.constraints_begin(),
                             mip.constraints_end())) {
    const Constraint& c = constraint;
    mpz_class value
      = MIP_Coefficient_Test::integer(c.inhomogeneous_term())*divisor;
    for (dimension_type j = 0; j != c.space_dimension(); ++j)
      value += MIP_Coefficient_Test::integer(c.coefficient(Variable(j)))
        *MIP_Coefficient_Test::integer(point.coefficient(Variable(j)));
    if (c.is_equality() ? value != 0 : value < 0) return false;
  }
  Variables_Set expected_integer_dimensions;
  for (unsigned i = 0; i != 4; ++i) {
    if ((m.integer_mask & (1u << i)) != 0)
      expected_integer_dimensions.insert(m.index[i]);
  }
  const auto& integer_dimensions = mip.integer_space_dimensions();
  if (integer_dimensions != expected_integer_dimensions) return false;
  for (const auto dimension : integer_dimensions) {
    if (MIP_Coefficient_Test::integer(point.coefficient(Variable(dimension)))
          % divisor != 0) return false;
  }
  const int expected = dependent_expected_twice(m, o, mode);
  mpz_class literal = 0;
  const int coefficients[] = {o.x, o.y, o.z, o.w};
  for (unsigned i = 0; i != 4; ++i) {
    const mpz_class coordinate = m.sign[i]
      *(MIP_Coefficient_Test::integer(point.coefficient(Variable(m.index[i])))
        -m.shift[i]*divisor);
    literal += coefficients[i]*coordinate;
  }
  literal += o.constant*divisor;
  const auto& exact_n = MIP_Coefficient_Test::integer(numerator);
  const auto& exact_d = MIP_Coefficient_Test::integer(denominator);
  const bool ok = exact_d > 0 && 2*exact_n == expected*exact_d
    && literal*exact_d == exact_n*divisor;
  if (!ok) {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    nout << "Dependent equalities: objective=" << mip.objective_function()
         << ", mode=" << mode << ", value=" << numerator << '/'
         << denominator << ", literal twice optimum=" << expected << '\n';
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_fresh_controls(const Dependent_MIP_Model& m,
                               Dependent_MIP_Objective o,
                               Optimization_Mode mode, int scale = 1) {
  const MIP_Problem::Control_Parameter_Value pricings[] = {
    MIP_Problem::PRICING_TEXTBOOK, MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
    MIP_Problem::PRICING_STEEPEST_EDGE_EXACT
  };
  for (const auto pricing : pricings) {
    MIP_Problem mip(m.dimension);
    dependent_build(mip, m, scale);
    mip.set_control_parameter(pricing);
    dependent_set_objective(mip, m, o, mode);
    if (mip.get_control_parameter(MIP_Problem::PRICING) != pricing
        || !dependent_check(mip, m, o, mode)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_vertex_extrema() {
  const Dependent_MIP_Model model;
  const Dependent_MIP_Objective objectives[] = {
    {1,0,0,0,0}, {0,1,0,0,0}, {0,0,1,0,0}, {0,0,0,1,0},
    {1,2,0,0,0}, {1,-2,0,0,0}, {0,0,1,-1,0}, {1,-1,-1,1,0}
  };
  for (const auto objective : objectives) {
    for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
      if (!dependent_fresh_controls(model, objective, mode)) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool dependent_equalities_signed_coordinates() {
  for (unsigned mask = 0; mask != 16; ++mask) {
    Dependent_MIP_Model model;
    for (unsigned i = 0; i != 4; ++i)
      model.sign[i] = (mask & (1u << i)) == 0 ? 1 : -1;
    for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
      if (!dependent_fresh_controls(model, {-2,3,1,-1,1}, mode)) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool dependent_equalities_translated_coordinates() {
  const int translations[][4] = {{-3,2,-1,4}, {2,-2,5,-3}, {0,1,-2,0}};
  for (const auto& translation : translations) {
    Dependent_MIP_Model model;
    for (unsigned i = 0; i != 4; ++i) model.shift[i] = translation[i];
    for (const auto objective : {Dependent_MIP_Objective{1,-2,0,0,3},
                                 Dependent_MIP_Objective{0,0,1,-1,-2}}) {
      for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
        if (!dependent_fresh_controls(model, objective, mode)) return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_scaled_rows() {
  const Dependent_MIP_Model model;
  for (const int scale : {1,-1,2,-3}) {
    if (!dependent_fresh_controls(model, {1,-2,0,0,0}, MAXIMIZATION,
                                   scale)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_row_order() {
  const unsigned orders[][3] = {{0,1,2}, {0,2,1}, {1,0,2},
                                {1,2,0}, {2,0,1}, {2,1,0}};
  const Dependent_MIP_Model model;
  for (const auto& order : orders) {
    MIP_Problem mip(4);
    dependent_add_bounds(mip, model);
    for (unsigned i = 0; i != 3; ++i)
      dependent_add_row(mip, model, order[i], i == 1 ? -2 : 1);
    mip.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT);
    dependent_set_objective(mip, model, {1,2,0,0,0}, MINIMIZATION);
    if (!dependent_check(mip, model, {1,2,0,0,0}, MINIMIZATION)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_redundant_affine_rows() {
  const Dependent_MIP_Model model;
  for (unsigned first_row = 3; first_row != 6; ++first_row) {
    MIP_Problem mip(4);
    dependent_build(mip, model);
    dependent_add_row(mip, model, first_row, -1);
    dependent_add_row(mip, model, 3+(first_row-2)%3, 2);
    dependent_set_objective(mip, model, {0,0,1,-1,0}, MAXIMIZATION);
    if (!dependent_check(mip, model, {0,0,1,-1,0}, MAXIMIZATION)) return false;
    dependent_add_row(mip, model, first_row, 3);
    if (!dependent_check(mip, model, {0,0,1,-1,0}, MAXIMIZATION)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_integer_controls(unsigned mask) {
  Dependent_MIP_Model model;
  model.integer_mask = mask;
  const Dependent_MIP_Objective objectives[] = {
    {1,0,0,0,0}, {0,1,0,0,0}, {1,-2,0,0,0}, {0,0,1,-1,0}
  };
  for (const auto objective : objectives) {
    for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
      if (!dependent_fresh_controls(model, objective, mode)) return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_integer_first_coordinate() {
  return dependent_integer_controls(1);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_integer_second_coordinate() {
  return dependent_integer_controls(2);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_all_integer_coordinates() {
  return dependent_integer_controls(15);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool pending_equalities_after_bounded_solve() {
  const Dependent_MIP_Model model;
  const Dependent_MIP_Objective objective = {1,-2,0,0,0};
  MIP_Problem mip(4);
  dependent_add_bounds(mip, model);
  dependent_set_objective(mip, model, objective, MAXIMIZATION);
  if (!dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  for (unsigned row = 0; row != 3; ++row) {
    dependent_add_row(mip, model, row);
    if (!dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  }
  dependent_set_objective(mip, model, {0,0,1,-1,0}, MINIMIZATION);
  return dependent_check(mip, model, {0,0,1,-1,0}, MINIMIZATION);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool pending_dependent_row_after_two_equalities() {
  const Dependent_MIP_Model model;
  MIP_Problem mip(4);
  dependent_add_bounds(mip, model);
  dependent_add_row(mip, model, 0);
  dependent_add_row(mip, model, 1);
  dependent_set_objective(mip, model, {0,0,1,-1,2}, MAXIMIZATION);
  if (!dependent_check(mip, model, {0,0,1,-1,2}, MAXIMIZATION)) return false;
  dependent_add_row(mip, model, 2, -3);
  dependent_set_objective(mip, model, {0,0,1,-1,2}, MINIMIZATION);
  return dependent_check(mip, model, {0,0,1,-1,2}, MINIMIZATION);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_pricing_after_cached_solution() {
  const Dependent_MIP_Model model;
  MIP_Problem mip(4);
  dependent_build(mip, model);
  const MIP_Problem::Control_Parameter_Value pricings[] = {
    MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
    MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT, MIP_Problem::PRICING_TEXTBOOK
  };
  unsigned i = 0;
  for (const auto pricing : pricings) {
    const Dependent_MIP_Objective objective
      = i++ == 1 ? Dependent_MIP_Objective{1,2,0,0,0}
                  : Dependent_MIP_Objective{1,-2,0,0,0};
    mip.set_control_parameter(pricing);
    dependent_set_objective(mip, model, objective, MAXIMIZATION);
    if (mip.get_control_parameter(MIP_Problem::PRICING) != pricing
        || !dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_objective_and_mode_history() {
  const Dependent_MIP_Model model;
  MIP_Problem mip(4);
  dependent_build(mip, model);
  const Dependent_MIP_Objective objectives[] = {
    {1,0,0,0,0}, {1,2,0,0,1}, {1,-2,0,0,-1},
    {0,0,0,0,7}, {-1,-1,1,0,0}, {0,0,1,-1,0}
  };
  for (const auto objective : objectives) {
    for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
      dependent_set_objective(mip, model, objective, mode);
      if (!dependent_check(mip, model, objective, mode)) return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_tighten_u_history() {
  Dependent_MIP_Model model;
  const Dependent_MIP_Objective objective = {1,-2,0,0,0};
  MIP_Problem mip(4);
  dependent_build(mip, model);
  dependent_set_objective(mip, model, objective, MAXIMIZATION);
  if (!dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  const auto u = dependent_coordinate(model, 0)+dependent_coordinate(model, 1);
  mip.add_constraint(u >= 1);
  model.u_lower = 1;
  if (!dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  mip.add_constraint(u <= 1);
  model.u_upper = 1;
  dependent_set_objective(mip, model, {0,0,1,-1,0}, MINIMIZATION);
  return dependent_check(mip, model, {0,0,1,-1,0}, MINIMIZATION);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_tighten_v_history() {
  Dependent_MIP_Model model;
  const Dependent_MIP_Objective objective = {1,-2,0,0,0};
  MIP_Problem mip(4);
  dependent_build(mip, model);
  dependent_set_objective(mip, model, objective, MAXIMIZATION);
  if (!dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  const auto v = dependent_coordinate(model, 0)-dependent_coordinate(model, 1);
  mip.add_constraint(v <= 2);
  model.v_upper = 2;
  if (!dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  mip.add_constraint(v >= 2);
  model.v_lower = 2;
  dependent_set_objective(mip, model, {0,0,1,-1,0}, MINIMIZATION);
  return dependent_check(mip, model, {0,0,1,-1,0}, MINIMIZATION);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_late_integrality() {
  Dependent_MIP_Model model;
  const Dependent_MIP_Objective objective = {1,-2,0,0,0};
  MIP_Problem mip(4);
  dependent_build(mip, model);
  dependent_set_objective(mip, model, objective, MAXIMIZATION);
  if (!dependent_check(mip, model, objective, MAXIMIZATION)) return false;
  for (unsigned mask : {1u,3u,15u}) {
    model.integer_mask = mask;
    dependent_add_integers(mip, model);
    if (!mip.OK() || !dependent_check(mip, model, objective, MAXIMIZATION))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_copy_pending_rows() {
  const Dependent_MIP_Model model;
  const Dependent_MIP_Objective objective = {1,-2,0,0,0};
  MIP_Problem source(4);
  dependent_add_bounds(source, model);
  dependent_add_row(source, model, 0);
  dependent_add_row(source, model, 1);
  dependent_set_objective(source, model, objective, MAXIMIZATION);
  if (!dependent_check(source, model, objective, MAXIMIZATION)) return false;
  dependent_add_row(source, model, 2);
  MIP_Problem copy(source);
  Dependent_MIP_Model clipped(model);
  clipped.v_upper = 1;
  copy.add_constraint(dependent_coordinate(model, 0)
                      -dependent_coordinate(model, 1) <= 1);
  return dependent_check(copy, clipped, objective, MAXIMIZATION)
    && dependent_check(source, model, objective, MAXIMIZATION);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_copy_solved_divergence() {
  const Dependent_MIP_Model model;
  const Dependent_MIP_Objective objective = {0,0,1,-1,0};
  MIP_Problem source(4);
  dependent_build(source, model);
  dependent_set_objective(source, model, objective, MAXIMIZATION);
  if (!dependent_check(source, model, objective, MAXIMIZATION)) return false;
  MIP_Problem copy(source);
  Dependent_MIP_Model clipped(model);
  clipped.u_upper = 1;
  copy.add_constraint(dependent_coordinate(model, 0)
                      +dependent_coordinate(model, 1) <= 1);
  dependent_set_objective(copy, clipped, objective, MINIMIZATION);
  return dependent_check(copy, clipped, objective, MINIMIZATION)
    && dependent_check(source, model, objective, MAXIMIZATION);
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_infeasible_cached_history() {
  const Dependent_MIP_Model model;
  MIP_Problem mip(4);
  dependent_build(mip, model);
  dependent_set_objective(mip, model, {1,0,0,0,0}, MAXIMIZATION);
  if (!dependent_check(mip, model, {1,0,0,0,0}, MAXIMIZATION)) return false;
  const auto x = dependent_coordinate(model, 0);
  const auto z = dependent_coordinate(model, 2);
  const auto w = dependent_coordinate(model, 3);
  mip.add_constraint(z+w-2*x == 4);
  if (mip.solve() != UNFEASIBLE_MIP_PROBLEM || !mip.OK()
      || mip.is_satisfiable()) return false;
  mip.add_constraint(0*Variable(3) >= 0);
  dependent_add_row(mip, model, 3);
  dependent_set_objective(mip, model, {0,0,1,-1,0}, MINIMIZATION);
  return mip.solve() == UNFEASIBLE_MIP_PROBLEM && mip.OK()
    && !mip.is_satisfiable();
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool dependent_equalities_clear_rebuild_sparse_history() {
  const Dependent_MIP_Model model;
  MIP_Problem mip(4);
  dependent_build(mip, model);
  dependent_set_objective(mip, model, {1,-2,0,0,0}, MAXIMIZATION);
  if (!dependent_check(mip, model, {1,-2,0,0,0}, MAXIMIZATION)) return false;
  mip.clear();
  if (mip.space_dimension() != 0
      || mip.constraints_begin() != mip.constraints_end()
      || !mip.integer_space_dimensions().empty() || !mip.OK()) return false;
  mip.add_space_dimensions_and_embed(7);
  Dependent_MIP_Model sparse;
  sparse.dimension = 7;
  sparse.index[0] = 5;
  sparse.index[1] = 0;
  sparse.index[2] = 6;
  sparse.index[3] = 2;
  sparse.shift[0] = -2;
  sparse.shift[2] = 3;
  dependent_build(mip, sparse);
  dependent_set_objective(mip, sparse, {-2,3,1,-1,1}, MAXIMIZATION);
  if (!dependent_check(mip, sparse, {-2,3,1,-1,1}, MAXIMIZATION)) return false;
  for (const auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                             MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                             MIP_Problem::PRICING_TEXTBOOK}) {
    mip.set_control_parameter(pricing);
    dependent_set_objective(mip, sparse, {0,0,1,-1,0}, MINIMIZATION);
    if (mip.get_control_parameter(MIP_Problem::PRICING) != pricing
        || !dependent_check(mip, sparse, {0,0,1,-1,0}, MINIMIZATION)) return false;
  }
  return true;
}

// These checks use only a strict lower bound: every public input constraint
// is owned by the problem, and a selected 4097-bit coefficient needs at least
// ceil(4097/CHAR_BIT) bytes outside its fixed-size Constraint object.
// Vector growth, tableau shape and GMP allocation rounding are unspecified.
/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
bool
frontier_memory_bounds(const MIP_Problem& problem, std::size_t constraints,
                       memory_size_type coefficient_bytes = 0) {
  const memory_size_type external = problem.external_memory_in_bytes();
  const memory_size_type total = problem.total_memory_in_bytes();
  const memory_size_type lower_bound
    = constraints * sizeof(Constraint) + coefficient_bytes;
  nout << "MIP memory: external=" << external
       << ", owned lower bound=" << lower_bound << endl;
  return problem.OK() && external >= lower_bound
    && total == sizeof(problem) + external
    && problem.external_memory_in_bytes() == external
    && problem.total_memory_in_bytes() == total;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
bool
frontier_value(const MIP_Problem& problem, Coefficient_traits::const_reference n,
               Coefficient_traits::const_reference d) {
  Coefficient actual_n, actual_d;
  problem.optimal_value(actual_n, actual_d);
  return actual_d > 0
    && MIP_Coefficient_Test::integer(d)*MIP_Coefficient_Test::integer(actual_n)
       == MIP_Coefficient_Test::integer(n)*MIP_Coefficient_Test::integer(actual_d);
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
frontier_iterator_values(const MIP_Problem& problem,
                         const std::vector<Constraint>& expected) {
  const auto begin = problem.constraints_begin();
  const auto end = problem.constraints_end();
  using Difference = MIP_Problem::const_iterator::difference_type;
  const Difference size = static_cast<Difference>(expected.size());
  if (end - begin != size || begin - end != -size
      || begin + size != end || end - size != begin
      || begin + 0 != begin || end - 0 != end) {
    return false;
  }
  for (Difference i = 0; i < size; ++i) {
    auto forward = begin + i;
    auto backward = end - (size - i);
    if (forward != backward || !forward->is_equal_to(expected[static_cast<std::size_t>(i)])
        || !(*backward).is_equal_to(expected[static_cast<std::size_t>(i)])) {
      return false;
    }
    auto offset = end;
    if (&(offset += i - size) != &offset || offset != forward
        || &(offset -= i - size) != &offset || offset != end) {
      return false;
    }
    offset = begin;
    if (&(offset += i) != &offset || offset != forward
        || &(offset -= i) != &offset || offset != begin) {
      return false;
    }
    const auto old_forward = forward++;
    if (old_forward != begin + i || forward != begin + (i + 1)) {
      return false;
    }
    if (&(--forward) != &forward || forward != old_forward) {
      return false;
    }
    backward = end - i;
    const auto old_backward = backward--;
    if (old_backward != end - i || backward != end - (i + 1)
        || !(old_backward != backward)) {
      return false;
    }
    if (&(++backward) != &backward || backward != old_backward) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
std::vector<Constraint>
frontier_input_sequence(const MIP_Problem& problem) {
  std::vector<Constraint> sequence;
  for (auto& constraint :
       std::ranges::subrange(problem.constraints_begin(),
                             problem.constraints_end())) {
    sequence.push_back(constraint);
  }
  return sequence;
}

/*!
  \brief Check constraint iterator random access pending.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001471
*/
bool
constraint_iterator_random_access_pending() {
  const Variable A(0), B(1), C(2);
  MIP_Problem problem(3);
  const std::vector<Constraint> inputs
    = {A >= -3, B <= 5, C == A + B, A + B <= 2};
  for (const Constraint& input : inputs) {
    problem.add_constraint(input);
  }
  // Establish the complete input multiset independently of traversal order.
  const auto sequence = frontier_input_sequence(problem);
  if (sequence.size() != inputs.size()) {
    return false;
  }
  for (const Constraint& input : inputs) {
    unsigned occurrences = 0;
    for (const Constraint& observed : sequence) {
      if (observed.is_equal_to(input)) {
        ++occurrences;
      }
    }
    if (occurrences != 1) {
      return false;
    }
  }
  return frontier_iterator_values(problem, sequence)
    && frontier_memory_bounds(problem, inputs.size());
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
constraint_iterator_copy_and_pending_solve() {
  const Variable A(0), B(1);
  MIP_Problem problem(2);
  problem.add_constraint(A >= 0);
  problem.add_constraint(B >= 0);
  problem.add_constraint(2*A + B <= 5);
  problem.set_objective_function(A + B);
  auto sequence = frontier_input_sequence(problem);
  if (!frontier_iterator_values(problem, sequence)
      || problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, Coefficient(5), Coefficient(1))
      || !frontier_iterator_values(problem, sequence)) {
    return false;
  }
  MIP_Problem copy(problem);
  if (!frontier_iterator_values(copy, sequence)) {
    return false;
  }
  problem.add_constraint(B <= 1);
  const auto tightened = frontier_input_sequence(problem);
  if (tightened.size() != sequence.size() + 1
      || !frontier_iterator_values(problem, tightened)
      || !frontier_iterator_values(copy, sequence)
      || problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, Coefficient(3), Coefficient(1))) {
    return false;
  }
  return frontier_iterator_values(problem, tightened)
    && frontier_iterator_values(copy, sequence)
    && copy.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(copy, Coefficient(5), Coefficient(1));
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
memory_trivial_and_clear_reuse() {
  MIP_Problem problem;
  const std::vector<Constraint> empty;
  if (!frontier_iterator_values(problem, empty)
      || !frontier_memory_bounds(problem, 0)
      || problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, Coefficient(0), Coefficient(1))
      || !frontier_memory_bounds(problem, 0)) {
    return false;
  }
  problem.add_space_dimensions_and_embed(19);
  const Variable S(18);
  problem.add_constraint(S >= -2);
  problem.add_constraint(S <= 3);
  problem.set_objective_function(2*S + 1);
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, Coefficient(7), Coefficient(1))
      || !frontier_memory_bounds(problem, 2)) {
    return false;
  }
  problem.clear();
  return problem.space_dimension() == 0
    && problem.integer_space_dimensions().empty()
    && frontier_iterator_values(problem, empty)
    && frontier_memory_bounds(problem, 0)
    && problem.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(problem, Coefficient(0), Coefficient(1));
}

#ifdef PPL_GMP_INTEGERS
/*!
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
constexpr unsigned memory_coefficient_exponent = 4096;
/*!
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
constexpr memory_size_type minimum_coefficient_bytes
  = (memory_coefficient_exponent + 1 + CHAR_BIT - 1) / CHAR_BIT;
#else
// Bounded coefficients store their value inline.
constexpr unsigned memory_coefficient_exponent = 1;
constexpr memory_size_type minimum_coefficient_bytes = 0;
#endif

/*! @verifies PPL-SPEC-001482
*/
bool
memory_multiprecision_pending_copy() {
  const Variable A(0);
  Coefficient large(1);
  mul_2exp_assign(large, large, memory_coefficient_exponent);
  const memory_size_type coefficient_bytes = minimum_coefficient_bytes;
  std::unique_ptr<MIP_Problem> source(new MIP_Problem(1));
  source->add_constraint(A >= large);
  source->add_constraint(A <= large + 2);
  source->set_objective_function(3*A + 1);
  if (!frontier_memory_bounds(*source, 2, coefficient_bytes)) {
    return false;
  }
  MIP_Problem copy(*source);
  source.reset();
  if (!frontier_memory_bounds(copy, 2, coefficient_bytes)
      || copy.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(copy, 3*large + 7, Coefficient(1))
      || !frontier_memory_bounds(copy, 2, coefficient_bytes)) {
    return false;
  }
  copy.add_constraint(A <= large + 1);
  return frontier_memory_bounds(copy, 3, coefficient_bytes)
    && copy.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(copy, 3*large + 4, Coefficient(1))
    && frontier_memory_bounds(copy, 3, coefficient_bytes);
}

/*!
  @verifies PPL-SPEC-001482
*/
bool
memory_rational_solve_and_pending_bound() {
  const Variable A(0);
  MIP_Problem problem(1);
  problem.add_constraint(A >= 0);
  problem.add_constraint(2*A <= 5);
  problem.set_objective_function(3*A + 1);
  if (!frontier_memory_bounds(problem, 2)
      || problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, Coefficient(17), Coefficient(2))
      || !frontier_memory_bounds(problem, 2)) {
    return false;
  }
  const Generator saved = problem.optimizing_point();
  const memory_size_type stable = problem.external_memory_in_bytes();
  if (saved != point(5*A, 2)
      || problem.external_memory_in_bytes() != stable) {
    return false;
  }
  problem.add_constraint(A <= 2);
  return frontier_memory_bounds(problem, 3)
    && problem.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(problem, Coefficient(7), Coefficient(1))
    && problem.optimizing_point() == point(2*A)
    && saved == point(5*A, 2)
    && frontier_memory_bounds(problem, 3);
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
memory_branch_and_bound_copy_history() {
  const Variable A(0), B(1);
  MIP_Problem problem(2);
  problem.add_constraint(A >= 0);
  problem.add_constraint(B >= 0);
  problem.add_constraint(2*A <= 5);
  problem.add_constraint(2*B <= 5);
  problem.add_constraint(2*A + 2*B <= 7);
  problem.add_to_integer_space_dimensions(Variables_Set(A, B));
  problem.set_objective_function(3*A + 2*B);
  // Enumerating A,B in {0,1,2} with A+B <= 3 gives unique optimum (2,1).
  if (!frontier_memory_bounds(problem, 5)
      || problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, Coefficient(8), Coefficient(1))
      || problem.optimizing_point() != point(2*A + B)
      || !frontier_memory_bounds(problem, 5)) {
    return false;
  }
  MIP_Problem copy(problem);
  problem.add_constraint(A <= 1);
  return frontier_memory_bounds(problem, 6)
    && frontier_memory_bounds(copy, 5)
    && problem.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(problem, Coefficient(7), Coefficient(1))
    && problem.optimizing_point() == point(A + 2*B)
    && copy.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(copy, Coefficient(8), Coefficient(1))
    && frontier_memory_bounds(problem, 6)
    && frontier_memory_bounds(copy, 5);
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
memory_infeasible_and_unbounded_states() {
  const Variable A(0);
  MIP_Problem infeasible(1);
  infeasible.add_constraint(A <= 0);
  infeasible.add_constraint(A >= 1);
  if (!frontier_memory_bounds(infeasible, 2)
      || infeasible.solve() != UNFEASIBLE_MIP_PROBLEM
      || !frontier_memory_bounds(infeasible, 2)) {
    return false;
  }
  MIP_Problem copy(infeasible);
  if (!frontier_memory_bounds(copy, 2)
      || copy.solve() != UNFEASIBLE_MIP_PROBLEM) {
    return false;
  }
  MIP_Problem unbounded(1);
  unbounded.add_constraint(A >= 0);
  unbounded.set_objective_function(A);
  if (!frontier_memory_bounds(unbounded, 1)
      || unbounded.solve() != UNBOUNDED_MIP_PROBLEM
      || !frontier_memory_bounds(unbounded, 1)) {
    return false;
  }
  unbounded.add_constraint(2*A <= 3);
  return frontier_memory_bounds(unbounded, 2)
    && unbounded.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(unbounded, Coefficient(3), Coefficient(2))
    && frontier_memory_bounds(unbounded, 2)
    && infeasible.solve() == UNFEASIBLE_MIP_PROBLEM
    && copy.solve() == UNFEASIBLE_MIP_PROBLEM;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
namespace_swap_pending_and_solved_metadata() {
  const Variable A(0), B(1);
  MIP_Problem solved(1);
  solved.add_constraint(A >= 0);
  solved.add_constraint(2*A <= 5);
  solved.add_to_integer_space_dimensions(Variables_Set(A));
  solved.set_objective_function(3*A + 1);
  solved.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
  if (solved.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(solved, Coefficient(7), Coefficient(1))) {
    return false;
  }
  MIP_Problem pending(2);
  pending.add_constraint(B >= -3);
  pending.add_constraint(B <= 4);
  pending.set_objective_function(2*B - 1);
  pending.set_optimization_mode(MINIMIZATION);
  const auto solved_inputs = frontier_input_sequence(solved);
  const auto pending_inputs = frontier_input_sequence(pending);
  const memory_size_type solved_bytes = solved.external_memory_in_bytes();
  const memory_size_type pending_bytes = pending.external_memory_in_bytes();
  Parma_Polyhedra_Library::swap(solved, pending);
  if (solved.space_dimension() != 2 || pending.space_dimension() != 1
      || solved.optimization_mode() != MINIMIZATION
      || pending.optimization_mode() != MAXIMIZATION
      || !solved.integer_space_dimensions().empty()
      || pending.integer_space_dimensions() != Variables_Set(A)
      || pending.get_control_parameter(MIP_Problem::PRICING)
           != MIP_Problem::PRICING_TEXTBOOK
      || solved.external_memory_in_bytes() != pending_bytes
      || pending.external_memory_in_bytes() != solved_bytes
      || !frontier_iterator_values(solved, pending_inputs)
      || !frontier_iterator_values(pending, solved_inputs)
      || !frontier_value(pending, Coefficient(7), Coefficient(1))
      || solved.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(solved, Coefficient(-7), Coefficient(1))) {
    return false;
  }
  const memory_size_type before_self = pending.external_memory_in_bytes();
  Parma_Polyhedra_Library::swap(pending, pending);
  return pending.external_memory_in_bytes() == before_self
    && frontier_value(pending, Coefficient(7), Coefficient(1))
    && frontier_memory_bounds(solved, 2)
    && frontier_memory_bounds(pending, 2);
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
ostream_problem_metadata_and_const_observation() {
  const Variable A(0);
  MIP_Problem problem(1);
  problem.add_constraint(A >= 0);
  problem.add_constraint(A <= 2);
  problem.add_to_integer_space_dimensions(Variables_Set(A));
  problem.set_objective_function(3*A + 1);
  problem.set_optimization_mode(MINIMIZATION);
  const MIP_Problem& observed = problem;
  std::ostringstream pending;
  Parma_Polyhedra_Library::IO_Operators::operator<<(pending, observed);
  const std::string text = pending.str();
  for (const char* field : {"Constraints:", "A >= 0", "-A >= -2",
                            "Objective function: 3*A + 1",
                            "Optimization mode: MINIMIZATION",
                            "Integer variables: { A }"}) {
    if (text.find(field) == std::string::npos) {
      nout << text << endl;
      return false;
    }
  }
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, Coefficient(1), Coefficient(1))) {
    return false;
  }
  std::ostringstream solved;
  Parma_Polyhedra_Library::IO_Operators::operator<<(solved, observed);
  if (solved.str() != text) {
    return false;
  }
  problem.set_optimization_mode(MAXIMIZATION);
  std::ostringstream changed;
  Parma_Polyhedra_Library::IO_Operators::operator<<(changed, observed);
  return changed.str().find("Optimization mode: MAXIMIZATION")
      != std::string::npos
    && changed.str().find("Optimization mode: MINIMIZATION")
      == std::string::npos
    && problem.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(problem, Coefficient(7), Coefficient(1));
}

/*! @verifies PPL-SPEC-001481
    @verifies PPL-SPEC-001482
*/
bool
memory_loaded_solved_multiprecision_history() {
  const Variable A(0);
  Coefficient large(1);
  mul_2exp_assign(large, large, memory_coefficient_exponent);
  const memory_size_type coefficient_bytes = minimum_coefficient_bytes;
  MIP_Problem original(1);
  original.add_constraint(A >= large);
  original.add_constraint(2*A <= 2*large + 3);
  original.set_objective_function(2*A - 1);
  if (original.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(original, 2*large + 2, Coefficient(1))) {
    return false;
  }
  std::ostringstream dump;
  original.ascii_dump(dump);
  MIP_Problem restored;
  std::istringstream input(dump.str());
  if (!restored.ascii_load(input)
      || !frontier_memory_bounds(restored, 2, coefficient_bytes)
      || !frontier_value(restored, 2*large + 2, Coefficient(1))) {
    return false;
  }
  restored.add_constraint(A <= large + 1);
  return frontier_memory_bounds(restored, 3, coefficient_bytes)
    && restored.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(restored, 2*large + 1, Coefficient(1))
    && frontier_value(original, 2*large + 2, Coefficient(1))
    && frontier_memory_bounds(restored, 3, coefficient_bytes)
    && frontier_memory_bounds(original, 2, coefficient_bytes);
}

/*!
  @verifies PPL-SPEC-001482
*/
bool
integer_index_payload_is_counted() {
  constexpr dimension_type count = 512;
  MIP_Problem problem(count);
  const memory_size_type before = problem.external_memory_in_bytes();
  const Variables_Set integers(Variable(0), Variable(count - 1));
  problem.add_to_integer_space_dimensions(integers);
  const memory_size_type after = problem.external_memory_in_bytes();
  // Distinct addressable set elements cannot fit in its fixed-size header.
  // Exclude tree links, padding, allocator overhead and all other members.
  const memory_size_type index_bytes = count * sizeof(dimension_type);
  const memory_size_type minimum_external
    = index_bytes > sizeof(Variables_Set)
        ? index_bytes - sizeof(Variables_Set) : 0;
  return problem.OK() && problem.integer_space_dimensions() == integers
    && after >= minimum_external && after > before
    && problem.total_memory_in_bytes() == sizeof(problem) + after;
}

/*!
  @verifies PPL-SPEC-001482
*/
bool
integer_payload_lower_bound(const MIP_Problem& problem) {
  const Variables_Set& integers = problem.integer_space_dimensions();
  const memory_size_type index_bytes
    = integers.size() * sizeof(dimension_type);
  const memory_size_type minimum_external
    = index_bytes > sizeof(Variables_Set)
        ? index_bytes - sizeof(Variables_Set) : 0;
  const memory_size_type external = problem.external_memory_in_bytes();
  return problem.OK() && external >= minimum_external
    && problem.total_memory_in_bytes() == sizeof(problem) + external;
}

/*!
  @verifies PPL-SPEC-001482
*/
bool
integer_index_memory_copy_clear_and_swap_history() {
  const Variables_Set integers(Variable(0), Variable(511));
  MIP_Problem source(512);
  source.add_to_integer_space_dimensions(integers);
  MIP_Problem copy(source);
  MIP_Problem assigned(1);
  assigned = copy;
  source.clear();
  if (source.space_dimension() != 0
      || !source.integer_space_dimensions().empty()
      || !integer_payload_lower_bound(source)
      || copy.integer_space_dimensions() != integers
      || assigned.integer_space_dimensions() != integers
      || !integer_payload_lower_bound(copy)
      || !integer_payload_lower_bound(assigned))
    return false;
  MIP_Problem smaller(3);
  Variables_Set small_integers;
  small_integers.insert(Variable(1));
  smaller.add_to_integer_space_dimensions(small_integers);
  const memory_size_type copy_memory = copy.external_memory_in_bytes();
  const memory_size_type small_memory = smaller.external_memory_in_bytes();
  Parma_Polyhedra_Library::swap(copy, smaller);
  if (copy.integer_space_dimensions() != small_integers
      || smaller.integer_space_dimensions() != integers
      || copy.external_memory_in_bytes() != small_memory
      || smaller.external_memory_in_bytes() != copy_memory
      || !integer_payload_lower_bound(copy)
      || !integer_payload_lower_bound(smaller))
    return false;
  Parma_Polyhedra_Library::swap(smaller, smaller);
  assigned.clear();
  return smaller.integer_space_dimensions() == integers
    && smaller.external_memory_in_bytes() == copy_memory
    && integer_payload_lower_bound(smaller)
    && assigned.integer_space_dimensions().empty()
    && integer_payload_lower_bound(assigned);
}

// The affine coordinates u,v,w below identify a tetrahedron. Its four
// vertices are (0,0,0), (L,0,0), (0,L,0), (0,0,L), so a linear objective
// attains its extrema on this explicit list. Auxiliary equalities embed the
// same tetrahedron in five dimensions; they introduce no additional choices.
/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
using Simplex_Point = std::array<mpq_class, 5>;

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
mpq_class
simplex_read_coefficient(const Coefficient& value) {
  std::ostringstream output;
  output << value;
  return mpq_class(output.str());
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
affine_simplex_pricing_matrix(unsigned scenario) {
  const bool padded = (scenario & 1) != 0;
  const bool rational = (scenario & 2) != 0;
  const bool reflected = (scenario & 4) != 0;
  const Variable x(0), y(padded ? 2 : 1), z(padded ? 5 : 2);
  const Variable a(padded ? 1 : 3), b(4);
  const dimension_type dimension = padded ? 6 : 5;
  const int sx = reflected ? -2 : (rational ? 2 : 1);
  const int sy = rational ? 3 : 1;
  const int sz = reflected ? -5 : (rational ? 5 : 1);
  const int h = scenario == 0 ? 0 : -3;
  const int k = scenario == 0 ? 0 : 2;
  const int l = scenario == 0 ? 0 : -1;
  const int limit = 5;
  const Linear_Expression u = sx*x - h;
  const Linear_Expression v = sy*y - 2*x - k;
  const Linear_Expression w = sz*z + 3*y - 5*x - l;
  const Linear_Expression ea = a - 2*x + 3*z - 7;
  const Linear_Expression eb = b + x - 2*y + z + 3;
  std::array<Simplex_Point, 4> vertices;
  for (unsigned i = 0; i != vertices.size(); ++i) {
    const mpq_class pu = i == 1 ? limit : 0;
    const mpq_class pv = i == 2 ? limit : 0;
    const mpq_class pw = i == 3 ? limit : 0;
    auto& point = vertices.at(i);
    point.at(0) = (pu+h)/sx;
    point.at(1) = (pv+2*point.at(0)+k)/sy;
    point.at(2) = (pw-3*point.at(1)+5*point.at(0)+l)/sz;
    point.at(3) = 2*point.at(0)-3*point.at(2)+7;
    point.at(4) = -point.at(0)+2*point.at(1)-point.at(2)-3;
  }
  const std::array<std::array<int, 5>, 5> costs = {{{{1,-2,3,0,0}},
    {{0,0,0,1,-1}}, {{-3,1,-2,2,1}}, {{0,0,0,0,0}}, {{2,-1,0,-1,2}}}};
  const MIP_Problem::Control_Parameter_Value pricings[] = {
    MIP_Problem::PRICING_TEXTBOOK, MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
    MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT
  };
  for (unsigned history = 0; history != 3; ++history) {
    for (const auto pricing : pricings) {
      MIP_Problem problem(dimension);
      problem.set_control_parameter(pricing);
      problem.add_constraint(u >= 0);
      problem.add_constraint(v >= 0);
      problem.add_constraint(w >= 0);
      problem.add_constraint(u+v+w <= limit);
      if (history != 0) {
        problem.set_objective_function(x-2*y+3*z);
        if (problem.solve() != OPTIMIZED_MIP_PROBLEM)
          return false;
      }
      // Reverse genuinely dependent equality rows after a cached solve.
      if (history == 2) {
        problem.add_constraint(3*ea-2*eb == 0);
        problem.add_constraint(eb == 0);
        problem.add_constraint(ea == 0);
      }
      else {
        problem.add_constraint(ea == 0);
        problem.add_constraint(eb == 0);
        problem.add_constraint(3*ea-2*eb == 0);
      }
      for (const auto& cost : costs) {
        Linear_Expression objective(cost.at(0)*x+cost.at(1)*y+cost.at(2)*z
                                    +cost.at(3)*a+cost.at(4)*b+2);
        problem.set_objective_function(objective);
        for (const auto mode : {MINIMIZATION, MAXIMIZATION}) {
          mpq_class expected;
          for (unsigned i = 0; i != vertices.size(); ++i) {
            mpq_class value(2);
            for (unsigned j = 0; j != 5; ++j)
              value += cost.at(j)*vertices.at(i).at(j);
            if (i == 0 || (mode == MINIMIZATION ? value < expected
                                               : value > expected))
              expected = value;
          }
          problem.set_optimization_mode(mode);
          if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()) {
            nout << "affine simplex status, scenario=" << scenario
                 << " history=" << history << " pricing=" << pricing << endl;
            return false;
          }
          Coefficient numerator, denominator;
          problem.optimal_value(numerator, denominator);
          const mpq_class den = simplex_read_coefficient(denominator);
          if (den <= 0 || simplex_read_coefficient(numerator)/den != expected)
            return false;
          const Generator& optimum = problem.optimizing_point();
          const mpq_class divisor = simplex_read_coefficient(optimum.divisor());
          if (!optimum.is_point() || divisor <= 0)
            return false;
          Simplex_Point found;
          const std::array<Variable, 5> axes = {{x,y,z,a,b}};
          for (unsigned j = 0; j != 5; ++j)
            found.at(j) = simplex_read_coefficient(optimum.coefficient(axes.at(j)))
              / divisor;
          const mpq_class fu = sx*found.at(0)-h;
          const mpq_class fv = sy*found.at(1)-2*found.at(0)-k;
          const mpq_class fw = sz*found.at(2)+3*found.at(1)-5*found.at(0)-l;
          mpq_class value(2);
          for (unsigned j = 0; j != 5; ++j)
            value += cost.at(j)*found.at(j);
          if (fu < 0 || fv < 0 || fw < 0 || fu+fv+fw > limit
              || found.at(3) != 2*found.at(0)-3*found.at(2)+7
              || found.at(4) != -found.at(0)+2*found.at(1)-found.at(2)-3
              || value != expected)
            return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool affine_tetrahedron_pricing_matches_four_literal_vertices() { return affine_simplex_pricing_matrix(0); }
/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool sparse_affine_tetrahedron_retains_its_literal_vertex_extrema() { return affine_simplex_pricing_matrix(1); }
/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool rational_tetrahedron_pricing_matches_exact_vertex_extrema() { return affine_simplex_pricing_matrix(2); }
/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool sparse_rational_tetrahedron_keeps_dependent_equalities_consistent() { return affine_simplex_pricing_matrix(3); }
/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool reflected_tetrahedron_pricing_preserves_negative_coordinates() { return affine_simplex_pricing_matrix(4); }
/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool sparse_reflected_tetrahedron_preserves_cached_objective_changes() { return affine_simplex_pricing_matrix(5); }
/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool rational_reflections_keep_auxiliary_equalities_and_extrema() { return affine_simplex_pricing_matrix(6); }
/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool sparse_rational_reflections_keep_all_pricing_extrema() { return affine_simplex_pricing_matrix(7); }

#ifdef PPL_GMP_INTEGERS
/*!
  @verifies PPL-SPEC-001476
*/
bool
large_basis_value(const MIP_Problem& problem, const mpq_class& expected) {
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()) {
    return false;
  }
  Coefficient numerator, denominator;
  problem.optimal_value(numerator, denominator);
  mpq_class actual(numerator, denominator);
  actual.canonicalize();
  if (actual != expected) {
    nout << "expected " << expected << ", obtained " << actual << '\n';
    return false;
  }
  return true;
}

#endif

/*! \brief Checks pricing with multiprecision rational vertices.

    For \f$a,b,c > 1\f$, the box has coordinate maxima
    \f$1/a,1/b,1/c\f$. An integral coordinate must be zero; imposing
    \f$ax=1\f$ after requiring
    integral x therefore makes the region empty.

    @verifies PPL-SPEC-001475
    @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480
    @verifies PPL-SPEC-001481 */
bool
large_basis_pricing_preserves_public_queries() {
#ifdef PPL_GMP_INTEGERS
  const Variable x(0), y(1), z(2);
  for (unsigned bits : {1024U, 1100U, 4096U}) {
    const mpz_class a = (mpz_class(1) << bits) + 1;
    const mpz_class b = a + 2;
    const mpz_class c = a + 4;
    mpq_class upper = mpq_class(1, a) + mpq_class(1, b) + mpq_class(1, c);
    upper.canonicalize();
    for (const auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                              MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                              MIP_Problem::PRICING_TEXTBOOK}) {
      MIP_Problem problem(3);
      problem.set_control_parameter(pricing);
      problem.add_constraint(x >= 0);
      problem.add_constraint(y >= 0);
      problem.add_constraint(z >= 0);
      problem.add_constraint(a * x <= 1);
      problem.add_constraint(b * y <= 1);
      problem.add_constraint(c * z <= 1);
      problem.set_objective_function(x + y + z);
      if (!large_basis_value(problem, upper)) {
        return false;
      }
      const Generator& vertex = problem.optimizing_point();
      if (a * vertex.coefficient(x) != vertex.divisor()
          || b * vertex.coefficient(y) != vertex.divisor()
          || c * vertex.coefficient(z) != vertex.divisor()) {
        return false;
      }
      std::ostringstream output;
      problem.ascii_dump(output);
      MIP_Problem reloaded;
      std::istringstream input(output.str());
      if (!reloaded.ascii_load(input) || !large_basis_value(reloaded, upper)) {
        return false;
      }
      problem.set_optimization_mode(MINIMIZATION);
      if (!large_basis_value(problem, mpq_class(0))) {
        return false;
      }
      problem.set_optimization_mode(MAXIMIZATION);
      problem.add_to_integer_space_dimensions(Variables_Set(x));
      mpq_class mixed_upper = mpq_class(1, b) + mpq_class(1, c);
      mixed_upper.canonicalize();
      if (!large_basis_value(problem, mixed_upper)
          || problem.optimizing_point().coefficient(x) != 0) {
        return false;
      }
      problem.add_to_integer_space_dimensions(Variables_Set(y, z));
      if (!large_basis_value(problem, mpq_class(0))) {
        return false;
      }
      problem.add_constraint(a * x == 1);
      if (problem.is_satisfiable()
          || problem.solve() != UNFEASIBLE_MIP_PROBLEM || !problem.OK()) {
        return false;
      }
    }
  }
#endif
  return true;
}

/*! \brief Checks reference products beyond a bounded coefficient range.

    The constant optimum is \f$16\f$. Comparing it with \f$0/16\f$
    requires the exact product \f$16 \cdot 16 = 256\f$ in the oracle.
    @verifies PPL-SPEC-001479 */
bool
exact_reference_products_keep_large_cross_products() {
  const Coefficient sixteen(16);
  const mpz_class square = MIP_Coefficient_Test::integer(sixteen)
                          *MIP_Coefficient_Test::integer(sixteen);
  if (square != 256 || square == 0) {
    return false;
  }
  MIP_Problem problem;
  problem.set_objective_function(Linear_Expression(16));
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM
      || !frontier_value(problem, sixteen, Coefficient(1))
      || frontier_value(problem, Coefficient(0), sixteen)) {
    return false;
  }
  problem.set_objective_function(Linear_Expression(-16));
  return problem.solve() == OPTIMIZED_MIP_PROBLEM
    && frontier_value(problem, Coefficient(-16), Coefficient(1))
    && !frontier_value(problem, Coefficient(0), sixteen);
}

/*! \brief Checks the affine image of a literal three-vertex triangle.

    The region \f$x,y \ge 0,\ x+y \le 1,\ a=x-y\f$ has vertices
    \f$(0,0,0), (1,0,1), (0,1,-1)\f$. Linear extrema occur there.
    Integral \f$x,y\f$ preserve these extrema; \f$2x=1\f$ is then infeasible.
    @verifies PPL-SPEC-001475
    @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
small_affine_simplex_has_literal_vertex_optima() {
  const Variable x(0), y(1), a(2);
  const std::array<Variable, 3> axes{{x,y,a}};
  const std::array<std::array<int, 3>, 3> vertices{{
    {{0,0,0}}, {{1,0,1}}, {{0,1,-1}}
  }};
  const std::array<std::array<int, 3>, 3> costs{{
    {{1,1,0}}, {{0,0,1}}, {{-1,1,0}}
  }};
  for (const auto pricing : {MIP_Problem::PRICING_TEXTBOOK,
                             MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                             MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT}) {
    for (const bool pending : {false, true}) {
      MIP_Problem problem(3);
      problem.set_control_parameter(pricing);
      problem.add_constraint(x >= 0);
      problem.add_constraint(y >= 0);
      problem.add_constraint(x+y <= 1);
      if (pending) {
        problem.set_objective_function(x+y);
        if (problem.solve() != OPTIMIZED_MIP_PROBLEM
            || !frontier_value(problem, Coefficient(1), Coefficient(1))) {
          return false;
        }
        problem.add_constraint(a+y == x);
        problem.add_constraint(a == x-y);
      }
      else {
        problem.add_constraint(a == x-y);
        problem.add_constraint(a+y == x);
      }
      for (const auto& cost : costs) {
        Linear_Expression objective;
        for (unsigned i = 0; i != 3; ++i) {
          objective += cost[i]*axes[i];
        }
        problem.set_objective_function(objective);
        for (const auto mode : {MINIMIZATION, MAXIMIZATION}) {
          int expected = 0;
          bool first = true;
          for (const auto& vertex : vertices) {
            int value = 0;
            for (unsigned i = 0; i != 3; ++i) {
              value += cost[i]*vertex[i];
            }
            if (first || (mode == MINIMIZATION ? value < expected
                                               : value > expected)) {
              expected = value;
            }
            first = false;
          }
          problem.set_optimization_mode(mode);
          if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()
              || !frontier_value(problem, Coefficient(expected), Coefficient(1))) {
            return false;
          }
          const auto& point = problem.optimizing_point();
          const auto& d = MIP_Coefficient_Test::integer(point.divisor());
          const auto& px = MIP_Coefficient_Test::integer(point.coefficient(x));
          const auto& py = MIP_Coefficient_Test::integer(point.coefficient(y));
          if (!point.is_point() || d <= 0 || px < 0 || py < 0 || px+py > d
              || MIP_Coefficient_Test::integer(point.coefficient(a)) != px-py) {
            return false;
          }
        }
      }
      problem.add_to_integer_space_dimensions(Variables_Set(x,y));
      problem.set_objective_function(a);
      for (const auto mode : {MINIMIZATION, MAXIMIZATION}) {
        problem.set_optimization_mode(mode);
        const int expected = mode == MINIMIZATION ? -1 : 1;
        if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()
            || !frontier_value(problem, Coefficient(expected), Coefficient(1))) {
          return false;
        }
      }
      problem.add_constraint(2*x == 1);
      if (problem.is_satisfiable() || problem.solve() != UNFEASIBLE_MIP_PROBLEM
          || !problem.OK()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(exact_reference_products_keep_large_cross_products);
  DO_TEST(small_affine_simplex_has_literal_vertex_optima);
  DO_TEST(large_basis_pricing_preserves_public_queries);
  DO_TEST(zero_dimensional_satisfiability_then_mode_change);
  DO_TEST(embedded_free_dimension_extends_cached_optimizing_point);
  DO_TEST(copy_pending_continuous);
  DO_TEST(copy_solved_integer);
  DO_TEST(copy_infeasible_continuous);
  DO_TEST(integer_dimensions_preserve_solved_problem);
  DO_TEST(integer_dimensions_preserve_infeasibility);
  DO_TEST(unbounded_integral_anchor);
  DO_TEST(bounded_fractional_anchor);
  DO_TEST(infeasible_unbounded_relaxation);
  DO_TEST(mixed_rational_pricing);
  DO_TEST(negative_mixed_minimization);
  DO_TEST(two_integer_branch_levels);
  DO_TEST(integer_coupled_equality_infeasible);
  DO_TEST(mixed_objective_and_mode_history);
  DO_TEST(mixed_incremental_bounds_and_integrality);
  DO_TEST(copy_solved_mixed_rational);
  DO_TEST(mixed_bounded_unbounded_swap);
  DO_TEST(unbounded_fractional_anchor);
  DO_TEST(mixed_dimension_extension);
  DO_TEST(pending_existing_integer_objective);
  DO_TEST(dependent_equalities_vertex_extrema);
  DO_TEST_COEFFICIENT_PROFILE(dependent_equalities_signed_coordinates, 16);
  DO_TEST_COEFFICIENT_PROFILE(dependent_equalities_translated_coordinates, 16);
  DO_TEST(dependent_equalities_scaled_rows);
  DO_TEST(dependent_equalities_row_order);
  DO_TEST(dependent_equalities_redundant_affine_rows);
  DO_TEST(dependent_equalities_integer_first_coordinate);
  DO_TEST(dependent_equalities_integer_second_coordinate);
  DO_TEST(dependent_equalities_all_integer_coordinates);
  DO_TEST(pending_equalities_after_bounded_solve);
  DO_TEST(pending_dependent_row_after_two_equalities);
  DO_TEST(dependent_equalities_pricing_after_cached_solution);
  DO_TEST(dependent_equalities_objective_and_mode_history);
  DO_TEST(dependent_equalities_tighten_u_history);
  DO_TEST(dependent_equalities_tighten_v_history);
  DO_TEST(dependent_equalities_late_integrality);
  DO_TEST(dependent_equalities_copy_pending_rows);
  DO_TEST(dependent_equalities_copy_solved_divergence);
  DO_TEST(dependent_equalities_infeasible_cached_history);
  DO_TEST(dependent_equalities_clear_rebuild_sparse_history);
  DO_TEST(constraint_iterator_random_access_pending);
  DO_TEST(constraint_iterator_copy_and_pending_solve);
  DO_TEST(memory_trivial_and_clear_reuse);
  DO_TEST(memory_multiprecision_pending_copy);
  DO_TEST(memory_rational_solve_and_pending_bound);
  DO_TEST(memory_branch_and_bound_copy_history);
  DO_TEST(memory_infeasible_and_unbounded_states);
  DO_TEST(namespace_swap_pending_and_solved_metadata);
  DO_TEST(ostream_problem_metadata_and_const_observation);
  DO_TEST(memory_loaded_solved_multiprecision_history);
  DO_TEST(integer_index_payload_is_counted);
  DO_TEST(integer_index_memory_copy_clear_and_swap_history);
  DO_TEST_COEFFICIENT_PROFILE(affine_tetrahedron_pricing_matches_four_literal_vertices, 32);
  DO_TEST_COEFFICIENT_PROFILE(sparse_affine_tetrahedron_retains_its_literal_vertex_extrema, 32);
  DO_TEST_COEFFICIENT_PROFILE(rational_tetrahedron_pricing_matches_exact_vertex_extrema, 64);
  DO_TEST_COEFFICIENT_PROFILE(sparse_rational_tetrahedron_keeps_dependent_equalities_consistent, 64);
  DO_TEST_COEFFICIENT_PROFILE(reflected_tetrahedron_pricing_preserves_negative_coordinates, 32);
  DO_TEST_COEFFICIENT_PROFILE(sparse_reflected_tetrahedron_preserves_cached_objective_changes, 32);
  DO_TEST_COEFFICIENT_PROFILE(rational_reflections_keep_auxiliary_equalities_and_extrema, 64);
  DO_TEST_COEFFICIENT_PROFILE(sparse_rational_reflections_keep_all_pricing_extrema, 64);
END_MAIN
