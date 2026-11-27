/* Test MIP_Problem::ascii_dump() and MIP_Problem::ascii_load().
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

#include "files.hh"
#include <string>
#include <fstream>
#include <sstream>
#include <initializer_list>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_solved_continuous_problem() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A - B >= 2);
  cs.insert(B >= 0);

  Linear_Expression cost(A + 2*B);
  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  mip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = mip2.ascii_load(f);
  close(f);
  return ok;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
reject_corrupted_mip_space_dimension_header() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(10*A - B >= 11);
  cs.insert(B >= 0);

  Linear_Expression cost(17*A + 2*B);

  MIP_Problem mip1(cs.space_dimension(), cs, cost, MINIMIZATION);
  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  f.seekp(0);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = !mip2.ascii_load(f);
  close(f);
  return ok;
}

/*! @verifies PPL-SPEC-001481 */
bool
reject_corrupted_optimization_mode() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(1);

  Constraint_System cs;
  cs.insert(15*A - C >= 11);
  cs.insert(B >= 0);
  cs.insert(C <= 11);

  Linear_Expression cost(17*A + 2*B -2*C);
  MIP_Problem mip1(cs.space_dimension(), cs, cost, MINIMIZATION);
  mip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "opt_mode");
  f.seekp(0, ios_base::cur);
  f << " Q";
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = !mip2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_solved_infeasible_problem() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A >= 10);
  cs.insert(A <= 5);
  cs.insert(C <= 11);

  Linear_Expression cost(A + 2*B + 3*C);

  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  mip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = mip2.ascii_load(f);
  close(f);
  return ok;
}

/*! @verifies PPL-SPEC-001481 */
bool
reject_corrupted_tableau_basis() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A >= 123);
  cs.insert(A + 2*B + 11*C <= 5434);
  cs.insert(C <= 11);

  Linear_Expression cost(A - 11*B);

  MIP_Problem mip1(cs.space_dimension(), cs, cost, MINIMIZATION);
  mip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);
  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "base(");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = !mip2.ascii_load(f);
  close(f);
  return ok;
}

// Unfeasible problem, not solved.
/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_unsolved_infeasible_problem() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A - B >= 2);
  cs.insert(C >= 10);
  cs.insert(B >= 10);
  cs.insert(B + C <= 15);

  Linear_Expression cost(A + 2*B);
  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = mip2.ascii_load(f) && mip1.solve() == mip2.solve();
  close(f);
  return ok;
}

// Unbounded problem, not solved.
/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_unsolved_unbounded_problem() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;

  cs.insert(A >= 2);
  cs.insert(C >= 10);
  cs.insert(B + A <= 15);

  Linear_Expression cost(1*C);

  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  MIP_Problem mip2;
  open(f, my_file, ios_base::in);
  bool ok = mip2.ascii_load(f) && mip1.solve() == mip2.solve();
  close(f);
  return ok;
}

// Problem with optimum, not solved.
/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_unsolved_bounded_optimum() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A + B >= 2);
  cs.insert(C >= 10);
  cs.insert(B + C <= 15);
  cs.insert(A <= 30);
  cs.insert(B <= 50);

  Linear_Expression cost(1*C + 2*B);

  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = mip2.ascii_load(f) &&
    mip1.optimizing_point() == mip2.optimizing_point();
  close(f);
  return ok;
}

// Unfeasible problem, solved.
/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_cached_infeasible_result() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A - B >= 2);
  cs.insert(C >= 10);
  cs.insert(B >= 10);
  cs.insert(B + C <= 15);

  Linear_Expression cost(A + 2*B);
  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  mip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = mip2.ascii_load(f) && mip1.solve() == mip2.solve();
  close(f);
  return ok;
}

// Unbounded problem, solved.
/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_cached_unbounded_result() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;

  cs.insert(A >= 2);
  cs.insert(C >= 10);
  cs.insert(B + A <= 15);

  Linear_Expression cost(1*C);
  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  mip1.solve();

  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  MIP_Problem mip2;
  open(f, my_file, ios_base::in);
  bool ok = mip2.ascii_load(f) && mip1.solve() == mip2.solve();
  close(f);
  return ok;
}

