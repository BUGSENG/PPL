/* Test PIP_Problem::ascii_dump() and PIP_Problem::ascii_load().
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

#include "files.hh"
#include <string>
#include <fstream>
#include <climits>
#include <sstream>
#include <vector>
#include <vector>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

/*!
  @verifies PPL-SPEC-001494
*/
bool
cleared_problem_roundtrip_has_no_constraints() {
  const char* my_file = "ascii_dump_load1.dat";

  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 1);

  PIP_Problem pip1(3, cs.begin(), cs.end(), Variables_Set());
  pip1.clear();

  fstream f;
  open(f, my_file, ios_base::out);
  pip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  PIP_Problem pip2;
  pip2.ascii_load(f);
  close(f);

  bool ok = pip1.space_dimension() == 0
    && pip2.space_dimension() == 0
    && pip1.constraints_begin() == pip1.constraints_end()
    && pip2.constraints_begin() == pip2.constraints_end();

  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
trivial_solved_problem_roundtrip_has_no_constraints() {
  const char* my_file = "ascii_dump_load1.dat";

  PIP_Problem pip1(3);
  pip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  pip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  PIP_Problem pip2;
  pip2.ascii_load(f);
  close(f);

  bool ok = pip1.space_dimension() == 3
    && pip2.space_dimension() == 3
    && pip1.constraints_begin() == pip1.constraints_end()
    && pip2.constraints_begin() == pip2.constraints_end();

  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
roundtrip_unsolved_inconsistent_constraints() {
  const char* my_file = "ascii_dump_load1.dat";

  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 0);

  PIP_Problem pip1(1, cs.begin(), cs.end(), Variables_Set());
  pip1.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_DEEPEST);
  pip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  pip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  PIP_Problem pip2;
  pip2.ascii_load(f);
  close(f);

  bool ok = pip1.space_dimension() == pip2.space_dimension()
    && 2 == std::distance(pip1.constraints_begin(), pip1.constraints_end())
    && 2 == std::distance(pip2.constraints_begin(), pip2.constraints_end());

  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
roundtrip_solved_single_lower_bound() {
  const char* my_file = "ascii_dump_load1.dat";

  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 5);

  PIP_Problem pip1(3, cs.begin(), cs.end(), Variables_Set());

  fstream f;
  open(f, my_file, ios_base::out);
  pip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  PIP_Problem pip2;
  pip2.ascii_load(f);
  close(f);

  bool ok = pip1.space_dimension() == pip2.space_dimension()
    && 1 == std::distance(pip1.constraints_begin(), pip1.constraints_end())
    && 1 == std::distance(pip2.constraints_begin(), pip2.constraints_end());

  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
roundtrip_solved_inconsistent_constraints() {
  const char* my_file = "ascii_dump_load1.dat";

  Variable A(0);
  Variable P(1);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 0);

  PIP_Problem pip1(2, cs.begin(), cs.end(), Variables_Set(P));
  pip1.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_ALL);
  pip1.set_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN);
  pip1.set_big_parameter_dimension(1);
  pip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  pip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  PIP_Problem pip2;
  pip2.ascii_load(f);
  close(f);

  bool ok = pip1.space_dimension() == pip2.space_dimension()
    && 2 == std::distance(pip1.constraints_begin(), pip1.constraints_end())
    && 2 == std::distance(pip2.constraints_begin(), pip2.constraints_end());

  return ok;
}

