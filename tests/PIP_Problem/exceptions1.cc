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

#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001484
*/
bool
reject_constructor_parameter_outside_dimension() {
  Constraint_System cs;
  Variable x(0);
  Variables_Set params(x);

  try {
    // This is an incorrect use of the constructor:
    // the parameters in `params' should be space dimensions
    // that are valid for the PIP_Problem we are going to build.
    PIP_Problem pip(0, cs.begin(), cs.end(), params);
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
  @verifies PPL-SPEC-001484
*/
bool
reject_iterator_constructor_above_maximum_dimension() {
  Constraint_System cs;

  try {
    // This is an incorrect use of the constructor:
    // invalid space dimension required.
    PIP_Problem pip(1 + PIP_Problem::max_space_dimension(),
                    cs.begin(), cs.end(), Variables_Set());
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
  \brief Check reject dimension constructor above maximum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001484
*/
bool
reject_dimension_constructor_above_maximum() {
  try {
    // This is an incorrect use of the constructor:
    // invalid space dimension required.
    PIP_Problem pip(1 + PIP_Problem::max_space_dimension());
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
  \brief Check reject variable and parameter embedding overflow.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001486
*/
bool
reject_variable_and_parameter_embedding_overflow() {
  PIP_Problem pip;
  try {
    // Adding too many space dimensions.
    pip.add_space_dimensions_and_embed(1, PIP_Problem::max_space_dimension());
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
  @verifies PPL-SPEC-001484
*/
bool
reject_constructor_constraint_dimension_mismatch() {
  Variable X(0);
  Variable Y(1);
  Variable Z(2);
  Constraint_System cs;
  cs.insert(X == 0);
  cs.insert(Y == 1);
  cs.insert(Z <= 2);

  try {
    // This is an incorrect use of the constructor:
    // the space dimensions of the constraints should not be greater
    // than the space dimension of the PIP problem.
    PIP_Problem pip(2, cs.begin(), cs.end(), Variables_Set());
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
  \brief Check reject parameter index outside dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001487
*/
bool
reject_parameter_index_outside_dimension() {
  PIP_Problem pip;
  try {
    // Adding invalid parameter space dimensions.
    Variable m(4);
    pip.add_to_parameter_space_dimensions(Variables_Set(m));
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
  \brief Check reject added constraint dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
*/
bool
reject_added_constraint_dimension_mismatch() {
  PIP_Problem pip;
  try {
    // Adding space dimension incompatible constraint.
    Variable x(2);
    pip.add_constraint(x >= 0);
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
  \brief Check reject invalid pip control value.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001491
*/
bool
reject_invalid_pip_control_value() {
  PIP_Problem pip;
  try {
    // Setting an invalid control parameter value.
    pip.set_control_parameter(PIP_Problem::CONTROL_PARAMETER_VALUE_SIZE);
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
  @verifies PPL-SPEC-001487
*/
bool
reject_reclassifying_solved_variable_as_parameter() {
  Variable X1(0);
  Variable X2(1);
  Variable I0(2);
  Variable J0(3);
  Variable N(4);
  Variables_Set params(I0, N);

  Constraint_System cs;
  cs.insert(-X1 + N - 1 >= 0);
  cs.insert(X1 - X2 >= 0);
  cs.insert(X1 + I0 == N);
  cs.insert(X2 + J0 - N - 1 >= 0);
  cs.insert(I0 >= 1);
  cs.insert(N >= 1);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  (void) pip.is_satisfiable();
  // Adding 2 additional space dimensions.
  pip.add_space_dimensions_and_embed(2, 0);

  try {
    // Trying to mark a problem variable as a parameter.
    pip.add_to_parameter_space_dimensions(Variables_Set(X1));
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
  @verifies PPL-SPEC-001492
*/
bool
reject_nonparameter_big_dimension() {
  PIP_Problem pip;

  try {
    // Trying to set an invalid big parameter dimension.
    pip.set_big_parameter_dimension(1);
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
  @verifies PPL-SPEC-001492
*/
bool
reject_big_dimension_after_solved_variable_embedding() {
  Variable X1(0);
  Variable X2(1);
  Variable I0(2);
  Variable J0(3);
  Variable N(4);
  Variables_Set params(I0, N);

  Constraint_System cs;
  cs.insert(-X1 + N - 1 >= 0);
  cs.insert(X1 - X2 >= 0);
  cs.insert(X1 + I0 == N);
  cs.insert(X2 + J0 - N - 1 >= 0);
  cs.insert(I0 >= 1);
  cs.insert(N >= 1);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  (void) pip.is_satisfiable();
  // Adding 2 additional space dimensions.
  pip.add_space_dimensions_and_embed(2, 0);

  try {
    // Trying to set an invalid big parameter dimension.
    pip.set_big_parameter_dimension(3);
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
  \brief Check reject artificial parameter zero denominator.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001500
*/
bool
reject_artificial_parameter_zero_denominator() {
  typedef PIP_Tree_Node::Artificial_Parameter Art_Param;
  Variable A(0);

  try {
    // Trying to set an invalid (zero) denominator.
    Art_Param ap(3*A + 8, 0);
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
  @verifies PPL-SPEC-001493
*/
bool
reject_printing_solution_before_solve() {
  PIP_Problem pip;
  try {
    // Printing the solution before trying to solve the problem.
    pip.print_solution(nout);
  }
  catch (std::logic_error& e) {
    nout << "logic_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001503
*/
bool
reject_parametric_value_query_for_parameter() {
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  (void) pip.solve();

  const PIP_Decision_Node* root = pip.solution()->as_decision();
  const PIP_Decision_Node* t_child = root->child_node(true)->as_decision();
  const PIP_Solution_Node* t_t_child = t_child->child_node(true)->as_solution();

  try {
    // It is illegal to ask for the parametric value of a parameter.
    (void) t_t_child->parametric_values(n);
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
  @verifies PPL-SPEC-001503
*/
bool
reject_parametric_value_query_outside_dimension() {
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  (void) pip.solve();

  const PIP_Decision_Node* root = pip.solution()->as_decision();
  const PIP_Decision_Node* t_child = root->child_node(true)->as_decision();
  const PIP_Solution_Node* t_t_child = t_child->child_node(true)->as_solution();

  try {
    // It is illegal to ask for the parametric value of a variable
    // having space dimension greater than that o fthe problem.
    (void) t_t_child->parametric_values(Variable(4));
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
  \brief Check reject variable only overflow preserves solved parity problem.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001486
*/
bool
reject_variable_only_overflow_preserves_solved_parity_problem() {
  const Variable A(0);
  for (int rhs = 0; rhs <= 7; ++rhs) {
    PIP_Problem problem(1);
    problem.add_constraint(2*A == rhs);
    const bool feasible = rhs % 2 == 0;
    const PIP_Problem_Status expected = feasible
      ? OPTIMIZED_PIP_PROBLEM : UNFEASIBLE_PIP_PROBLEM;
    if (problem.solve() != expected || !problem.OK()) {
      return false;
    }
    std::ostringstream before;
    problem.ascii_dump(before);
    bool caught = false;
    try {
      // Only max-1 dimensions are available in this one-dimensional
      // problem. The variable count alone must therefore be rejected
      // before any dimension, parameter, status or tree is changed.
      problem.add_space_dimensions_and_embed(
        PIP_Problem::max_space_dimension(), 0);
    }
    catch (const std::length_error&) {
      caught = true;
    }
    catch (...) {
      return false;
    }
    std::ostringstream after;
    problem.ascii_dump(after);
    if (!caught || before.str() != after.str()
        || problem.space_dimension() != 1
        || !problem.parameter_space_dimensions().empty()
        || std::distance(problem.constraints_begin(),
                         problem.constraints_end()) != 1
        || problem.is_satisfiable() != feasible
        || problem.solve() != expected || !problem.OK()) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(reject_constructor_parameter_outside_dimension);
  DO_TEST(reject_iterator_constructor_above_maximum_dimension);
  DO_TEST(reject_dimension_constructor_above_maximum);
  DO_TEST(reject_variable_and_parameter_embedding_overflow);
  DO_TEST(reject_constructor_constraint_dimension_mismatch);
  DO_TEST(reject_parameter_index_outside_dimension);
  DO_TEST(reject_added_constraint_dimension_mismatch);
  DO_TEST(reject_invalid_pip_control_value);
  DO_TEST(reject_reclassifying_solved_variable_as_parameter);
  DO_TEST(reject_nonparameter_big_dimension);
  DO_TEST(reject_big_dimension_after_solved_variable_embedding);
  DO_TEST(reject_artificial_parameter_zero_denominator);
  DO_TEST(reject_printing_solution_before_solve);
  DO_TEST(reject_parametric_value_query_for_parameter);
  DO_TEST(reject_parametric_value_query_outside_dimension);
  DO_TEST(reject_variable_only_overflow_preserves_solved_parity_problem);
END_MAIN