// Problem with optimum, solved.
/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_cached_optimizing_point() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A + B >= 2);
  cs.insert(C >= 10);
  cs.insert(B + C <= 15);
  cs.insert(A <= 30);
  cs.insert(B <= 50);

  Linear_Expression cost(1*C);
  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  mip1.solve();
  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = mip2.ascii_load(f) &&
    mip1.optimizing_point() == mip2.optimizing_point();
  close(f);
  return ok;
}

// Problem with optimum and integer variables, solved.
/*!
  @verifies PPL-SPEC-001481
*/
bool
roundtrip_solved_mixed_integer_optimum() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A + B >= 2);
  cs.insert(C >= 10);
  cs.insert(B + C <= 15);
  cs.insert(A <= 20);
  cs.insert(B <= 40);

  Linear_Expression cost(1*C);
  MIP_Problem mip1(cs.space_dimension(), cs, cost, MAXIMIZATION);
  mip1.add_to_integer_space_dimensions(Variables_Set(A,C));
  mip1.solve();
  fstream f;
  open(f, my_file, ios_base::out);
  mip1.ascii_dump(f);
  close(f);
  open(f, my_file, ios_base::in);
  MIP_Problem mip2;
  bool ok = mip2.ascii_load(f) &&
    mip1.optimizing_point() == mip2.optimizing_point();
  close(f);
  return ok;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