/*!
  \brief Check print default pip problem.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001493
  @verifies PPL-SPEC-001495
*/
bool
print_default_pip_problem() {
  PIP_Problem pip1;
  using namespace IO_Operators;
  nout << pip1 << endl;
  return true;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
solved_parameterized_problem_roundtrip_and_memory_queries() {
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

  (void) pip.solve();

  std::stringstream ss;
  pip.ascii_dump(ss);

  PIP_Problem pip2;
  bool ok = pip2.ascii_load(ss);

  std::stringstream ss2;
  pip2.ascii_dump(ss2);

  ok &= (ss.str() == ss2.str());

  // This further check is mainly made for coverage purposes.
  memory_size_type total = pip2.total_memory_in_bytes();
  memory_size_type external = pip2.external_memory_in_bytes();
  ok &= (external < total);

  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
artificial_parameter_roundtrip_preserves_ratio() {
  typedef PIP_Tree_Node::Artificial_Parameter Art_Param;

  Variable A(0);

  Art_Param ap1(3*A + 8, -5);
  std::stringstream ss1;
  ap1.ascii_dump(ss1);

  Art_Param ap2;
  bool ok = ap2.ascii_load(ss1);

  std::stringstream ss2;
  ap2.ascii_dump(ss2);

  ok &= (ap1 == ap2) && (ss1.str() == ss2.str());

  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
roundtrip_piecewise_solution_tree() {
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
  // Compute the solution tree.
  (void) pip.solve();
  // Printing ensures parametric solution values are generated.
  pip.print_solution(nout);

  std::stringstream ss;
  pip.ascii_dump(ss);

  PIP_Problem pip2;
  bool ok = pip2.ascii_load(ss);

  std::stringstream ss2;
  pip2.ascii_dump(ss2);

  ok &= (ss.str() == ss2.str());

  return ok;
}

// Exercise failed extraction and an unexpected token separately: both are
// malformed input, but they take different paths through the token checks.
/*!
  @verifies PPL-SPEC-001494
*/
template <typename T>
bool
check_ascii_token_errors(const string& valid, const char* token,
                         string::size_type start = 0) {
  const string::size_type pos = valid.find(token, start);
  if (pos == string::npos) {
    std::cerr << "Missing test fixture token: " << token << endl;
    return false;
  }

  std::istringstream truncated(valid.substr(0, pos));
  T truncated_value;
  if (truncated_value.ascii_load(truncated)) {
    std::cerr << "Accepted input truncated before: " << token << endl;
    return false;
  }

  string malformed(valid);
  malformed.replace(pos, string(token).size(), " unexpected_token ");
  std::istringstream corrupted(malformed);
  T corrupted_value;
  if (corrupted_value.ascii_load(corrupted)) {
    std::cerr << "Accepted unexpected token instead of: " << token << endl;
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
reject_malformed_artificial_parameter_tokens() {
  typedef PIP_Tree_Node::Artificial_Parameter Art_Param;
  const Art_Param original(3*Variable(0) + 8, 5);
  std::ostringstream out;
  original.ascii_dump(out);
  const string valid = out.str();

  // Keep a successful control for the dump used by the negative cases.
  Art_Param restored;
  std::istringstream in(valid);
  if (!restored.ascii_load(in) || restored != original) {
    return false;
  }

  bool ok = check_ascii_token_errors<Art_Param>(valid,
                                               "artificial_parameter");
  ok &= check_ascii_token_errors<Art_Param>(valid, "size");
  ok &= check_ascii_token_errors<Art_Param>(valid, "/");
  // The denominator must also be present and parse as a coefficient.
  ok &= check_ascii_token_errors<Art_Param>(valid, "5", valid.find('/'));
  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
reject_malformed_solution_tree_and_tableau_tokens() {
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Constraint_System cs;
  cs.insert(3*j >= -2*i + 8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem original(cs.space_dimension(), cs.begin(), cs.end(),
                       Variables_Set(n, m));
  (void) original.solve();
  // Populate the solution expressions as well as the decision tree.
  original.print_solution(nout);
  std::ostringstream out;
  original.ascii_dump(out);
  const string valid = out.str();

  PIP_Problem restored;
  std::istringstream in(valid);
  if (!restored.ascii_load(in)) {
    return false;
  }
  std::ostringstream roundtrip;
  restored.ascii_dump(roundtrip);
  if (roundtrip.str() != valid) {
    return false;
  }

  // Start at the tree, so similarly named fields of PIP_Problem do not
  // accidentally stand in for the node and tableau fields being tested.
  const string::size_type tree = valid.find("current_solution:");
  const char* const tokens[] = {
    "constraints_\n", "artificial_parameters(", " )\n",
    "\ntrue_child:", "\nfalse_child:",
    "\ntableau\n", "\ndenominator ", "\nvariables ", "\nparameters ",
    "\nbasis ", "\nmapping ", "\nvar_row ", "\nvar_column ",
    "\nspecial_equality_row ", "\nbig_dimension ", "\nsign ",
    "\nsolution ", "\nsolution_valid "
  };
  bool ok = true;
  for (const char* token : tokens) {
    ok &= check_ascii_token_errors<PIP_Problem>(valid, token, tree);
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
propagate_solution_constraint_load_rejection() {
  PIP_Problem pip(1);
  pip.solve();

  std::stringstream dump;
  pip.ascii_dump(dump);
  string serialized = dump.str();

  PIP_Problem valid;
  if (!valid.ascii_load(dump) || !valid.OK()) {
    return false;
  }

  const string constraints_header = "constraints_\n";
  const string::size_type begin = serialized.find(constraints_header);
  const string::size_type end
    = serialized.find("artificial_parameters(", begin);
  if (begin == string::npos || end == string::npos) {
    return false;
  }

  // Constraint_System::ascii_load() rejects this token without setting failbit.
  // Loading the containing solution node must propagate that rejection.
  serialized.replace(begin + constraints_header.size(),
                     end - begin - constraints_header.size(), "invalid\n");
  std::istringstream malformed(serialized);
  PIP_Problem rejected;
  return !rejected.ascii_load(malformed);
}

/*!
  \brief Check solution expression memory is accounted.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001493
  @verifies PPL-SPEC-001495
*/
bool
solution_expression_memory_is_accounted() {
  const Variable x(0), y(1), p(2), q(3);
  Constraint_System cs;
  cs.insert(x >= p);
  cs.insert(y >= q + 2);
  PIP_Problem pip(4, cs.begin(), cs.end(), Variables_Set(p, q));
  if (pip.solve() != OPTIMIZED_PIP_PROBLEM || pip.solution() == nullptr) {
    return false;
  }
  const PIP_Solution_Node* node = pip.solution()->as_solution();
  if (node == nullptr) {
    return false;
  }

  // Parametric expressions are a lazy cache.  Materializing it must count
  // both the vector's elements and their separately allocated storage.
  const memory_size_type before = node->external_memory_in_bytes();
  const Linear_Expression& x_value = node->parametric_values(x);
  const Linear_Expression& y_value = node->parametric_values(y);
  if (!x_value.is_equal_to(Linear_Expression(p))
      || !y_value.is_equal_to(Linear_Expression(q + 2))) {
    return false;
  }
  const memory_size_type expression_storage
    = x_value.external_memory_in_bytes() + y_value.external_memory_in_bytes();
  const memory_size_type after = node->external_memory_in_bytes();
  return expression_storage != 0
    && after >= before + 2*sizeof(Linear_Expression) + expression_storage
    && node->total_memory_in_bytes() == sizeof(*node) + after
    && node->external_memory_in_bytes() == after;
}

/*!
  @verifies PPL-SPEC-001495
  @verifies PPL-SPEC-001505
*/
bool
parameter_index_storage_is_accounted() {
  // Before solving, changing the parameter set changes only its node storage.
  PIP_Problem pip(130);
  const memory_size_type empty_storage = pip.external_memory_in_bytes();
  Variables_Set parameters;
  const dimension_type indexes[] = {0, 8, 63, 64, 129};
  for (dimension_type index : indexes) {
    parameters.insert(Variable(index));
    pip.add_to_parameter_space_dimensions(Variables_Set(Variable(index)));
    if (pip.external_memory_in_bytes()
        != empty_storage + parameters.external_memory_in_bytes()) {
      return false;
    }
  }
  const memory_size_type full_storage = pip.external_memory_in_bytes();
  pip.add_to_parameter_space_dimensions(parameters);
  return pip.external_memory_in_bytes() == full_storage;
}

/*!
  @verifies PPL-SPEC-001495
  @verifies PPL-SPEC-001505
*/
bool
solution_tree_memory_includes_owned_nodes() {
  PIP_Problem empty;
  if (empty.solve() != OPTIMIZED_PIP_PROBLEM) {
    return false;
  }
  const memory_size_type empty_storage
    = empty.solution()->external_memory_in_bytes();
  const dimension_type dimensions[] = {1, 7, 8, 9, 63, 64, 65, 127, 128, 129};
  for (dimension_type dimension : dimensions) {
    PIP_Problem pip(dimension);
    if (pip.solve() != OPTIMIZED_PIP_PROBLEM
        || pip.solution()->as_solution() == nullptr) {
      return false;
    }
    // With no constraints or parameters, only the basis and two index
    // vectors allocate storage.  Use this STL's capacity growth policy,
    // rather than assuming a particular packed word size or vector growth.
    std::vector<bool> packed;
    std::vector<dimension_type> indexes;
    for (dimension_type i = 0; i != dimension; ++i) {
      packed.push_back(true);
      indexes.push_back(i);
    }
    const memory_size_type packed_bytes
      = (packed.capacity() + CHAR_BIT - 1) / CHAR_BIT;
    const memory_size_type index_bytes
      = 2*indexes.capacity()*sizeof(dimension_type);
    if (pip.solution()->external_memory_in_bytes()
        != empty_storage + packed_bytes + index_bytes) {
      nout << "incorrect packed basis storage at dimension " << dimension
           << endl;
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001500
  @verifies PPL-SPEC-001501
*/
bool
artificial_parameter_constructor_normalizes_ratio() {
  typedef PIP_Tree_Node::Artificial_Parameter Art_Param;
  const Variable p(0);
  const Linear_Expression numerators[] = {
    Linear_Expression(0), Linear_Expression(6*p + 4),
    Linear_Expression(6*p + 9), Linear_Expression(-6*p - 9),
    Linear_Expression(6*p + 9), Linear_Expression(p + 1)
  };
  const int denominators[] = {7, 2, 15, -15, 7, -1};
  const Linear_Expression expected_numerators[] = {
    Linear_Expression(0), Linear_Expression(3*p + 2),
    Linear_Expression(2*p + 3), Linear_Expression(2*p + 3),
    Linear_Expression(6*p + 9), Linear_Expression(-p - 1)
  };
  const int expected_denominators[] = {1, 1, 5, 5, 7, 1};
  for (unsigned i = 0; i != 6; ++i) {
    const Art_Param parameter(numerators[i], denominators[i]);
    if (!parameter.OK()
        || parameter.denominator() != expected_denominators[i]
        || !parameter.is_equal_to(expected_numerators[i])) {
      return false;
    }
  }
  try {
    const Art_Param invalid(p, 0);
    return false;
  }
  catch (const std::invalid_argument&) {
    return true;
  }
}

/*!
  @verifies PPL-SPEC-001500
  @verifies PPL-SPEC-001501
*/
bool
artificial_parameter_load_preserves_valid_reducible_ratio() {
  typedef PIP_Tree_Node::Artificial_Parameter Art_Param;
  const Variable p(0);
  const Art_Param canonical(2*p + 4, 3);
  std::ostringstream out;
  canonical.ascii_dump(out);
  string serialized = out.str();
  const string::size_type denominator = serialized.rfind(" / 3");
  if (denominator == string::npos) {
    return false;
  }
  serialized.replace(denominator, 4, " / 2");
  Art_Param restored;
  std::istringstream in(serialized);
  if (!restored.ascii_load(in) || !restored.OK()
      || restored.denominator() != 2
      || !restored.is_equal_to(Linear_Expression(2*p + 4))) {
    return false;
  }
  // Loading must preserve this valid, reducible ratio verbatim.  A fresh
  // constructor normalizes the same ratio instead, without changing it.
  const Art_Param normalized(2*p + 4, 2);
  std::ostringstream roundtrip;
  restored.ascii_dump(roundtrip);
  return roundtrip.str() == serialized && normalized.denominator() == 1
    && normalized.is_equal_to(Linear_Expression(p + 2));
}

// Evaluate only the documented public solution-tree representation.  The
// answers below come from direct bounded integer enumeration, not the tree.
/*!
  @verifies PPL-SPEC-001486
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
bool
serialized_expression_value(const Linear_Expression& expression,
                            const std::vector<Coefficient>& values,
                            dimension_type original_dimensions,
                            const Variables_Set& parameters,
                            Coefficient& result) {
  result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    const dimension_type index = i.variable().id();
    // Original unknowns are not allowed in public parametric expressions.
    // Appended artificial parameters are admitted only after definition.
    if (index >= values.size()
        || (*i != 0 && index < original_dimensions
            && parameters.find(index) == parameters.end()))
      return false;
    result += *i * values[index];
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001486
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
bool
serialized_tree_values(const PIP_Tree_Node* node,
                       std::vector<Coefficient> values,
                       const std::vector<Variable>& variables,
                       dimension_type original_dimensions,
                       const Variables_Set& parameters,
                       std::vector<Coefficient>& answer) {
  if (node == nullptr)
    return false;
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    Coefficient numerator;
    if (parameter.denominator() <= 0
        || !serialized_expression_value(parameter, values, original_dimensions,
                                       parameters, numerator))
      return false;
    Coefficient quotient = numerator / parameter.denominator();
    if (numerator < 0 && numerator % parameter.denominator() != 0)
      --quotient;
    values.push_back(quotient);
  }
  bool guard = true;
  const Constraint_System& constraints = node->constraints();
  for (auto& element : constraints) {
    Coefficient value;
    if (!serialized_expression_value(Linear_Expression(element.expression()),
                                      values, original_dimensions,
                                      parameters, value))
      return false;
    if (element.is_equality() ? value != 0
                        : (element.is_strict_inequality()
                           ? value <= 0 : value < 0)) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision())
    return serialized_tree_values(decision->child_node(guard), values,
                                  variables, original_dimensions,
                                  parameters, answer);
  if (!guard)
    return false;
  const PIP_Solution_Node* solution = node->as_solution();
  if (solution == nullptr)
    return false;
  for (unsigned i = 0; i != variables.size(); ++i) {
    if (!serialized_expression_value(solution->parametric_values(variables[i]),
                                     values, original_dimensions,
                                     parameters, answer[i]))
      return false;
  }
  return true;
}

// All sampled parameters are in [0,8].  Every feasible least solution below
// is at most 8 in each coordinate, so [0,12]^2 is a complete oracle search.
/*!
  @verifies PPL-SPEC-001486
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
bool
enumerated_serialized_answer(unsigned model, int n, int m,
                             std::vector<Coefficient>& answer) {
  for (int x = 0; x <= 12; ++x) {
    for (int y = 0; y <= 12; ++y) {
      const Coefficient X(x), Y(y), N(n), M(m);
      bool feasible = false;
      switch (model) {
      case 0: feasible = 3*X >= N; break;
      case 1: feasible = 3*X >= N && 2*Y >= N + 1; break;
      case 2: feasible = X >= N - M; break;
      case 3: feasible = 2*X == N; break;
      case 4: feasible = 3*X >= N && X >= 2; break;
      case 5: feasible = 3*X >= N && 2*Y >= M + 1 && Y >= X; break;
      }
      if (feasible) {
        answer[0] = X;
        if (answer.size() == 2)
          answer[1] = Y;
        return true;
      }
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001486
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
bool
check_serialized_samples(PIP_Problem& problem, unsigned model) {
  if (!problem.OK() || problem.solve() != OPTIMIZED_PIP_PROBLEM)
    return false;
  const dimension_type dimensions[] = {2, 3, 3, 2, 2, 4};
  if (model >= 6 || problem.space_dimension() != dimensions[model])
    return false;
  std::vector<Variable> variables(1, Variable(0));
  if (model == 1)
    variables.push_back(Variable(1));
  else if (model == 5)
    variables.push_back(Variable(2));
  const bool two_parameters = model == 2 || model == 5;
  for (int n = 0; n <= 8; ++n) {
    for (int m = 0; m <= (two_parameters ? 8 : 0); ++m) {
      std::vector<Coefficient> input(problem.space_dimension(), Coefficient(0));
      input[model == 1 ? 2 : 1] = n;
      if (model == 2)
        input[2] = m;
      else if (model == 5)
        input[3] = m;
      std::vector<Coefficient> expected(variables.size());
      std::vector<Coefficient> actual(variables.size());
      const bool expected_feasible
        = enumerated_serialized_answer(model, n, m, expected);
      // Parameters are nonnegative and satisfy the initial context.  Borrowed
      // roots/expressions are consumed here, before any problem mutation.
      const PIP_Tree tree = problem.optimizing_solution();
      if (tree != nullptr && !tree->OK())
        return false;
      const bool actual_feasible
        = serialized_tree_values(tree, input, variables,
                                 problem.space_dimension(),
                                 problem.parameter_space_dimensions(), actual);
      if (actual_feasible != expected_feasible
          || (actual_feasible && actual != expected)) {
        nout << "loaded PIP oracle mismatch: model=" << model
             << ", n=" << n << ", m=" << m
             << ", expected feasible=" << expected_feasible
             << ", actual feasible=" << actual_feasible << endl;
        return false;
      }
    }
  }
  return problem.OK();
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
load_pip_roundtrip(const PIP_Problem& original, PIP_Problem& restored) {
  std::ostringstream out;
  original.ascii_dump(out);
  std::istringstream in(out.str());
  return original.OK() && restored.ascii_load(in) && restored.OK()
    && restored.space_dimension() == original.space_dimension()
    && restored.parameter_space_dimensions()
       == original.parameter_space_dimensions()
    && restored.get_big_parameter_dimension()
       == original.get_big_parameter_dimension()
    && restored.get_control_parameter(PIP_Problem::CUTTING_STRATEGY)
       == original.get_control_parameter(PIP_Problem::CUTTING_STRATEGY)
    && restored.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY)
       == original.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pending_parametric_ceiling_roundtrip() {
  const Variable x(0), n(1);
  Constraint_System cs;
  cs.insert(3*x >= n);
  PIP_Problem original(2, cs.begin(), cs.end(), Variables_Set(n));
  original.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_DEEPEST);
  PIP_Problem restored;
  return load_pip_roundtrip(original, restored)
    && check_serialized_samples(restored, 0);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
materialized_two_ceilings_roundtrip() {
  const Variable x(0), y(1), n(2);
  Constraint_System cs;
  cs.insert(3*x >= n);
  cs.insert(2*y >= n + 1);
  PIP_Problem original(3, cs.begin(), cs.end(), Variables_Set(n));
  original.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_ALL);
  if (!check_serialized_samples(original, 1))
    return false;
  // The preceding public queries materialize the parametric value cache.
  PIP_Problem restored;
  return load_pip_roundtrip(original, restored)
    && check_serialized_samples(restored, 1);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
parametric_difference_decision_roundtrip() {
  const Variable x(0), n(1), m(2);
  Constraint_System cs;
  cs.insert(x >= n - m);
  PIP_Problem original(3, cs.begin(), cs.end(), Variables_Set(n, m));
  original.set_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN);
  if (original.solve() != OPTIMIZED_PIP_PROBLEM)
    return false;
  // Lexicographic minimum is max(0,n-m), across both decision regions.
  PIP_Problem restored;
  return load_pip_roundtrip(original, restored)
    && check_serialized_samples(restored, 2);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
parametric_parity_bottom_roundtrip() {
  const Variable x(0), n(1);
  Constraint_System cs;
  cs.insert(2*x == n);
  PIP_Problem original(2, cs.begin(), cs.end(), Variables_Set(n));
  if (original.solve() != OPTIMIZED_PIP_PROBLEM)
    return false;
  // Even n has x=n/2; odd n has no integral feasible point.
  PIP_Problem restored;
  return load_pip_roundtrip(original, restored)
    && check_serialized_samples(restored, 3);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pending_parametric_cut_roundtrip() {
  const Variable x(0), n(1);
  Constraint_System cs;
  cs.insert(3*x >= n);
  PIP_Problem original(2, cs.begin(), cs.end(), Variables_Set(n));
  if (!check_serialized_samples(original, 0))
    return false;
  original.add_constraint(x >= 2);
  PIP_Problem restored;
  return load_pip_roundtrip(original, restored)
    && check_serialized_samples(restored, 4);
}

/*!
  @verifies PPL-SPEC-001486
  @verifies PPL-SPEC-001494
*/
bool
renumbered_artificial_parameter_roundtrip() {
  const Variable x(0), n(1), y(2), m(3);
  Constraint_System cs;
  cs.insert(3*x >= n);
  PIP_Problem original(2, cs.begin(), cs.end(), Variables_Set(n));
  if (!check_serialized_samples(original, 0))
    return false;
  original.add_space_dimensions_and_embed(1, 1);
  original.add_constraint(2*y >= m + 1);
  original.add_constraint(y >= x);
  PIP_Problem restored;
  // x=ceil(n/3); y=max(x,ceil((m+1)/2)).  Old artificial parameters
  // must be renumbered past the two newly introduced problem dimensions.
  return load_pip_roundtrip(original, restored)
    && check_serialized_samples(restored, 5);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
ceiling_serialization_control(string& valid) {
  const Variable x(0), n(1);
  Constraint_System cs;
  cs.insert(3*x >= n);
  PIP_Problem original(2, cs.begin(), cs.end(), Variables_Set(n));
  if (!check_serialized_samples(original, 0))
    return false;
  std::ostringstream out;
  original.ascii_dump(out);
  valid = out.str();
  PIP_Problem restored;
  return load_pip_roundtrip(original, restored)
    && check_serialized_samples(restored, 0);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
reject_pip_field_value(const string& valid, const char* field) {
  string::size_type pos = valid.find(field);
  if (pos == string::npos)
    return false;
  pos = valid.find_first_not_of(" \t\r\n", pos + string(field).size());
  if (pos == string::npos)
    return false;
  const string::size_type end = valid.find_first_of(" \t\r\n", pos);
  const string token = valid.substr(pos, (end == string::npos
                                        ? valid.size() : end) - pos);
  // Only the boolean result of each failed load is inspected.
  return check_ascii_token_errors<PIP_Problem>(valid, token.c_str(), pos);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_problem_header_tag_rejections() {
  string valid;
  if (!ceiling_serialization_control(valid))
    return false;
  const char* const tokens[] = {
    "external_space_dim:", "internal_space_dim:", "input_cs(",
    "first_pending_constraint:", "status:", "parameters\n",
    "initial_context", "control_parameters", "big_parameter_dimension:",
    "current_solution:"
  };
  bool ok = true;
  for (const char* token : tokens)
    ok &= check_ascii_token_errors<PIP_Problem>(valid, token);
  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_problem_numeric_field_rejections() {
  string valid;
  if (!ceiling_serialization_control(valid))
    return false;
  const char* const fields[] = {"external_space_dim:", "internal_space_dim:",
                                "input_cs(", "first_pending_constraint:",
                                "big_parameter_dimension:"};
  bool ok = true;
  for (const char* field : fields)
    ok &= reject_pip_field_value(valid, field);
  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_problem_enum_and_kind_rejections() {
  string valid;
  if (!ceiling_serialization_control(valid))
    return false;
  bool ok = reject_pip_field_value(valid, "status:");
  ok &= reject_pip_field_value(valid, "control_parameters");
  // The second configured control value follows the cutting strategy.
  ok &= check_ascii_token_errors<PIP_Problem>(valid, "PIVOT_ROW_STRATEGY_FIRST");
  ok &= reject_pip_field_value(valid, "current_solution:");
  return ok;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_input_constraint_marker_rejections() {
  string valid;
  if (!ceiling_serialization_control(valid))
    return false;
  const string::size_type input = valid.find("input_cs(");
  const string::size_type next = valid.find("first_pending_constraint:", input);
  const string::size_type relation = valid.find(">=", input);
  const string::size_type topology = valid.find("(C)", input);
  if (input == string::npos || next == string::npos
      || relation >= next || topology >= next)
    return false;
  return check_ascii_token_errors<PIP_Problem>(valid, ">=", relation)
    && check_ascii_token_errors<PIP_Problem>(valid, "(C)", topology);
}

// Build the expected diagnostic from independently retained input rows and
// parameter identities, never from the observed problem's own iterators.
/*!
  @verifies PPL-SPEC-001493
  @verifies PPL-SPEC-001494
*/
std::string
pip_literal_human_model(dimension_type dimension,
                        const std::vector<Constraint>& rows,
                        const Variables_Set& parameters,
                        dimension_type big = not_a_dimension()) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  std::ostringstream s;
  s << "Space dimension: " << dimension << "\nConstraints:";
  for (const Constraint& row : rows)
    s << '\n' << row;
  s << "\nProblem parameters: " << parameters;
  if (big == not_a_dimension())
    s << "\nNo big-parameter set.\n";
  else
    s << "\nBig-parameter: " << Variable(big);
  s << '\n';
  return s.str();
}

/*!
  @verifies PPL-SPEC-001493
  @verifies PPL-SPEC-001494
*/
std::string
pip_human_model_text(const PIP_Problem& problem) {
  std::ostringstream s;
  Parma_Polyhedra_Library::IO_Operators::operator<<(s, problem);
  return s.str();
}

/*!
  @verifies PPL-SPEC-001493
  @verifies PPL-SPEC-001494
*/
std::vector<Constraint>
pip_literal_human_rows(bool big) {
  const Variable X(0), Y(1), P(2), M(3);
  if (big)
    return {X >= M - 2, X <= M + 3, Y >= X + 1,
            Y <= M + 5, P <= 6};
  return {2*X >= P, Y >= X + 1, P <= 6};
}

/*!
  @verifies PPL-SPEC-001493
*/
bool
pip_diagnostics_include_literal_rows_and_parameter_identities() {
  for (bool big : {false, true}) {
    const auto rows = pip_literal_human_rows(big);
    Variables_Set parameters(Variable(2));
    if (big)
      parameters.insert(Variable(3));
    const dimension_type dimension = big ? 4 : 3;
    PIP_Problem problem(dimension, rows.begin(), rows.end(), parameters);
    if (big)
      problem.set_big_parameter_dimension(3);
    const std::string expected = pip_literal_human_model(
      dimension, rows, parameters, big ? 3 : not_a_dimension());
    if (!problem.OK() || pip_human_model_text(problem) != expected)
      return false;
  }
  return true;
}

/*!
  \brief Check pip diagnostics follow pending input constraint admission.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001493
  @verifies PPL-SPEC-001495
*/
bool
pip_diagnostics_follow_pending_input_constraint_admission() {
  const Variable Y(1), P(2);
  auto rows = pip_literal_human_rows(false);
  const Variables_Set parameters(P);
  PIP_Problem problem(3, rows.begin(), rows.end(), parameters);
  const std::string before = pip_literal_human_model(3, rows, parameters);
  if (pip_human_model_text(problem) != before)
    return false;
  const Constraint cut(Y <= P + 4);
  problem.add_constraint(cut);
  rows.push_back(cut);
  const std::string after = pip_literal_human_model(3, rows, parameters);
  return before != after && problem.OK()
    && pip_human_model_text(problem) == after
    && problem.space_dimension() == 3;
}

/*!
  @verifies PPL-SPEC-001493
*/
bool
pip_diagnostics_preserve_the_input_model_after_optimization() {
  for (bool big : {false, true}) {
    const auto rows = pip_literal_human_rows(big);
    Variables_Set parameters(Variable(2));
    if (big)
      parameters.insert(Variable(3));
    const dimension_type dimension = big ? 4 : 3;
    PIP_Problem problem(dimension, rows.begin(), rows.end(), parameters);
    if (big)
      problem.set_big_parameter_dimension(3);
    const std::string expected = pip_literal_human_model(
      dimension, rows, parameters, big ? 3 : not_a_dimension());
    const PIP_Problem& observed = problem;
    if (pip_human_model_text(observed) != expected
        || problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()
        || pip_human_model_text(observed) != expected)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_diagnostics_owned_copy_swap_and_machine_roundtrip_histories() {
  const auto ordinary_rows = pip_literal_human_rows(false);
  const auto big_rows = pip_literal_human_rows(true);
  const Variables_Set ordinary_parameters(Variable(2));
  Variables_Set big_parameters(Variable(2), Variable(3));
  const std::string ordinary_text
    = pip_literal_human_model(3, ordinary_rows, ordinary_parameters);
  const std::string big_text
    = pip_literal_human_model(4, big_rows, big_parameters, 3);
  PIP_Problem owned;
  {
    PIP_Problem donor(3, ordinary_rows.begin(), ordinary_rows.end(),
                      ordinary_parameters);
    if (donor.solve() != OPTIMIZED_PIP_PROBLEM)
      return false;
    owned = donor;
  }
  PIP_Problem copy(owned);
  PIP_Problem other(4, big_rows.begin(), big_rows.end(), big_parameters);
  other.set_big_parameter_dimension(3);
  if (other.solve() != OPTIMIZED_PIP_PROBLEM)
    return false;
  swap(owned, other);
  if (pip_human_model_text(owned) != big_text
      || pip_human_model_text(other) != ordinary_text
      || pip_human_model_text(copy) != ordinary_text)
    return false;
  std::stringstream dump;
  copy.ascii_dump(dump);
  PIP_Problem restored;
  return restored.ascii_load(dump) && restored.OK()
    && restored.solve() == OPTIMIZED_PIP_PROBLEM
    && pip_human_model_text(restored) == ordinary_text
    && pip_human_model_text(copy) == ordinary_text;
}


// A shorter token prefix models a genuinely interrupted dump, not invented
// bookkeeping. Failed destinations are only destroyed, never inspected.
/*!
  @verifies PPL-SPEC-001494
*/
template <typename Problem>
bool every_incomplete_solver_dump_prefix(const Problem& original) {
  std::ostringstream dump;
  original.ascii_dump(dump);
  std::istringstream tokenizer(dump.str());
  std::vector<std::string> tokens;
  for (std::string token; tokenizer >> token; ) tokens.push_back(token);
  if (tokens.empty() || !original.OK()) return false;
  std::string complete;
  for (const auto& token : tokens) complete += token + " ";
  const std::string sentinel("complete_dump_boundary_sentinel");
  std::istringstream complete_input(complete + sentinel);
  Problem restored;
  std::string trailing, extra;
  if (!restored.ascii_load(complete_input) || !restored.OK()
      || !(complete_input >> trailing) || trailing != sentinel
      || (complete_input >> extra)) return false;
  std::string prefix;
  for (const auto& token : tokens) {
    std::istringstream interrupted(prefix);
    Problem rejected;
    if (rejected.ascii_load(interrupted)) return false;
    prefix += token + " ";
  }
  nout << "Checked " << tokens.size()
       << " incomplete authentic token prefixes." << endl;
  return original.OK();
}

// Public recursive memory queries are coupled to independently known rounding
// solutions and owned copies. No exact allocator capacities are assumed.
/*!
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
bool pip_owned_tree_memory(const PIP_Tree_Node* node, dimension_type& parameters,
                            dimension_type& decisions) {
  if (node == nullptr) return true;
  if (!node->OK()) return false;
  memory_size_type parameter_storage = 0;
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    if (!parameter.OK() || parameter.denominator() <= 0
        || parameter.total_memory_in_bytes()
           != sizeof(parameter) + parameter.external_memory_in_bytes())
      return false;
    parameter_storage += parameter.total_memory_in_bytes();
    ++parameters;
  }
  if (node->external_memory_in_bytes() < parameter_storage) return false;
  if (const PIP_Decision_Node* decision = node->as_decision()) {
    ++decisions;
    return decision->total_memory_in_bytes()
             == sizeof(*decision) + decision->external_memory_in_bytes()
      && pip_owned_tree_memory(decision->child_node(true), parameters, decisions)
      && pip_owned_tree_memory(decision->child_node(false), parameters, decisions);
  }
  const PIP_Solution_Node* solution = node->as_solution();
  return solution != nullptr && solution->total_memory_in_bytes()
    == sizeof(*solution) + solution->external_memory_in_bytes();
}
/*!
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
bool pip_rounding_memory_model(PIP_Problem& problem, unsigned model,
                               bool require_parameters, bool require_decision) {
  if (!check_serialized_samples(problem, model)) return false;
  dimension_type parameters = 0, decisions = 0;
  return pip_owned_tree_memory(problem.optimizing_solution(), parameters, decisions)
    && (!require_parameters || parameters > 0)
    && (!require_decision || decisions > 0) && problem.OK();
}
/*!
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
PIP_Problem pip_literal_ceiling_memory_model() {
  const Variable X(0), N(1);
  Constraint_System rows; rows.insert(3*X >= N);
  return PIP_Problem(2, rows.begin(), rows.end(), Variables_Set(N));
}
/*!
  @verifies PPL-SPEC-001494
*/
bool pip_ceiling_solution_queries_owned_artificial_parameter_memory() {
  const Variable X(0), N(1), defined_artificial(2), undefined_artificial(3);
  const Variables_Set parameters(N);
  const std::vector<Coefficient> values{Coefficient(0), Coefficient(5),
                                         Coefficient(7)};
  Coefficient evaluated;
  if (serialized_expression_value(X + N, values, 2, parameters, evaluated)
      || !serialized_expression_value(2*N + 3, values, 2, parameters, evaluated)
      || evaluated != 13
      || !serialized_expression_value(defined_artificial - N, values, 2,
                                       parameters, evaluated)
      || evaluated != 2
      || serialized_expression_value(undefined_artificial, values, 2,
                                      parameters, evaluated)) return false;
  auto original = pip_literal_ceiling_memory_model();
  if (!pip_rounding_memory_model(original, 0, true, false)) return false;
  PIP_Problem restored;
  return load_pip_roundtrip(original, restored)
    && pip_rounding_memory_model(restored, 0, true, false)
    && pip_rounding_memory_model(original, 0, true, false);
}
/*!
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
bool pip_owned_rounding_copies_outlive_donors_and_pending_cut_mutation() {
  const Variable X(0), Y(1), N(2);
  PIP_Problem owned;
  {
    Constraint_System rows; rows.insert(3*X >= N); rows.insert(2*Y >= N+1);
    PIP_Problem donor(3, rows.begin(), rows.end(), Variables_Set(N));
    if (!pip_rounding_memory_model(donor, 1, true, false)) return false;
    owned = donor;
  }
  PIP_Problem copy(owned);
  auto other = pip_literal_ceiling_memory_model();
  if (!pip_rounding_memory_model(other, 0, true, false)) return false;
  other.add_constraint(X >= 2);
  if (!pip_rounding_memory_model(other, 4, true, false)) return false;
  swap(owned, other);
  return pip_rounding_memory_model(owned, 4, true, false)
    && pip_rounding_memory_model(other, 1, true, false)
    && pip_rounding_memory_model(copy, 1, true, false);
}
/*!
  \brief Check pip piecewise difference tree memory preserves both parameter
  regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001493
  @verifies PPL-SPEC-001495
*/
bool pip_piecewise_difference_tree_memory_preserves_both_parameter_regions() {
  const Variable X(0), N(1), M(2);
  Constraint_System rows; rows.insert(X >= N-M);
  PIP_Problem problem(3, rows.begin(), rows.end(), Variables_Set(N, M));
  if (!pip_rounding_memory_model(problem, 2, false, true)) return false;
  PIP_Problem copy(problem);
  return pip_rounding_memory_model(copy, 2, false, true)
    && pip_rounding_memory_model(problem, 2, false, true);
}
/*!
  @verifies PPL-SPEC-001494
*/
bool pip_parity_bottom_regions_and_owned_floor_terms_survive_memory_queries() {
  const Variable X(0), N(1);
  Constraint_System rows; rows.insert(2*X == N);
  PIP_Problem problem(2, rows.begin(), rows.end(), Variables_Set(N));
  if (!pip_rounding_memory_model(problem, 3, true, false)) return false;
  PIP_Problem restored;
  return load_pip_roundtrip(problem, restored)
    && pip_rounding_memory_model(restored, 3, true, false);
}
/*!
  @verifies PPL-SPEC-001494
*/
bool pip_incomplete_fresh_zero_dimensional_dump_prefixes_are_rejected() {
  const PIP_Problem fresh;
  return every_incomplete_solver_dump_prefix(fresh);
}
/*!
  @verifies PPL-SPEC-001494
*/
bool pip_incomplete_constant_solution_dump_prefixes_are_rejected() {
  const Variable X(0), N(1);
  Constraint_System rows; rows.insert(X >= 2); rows.insert(N <= 3);
  PIP_Problem problem(2, rows.begin(), rows.end(), Variables_Set(N));
  if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()) return false;
  for (int n = 0; n <= 3; ++n) {
    std::vector<Coefficient> values(2, Coefficient(0)), result(1);
    values.at(1) = n;
    if (!serialized_tree_values(problem.optimizing_solution(), values,
                                 std::vector<Variable>{X},
                                 problem.space_dimension(),
                                 problem.parameter_space_dimensions(), result)
        || result.at(0) != 2) return false;
  }
  return every_incomplete_solver_dump_prefix(problem);
}
/*!
  @verifies PPL-SPEC-001494
*/
bool pip_incomplete_ceiling_solution_dump_prefixes_are_rejected() {
  auto problem = pip_literal_ceiling_memory_model();
  return pip_rounding_memory_model(problem, 0, true, false)
    && every_incomplete_solver_dump_prefix(problem);
}
/*!
  @verifies PPL-SPEC-001494
*/
bool pip_incomplete_piecewise_decision_dump_prefixes_are_rejected() {
  const Variable X(0), N(1), M(2);
  Constraint_System rows; rows.insert(X >= N-M);
  PIP_Problem problem(3, rows.begin(), rows.end(), Variables_Set(N, M));
  return pip_rounding_memory_model(problem, 2, false, true)
    && every_incomplete_solver_dump_prefix(problem);
}

// A pending cancellation stops solve() at its first normal checkpoint. The
// resulting dump comes from a public operation, without edited tableau state.
/*!
  @verifies PPL-SPEC-001494
*/
struct Pip_Serialization_Cancel : public Throwable {
  mutable unsigned throws = 0;
  /*! \brief
    Count the cancellation callback and throw this request object.

    @verifies PPL-SPEC-001494
  */
  void throw_me() const override {
    ++throws;
    throw *this;
  }
};
/*!
  @verifies PPL-SPEC-001494
*/
struct Pip_Serialization_Abandon_Guard {
  const Throwable* saved;
  /*!
    @verifies PPL-SPEC-001494
  */
  Pip_Serialization_Abandon_Guard() : saved(abandon_expensive_computations) {
    abandon_expensive_computations = nullptr;
  }
  /*! \brief
    Restore the pending abandonment request saved before the cancellation
    test.

    @verifies PPL-SPEC-001494
  */
  ~Pip_Serialization_Abandon_Guard() {
    abandon_expensive_computations = saved;
  }
};

/*!
  @verifies PPL-SPEC-001494
*/
bool
interrupted_pip_dump(PIP_Problem& problem, PIP_Problem& restored,
                     const char* required_sign) {
  Pip_Serialization_Abandon_Guard guard;
  const Pip_Serialization_Cancel request;
  bool caught = false;
  abandon_expensive_computations = &request;
  try {
    (void) problem.solve();
  }
  catch (const Pip_Serialization_Cancel&) {
    caught = true;
  }
  abandon_expensive_computations = nullptr;
  if (!caught || request.throws != 1 || !problem.OK())
    return false;
  std::ostringstream out;
  problem.ascii_dump(out);
  const std::string machine = out.str();
  if (required_sign != nullptr && machine.find(required_sign) == string::npos)
    return false;
  const std::string sentinel("interrupted_pip_record_boundary");
  std::istringstream in(machine + sentinel);
  std::string trailing, extra;
  if (!restored.ascii_load(in) || !restored.OK()
      || !(in >> trailing) || trailing != sentinel || (in >> extra))
    return false;
  std::ostringstream again;
  restored.ascii_dump(again);
  return again.str() == machine;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
interrupted_negative_ceiling_rows_roundtrip_before_resumption() {
  auto original = pip_literal_ceiling_memory_model();
  PIP_Problem restored;
  return interrupted_pip_dump(original, restored, "NEGATIVE")
    && check_serialized_samples(restored, 0)
    && check_serialized_samples(original, 0);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
interrupted_mixed_parameter_rows_roundtrip_before_branching() {
  const Variable X(0), N(1), M(2);
  Constraint_System rows;
  rows.insert(X >= N-M);
  PIP_Problem original(3, rows.begin(), rows.end(), Variables_Set(N, M));
  PIP_Problem restored;
  return interrupted_pip_dump(original, restored, "MIXED")
    && check_serialized_samples(restored, 2)
    && check_serialized_samples(original, 2);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
interrupted_equality_rows_retain_integral_parity_regions() {
  const Variable X(0), N(1);
  Constraint_System rows;
  rows.insert(2*X == N);
  PIP_Problem original(2, rows.begin(), rows.end(), Variables_Set(N));
  PIP_Problem restored;
  return interrupted_pip_dump(original, restored, "NEGATIVE")
    && check_serialized_samples(restored, 3)
    && check_serialized_samples(original, 3);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
interrupted_two_variable_ceilings_retain_both_optima() {
  const Variable X(0), Y(1), N(2);
  Constraint_System rows;
  rows.insert(3*X >= N);
  rows.insert(2*Y >= N+1);
  PIP_Problem original(3, rows.begin(), rows.end(), Variables_Set(N));
  PIP_Problem restored;
  return interrupted_pip_dump(original, restored, "NEGATIVE")
    && check_serialized_samples(restored, 1)
    && check_serialized_samples(original, 1);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
interrupted_pending_cut_retains_a_materialized_rounding_tree() {
  const Variable X(0);
  auto original = pip_literal_ceiling_memory_model();
  if (!check_serialized_samples(original, 0))
    return false;
  original.add_constraint(X >= 2);
  PIP_Problem restored;
  return interrupted_pip_dump(original, restored, nullptr)
    && check_serialized_samples(restored, 4)
    && check_serialized_samples(original, 4);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
interrupted_mixed_tree_owned_copy_outlives_the_original() {
  const Variable X(0), N(1), M(2);
  PIP_Problem owned;
  {
    Constraint_System rows;
    rows.insert(X >= N-M);
    PIP_Problem original(3, rows.begin(), rows.end(), Variables_Set(N, M));
    PIP_Problem restored;
    if (!interrupted_pip_dump(original, restored, "MIXED"))
      return false;
    owned = restored;
  }
  PIP_Problem copy(owned);
  return check_serialized_samples(owned, 2)
    && check_serialized_samples(copy, 2);
}

// UNKNOWN is the documented default of the sign cache. Replacing a computed
// sign by UNKNOWN forgets cached information, without changing the tableau,
// input constraints, solution, ownership or mathematical problem.
/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_dump_with_unknown_sign_cache(const PIP_Problem& problem,
                                 std::string& changed) {
  std::ostringstream output;
  problem.ascii_dump(output);
  const std::string original = output.str();
  std::vector<std::pair<std::string::size_type, std::string>> tokens;
  std::string::size_type begin = 0;
  while (begin < original.size()) {
    const auto end = original.find('\n', begin);
    const auto length = (end == std::string::npos ? original.size() : end)
      - begin;
    const std::string line = original.substr(begin, length);
    std::istringstream input(line);
    std::string field;
    if (input >> field && field == "sign") {
      dimension_type size;
      if (!(input >> size))
        return false;
      auto position = line.find("sign") + 4;
      position = line.find_first_not_of(" \t\r", position);
      position = line.find_first_of(" \t\r", position);
      for (dimension_type i = 0; i != size; ++i) {
        std::string token;
        if (!(input >> token)
            || (token != "UNKNOWN" && token != "ZERO"
                && token != "POSITIVE" && token != "NEGATIVE"
                && token != "MIXED"))
          return false;
        position = line.find_first_not_of(" \t\r", position);
        if (position == std::string::npos
            || line.compare(position, token.size(), token) != 0)
          return false;
        if (token != "UNKNOWN")
          tokens.emplace_back(begin + position, token);
        position += token.size();
      }
      if (input >> field)
        return false;
    }
    begin = end == std::string::npos ? original.size() : end + 1;
  }
  if (tokens.empty())
    return false;
  changed = original;
  for (auto& entry : std::views::reverse(tokens))
    changed.replace(entry.first, entry.second.size(), "UNKNOWN");
  // Independently reverse the edits, including any changes in token length.
  std::string restored = changed;
  for (const auto& token : tokens) {
    const auto position = token.first;
    if (restored.compare(position, 7, "UNKNOWN") != 0)
      return false;
    restored.replace(position, 7, token.second);
    // Each reversed replacement restores the original offsets immediately.
  }
  return restored == original && problem.OK();
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_unknown_cache_roundtrip(const PIP_Problem& original,
                            PIP_Problem& restored) {
  std::string changed;
  if (!pip_dump_with_unknown_sign_cache(original, changed))
    return false;
  const std::string sentinel("unknown_sign_cache_record_boundary");
  std::istringstream input(changed + sentinel);
  std::string trailing, extra;
  if (!restored.ascii_load(input) || !restored.OK()
      || !(input >> trailing) || trailing != sentinel || (input >> extra))
    return false;
  std::ostringstream output;
  restored.ascii_dump(output);
  return output.str() == changed;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
unknown_sign_cache_roundtrip_resumes_single_ceiling() {
  auto original = pip_literal_ceiling_memory_model();
  PIP_Problem interrupted, restored;
  return interrupted_pip_dump(original, interrupted, "NEGATIVE")
    && pip_unknown_cache_roundtrip(interrupted, restored)
    && check_serialized_samples(restored, 0)
    && check_serialized_samples(original, 0);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
unknown_sign_cache_roundtrip_resumes_mixed_difference() {
  const Variable X(0), N(1), M(2);
  Constraint_System rows;
  rows.insert(X >= N-M);
  PIP_Problem original(3, rows.begin(), rows.end(), Variables_Set(N, M));
  PIP_Problem interrupted, restored;
  return interrupted_pip_dump(original, interrupted, "MIXED")
    && pip_unknown_cache_roundtrip(interrupted, restored)
    && check_serialized_samples(restored, 2)
    && check_serialized_samples(original, 2);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
unknown_sign_cache_roundtrip_resumes_equality_parity() {
  const Variable X(0), N(1);
  Constraint_System rows;
  rows.insert(2*X == N);
  PIP_Problem original(2, rows.begin(), rows.end(), Variables_Set(N));
  PIP_Problem interrupted, restored;
  return interrupted_pip_dump(original, interrupted, "NEGATIVE")
    && pip_unknown_cache_roundtrip(interrupted, restored)
    && check_serialized_samples(restored, 3)
    && check_serialized_samples(original, 3);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
unknown_sign_cache_roundtrip_resumes_independent_ceilings() {
  const Variable X(0), Y(1), N(2);
  Constraint_System rows;
  rows.insert(3*X >= N);
  rows.insert(2*Y >= N+1);
  PIP_Problem original(3, rows.begin(), rows.end(), Variables_Set(N));
  PIP_Problem interrupted, restored;
  return interrupted_pip_dump(original, interrupted, "NEGATIVE")
    && pip_unknown_cache_roundtrip(interrupted, restored)
    && check_serialized_samples(restored, 1)
    && check_serialized_samples(original, 1);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
unknown_sign_cache_roundtrip_preserves_pending_lower_cut() {
  const Variable X(0);
  auto original = pip_literal_ceiling_memory_model();
  if (!check_serialized_samples(original, 0))
    return false;
  original.add_constraint(X >= 2);
  PIP_Problem interrupted, restored;
  return interrupted_pip_dump(original, interrupted, nullptr)
    && pip_unknown_cache_roundtrip(interrupted, restored)
    && check_serialized_samples(restored, 4)
    && check_serialized_samples(original, 4);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
unknown_sign_cache_owned_copy_survives_donor_destruction() {
  const Variable X(0), N(1), M(2);
  PIP_Problem owned;
  {
    Constraint_System rows;
    rows.insert(X >= N-M);
    PIP_Problem original(3, rows.begin(), rows.end(), Variables_Set(N, M));
    PIP_Problem interrupted, restored;
    if (!interrupted_pip_dump(original, interrupted, "MIXED")
        || !pip_unknown_cache_roundtrip(interrupted, restored))
      return false;
    owned = restored;
  }
  PIP_Problem copy(owned);
  return check_serialized_samples(owned, 2)
    && check_serialized_samples(copy, 2);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_nested_false_decision_dump(std::string& machine,
                               std::string::size_type& child) {
  const Variable X(0), Y(1), N(2), M(3), P(4), Q(5);
  Constraint_System rows;
  rows.insert(X >= N-M);
  rows.insert(Y >= P-Q);
  PIP_Problem original(6, rows.begin(), rows.end(), Variables_Set(N, Q));
  if (original.solve() != OPTIMIZED_PIP_PROBLEM || !original.OK())
    return false;
  // The two hinges involve disjoint parameter pairs. Whichever mixed row
  // is tested first, both its branches retain the other independent hinge.
  // Their least solution is (max(N-M,0), max(P-Q,0)) in all four regions.
  const auto matches_literal_hinges = [](const PIP_Problem& problem) {
    const std::vector<Variable> variables{Variable(0), Variable(1)};
    for (int n = 0; n <= 3; ++n)
      for (int m = 0; m <= 3; ++m)
        for (int p = 0; p <= 3; ++p)
          for (int q = 0; q <= 3; ++q) {
            std::vector<Coefficient> values{
              Coefficient(0), Coefficient(0), Coefficient(n), Coefficient(m),
              Coefficient(p), Coefficient(q)};
            std::vector<Coefficient> result(2);
            const int first = n >= m ? n-m : 0;
            const int second = p >= q ? p-q : 0;
            if (!serialized_tree_values(problem.optimizing_solution(), values,
                                         variables, problem.space_dimension(),
                                         problem.parameter_space_dimensions(),
                                         result)
                || result[0] != first || result[1] != second)
              return false;
          }
    return true;
  };
  if (!matches_literal_hinges(original))
    return false;
  std::ostringstream output;
  original.ascii_dump(output);
  machine = output.str();
  const std::string marker("false_child: DECISION");
  child = machine.find(marker);
  if (child == std::string::npos)
    return false;
  child += marker.size();
  std::istringstream control(machine);
  PIP_Problem restored;
  return restored.ascii_load(control) && restored.OK()
    && matches_literal_hinges(restored);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
reject_nested_false_decision_with_corrupt_base_marker() {
  std::string machine;
  std::string::size_type child;
  if (!pip_nested_false_decision_dump(machine, child))
    return false;
  const auto marker = machine.find("constraints_", child);
  if (marker == std::string::npos)
    return false;
  machine.replace(marker, std::string("constraints_").size(),
                  "invalid_nested_false_constraints");
  std::istringstream input(machine);
  PIP_Problem rejected;
  return !rejected.ascii_load(input);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
reject_truncation_inside_nested_false_decision_base() {
  std::string machine;
  std::string::size_type child;
  if (!pip_nested_false_decision_dump(machine, child))
    return false;
  std::istringstream input(machine.substr(0, child));
  PIP_Problem rejected;
  return !rejected.ascii_load(input);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_constraint_count_rejects_an_unexpected_closing_token() {
  string ceiling;
  if (!ceiling_serialization_control(ceiling)) {
    return false;
  }
  std::ostringstream fresh_dump;
  const PIP_Problem fresh;
  fresh.ascii_dump(fresh_dump);
  for (const string& valid : {fresh_dump.str(), ceiling}) {
    const string::size_type section = valid.find("input_cs(");
    const string::size_type closer = valid.find(')', section);
    if (section == string::npos || closer == string::npos) {
      return false;
    }
    // Only the required ')' token is changed. The preceding count,
    // complete remainder and the source's verified solution stay intact.
    string changed(valid);
    changed.replace(closer, 1, "UNEXPECTED_DELIMITER");
    std::istringstream input(changed);
    PIP_Problem rejected;
    if (rejected.ascii_load(input)) {
      return false;
    }
    // No operation observes a destination after an unsuccessful load.
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_solved_snapshot_requires_a_context_constant_column() {
  PIP_Problem original(1);
  if (original.solve() != OPTIMIZED_PIP_PROBLEM) {
    return false;
  }
  std::ostringstream out;
  original.ascii_dump(out);
  string record = out.str();
  const string field = "initial_context\n0 x 1";
  const auto position = record.find(field);
  if (position == string::npos) {
    return false;
  }
  // Both context records have zero rows. A solved problem still needs its
  // constant column, even when there are no parameter constraints.
  record.replace(position, field.size(), "initial_context\n0 x 0");
  std::istringstream in(record);
  PIP_Problem rejected;
  return !rejected.ascii_load(in);
}

/*!
  @verifies PPL-SPEC-001494
*/
bool
pip_snapshot_resumes_after_embedding_a_pending_parameter() {
  const Variable x(0), n(1);
  PIP_Problem original(1);
  original.add_constraint(x >= 2);
  if (original.solve() != OPTIMIZED_PIP_PROBLEM) {
    return false;
  }
  original.add_space_dimensions_and_embed(0, 1);

  PIP_Problem restored;
  if (!load_pip_roundtrip(original, restored)
      || restored.parameter_space_dimensions() != Variables_Set(n)) {
    return false;
  }
  const auto* tree = restored.optimizing_solution();
  const auto* leaf = tree != nullptr ? tree->as_solution() : nullptr;
  return leaf != nullptr
    && leaf->parametric_values(x).is_equal_to(Linear_Expression(2));
}

} // namespace

BEGIN_MAIN
  DO_TEST(cleared_problem_roundtrip_has_no_constraints);
  DO_TEST(trivial_solved_problem_roundtrip_has_no_constraints);
  DO_TEST(roundtrip_unsolved_inconsistent_constraints);
  DO_TEST(roundtrip_solved_single_lower_bound);
  DO_TEST(roundtrip_solved_inconsistent_constraints);
  DO_TEST(print_default_pip_problem);
  DO_TEST(solved_parameterized_problem_roundtrip_and_memory_queries);
  DO_TEST(artificial_parameter_roundtrip_preserves_ratio);
  DO_TEST(roundtrip_piecewise_solution_tree);
  DO_TEST(reject_malformed_artificial_parameter_tokens);
  DO_TEST(reject_malformed_solution_tree_and_tableau_tokens);
  DO_TEST(propagate_solution_constraint_load_rejection);
  DO_TEST(solution_expression_memory_is_accounted);
  DO_TEST(parameter_index_storage_is_accounted);
  DO_TEST(solution_tree_memory_includes_owned_nodes);
  DO_TEST(artificial_parameter_constructor_normalizes_ratio);
  DO_TEST(artificial_parameter_load_preserves_valid_reducible_ratio);
  DO_TEST(pending_parametric_ceiling_roundtrip);
  DO_TEST(materialized_two_ceilings_roundtrip);
  DO_TEST(parametric_difference_decision_roundtrip);
  DO_TEST(parametric_parity_bottom_roundtrip);
  DO_TEST(pending_parametric_cut_roundtrip);
  DO_TEST(renumbered_artificial_parameter_roundtrip);
  DO_TEST(pip_problem_header_tag_rejections);
  DO_TEST(pip_problem_numeric_field_rejections);
  DO_TEST(pip_problem_enum_and_kind_rejections);
  DO_TEST(pip_input_constraint_marker_rejections);
  DO_TEST(pip_diagnostics_include_literal_rows_and_parameter_identities);
  DO_TEST(pip_diagnostics_follow_pending_input_constraint_admission);
  DO_TEST(pip_diagnostics_preserve_the_input_model_after_optimization);
  DO_TEST(pip_diagnostics_owned_copy_swap_and_machine_roundtrip_histories);
  DO_TEST(pip_ceiling_solution_queries_owned_artificial_parameter_memory);
  DO_TEST(pip_owned_rounding_copies_outlive_donors_and_pending_cut_mutation);
  DO_TEST(pip_piecewise_difference_tree_memory_preserves_both_parameter_regions);
  DO_TEST(pip_parity_bottom_regions_and_owned_floor_terms_survive_memory_queries);
  DO_TEST(pip_incomplete_fresh_zero_dimensional_dump_prefixes_are_rejected);
  DO_TEST(pip_incomplete_constant_solution_dump_prefixes_are_rejected);
  DO_TEST(pip_incomplete_ceiling_solution_dump_prefixes_are_rejected);
  DO_TEST(pip_incomplete_piecewise_decision_dump_prefixes_are_rejected);
  DO_TEST(interrupted_negative_ceiling_rows_roundtrip_before_resumption);
  DO_TEST(interrupted_mixed_parameter_rows_roundtrip_before_branching);
  DO_TEST(interrupted_equality_rows_retain_integral_parity_regions);
  DO_TEST(interrupted_two_variable_ceilings_retain_both_optima);
  DO_TEST(interrupted_pending_cut_retains_a_materialized_rounding_tree);
  DO_TEST(interrupted_mixed_tree_owned_copy_outlives_the_original);
  DO_TEST(unknown_sign_cache_roundtrip_resumes_single_ceiling);
  DO_TEST(unknown_sign_cache_roundtrip_resumes_mixed_difference);
  DO_TEST(unknown_sign_cache_roundtrip_resumes_equality_parity);
  DO_TEST(unknown_sign_cache_roundtrip_resumes_independent_ceilings);
  DO_TEST(unknown_sign_cache_roundtrip_preserves_pending_lower_cut);
  DO_TEST(unknown_sign_cache_owned_copy_survives_donor_destruction);
  DO_TEST(reject_nested_false_decision_with_corrupt_base_marker);
  DO_TEST(reject_truncation_inside_nested_false_decision_base);
  DO_TEST(pip_constraint_count_rejects_an_unexpected_closing_token);
  DO_TEST(pip_solved_snapshot_requires_a_context_constant_column);
  DO_TEST(pip_snapshot_resumes_after_embedding_a_pending_parameter);
END_MAIN
