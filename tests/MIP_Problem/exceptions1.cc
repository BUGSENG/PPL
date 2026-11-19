/* Test that the right exceptions are thrown in case of incorrect uses.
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
#include <vector>

namespace {

/*!
  \brief Check reject adding strict constraint system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001472
*/
bool
reject_adding_strict_constraint_system() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(A > -6);
  MIP_Problem mip(cs.space_dimension());

  try {
    // This tries to build an invalid MIP_Problem object: the feasible
    // strict row depends on a continuous coordinate.
    mip.add_constraints(cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject objective above problem dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001474
*/
bool
reject_objective_above_problem_dimension() {
  Variable A(0);
  MIP_Problem mip;

  try {
    // This tries to build an invalid MIP_Problem object: the space dimension
    // of the objective function can not be greater than the space dimension
    // of the feasible region.
    mip.set_objective_function(A);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject feasible point of infeasible problem.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001478
*/
bool
reject_feasible_point_of_infeasible_problem() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(A <= 0);
  MIP_Problem mip(cs.space_dimension(), cs, A, MAXIMIZATION);

  try {
    // We cannot extract a feasible point from an unsatisfiable MIP_Problem.
    Generator fp = mip.feasible_point();
  }
  catch (std::domain_error& e) {
    nout << "domain_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject optimizing point of unbounded problem.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001479
*/
bool
reject_optimizing_point_of_unbounded_problem() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 6);
  MIP_Problem mip(cs.space_dimension(), cs, A, MAXIMIZATION);

  try {
    // We cannot extract an optimizing point from an unbounded MIP_Problem.
    Generator fp = mip.optimizing_point();
  }
  catch (std::domain_error& e) {
    nout << "domain_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001477
*/
bool
reject_objective_evaluation_at_incompatible_point() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs;
  cs.insert(A >= 6);
  MIP_Problem mip(cs.space_dimension(), cs, A, MAXIMIZATION);
  Generator p = point(A + B);
  Coefficient num;
  Coefficient den;

  try {
    // This tries to evaluate the objective function on a space-dimension
    // incompatible generator.
    mip.evaluate_objective_function(p, num, den);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001477
*/
bool
reject_objective_evaluation_on_ray() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 6);
  MIP_Problem mip(cs.space_dimension(), cs, A, MAXIMIZATION);
  Generator r = ray(A);
  Coefficient num;
  Coefficient den;

  try {
    // This tries to evaluate the objective function on a ray.
    mip.evaluate_objective_function(r, num, den);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject problem above maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001468
*/
bool
reject_problem_above_maximum_dimension() {
  try {
    // This tries to overflow the maximum space dimension.
    MIP_Problem mip(MIP_Problem::max_space_dimension() + 1);
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject embedding above maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001472
*/
bool
reject_embedding_above_maximum_dimension() {
  MIP_Problem mip(1);
  try {
    // This tries to overflow the maximum space dimension.
    mip.add_space_dimensions_and_embed(MIP_Problem::max_space_dimension());
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject constructor objective dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
reject_constructor_objective_dimension_mismatch() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(A <= 0);
  dimension_type cs_space_dimension = cs.space_dimension();

  Linear_Expression cost(A + B);

  try {
    // This tries to make the cost function incompatible with the MIP_Problem
    // space dimension.
    MIP_Problem mip(cs_space_dimension, cs, cost, MAXIMIZATION);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject constraint system constructor dimension overflow.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
reject_constraint_system_constructor_dimension_overflow() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(A <= 0);

  Linear_Expression cost(A + B);

  try {
    // This tries to overflow the maximum space dimension.
    MIP_Problem mip(MIP_Problem::max_space_dimension() + 1,
                    cs, cost, MAXIMIZATION);
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject constructor strict inequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
reject_constructor_strict_inequality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(A < 0);
  dimension_type cs_space_dimension = cs.space_dimension();

  Linear_Expression cost(A + B);

  try {
    // This tries to build an MIP_Problem with strict inequalities.
    MIP_Problem mip(cs_space_dimension, cs, cost, MAXIMIZATION);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject single constraint dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001472
*/
bool
reject_single_constraint_dimension_mismatch() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B <= 0);
  dimension_type cs_space_dimension = cs.space_dimension();

  Linear_Expression cost(A + B);

  MIP_Problem mip(cs_space_dimension, cs, cost, MAXIMIZATION);
  try {
    // This tries to add Constraint that exceeds the MIP_Problem
    // space dimension.
    mip.add_constraint(C >= 0);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject single strict constraint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001472
*/
bool
reject_single_strict_constraint() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B <= 0);
  dimension_type cs_space_dimension = cs.space_dimension();

  Linear_Expression cost(A + B);

  MIP_Problem mip(cs_space_dimension, cs, cost, MAXIMIZATION);
  try {
    // This tries to add a strict inequality.
    mip.add_constraint(B > 0);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject added constraint system dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001472
*/
bool
reject_added_constraint_system_dimension_mismatch() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B <= 0);
  dimension_type cs_space_dimension = cs.space_dimension();

  Linear_Expression cost(A + B);

  Constraint_System incompatible_cs;
  incompatible_cs.insert(C >= 6);
  incompatible_cs.insert(D <= 0);

  MIP_Problem mip(cs_space_dimension, cs, cost, MAXIMIZATION);
  try {
    // Adds a Constraint_System that exceeds the space dimension of the
    // MIP_Problem.
    mip.add_constraints(incompatible_cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject added system containing strict constraint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001472
*/
bool
reject_added_system_containing_strict_constraint() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B <= 0);
  dimension_type cs_space_dimension = cs.space_dimension();

  Linear_Expression cost(A + B);

  Constraint_System incompatible_cs;
  incompatible_cs.insert(A >= 10);
  incompatible_cs.insert(B < 22 );

  MIP_Problem mip(cs_space_dimension, cs, cost, MAXIMIZATION);
  try {
    // This tries to add Constraint_System that contains a strict inequality.
    mip.add_constraints(incompatible_cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject iterator constructor dimension overflow.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
reject_iterator_constructor_dimension_overflow() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B <= 0);

  Linear_Expression cost(A + B);

  try {
    // This tries to overflow the maximum space dimension.
    MIP_Problem mip(MIP_Problem::max_space_dimension() + 1,
                    cs.begin(), cs.end(),
                    A + B, MAXIMIZATION);
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject iterator constructor objective dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
reject_iterator_constructor_objective_dimension_mismatch() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B <= 0);

  Linear_Expression cost(A + B);

  try {
    // This tries to let exceed the objective function space dimension.
    MIP_Problem mip(cs.space_dimension(),
                    cs.begin(), cs.end(),
                    A + B + C, MAXIMIZATION);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject iterator constructor strict inequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
reject_iterator_constructor_strict_inequality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B < 0);

  Linear_Expression cost(A + B);

  try {
    // This tries to build an MIP_Problem with strict inequalities..
    MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(),
                    A + B, MAXIMIZATION);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check reject iterator constructor constraint dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
reject_iterator_constructor_constraint_dimension_mismatch() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 6);
  cs.insert(B <= 0);

  Linear_Expression cost(A + B);

  try {
    // This tries to build an MIP_Problem with a wrong space dimension.
    MIP_Problem mip(cs.space_dimension() - 1, cs.begin(), cs.end(),
                    A + B, MAXIMIZATION);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


/* @verifies PPL-SPEC-001469 */
bool
expect_constraint_system_constructor_rejection(
    dimension_type dimension, const Constraint_System& constraints,
    const Linear_Expression& objective, Optimization_Mode mode,
    const char* diagnostic_key) {
  const NNC_Polyhedron original(constraints);
  const dimension_type original_dimension = constraints.space_dimension();
  const Linear_Expression original_objective(objective);
  try {
    const MIP_Problem rejected(dimension, constraints, objective, mode);
  }
  catch (const std::invalid_argument& error) {
    nout << error.what() << '\n';
    return std::string(error.what()).find(diagnostic_key) != std::string::npos
      && constraints.space_dimension() == original_dimension
      && NNC_Polyhedron(constraints) == original
      && objective.is_equal_to(original_objective);
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  \brief Check constraint system constructor rejects oversized empty
  dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
constraint_system_constructor_rejects_oversized_empty_dimensions() {
  for (dimension_type dimension : {0U, 1U, 3U}) {
    Constraint_System constraints;
    constraints.set_space_dimension(dimension+1);
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_constraint_system_constructor_rejection(
            dimension, constraints, Linear_Expression(7), mode,
            "cs.space_dimension"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint system constructor rejects oversized supported
  rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
constraint_system_constructor_rejects_oversized_supported_rows() {
  const Variable A(0), B(1);
  for (bool equality : {false, true}) {
    Constraint_System constraints;
    constraints.insert(A >= -2);
    constraints.insert(equality ? B == 1 : B <= 1);
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_constraint_system_constructor_rejection(
            1, constraints, Linear_Expression(A), mode, "cs.space_dimension"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint system constructor reaches strict guard with valid
  objective.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
constraint_system_constructor_reaches_strict_guard_with_valid_objective() {
  const Variable A(0);
  for (bool lower : {false, true}) {
    Constraint_System constraints;
    constraints.insert(lower ? A > -3 : A < 3);
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_constraint_system_constructor_rejection(
            1, constraints, Linear_Expression(A+1), mode, "strict inequality"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint system constructor preserves constant universe
  optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
constraint_system_constructor_preserves_constant_universe_optima() {
  for (dimension_type dimension : {0U, 1U, 3U}) {
    for (bool explicit_dimension : {false, true}) {
      Constraint_System constraints;
      if (explicit_dimension)
        constraints.set_space_dimension(dimension);
      for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
        MIP_Problem problem(dimension, constraints, Linear_Expression(7), mode);
        if (!problem.OK() || problem.space_dimension() != dimension
            || problem.solve() != OPTIMIZED_MIP_PROBLEM)
          return false;
        Coefficient numerator, denominator;
        problem.optimal_value(numerator, denominator);
        if (denominator <= 0 || numerator != 7*denominator)
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001469
*/
bool
constraint_system_constructor_owns_constraint_and_objective_inputs() {
  const Variable A(0);
  for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
    Constraint_System constraints;
    constraints.insert(A >= 0);
    constraints.insert(A <= 3);
    Linear_Expression objective(2*A+1);
    MIP_Problem problem(2, constraints, objective, mode);
    constraints.insert(A <= 1);
    objective.set_coefficient(A, -10);
    if (!problem.OK() || problem.space_dimension() != 2
        || !problem.objective_function().is_equal_to(2*A+1)
        || problem.solve() != OPTIMIZED_MIP_PROBLEM)
      return false;
    Coefficient numerator, denominator;
    problem.optimal_value(numerator, denominator);
    const int expected = mode == MAXIMIZATION ? 7 : 1;
    if (denominator <= 0 || numerator != expected*denominator)
      return false;
  }
  return true;
}

/*!
  \brief Check constraint system constructor recovers after rejected
  attempts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
constraint_system_constructor_recovers_after_rejected_attempts() {
  const Variable A(0);
  for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
    Constraint_System oversized;
    oversized.set_space_dimension(2);
    Constraint_System strict;
    strict.insert(A > 0);
    const Linear_Expression objective(A+5);
    if (!expect_constraint_system_constructor_rejection(
          1, oversized, objective, mode, "cs.space_dimension")
        || !expect_constraint_system_constructor_rejection(
          1, strict, objective, mode, "strict inequality"))
      return false;
    Constraint_System supported;
    supported.insert(2*A >= 1);
    supported.insert(2*A <= 3);
    MIP_Problem problem(1, supported, objective, mode);
    if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK())
      return false;
    Coefficient numerator, denominator;
    problem.optimal_value(numerator, denominator);
    const int expected_numerator = mode == MAXIMIZATION ? 13 : 11;
    if (denominator <= 0 || 2*numerator != expected_numerator*denominator)
      return false;
  }
  return true;
}


/* @verifies PPL-SPEC-001469 */
bool
iterator_constructor_inputs_unchanged(
    const std::vector<Constraint>& constraints,
    const std::vector<Constraint>& original,
    const Variables_Set& integers, const Variables_Set& original_integers,
    const Linear_Expression& objective,
    const Linear_Expression& original_objective) {
  if (constraints.size() != original.size() || integers != original_integers
      || !objective.is_equal_to(original_objective))
    return false;
  for (std::size_t i = 0; i < constraints.size(); ++i) {
    if (!constraints.at(i).is_equal_to(original.at(i)))
      return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001469 */
bool
expect_iterator_constructor_rejection(
    dimension_type dimension, const std::vector<Constraint>& constraints,
    const Variables_Set& integers, const Linear_Expression& objective,
    Optimization_Mode mode, bool integer_overload, bool length_error,
    const char* diagnostic_key) {
  const std::vector<Constraint> original(constraints);
  const Variables_Set original_integers(integers);
  const Linear_Expression original_objective(objective);
  bool expected = false;
  try {
    if (integer_overload) {
      const MIP_Problem rejected(dimension, constraints.begin(),
                                constraints.end(), integers, objective, mode);
    }
    else {
      const MIP_Problem rejected(dimension, constraints.begin(),
                                constraints.end(), objective, mode);
    }
  }
  catch (const std::length_error& error) {
    nout << error.what() << '\n';
    expected = length_error
      && std::string(error.what()).find(diagnostic_key) != std::string::npos;
  }
  catch (const std::invalid_argument& error) {
    nout << error.what() << '\n';
    expected = !length_error
      && std::string(error.what()).find(diagnostic_key) != std::string::npos;
  }
  catch (...) {
    return false;
  }
  return expected
    && iterator_constructor_inputs_unchanged(constraints, original,
         integers, original_integers, objective, original_objective);
}

/*!
  \brief Check iterator integer constructor rejects outside integer indices.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_rejects_outside_integer_indices() {
  for (dimension_type dimension : {0U, 1U, 3U}) {
    const Variables_Set integers{Variable(dimension)};
    const std::vector<Constraint> constraints;
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_iterator_constructor_rejection(
            dimension, constraints, integers, Linear_Expression(7), mode,
            true, false, "int_vars.space_dimension()"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check iterator integer constructor rejects excessive dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_rejects_excessive_dimension() {
  const std::vector<Constraint> constraints;
  const Variables_Set integers;
  for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
    if (!expect_iterator_constructor_rejection(
          MIP_Problem::max_space_dimension()+1, constraints, integers,
          Linear_Expression(0), mode, true, true,
          "dim exceeds the maximum allowed"))
      return false;
  }
  return true;
}

/*!
  \brief Check iterator integer constructor rejects incompatible objective.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_rejects_incompatible_objective() {
  const Variable A(0), B(1);
  const std::vector<Constraint> constraints{A >= 0, A <= 3};
  for (bool integral : {false, true}) {
    const Variables_Set integers = integral ? Variables_Set(A) : Variables_Set();
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_iterator_constructor_rejection(
            1, constraints, integers, Linear_Expression(A+B), mode,
            true, false, "obj.space_dimension()"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check iterator integer constructor rejects late strict rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_rejects_late_strict_rows() {
  const Variable A(0);
  const Variables_Set integers;
  for (bool lower : {false, true}) {
    // Vector order ensures two copied constraints precede the rejected row.
    const std::vector<Constraint> constraints{
      A >= -3, A <= 3, lower ? A > -2 : A < 2
    };
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_iterator_constructor_rejection(
            1, constraints, integers, Linear_Expression(A+1), mode,
            true, false, "a strict inequality constraint"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check iterator integer constructor rejects late oversized rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_rejects_late_oversized_rows() {
  const Variable A(0), B(1);
  const Variables_Set integers(A);
  for (bool equality : {false, true}) {
    const std::vector<Constraint> constraints{
      A >= -3, A <= 3, equality ? B == 1 : B <= 1
    };
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_iterator_constructor_rejection(
            1, constraints, integers, Linear_Expression(A+1), mode,
            true, false, "constraint having space"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check iterator rational constructor rejects late strict rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_rational_constructor_rejects_late_strict_rows() {
  const Variable A(0);
  const Variables_Set integers;
  for (bool lower : {false, true}) {
    const std::vector<Constraint> constraints{
      A >= -3, A <= 3, lower ? A > -2 : A < 2
    };
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      if (!expect_iterator_constructor_rejection(
            1, constraints, integers, Linear_Expression(A+1), mode,
            false, false, "a strict inequality constraint"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check iterator rational constructor reaches late dimension guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_rational_constructor_reaches_late_dimension_guard() {
  const Variable A(0), B(1);
  const Variables_Set integers;
  for (bool equality : {false, true}) {
    const std::vector<Constraint> constraints{
      A >= -3, A <= 3, equality ? B == 1 : B <= 1
    };
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      // The dimension-one objective cannot mask the late dimension-two row.
      if (!expect_iterator_constructor_rejection(
            1, constraints, integers, Linear_Expression(A+1), mode,
            false, false, "constraint having space"))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check iterator constructors use only empty range contents.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_constructors_use_only_empty_range_contents() {
  // An empty range carries no Constraint_System ambient dimension.
  Constraint_System donor;
  donor.set_space_dimension(4);
  const Variables_Set integers(Variable(0));
  for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
    MIP_Problem rational(1, donor.begin(), donor.end(), Linear_Expression(7),
                         mode);
    MIP_Problem integer(1, donor.begin(), donor.end(), integers,
                        Linear_Expression(7), mode);
    for (MIP_Problem* problem : {&rational, &integer}) {
      if (problem->space_dimension() != 1 || !problem->OK()
          || problem->solve() != OPTIMIZED_MIP_PROBLEM)
        return false;
      Coefficient numerator, denominator;
      problem->optimal_value(numerator, denominator);
      if (denominator <= 0 || numerator != 7*denominator)
        return false;
    }
    if (!rational.integer_space_dimensions().empty()
        || integer.integer_space_dimensions() != integers)
      return false;
  }
  return donor.space_dimension() == 4 && donor.empty();
}

/*!
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_distinguishes_integer_and_rational_optima() {
  const Variable A(0);
  const std::vector<Constraint> constraints{2*A >= 1, 2*A <= 3};
  for (bool integral : {false, true}) {
    const Variables_Set integers = integral ? Variables_Set(A) : Variables_Set();
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      MIP_Problem problem(1, constraints.begin(), constraints.end(), integers,
                          A+5, mode);
      if (!problem.OK() || problem.solve() != OPTIMIZED_MIP_PROBLEM
          || problem.integer_space_dimensions() != integers)
        return false;
      Coefficient numerator, denominator;
      problem.optimal_value(numerator, denominator);
      // [1/2,3/2] contains exactly one integer, namely 1.
      const int twice_expected = integral ? 12
        : mode == MAXIMIZATION ? 13 : 11;
      if (denominator <= 0 || 2*numerator != twice_expected*denominator)
        return false;
    }
  }
  return true;
}

/*! \brief Checks which coordinates the constructor requires to be integral.

    In \f$[1/2,3/2]^2\f$, each selected integer coordinate is one.
    An unselected coordinate attains its lower or upper endpoint when
    minimizing or maximizing the sum, respectively.

    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479 */
bool
iterator_integer_constructor_integrates_only_selected_coordinates() {
  const Variable A(0), B(1);
  const std::vector<Constraint> constraints{
    2*A >= 1, 2*A <= 3, 2*B >= 1, 2*B <= 3
  };
  for (unsigned selected : {1U, 2U, 3U}) {
    Variables_Set integers;
    if (selected & 1U)
      integers.insert(A);
    if (selected & 2U)
      integers.insert(B);
    for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
      MIP_Problem problem(2, constraints.begin(), constraints.end(), integers,
                          A+B, mode);
      if (!problem.OK() || problem.solve() != OPTIMIZED_MIP_PROBLEM
          || problem.integer_space_dimensions() != integers)
        return false;
      Coefficient numerator, denominator;
      problem.optimal_value(numerator, denominator);
      // Both coordinates lie in [1/2,3/2]. A selected integer must
      // equal 1; an unselected coordinate attains its rational endpoint.
      const bool both = selected == 3;
      const int expected_twice = both ? 4
        : mode == MAXIMIZATION ? 5 : 3;
      if (denominator <= 0 || 2*numerator != expected_twice*denominator)
        return false;
      const Generator& p = problem.optimizing_point();
      for (const Variable variable : {A, B}) {
        const bool integral = integers.count(variable.id()) != 0;
        const int coordinate_twice = integral ? 2
          : mode == MAXIMIZATION ? 3 : 1;
        if (2*p.coefficient(variable) != coordinate_twice*p.divisor())
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_owns_all_inputs_before_solving() {
  const Variable A(0);
  for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
    std::vector<Constraint> constraints{2*A >= 1, 2*A <= 3};
    Variables_Set integers(A);
    Linear_Expression objective(A+5);
    MIP_Problem problem(1, constraints.begin(), constraints.end(), integers,
                        objective, mode);
    constraints.clear();
    constraints.push_back(A == 0);
    integers.clear();
    objective = -10*A;
    if (!problem.OK()
        || problem.integer_space_dimensions() != Variables_Set(A)
        || !problem.objective_function().is_equal_to(A+5)
        || problem.solve() != OPTIMIZED_MIP_PROBLEM)
      return false;
    Coefficient numerator, denominator;
    problem.optimal_value(numerator, denominator);
    if (denominator <= 0 || numerator != 6*denominator)
      return false;
  }
  return true;
}

/*!
  \brief Check iterator integer constructor recovers after late rejections.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001469
*/
bool
iterator_integer_constructor_recovers_after_late_rejections() {
  const Variable A(0), B(1);
  const Variables_Set integers(A);
  const std::vector<Constraint> strict{A >= 0, A <= 3, A < 2};
  const std::vector<Constraint> oversized{A >= 0, A <= 3, B == 1};
  const std::vector<Constraint> supported{2*A >= 1, 2*A <= 3};
  for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
    for (bool integer_overload : {false, true}) {
      if (!expect_iterator_constructor_rejection(
            1, strict, Variables_Set(), Linear_Expression(A+5), mode,
            integer_overload, false, "a strict inequality constraint")
          || !expect_iterator_constructor_rejection(
            1, oversized, integers, Linear_Expression(A+5), mode,
            integer_overload, false, "constraint having space"))
        return false;
      MIP_Problem problem(1, supported.begin(), supported.end(), integers,
                          A+5, mode);
      if (!problem.OK() || problem.solve() != OPTIMIZED_MIP_PROBLEM)
        return false;
      Coefficient numerator, denominator;
      problem.optimal_value(numerator, denominator);
      if (denominator <= 0 || numerator != 6*denominator)
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(reject_adding_strict_constraint_system);
  DO_TEST(reject_objective_above_problem_dimension);
  DO_TEST(reject_feasible_point_of_infeasible_problem);
  DO_TEST(reject_optimizing_point_of_unbounded_problem);
  DO_TEST(reject_objective_evaluation_at_incompatible_point);
  DO_TEST(reject_objective_evaluation_on_ray);
  DO_TEST(reject_problem_above_maximum_dimension);
  DO_TEST(reject_embedding_above_maximum_dimension);
  DO_TEST(reject_constructor_objective_dimension_mismatch);
  DO_TEST(reject_constraint_system_constructor_dimension_overflow);
  DO_TEST(reject_constructor_strict_inequality);
  DO_TEST(reject_single_constraint_dimension_mismatch);
  DO_TEST(reject_single_strict_constraint);
  DO_TEST(reject_added_constraint_system_dimension_mismatch);
  DO_TEST(reject_added_system_containing_strict_constraint);
  DO_TEST(reject_iterator_constructor_dimension_overflow);
  DO_TEST(reject_iterator_constructor_objective_dimension_mismatch);
  DO_TEST(reject_iterator_constructor_strict_inequality);
  DO_TEST(reject_iterator_constructor_constraint_dimension_mismatch);
  DO_TEST(constraint_system_constructor_rejects_oversized_empty_dimensions);
  DO_TEST(constraint_system_constructor_rejects_oversized_supported_rows);
  DO_TEST(constraint_system_constructor_reaches_strict_guard_with_valid_objective);
  DO_TEST(constraint_system_constructor_preserves_constant_universe_optima);
  DO_TEST(constraint_system_constructor_owns_constraint_and_objective_inputs);
  DO_TEST(constraint_system_constructor_recovers_after_rejected_attempts);
  DO_TEST(iterator_integer_constructor_rejects_outside_integer_indices);
  DO_TEST(iterator_integer_constructor_rejects_excessive_dimension);
  DO_TEST(iterator_integer_constructor_rejects_incompatible_objective);
  DO_TEST(iterator_integer_constructor_rejects_late_strict_rows);
  DO_TEST(iterator_integer_constructor_rejects_late_oversized_rows);
  DO_TEST(iterator_rational_constructor_rejects_late_strict_rows);
  DO_TEST(iterator_rational_constructor_reaches_late_dimension_guard);
  DO_TEST(iterator_constructors_use_only_empty_range_contents);
  DO_TEST(iterator_integer_constructor_distinguishes_integer_and_rational_optima);
  DO_TEST(iterator_integer_constructor_integrates_only_selected_coordinates);
  DO_TEST(iterator_integer_constructor_owns_all_inputs_before_solving);
  DO_TEST(iterator_integer_constructor_recovers_after_late_rejections);
END_MAIN
