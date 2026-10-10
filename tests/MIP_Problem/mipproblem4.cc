/* Test the MIP_Problem class.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <memory>

namespace {

bool
test01() {
  MIP_Problem mip(0);
  mip.is_satisfiable();
  mip.set_optimization_mode(MINIMIZATION);
  mip.solve();
  return true;
}

bool
test02() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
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
END_MAIN