pricing_roundtrip(MIP_Problem::Control_Parameter_Value pricing,
                  bool solved) {
  const Variable A(0);
  const Variable B(1);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(2*A + B <= 5);
  cs.insert(A + 2*B <= 4);

  MIP_Problem original(2, cs.begin(), cs.end(), 3*A + 2*B, MAXIMIZATION);
  original.set_control_parameter(pricing);
  if (!original.OK()
      || (solved && original.solve() != OPTIMIZED_MIP_PROBLEM))
    return false;

  std::stringstream saved;
  original.ascii_dump(saved);
  MIP_Problem restored;
  if (restored.get_control_parameter(MIP_Problem::PRICING)
      != MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT
      || !restored.ascii_load(saved)
      || !restored.OK()
      || restored.get_control_parameter(MIP_Problem::PRICING) != pricing
      || restored.space_dimension() != 2
      || restored.optimization_mode() != MAXIMIZATION
      || restored.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  // Independently of the saved solver state, the bound
  // 3*(3*A + 2*B) = 4*(2*A + B) + (A + 2*B) <= 24
  // has positive multipliers. Its unique attaining point is (2, 1).
  const Generator& optimum = restored.optimizing_point();
  Coefficient num;
  Coefficient den;
  restored.optimal_value(num, den);
  if (!restored.OK() || !optimum.OK() || !optimum.is_point()
      || optimum.space_dimension() != 2 || optimum.divisor() != 1
      || optimum.coefficient(A) != 2 || optimum.coefficient(B) != 1
      || den <= 0 || num != 8*den)
    return false;
  restored.evaluate_objective_function(optimum, num, den);
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "Restored pricing optimum = " << optimum
       << "; value = " << num << "/" << den << endl;
  return den > 0 && num == 8*den
    && restored.get_control_parameter(MIP_Problem::PRICING) == pricing;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
exact_pricing_pending_roundtrip() {
  return pricing_roundtrip(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT, false);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
exact_pricing_solved_roundtrip() {
  return pricing_roundtrip(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT, true);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
textbook_pricing_pending_roundtrip() {
  return pricing_roundtrip(MIP_Problem::PRICING_TEXTBOOK, false);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
textbook_pricing_solved_roundtrip() {
  return pricing_roundtrip(MIP_Problem::PRICING_TEXTBOOK, true);
}

// Check the loaded model against exact mathematical answers, including states
// whose cached feasible point predates a constraint or integrality change.
/*!
  @verifies PPL-SPEC-001481
*/
bool
load_mip_roundtrip(const MIP_Problem& original, MIP_Problem& restored) {
  std::ostringstream out;
  original.ascii_dump(out);
  std::istringstream in(out.str());
  return original.OK() && restored.ascii_load(in) && restored.OK()
    && restored.space_dimension() == original.space_dimension()
    && restored.optimization_mode() == original.optimization_mode()
    && restored.integer_space_dimensions()
       == original.integer_space_dimensions();
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
loaded_mip_optimum(MIP_Problem& restored, const Generator& expected,
                   int numerator, int denominator = 1) {
  if (restored.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  Coefficient n;
  Coefficient d;
  restored.optimal_value(n, d);
  if (d <= 0 || denominator*n != numerator*d)
    return false;
  const Generator& point = restored.optimizing_point();
  if (!point.OK() || point != expected)
    return false;
  restored.evaluate_objective_function(point, n, d);
  return restored.OK() && d > 0 && denominator*n == numerator*d;
}

/*!
  @verifies PPL-SPEC-001481
*/
MIP_Problem
serialized_mixed_model() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 2);
  cs.insert(B >= 0);
  cs.insert(3*A + 2*B <= 7);
  MIP_Problem problem(2, cs.begin(), cs.end(), 3*A + B, MAXIMIZATION);
  problem.add_to_integer_space_dimensions(Variables_Set(A));
  return problem;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mixed_integer_fractional_optimum_roundtrip() {
  const Variable A(0), B(1);
  // For A=0,1,2 the largest objective is 7/2,5,13/2 respectively.
  // The unique optimum is (2,1/2), independently of serialized tableaux.
  for (const bool solved : {false, true}) {
    MIP_Problem original = serialized_mixed_model();
    if (solved && original.solve() != OPTIMIZED_MIP_PROBLEM)
      return false;
    MIP_Problem restored;
    if (!load_mip_roundtrip(original, restored)
        || !loaded_mip_optimum(restored, point(4*A + B, 2), 13, 2))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
pending_cut_after_mixed_optimum_roundtrip() {
  const Variable A(0), B(1);
  MIP_Problem original = serialized_mixed_model();
  if (original.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  original.add_constraint(B <= 0);
  MIP_Problem restored;
  // B is now zero.  A=2 uniquely attains objective 6.
  return load_mip_roundtrip(original, restored)
    && loaded_mip_optimum(restored, point(2*A + 0*B), 6);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
pending_integrality_and_objective_roundtrip() {
  const Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(2*A <= 3);
  MIP_Problem original(1, cs.begin(), cs.end(), A, MAXIMIZATION);
  if (original.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  original.add_to_integer_space_dimensions(Variables_Set(A));
  original.set_objective_function(A + 1);
  MIP_Problem restored;
  // The old real optimum 3/2 is no longer integral; the new answer is 1.
  return load_mip_roundtrip(original, restored)
    && loaded_mip_optimum(restored, point(A), 2);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
pending_dimension_and_integer_cut_roundtrip() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 2);
  MIP_Problem original(1, cs.begin(), cs.end(), A, MAXIMIZATION);
  if (original.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  original.add_space_dimensions_and_embed(1);
  original.add_constraint(B >= 0);
  original.add_constraint(2*B <= 3);
  original.add_to_integer_space_dimensions(Variables_Set(B));
  original.set_objective_function(A + 3*B);
  MIP_Problem restored;
  // The independent product [0,2] x {0,1} has unique optimum (2,1).
  return load_mip_roundtrip(original, restored)
    && loaded_mip_optimum(restored, point(2*A + B), 5);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
integer_parity_infeasibility_roundtrip() {
  const Variable A(0), B(1);
  for (const bool solved : {false, true}) {
    Constraint_System cs;
    cs.insert(2*A == 1);
    cs.insert(B >= 0);
    MIP_Problem original(2, cs.begin(), cs.end(), B, MAXIMIZATION);
    original.add_to_integer_space_dimensions(Variables_Set(A));
    if (solved && original.solve() != UNFEASIBLE_MIP_PROBLEM)
      return false;
    MIP_Problem restored;
    if (!load_mip_roundtrip(original, restored)
        || restored.solve() != UNFEASIBLE_MIP_PROBLEM || !restored.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
integer_unbounded_ray_roundtrip() {
  const Variable A(0), B(1);
  for (const int sign : {-1, 1}) {
    for (const bool minimize : {false, true}) {
      Constraint_System cs;
      cs.insert(2*sign*A >= 1);
      cs.insert(2*sign*A <= 3);
      cs.insert(B >= 0);
      Linear_Expression objective(B);
      if (minimize)
        objective = -objective;
      MIP_Problem original(2, cs.begin(), cs.end(), objective,
                           minimize ? MINIMIZATION : MAXIMIZATION);
      original.add_to_integer_space_dimensions(Variables_Set(A));
      if (original.solve() != UNBOUNDED_MIP_PROBLEM)
        return false;
      MIP_Problem restored;
      if (!load_mip_roundtrip(original, restored)
          || restored.solve() != UNBOUNDED_MIP_PROBLEM)
        return false;
      // Integer A is sign.  The feasible upward B ray is independent.
      // No optimizing point or optimal value is requested when unbounded.
      const Generator& witness = restored.feasible_point();
      if (!witness.OK() || !witness.is_point()
          || witness.space_dimension() != 2 || witness.divisor() <= 0
          || witness.coefficient(A) != sign*witness.divisor()
          || witness.coefficient(B) < 0 || !restored.OK())
        return false;
    }
  }
  return true;
}

// Each rejection owns a fresh destination.  The load contract does not
// promise a valid or unchanged destination after failure; it is not inspected.
/*!
  @verifies PPL-SPEC-001481
*/
bool
reject_mip_token(const string& valid, const char* token,
                 bool following_value = false) {
  string::size_type pos = valid.find(token);
  if (pos == string::npos)
    return false;
  string::size_type length = string(token).size();
  if (following_value) {
    pos = valid.find_first_not_of(" \t\r\n", pos + length);
    if (pos == string::npos)
      return false;
    const string::size_type end = valid.find_first_of(" \t\r\n", pos);
    length = (end == string::npos ? valid.size() : end) - pos;
  }
  std::istringstream truncated(valid.substr(0, pos));
  MIP_Problem missing;
  if (missing.ascii_load(truncated))
    return false;
  string malformed(valid);
  malformed.replace(pos, length, "unexpected_token");
  std::istringstream in(malformed);
  MIP_Problem rejected;
  return !rejected.ascii_load(in);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mixed_serialization_control(string& valid) {
  const Variable A(0), B(1);
  MIP_Problem original = serialized_mixed_model();
  if (original.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  std::ostringstream out;
  original.ascii_dump(out);
  valid = out.str();
  MIP_Problem restored;
  return load_mip_roundtrip(original, restored)
    && loaded_mip_optimum(restored, point(4*A + B, 2), 13, 2);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_header_tag_rejections() {
  string valid;
  if (!mixed_serialization_control(valid))
    return false;
  const char* const tokens[] = {
    "external_space_dim:", "internal_space_dim:", "input_cs(",
    "inherited_constraints:", "first_pending_constraint:",
    "input_obj_function", "opt_mode", "initialized:", "pricing:",
    "status:", "tableau"
  };
  bool ok = true;
  for (const char* token : tokens)
    ok &= reject_mip_token(valid, token);
  return ok;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_numeric_field_rejections() {
  string valid;
  if (!mixed_serialization_control(valid))
    return false;
  const char* const fields[] = {
    "external_space_dim:", "internal_space_dim:", "input_cs(",
    "inherited_constraints:", "first_pending_constraint:",
    "working_cost(", "base(", "mapping("
  };
  bool ok = true;
  for (const char* field : fields)
    ok &= reject_mip_token(valid, field, true);
  return ok;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_state_enum_rejections() {
  string valid;
  if (!mixed_serialization_control(valid))
    return false;
  const char* const fields[] = {"opt_mode", "initialized:",
                                "pricing:", "status:"};
  bool ok = true;
  for (const char* field : fields)
    ok &= reject_mip_token(valid, field, true);
  return ok;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_working_state_tag_rejections() {
  string valid;
  if (!mixed_serialization_control(valid))
    return false;
  const char* const tokens[] = {"working_cost(", "base(", "last_generator",
                                "mapping(", "integer_variables", "->"};
  bool ok = true;
  for (const char* token : tokens)
    ok &= reject_mip_token(valid, token);
  return ok;
}


// A shorter token prefix models a genuinely interrupted dump, not invented
// bookkeeping. Failed destinations are only destroyed, never inspected.
/*!
  @verifies PPL-SPEC-001481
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

/*!
  \brief Check mip orthant negative minimum and positive maximum are
  unbounded.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001476
*/
bool mip_orthant_negative_minimum_and_positive_maximum_are_unbounded() {
  const Variable A(0);
  Constraint_System nonnegative; nonnegative.insert(A >= 0);
  for (const auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                             MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                             MIP_Problem::PRICING_TEXTBOOK}) {
    for (bool minimize : {false, true}) {
      const Linear_Expression objective = minimize ? -A : Linear_Expression(A);
      MIP_Problem problem(1, nonnegative.begin(), nonnegative.end(), objective,
                           minimize ? MINIMIZATION : MAXIMIZATION);
      problem.set_control_parameter(pricing);
      if (problem.solve() != UNBOUNDED_MIP_PROBLEM) return false;
      const Generator& feasible = problem.feasible_point();
      if (!feasible.OK() || !feasible.is_point() || feasible.space_dimension() != 1
          || feasible.divisor() <= 0 || feasible.coefficient(A) < 0
          || !problem.OK()) return false;
    }
  }
  return true;
}
/*!
  \brief Check mip orthant opposite objective directions attain literal zero.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001476
*/
bool mip_orthant_opposite_objective_directions_attain_literal_zero() {
  const Variable A(0);
  Constraint_System nonnegative; nonnegative.insert(A >= 0);
  for (const auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                             MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                             MIP_Problem::PRICING_TEXTBOOK}) {
    for (bool minimize : {false, true}) {
      const Linear_Expression objective = minimize ? Linear_Expression(A) : -A;
      MIP_Problem problem(1, nonnegative.begin(), nonnegative.end(), objective,
                           minimize ? MINIMIZATION : MAXIMIZATION);
      problem.set_control_parameter(pricing);
      if (!loaded_mip_optimum(problem, point(0*A), 0)) return false;
    }
  }
  return true;
}
/*! \brief Builds the interval \f$1/2 \le A \le 5/2\f$. */
/*!
  @verifies PPL-SPEC-001481
*/
MIP_Problem literal_phase_one_feasible_model() {
  const Variable A(0);
  Constraint_System rows; rows.insert(2*A >= 1); rows.insert(2*A <= 5);
  return MIP_Problem(1, rows.begin(), rows.end(), A, MINIMIZATION);
}
/*!
  @verifies PPL-SPEC-001481
*/
bool authentic_phase_one_snapshot(const MIP_Problem& original,
                                  MIP_Problem& restored) {
  std::ostringstream dump; original.ascii_dump(dump);
  if (dump.str().find("\nstatus: SATISFIABLE\n") == std::string::npos)
    return false;
  std::istringstream input(dump.str() + " phase_one_boundary_sentinel");
  std::string sentinel, extra;
  return restored.ascii_load(input) && restored.OK()
    && (input >> sentinel) && sentinel == "phase_one_boundary_sentinel"
    && !(input >> extra);
}
/*! @verifies PPL-SPEC-001481 */
bool mip_authentic_phase_one_satisfiable_state_roundtrips_before_optimization() {
  const Variable A(0);
  for (const auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                             MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                             MIP_Problem::PRICING_TEXTBOOK}) {
    auto original = literal_phase_one_feasible_model();
    original.set_control_parameter(pricing);
    if (!original.is_satisfiable() || !original.OK()) return false;
    const Generator& feasible = original.feasible_point();
    if (feasible.divisor() <= 0 || 2*feasible.coefficient(A) < feasible.divisor()
        || 2*feasible.coefficient(A) > 5*feasible.divisor()) return false;
    MIP_Problem restored;
    if (!authentic_phase_one_snapshot(original, restored)
        || !loaded_mip_optimum(restored, point(A, 2), 1, 2)
        || !loaded_mip_optimum(original, point(A, 2), 1, 2)) return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001481 */
bool mip_satisfiable_snapshot_copies_keep_independent_pending_cut_histories() {
  const Variable A(0);
  auto original = literal_phase_one_feasible_model();
  if (!original.is_satisfiable()) return false;
  MIP_Problem restored;
  if (!authentic_phase_one_snapshot(original, restored)) return false;
  const MIP_Problem saved(restored);
  restored.add_constraint(2*A >= 3);
  MIP_Problem pending_copy(restored), independent(saved);
  return loaded_mip_optimum(restored, point(3*A, 2), 3, 2)
    && loaded_mip_optimum(pending_copy, point(3*A, 2), 3, 2)
    && loaded_mip_optimum(independent, point(A, 2), 1, 2)
    && loaded_mip_optimum(original, point(A, 2), 1, 2);
}
/*!
  @verifies PPL-SPEC-001481
*/
bool mip_incomplete_fresh_zero_dimensional_dump_prefixes_are_rejected() {
  const MIP_Problem fresh;
  return every_incomplete_solver_dump_prefix(fresh);
}
/*! @verifies PPL-SPEC-001481 */
bool mip_incomplete_phase_one_satisfiable_dump_prefixes_are_rejected() {
  auto source = literal_phase_one_feasible_model();
  if (!source.is_satisfiable()) return false;
  MIP_Problem restored;
  return authentic_phase_one_snapshot(source, restored)
    && every_incomplete_solver_dump_prefix(source);
}
/*!
  @verifies PPL-SPEC-001481
*/
bool mip_incomplete_optimized_integer_dump_prefixes_are_rejected() {
  const Variable A(0);
  Constraint_System rows; rows.insert(A >= 0); rows.insert(2*A <= 5);
  MIP_Problem source(1, rows.begin(), rows.end(), A, MAXIMIZATION);
  source.add_to_integer_space_dimensions(Variables_Set(A));
  return loaded_mip_optimum(source, point(2*A), 2)
    && every_incomplete_solver_dump_prefix(source);
}
/*!
  @verifies PPL-SPEC-001481
*/
bool mip_incomplete_unbounded_dump_prefixes_are_rejected() {
  const Variable A(0);
  Constraint_System rows; rows.insert(A >= 0);
  MIP_Problem source(1, rows.begin(), rows.end(), -A, MINIMIZATION);
  return source.solve() == UNBOUNDED_MIP_PROBLEM
    && every_incomplete_solver_dump_prefix(source);
}

// A closing token follows a valid numeric count. Corrupting only that
// delimiter exercises a different contract from corrupting the count.
// Each failed destination is destroyed without inspecting its partial state.
/*!
  @verifies PPL-SPEC-001481
*/
bool
reject_mip_delimiter_at(const string& valid, string::size_type position,
                        const char* expected) {
  const string token(expected);
  if (position == string::npos || valid.compare(position, token.size(), token)) {
    return false;
  }
  std::istringstream missing_input(valid.substr(0, position));
  MIP_Problem missing;
  if (missing.ascii_load(missing_input)) {
    return false;
  }
  string changed(valid);
  changed.replace(position, token.size(), "UNEXPECTED_DELIMITER");
  std::istringstream changed_input(changed);
  MIP_Problem rejected;
  return !rejected.ascii_load(changed_input);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_counted_sections_reject_wrong_closing_tokens() {
  string valid;
  if (!mixed_serialization_control(valid)) {
    return false;
  }
  for (const char* section : {"input_cs(", "working_cost(",
                              "base(", "mapping("}) {
    const string::size_type start = valid.find(section);
    const string::size_type closer = valid.find(')', start);
    if (start == string::npos
        || !reject_mip_delimiter_at(valid, closer, ")")) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_mapping_rows_reject_each_wrong_second_arrow() {
  string valid;
  if (!mixed_serialization_control(valid)) {
    return false;
  }
  const string::size_type start = valid.find("mapping(");
  const string::size_type end = valid.find("integer_variables", start);
  if (start == string::npos || end == string::npos) {
    return false;
  }
  unsigned rows = 0;
  string::size_type position = start;
  while (true) {
    const string::size_type first = valid.find("->", position);
    if (first == string::npos || first >= end) {
      break;
    }
    const string::size_type second = valid.find("->", first + 2);
    if (second == string::npos || second >= end
        || !reject_mip_delimiter_at(valid, second, "->")) {
      return false;
    }
    position = second + 2;
    ++rows;
  }
  return rows != 0;
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_solved_snapshot_rejects_an_unprocessed_constraint() {
  const Variable x(0);
  MIP_Problem original(1);
  original.add_constraint(x <= 3);
  original.set_objective_function(x);
  if (original.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  std::ostringstream out;
  original.ascii_dump(out);
  string record = out.str();
  const string field = "first_pending_constraint: 1";
  const auto position = record.find(field);
  if (position == string::npos) {
    return false;
  }
  // The cached optimum is mathematically valid, but a solved state cannot
  // omit its only constraint from the processed prefix.
  record.replace(position, field.size(), "first_pending_constraint: 0");
  std::istringstream in(record);
  MIP_Problem rejected;
  return !rejected.ascii_load(in);
}

/*!
  @verifies PPL-SPEC-001481
*/
bool
mip_constraint_count_rejects_a_negative_sign() {
  const MIP_Problem original;
  std::ostringstream out;
  original.ascii_dump(out);
  string record = out.str();
  const string field = "input_cs( 0 )";
  const auto position = record.find(field);
  if (position == string::npos) {
    return false;
  }
  record.replace(position, field.size(), "input_cs( -0 )");
  std::istringstream in(record);
  MIP_Problem rejected;
  return !rejected.ascii_load(in);
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_solved_continuous_problem);
  DO_TEST(reject_corrupted_mip_space_dimension_header);
#if !defined(PPL_NATIVE_INTEGERS) || PPL_COEFFICIENT_BITS > 8
  DO_TEST_F8(reject_corrupted_optimization_mode);
#endif
  DO_TEST(roundtrip_solved_infeasible_problem);
#if !defined(PPL_NATIVE_INTEGERS) || PPL_COEFFICIENT_BITS > 16
  DO_TEST_F16(reject_corrupted_tableau_basis);
#endif
  DO_TEST(roundtrip_unsolved_infeasible_problem);
  DO_TEST(roundtrip_unsolved_unbounded_problem);
  DO_TEST(roundtrip_unsolved_bounded_optimum);
  DO_TEST(roundtrip_cached_infeasible_result);
  DO_TEST(roundtrip_cached_unbounded_result);
  DO_TEST(roundtrip_cached_optimizing_point);
  DO_TEST(roundtrip_solved_mixed_integer_optimum);
  DO_TEST(exact_pricing_pending_roundtrip);
  DO_TEST(exact_pricing_solved_roundtrip);
  DO_TEST(textbook_pricing_pending_roundtrip);
  DO_TEST(textbook_pricing_solved_roundtrip);
  DO_TEST(mixed_integer_fractional_optimum_roundtrip);
  DO_TEST(pending_cut_after_mixed_optimum_roundtrip);
  DO_TEST(pending_integrality_and_objective_roundtrip);
  DO_TEST(pending_dimension_and_integer_cut_roundtrip);
  DO_TEST(integer_parity_infeasibility_roundtrip);
  DO_TEST(integer_unbounded_ray_roundtrip);
  DO_TEST(mip_header_tag_rejections);
  DO_TEST(mip_numeric_field_rejections);
  DO_TEST(mip_state_enum_rejections);
  DO_TEST(mip_working_state_tag_rejections);
  DO_TEST(mip_orthant_negative_minimum_and_positive_maximum_are_unbounded);
  DO_TEST(mip_orthant_opposite_objective_directions_attain_literal_zero);
  DO_TEST(mip_authentic_phase_one_satisfiable_state_roundtrips_before_optimization);
  DO_TEST(mip_satisfiable_snapshot_copies_keep_independent_pending_cut_histories);
  DO_TEST(mip_incomplete_fresh_zero_dimensional_dump_prefixes_are_rejected);
  DO_TEST(mip_incomplete_phase_one_satisfiable_dump_prefixes_are_rejected);
  DO_TEST(mip_incomplete_optimized_integer_dump_prefixes_are_rejected);
  DO_TEST(mip_incomplete_unbounded_dump_prefixes_are_rejected);
  DO_TEST(mip_solved_snapshot_rejects_an_unprocessed_constraint);
  DO_TEST(mip_constraint_count_rejects_a_negative_sign);
  DO_TEST(mip_counted_sections_reject_wrong_closing_tokens);
  DO_TEST(mip_mapping_rows_reject_each_wrong_second_arrow);
END_MAIN
