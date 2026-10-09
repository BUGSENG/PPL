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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(copy_pending_continuous);
  DO_TEST(copy_solved_integer);
  DO_TEST(copy_infeasible_continuous);
  DO_TEST(integer_dimensions_preserve_solved_problem);
  DO_TEST(integer_dimensions_preserve_infeasibility);
END_MAIN
