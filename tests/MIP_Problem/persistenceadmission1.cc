/* Test solver value, persistence and ranking contracts.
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
#include <sstream>
#include <string>
#include <vector>

namespace {
template <class T>
std::string
dump(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}
std::string
replace_token(std::string text, const std::string& key,
              const std::string& value, unsigned skip = 0) {
  std::size_t at = text.find(key);
  if (at == std::string::npos)
    throw std::logic_error("Missing serialized test field.");
  at += key.size();
  do {
    at = text.find_first_not_of(" \t\n\r", at);
    const auto end = text.find_first_of(" \t\n\r", at);
    if (skip-- == 0) {
      text.replace(at, end - at, value);
      return text;
    }
    at = end;
  } while (true);
}
MIP_Problem
problem(unsigned state) {
  const Variable x(0), y(1);
  MIP_Problem value(2);
  value.add_constraint(x >= 0);
  value.add_constraint(y == 1);
  value.set_objective_function(3 * x + y + 2);
  value.add_to_integer_space_dimensions(Variables_Set(x));
  value.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
  if (state == 0)
    return value;
  if (state == 1) {
    value.add_constraint(x <= 4);
    value.is_satisfiable();
  } else if (state == 2) {
    value.add_constraint(x <= 4);
    value.solve();
  } else if (state == 3) {
    value.add_constraint(x <= (-1));
    value.solve();
  } else if (state == 4)
    value.solve();
  else {
    value.add_constraint(x <= 4);
    value.solve();
    value.add_constraint(x <= 2);
  }
  return value;
}
bool
same_answer(MIP_Problem& value, MIP_Problem& expected) {
  const auto result = value.solve();
  if (result != expected.solve() || !value.OK())
    return false;
  if (result == OPTIMIZED_MIP_PROBLEM) {
    Coefficient a, b, c, d;
    value.optimal_value(a, b);
    expected.optimal_value(c, d);
    if (a * d != b * c ||
        value.optimizing_point() != expected.optimizing_point())
      return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001470
    @verifies PPL-SPEC-001481
    @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
*/
bool
populated_destinations_replace_all_solver_states() {
  for (unsigned state = 0; state != 6; ++state) {
    MIP_Problem original = problem(state), expected(original);
    for (unsigned old_state = 0; old_state != 6; ++old_state) {
      MIP_Problem restored = problem(old_state);
      std::istringstream input(dump(original) + " frame_end");
      std::string suffix;
      if (!restored.ascii_load(input) || !restored.OK() || !(input >> suffix) ||
          suffix != "frame_end" || dump(restored) != dump(original) ||
          !same_answer(restored, expected))
        return false;
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001481
    @verifies PPL-SPEC-001482
*/
bool
malformed_counts_dimensions_and_cached_states_are_rejected() {
  const std::string valid = dump(problem(2));
  const std::vector<std::pair<std::string, std::string>> fields = {
      {"external_space_dim:", "-1"},
      {"internal_space_dim:", "3"},
      {"input_cs(", "-1"},
      {"inherited_constraints:", "999"},
      {"inherited_constraints:", "-1"},
      {"first_pending_constraint:", "999"},
      {"working_cost(", "999"},
      {"base(", "-1"},
      {"mapping(", "-1"},
      {"initialized:", "NO"}};
  for (const auto& field : fields) {
    MIP_Problem rejected = problem(2);
    std::istringstream input(replace_token(valid, field.first, field.second));
    if (rejected.ascii_load(input))
      return false;
    // Failure may leave a partial destination; destruction must remain safe.
  }
  for (const auto& mutation : std::vector<std::pair<unsigned, std::string>>{
           {0, "999"}, {1, "999"}, {2, "999"}}) {
    MIP_Problem rejected;
    const unsigned skip = mutation.first == 0 ? 2 : mutation.first == 1 ? 4 : 6;
    std::istringstream input(
        replace_token(valid, "mapping(", mutation.second, skip));
    if (rejected.ascii_load(input))
      return false;
  }
  MIP_Problem rejected;
  std::istringstream bad_base(replace_token(valid, "base(", "999", 2));
  return !rejected.ascii_load(bad_base);
}
/*! @verifies PPL-SPEC-001470
    @verifies PPL-SPEC-001472
    @verifies PPL-SPEC-001474
    @verifies PPL-SPEC-001479
*/
bool
solved_copies_keep_processed_and_pending_constraint_histories() {
  const Variable x(0), y(1);
  for (bool pending : {false, true}) {
    MIP_Problem original = problem(2);
    if (pending)
      original.add_constraint(x <= 3);
    MIP_Problem copy(original), assigned;
    assigned = original;
    // Processed-prefix preservation is observable in the reloadable state.
    if (dump(copy) != dump(original) || dump(assigned) != dump(original))
      return false;
    copy.add_constraint(x <= 1);
    assigned.add_constraint(x <= 2);
    original.set_optimization_mode(MINIMIZATION);
    for (auto pair : {std::make_pair(&copy, 1), std::make_pair(&assigned, 2),
                      std::make_pair(&original, 0)}) {
      MIP_Problem fresh(2);
      fresh.add_constraint(x >= 0);
      fresh.add_constraint(x <= pair.second);
      fresh.add_constraint(y == 1);
      fresh.add_to_integer_space_dimensions(Variables_Set(x));
      fresh.set_objective_function(3 * x + y + 2);
      if (!same_answer(*pair.first, fresh))
        return false;
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001471 */
bool
descriptor_iterators_support_each_declared_operation() {
  const Variable x(0);
  MIP_Problem value(1);
  if (value.constraints_begin() != value.constraints_end())
    return false;
  value.add_constraint(x >= 0);
  value.add_constraint(x <= 4);
  value.add_constraint(x == 2);
  const auto begin = value.constraints_begin(), end = value.constraints_end();
  auto i = begin;
  if (end - begin != 3 || i++ != begin || i != begin + 1 || ++i != begin + 2 ||
      i-- != begin + 2 || --i != begin || (i += 3) != end ||
      (i -= 2) != begin + 1 || (end - 3) != begin ||
      &*begin != begin.operator->())
    return false;
  return *begin == Constraint(x >= 0) && *(begin + 1) == Constraint(x <= 4) &&
         *(begin + 2) == Constraint(x == 2);
}
/*! @verifies PPL-SPEC-001481 */
bool
initialized_mip_rejects_a_nonpoint_cached_generator() {
  const std::string valid = dump(problem(2));
  auto broken = valid;
  const auto first =
      broken.find("last_generator\n") + std::string("last_generator\n").size();
  const auto last = broken.find("mapping(", first);
  if (first == std::string::npos || last == std::string::npos)
    return false;
  broken.replace(first, last - first, dump(ray(Variable(0))) + "\n");
  MIP_Problem rejected;
  std::istringstream input(broken);
  return !rejected.ascii_load(input);
}

} // namespace
BEGIN_MAIN
DO_TEST(populated_destinations_replace_all_solver_states);
DO_TEST(malformed_counts_dimensions_and_cached_states_are_rejected);
DO_TEST(solved_copies_keep_processed_and_pending_constraint_histories);
DO_TEST(descriptor_iterators_support_each_declared_operation);
DO_TEST(initialized_mip_rejects_a_nonpoint_cached_generator);
END_MAIN
