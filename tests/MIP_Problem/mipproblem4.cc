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

// In coordinates X,Y,Z,W, put U=X+Y and V=X-Y.  The rectangle
// 0<=U<=2, 0<=V<=3 has four literal vertices; Z=U+1 and W=V+2.
// The third equality is the sum of the first two, irrespective of row order.
struct Dependent_MIP_Model {
  int sign[4] = {1, 1, 1, 1};
  int shift[4] = {0, 0, 0, 0};
  unsigned index[4] = {0, 1, 2, 3};
  dimension_type dimension = 4;
  unsigned integer_mask = 0;
  int u_lower = 0, u_upper = 2, v_lower = 0, v_upper = 3;
};

struct Dependent_MIP_Objective {
  int x, y, z, w, constant;
};

Linear_Expression dependent_coordinate(const Dependent_MIP_Model& m,
                                        unsigned i) {
  return Linear_Expression(m.sign[i]*(Variable(m.index[i])-m.shift[i]));
}

Linear_Expression dependent_objective(const Dependent_MIP_Model& m,
                                       Dependent_MIP_Objective o) {
  return o.x*dependent_coordinate(m, 0)+o.y*dependent_coordinate(m, 1)
    +o.z*dependent_coordinate(m, 2)+o.w*dependent_coordinate(m, 3)
    +o.constant;
}

void dependent_set_objective(MIP_Problem& mip, const Dependent_MIP_Model& m,
                             Dependent_MIP_Objective o,
                             Optimization_Mode mode) {
  mip.set_objective_function(dependent_objective(m, o));
  mip.set_optimization_mode(mode);
}

void dependent_add_bounds(MIP_Problem& mip, const Dependent_MIP_Model& m) {
  const auto x = dependent_coordinate(m, 0);
  const auto y = dependent_coordinate(m, 1);
  mip.add_constraint(x+y >= m.u_lower);
  mip.add_constraint(x+y <= m.u_upper);
  mip.add_constraint(x-y >= m.v_lower);
  mip.add_constraint(x-y <= m.v_upper);
}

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

void dependent_add_integers(MIP_Problem& mip,
                            const Dependent_MIP_Model& m) {
  Variables_Set variables;
  for (unsigned i = 0; i != 4; ++i) {
    if ((m.integer_mask & (1u << i)) != 0) variables.insert(m.index[i]);
  }
  mip.add_to_integer_space_dimensions(variables);
}

void dependent_build(MIP_Problem& mip, const Dependent_MIP_Model& m,
                      int scale = 1) {
  dependent_add_bounds(mip, m);
  for (unsigned row = 0; row != 3; ++row)
    dependent_add_row(mip, m, row, scale);
  dependent_add_integers(mip, m);
}

// This numerical oracle evaluates only the literal rectangle corners or the
// five endpoints of its coordinate-integer slices.  It uses no solver/domain.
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
  const Coefficient& divisor = point.divisor();
  for (auto i = mip.constraints_begin(); i != mip.constraints_end(); ++i) {
    const Constraint& c = *i;
    Coefficient value = c.inhomogeneous_term()*divisor;
    for (dimension_type j = 0; j != c.space_dimension(); ++j)
      add_mul_assign(value, c.coefficient(Variable(j)),
                     point.coefficient(Variable(j)));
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
    if (point.coefficient(Variable(dimension)) % divisor != 0) return false;
  }
  const int expected = dependent_expected_twice(m, o, mode);
  Coefficient literal = 0;
  const int coefficients[] = {o.x, o.y, o.z, o.w};
  for (unsigned i = 0; i != 4; ++i) {
    const Coefficient coordinate = m.sign[i]
      *(point.coefficient(Variable(m.index[i]))-m.shift[i]*divisor);
    add_mul_assign(literal, Coefficient(coefficients[i]), coordinate);
  }
  add_mul_assign(literal, Coefficient(o.constant), divisor);
  const bool ok = denominator > 0 && 2*numerator == expected*denominator
    && literal*denominator == numerator*divisor;
  if (!ok) {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    nout << "Dependent equalities: objective=" << mip.objective_function()
         << ", mode=" << mode << ", value=" << numerator << '/'
         << denominator << ", literal twice optimum=" << expected << '\n';
  }
  return ok;
}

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

bool dependent_equalities_scaled_rows() {
  const Dependent_MIP_Model model;
  for (const int scale : {1,-1,2,-3}) {
    if (!dependent_fresh_controls(model, {1,-2,0,0,0}, MAXIMIZATION,
                                   scale)) return false;
  }
  return true;
}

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

bool dependent_equalities_integer_first_coordinate() {
  return dependent_integer_controls(1);
}

bool dependent_equalities_integer_second_coordinate() {
  return dependent_integer_controls(2);
}

bool dependent_equalities_all_integer_coordinates() {
  return dependent_integer_controls(15);
}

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
  DO_TEST(dependent_equalities_vertex_extrema);
  DO_TEST(dependent_equalities_signed_coordinates);
  DO_TEST(dependent_equalities_translated_coordinates);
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
END_MAIN
