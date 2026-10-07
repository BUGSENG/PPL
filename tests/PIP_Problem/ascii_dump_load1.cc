/* Test PIP_Problem::ascii_dump() and PIP_Problem::ascii_load().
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

#include "files.hh"
#include <string>
#include <fstream>
#include <climits>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

bool
test01() {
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

bool
test02() {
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

bool
test03() {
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

bool
test04() {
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

bool
test05() {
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

bool
test06() {
  PIP_Problem pip1;
  using namespace IO_Operators;
  nout << pip1 << endl;
  return true;
}

bool
test07() {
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

bool
test08() {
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

bool
test09() {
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

bool
test10() {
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

bool
test11() {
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

bool
test12() {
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

bool
test13() {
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

bool
test14() {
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

bool
test15() {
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

bool
test16() {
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

bool
test17() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST_F8(test09);
  DO_TEST(test10);
  DO_TEST_F8(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(test17);
END_MAIN
