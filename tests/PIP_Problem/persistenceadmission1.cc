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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <ranges>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

/* @verifies PPL-SPEC-001494 */
template <class T>
std::string
dump(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001491
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001495
  @verifies PPL-SPEC-001500
  @verifies PPL-SPEC-001501
  @verifies PPL-SPEC-001502
  @verifies PPL-SPEC-001505
*/
std::string
replace_token(std::string text, const std::string& key,
              const std::string& value, unsigned skip = 0) {
  auto at = text.find(key);
  if (at == std::string::npos) {
    throw std::logic_error("Missing serialized test field.");
  }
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

/* @verifies PPL-SPEC-001494 */
PIP_Problem
problem(unsigned state) {
  const Variable x(0), p(1);
  Constraint_System rows;
  rows.insert(3 * x >= p);
  rows.insert(p <= 6);
  PIP_Problem value(2, rows.begin(), rows.end(), Variables_Set(p));
  if (state == 0) {
    return value;
  }
  if (state == 2) {
    value.add_constraint(x <= (-1));
  }
  value.solve();
  if (state == 3) {
    value.add_constraint(p <= 3);
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001497
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
  @verifies PPL-SPEC-001502
  @verifies PPL-SPEC-001503
  @verifies PPL-SPEC-001505
*/
Coefficient
evaluate(const Linear_Expression& e, const std::vector<Coefficient>& values) {
  Coefficient result = e.inhomogeneous_term();
  for (auto i = e.begin(); i != e.end(); ++i) {
    result += *i * values.at(i.variable().id());
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001497
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
  @verifies PPL-SPEC-001502
  @verifies PPL-SPEC-001503
  @verifies PPL-SPEC-001505
*/
bool
answer(const PIP_Tree_Node* node, std::vector<Coefficient> values,
       Coefficient& x) {
  if (!node) {
    return false;
  }
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const Coefficient n = evaluate(parameter, values);
    const Coefficient d = parameter.denominator();
    if (d <= 0) {
      return false;
    }
    Coefficient q = n / d;
    if (n < 0 && n % d != 0) {
      --q;
    }
    values.push_back(q);
  }
  bool guard = true;
  for (const auto& c : node->constraints()) {
    const Coefficient n = evaluate(Linear_Expression(c.expression()), values);
    guard = guard && (c.is_equality()            ? n == 0
                      : c.is_strict_inequality() ? n > 0
                                                 : n >= 0);
  }
  if (const auto* d = node->as_decision()) {
    return answer(d->child_node(guard), values, x);
  }
  if (!guard || !node->as_solution()) {
    return false;
  }
  x = evaluate(node->as_solution()->parametric_values(Variable(0)), values);
  return true;
}

/*!
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool
literal_answers(PIP_Problem& value, unsigned state) {
  if (state == 2) {
    return value.solve() == UNFEASIBLE_PIP_PROBLEM && !value.solution();
  }
  if (value.solve() != OPTIMIZED_PIP_PROBLEM || !value.OK()) {
    return false;
  }
  for (int p = 0; p <= 6; ++p) {
    Coefficient x;
    if (state == 3 && p > 3) {
      continue;
    }
    if (!answer(value.solution(), {Coefficient(0), Coefficient(p)}, x) ||
        x != (p + 2) / 3) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001483
    @verifies PPL-SPEC-001485
    @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490
    @verifies PPL-SPEC-001494
    @verifies PPL-SPEC-001496
    @verifies PPL-SPEC-001503
*/
bool
populated_pip_reloads_replace_constraints_tree_and_pending_state() {
  for (unsigned state = 0; state != 4; ++state) {
    PIP_Problem original = problem(state);
    const std::string serialized = dump(original);
    for (unsigned old = 0; old != 4; ++old) {
      PIP_Problem restored = problem(old);
      std::istringstream input(serialized + " frame_end");
      std::string suffix;
      if (!restored.ascii_load(input) || !restored.OK() ||
          dump(restored) != serialized || !(input >> suffix) ||
          suffix != "frame_end" || !literal_answers(restored, state)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001494
    @verifies PPL-SPEC-001491
    @verifies PPL-SPEC-001495
*/
bool
pip_rejects_inconsistent_extents_controls_and_solution_status() {
  const std::string valid = dump(problem(1));
  for (const auto& f : std::vector<std::pair<std::string, std::string>>{
         {"external_space_dim:", "-1"},
         {"internal_space_dim:", "3"},
         {"input_cs(", "-1"},
         {"first_pending_constraint:", "999"},
         {"control_parameters", "PIVOT_ROW_STRATEGY_FIRST"},
         {"big_parameter_dimension:", "0"},
         {"current_solution:", "BOTTOM"},
         {"status:", "UNSATISFIABLE"}}) {
    PIP_Problem rejected = problem(1);
    std::istringstream input(replace_token(valid, f.first, f.second));
    if (rejected.ascii_load(input)) {
      return false;
    }
  }
  PIP_Problem rejected;
  std::istringstream input(
    replace_token(valid, "control_parameters", "CUTTING_STRATEGY_FIRST", 1));
  return !rejected.ascii_load(input);
}

/*! @verifies PPL-SPEC-001488 */
bool
empty_constraint_system_dimensions_are_checked() {
  PIP_Problem value(1);
  Constraint_System rows;
  rows.set_space_dimension(2);
  try {
    value.add_constraints(rows);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return value.space_dimension() == 1 &&
         value.constraints_begin() == value.constraints_end() && value.OK();
}

/*! @verifies PPL-SPEC-001497
    @verifies PPL-SPEC-001498
    @verifies PPL-SPEC-001499
    @verifies PPL-SPEC-001502
    @verifies PPL-SPEC-001503
    @verifies PPL-SPEC-001505
*/
bool
owned_tree_reload_replaces_artificial_parameters_and_retains_context() {
  PIP_Problem owner = problem(1);
  const PIP_Tree_Node* root = owner.solution();
  if (!root || root->art_parameter_count() == 0) {
    return false;
  }
  std::unique_ptr<PIP_Tree_Node> copy(root->clone());
  const std::string serialized = root->as_solution()
                                   ? dump(*root->as_solution())
                                   : dump(*root->as_decision());
  for (unsigned repetition = 0; repetition != 3; ++repetition) {
    std::istringstream in(serialized);
    const bool loaded =
      copy->as_solution()
        ? static_cast<PIP_Solution_Node*>(copy.get())->ascii_load(in)
        : static_cast<PIP_Decision_Node*>(copy.get())->ascii_load(in);
    if (!loaded || !copy->OK() ||
        copy->art_parameter_count() != root->art_parameter_count()) {
      return false;
    }
    for (int p = 0; p <= 6; ++p) {
      Coefficient x;
      if (!answer(copy.get(), {Coefficient(0), Coefficient(p)}, x) ||
          x != (p + 2) / 3) {
        return false;
      }
    }
    std::ostringstream printed;
    copy->print(printed);
    if (printed.str().empty() ||
        copy->total_memory_in_bytes() < copy->external_memory_in_bytes()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001502
    @verifies PPL-SPEC-001505
*/
bool
tree_load_rejects_invalid_mapping_and_tableau_metadata() {
  PIP_Problem owner = problem(1);
  const auto* leaf = owner.solution()->as_solution();
  if (!leaf) {
    return false;
  }
  const std::string valid = dump(*leaf);
  for (const auto& f : std::vector<std::pair<std::string, std::string>>{
         {"mapping", "999"},
         {"special_equality_row", "999"},
         {"big_dimension", "999"}}) {
    std::unique_ptr<PIP_Tree_Node> copy(leaf->clone());
    const unsigned skip = f.first == "mapping" ? 1 : 0;
    std::istringstream in(replace_token(valid, f.first, f.second, skip));
    if (static_cast<PIP_Solution_Node*>(copy.get())->ascii_load(in)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001500
    @verifies PPL-SPEC-001501
*/
bool
artificial_parameters_preserve_stored_factors_and_reject_nonpositive_denominators() {
  using AP = PIP_Tree_Node::Artificial_Parameter;
  const Variable p(1);
  const AP normalized(2 * p + 2, 4);
  if (normalized.denominator() != 2 || !normalized.is_equal_to(p + 1)) {
    return false;
  }
  for (const char* d : {"0", "-1"}) {
    AP rejected;
    std::istringstream in(replace_token(dump(normalized), "/", d));
    if (rejected.ascii_load(in)) {
      return false;
    }
  }
  const AP numerator(2 * p + 2, 1);
  AP loaded;
  std::istringstream in(replace_token(dump(numerator), "/", "4"));
  if (!loaded.ascii_load(in) || !loaded.OK() || loaded.denominator() != 4 ||
      !loaded.is_equal_to(2 * p + 2) || loaded == normalized) {
    return false;
  }
  AP copied(loaded), assigned;
  assigned = loaded;
  AP exchanged;
  swap(exchanged, assigned);
  return copied == loaded && exchanged == loaded && assigned != loaded &&
         loaded.total_memory_in_bytes() >= loaded.external_memory_in_bytes();
}

/*!
  @verifies PPL-SPEC-001502
  @verifies PPL-SPEC-001505
*/
std::vector<std::string>
vector_field(const std::string& text, const std::string& key) {
  const auto start = text.find(key);
  if (start == std::string::npos) {
    throw std::logic_error("Missing counted vector.");
  }
  std::istringstream input(text.substr(start + key.size()));
  unsigned count;
  input >> count;
  std::vector<std::string> values(count);
  for (auto& value : values) {
    input >> value;
  }
  return values;
}

/*!
  @verifies PPL-SPEC-001502
  @verifies PPL-SPEC-001505
*/
std::string
replace_vector(std::string text, const std::string& key,
               const std::vector<std::string>& values) {
  auto start = text.find(key);
  if (start == std::string::npos) {
    throw std::logic_error("Missing counted vector.");
  }
  start += key.size();
  auto end = text.find_first_not_of(" \t\n\r", start);
  const unsigned old_count = unsigned(std::stoul(text.substr(end)));
  for (unsigned i = 0; i <= old_count; ++i) {
    end = text.find_first_of(" \t\n\r", end);
    if (i != old_count) {
      end = text.find_first_not_of(" \t\n\r", end);
    }
  }
  std::string replacement = " " + std::to_string(values.size());
  for (const auto& value : values) {
    replacement += " " + value;
  }
  text.replace(start, end - start, replacement);
  return text;
}

/*! @verifies PPL-SPEC-001502
    @verifies PPL-SPEC-001505
*/
bool
leaf_vectors_are_checked_before_mapping_access() {
  PIP_Problem owner = problem(1);
  const auto* leaf = owner.solution()->as_solution();
  if (!leaf) {
    return false;
  }
  const std::string valid = dump(*leaf);
  const auto basis = vector_field(valid, "basis ");
  const auto mapping = vector_field(valid, "mapping ");
  const auto rows = vector_field(valid, "var_row ");
  const auto columns = vector_field(valid, "var_column ");
  if (basis.empty() || rows.empty() || columns.empty()) {
    return false;
  }
  std::vector<std::string> malformed;
  auto changed = basis;
  changed.pop_back();
  malformed.push_back(replace_vector(valid, "basis ", changed));
  changed = rows;
  changed.pop_back();
  malformed.push_back(replace_vector(valid, "var_row ", changed));
  auto moved = columns;
  moved.push_back(rows.back());
  malformed.push_back(replace_vector(
    replace_vector(valid, "var_row ", changed), "var_column ", moved));
  // Enlarge the row-side vectors together: only the tableau row count
  // disagrees.
  changed = rows;
  changed.push_back("0");
  auto extended_basis = basis, extended_mapping = mapping;
  extended_basis.push_back("false");
  extended_mapping.push_back("0");
  malformed.push_back(
    replace_vector(replace_vector(replace_vector(valid, "var_row ", changed),
                                  "basis ", extended_basis),
                   "mapping ", extended_mapping));
  for (unsigned i = 0; i < mapping.size(); ++i) {
    changed = mapping;
    changed[i] = "999";
    malformed.push_back(replace_vector(valid, "mapping ", changed));
  }
  for (const auto& key : {"var_row ", "var_column "}) {
    changed = vector_field(valid, key);
    changed[0] = "999";
    malformed.push_back(replace_vector(valid, key, changed));
  }
  for (const auto& d : {"0", "-1"}) {
    malformed.push_back(replace_token(valid, "denominator", d));
  }
  changed = vector_field(valid, "sign ");
  changed.pop_back();
  malformed.push_back(replace_vector(valid, "sign ", changed));
  malformed.push_back(replace_token(valid, "solution_valid", "true"));
  for (const auto& broken : malformed) {
    std::unique_ptr<PIP_Tree_Node> rejected(leaf->clone());
    std::istringstream input(broken);
    if (static_cast<PIP_Solution_Node*>(rejected.get())->ascii_load(input)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001502
    @verifies PPL-SPEC-001504
    @verifies PPL-SPEC-001505
*/
bool
decision_load_requires_a_true_child_and_a_single_complement_guard() {
  const Variable x(0), p(1), q(2);
  Constraint_System rows;
  rows.insert(x >= p - q);
  PIP_Problem owner(3, rows.begin(), rows.end(), Variables_Set(p, q));
  const auto* decision = owner.solution()->as_decision();
  if (!decision || !decision->child_node(false)) {
    return false;
  }
  const std::string valid = dump(*decision);
  auto missing_true = valid;
  const auto first = missing_true.find("true_child:");
  const auto last = missing_true.find("false_child:", first);
  if (first == std::string::npos || last == std::string::npos) {
    return false;
  }
  missing_true.replace(first, last - first, "true_child: BOTTOM\n");
  auto missing_guard = valid;
  const auto start = missing_guard.find("constraints_\n") +
                     std::string("constraints_\n").size();
  const auto stop = missing_guard.find("artificial_parameters(", start);
  Constraint_System no_guards;
  missing_guard.replace(start, stop - start, dump(no_guards) + "\n");
  for (const auto& broken : {missing_true, missing_guard}) {
    std::unique_ptr<PIP_Tree_Node> rejected(decision->clone());
    std::istringstream input(broken);
    if (static_cast<PIP_Decision_Node*>(rejected.get())->ascii_load(input)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001494
*/
std::string
replace_section(std::string text, const std::string& first,
                const std::string& last, const std::string& value) {
  auto begin = text.find(first);
  if (begin == std::string::npos) {
    throw std::logic_error("Missing serialized test section.");
  }
  begin += first.size();
  const auto end = text.find(last, begin);
  if (end == std::string::npos) {
    throw std::logic_error("Missing serialized test section terminator.");
  }
  text.replace(begin, end - begin, value + "\n");
  return text;
}

/*! Valid subrecords must also fit the enclosing problem and solved prefix.
    @verifies PPL-SPEC-001494
*/
bool
pip_component_extents_and_optimized_prefixes_are_checked() {
  const Variable z(2);
  const std::string valid = dump(problem(1));
  std::vector<std::string> malformed;
  malformed.push_back(
    replace_section(replace_token(valid, "input_cs(", "1"), "input_cs( 1 )\n",
                    "first_pending_constraint:", dump(Constraint(z >= 0))));
  malformed.push_back(replace_section(valid, "parameters", "initial_context",
                                      dump(Variables_Set(z))));
  malformed.push_back(replace_section(valid, "initial_context\n",
                                      "control_parameters", "0 x 3\n"));
  const Matrix<PIP_Tree_Node::Row> no_columns(1, 0);
  malformed.push_back(replace_section(
    valid, "initial_context\n", "control_parameters", dump(no_columns)));
  malformed.push_back(replace_token(valid, "internal_space_dim:", "1"));
  malformed.push_back(replace_token(valid, "first_pending_constraint:", "0"));
  for (const auto& text : malformed) {
    PIP_Problem rejected = problem(1);
    std::istringstream input(text);
    if (rejected.ascii_load(input)) {
      return false;
    }
  }
  // Exercise both admitted pivot controls with each cutting control.  The
  // same serialized solution must keep its literal context-relative values.
  for (const char* cutting :
       {"CUTTING_STRATEGY_FIRST", "CUTTING_STRATEGY_DEEPEST",
        "CUTTING_STRATEGY_ALL"}) {
    for (const char* pivot :
         {"PIVOT_ROW_STRATEGY_FIRST", "PIVOT_ROW_STRATEGY_MAX_COLUMN"}) {
      const auto text =
        replace_token(replace_token(valid, "control_parameters", cutting),
                      "control_parameters", pivot, 1);
      PIP_Problem restored;
      std::istringstream input(text);
      if (!restored.ascii_load(input) || !restored.OK() ||
          !literal_answers(restored, 1)) {
        return false;
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001494
*/
std::string
loaded_index_record(const std::string& original,
                    const std::vector<dimension_type>& indices) {
  std::ostringstream payload;
  payload << "variables( " << indices.size() << " )\n";
  for (dimension_type index : indices) {
    payload << index << ' ';
  }
  payload << '\n';
  std::string result(original);
  const auto begin = result.find("\nparameters");
  const auto end = result.find("\ninitial_context", begin);
  result.replace(begin, end - begin, "\nparameters\n" + payload.str());
  return result;
}

/*! @verifies PPL-SPEC-001494 */
bool
pip_reload_rejects_wrapping_parameter_indices() {
  const dimension_type largest = std::numeric_limits<dimension_type>::max();
  for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                    dimension_type(3)}) {
    for (bool processed : {false, true}) {
      PIP_Problem original(dimension);
      if (processed) {
        (void) original.solve();
      }
      const std::string valid = dump(original);
      const std::vector<std::vector<dimension_type>> invalid = {
        {largest}, {0, largest}, {dimension},
        {Variable::max_space_dimension()}};
      for (const auto& indices : invalid) {
        PIP_Problem value(2);
        std::istringstream input(loaded_index_record(valid, indices));
        if (value.ascii_load(input)) {
          return false;
        }
        std::istringstream replacement(valid + " END");
        std::string suffix;
        if (!value.ascii_load(replacement) || !value.OK()
            || value.space_dimension() != dimension
            || !(replacement >> suffix) || suffix != "END") {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001494 */
bool
pip_reload_retains_valid_parameter_index_sets() {
  for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                    dimension_type(3)}) {
    std::vector<std::vector<dimension_type>> selections = {{}};
    if (dimension != 0) {
      selections.push_back({0});
      selections.push_back({dimension - 1});
      selections.push_back({dimension - 1, 0, dimension - 1});
    }
    for (const auto& indices : selections) {
      Variables_Set expected;
      for (dimension_type index : indices) {
        expected.insert(Variable(index));
      }
      for (bool processed : {false, true}) {
        PIP_Problem original(dimension);
        original.add_to_parameter_space_dimensions(expected);
        if (processed) {
          (void) original.solve();
        }
        PIP_Problem value(2);
        std::istringstream input(loaded_index_record(dump(original), indices)
                                 + " END");
        std::string suffix;
        if (!value.ascii_load(input) || !value.OK()
            || value.space_dimension() != dimension
            || value.parameter_space_dimensions() != expected
            || !(input >> suffix) || suffix != "END") {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(populated_pip_reloads_replace_constraints_tree_and_pending_state);
DO_TEST(pip_rejects_inconsistent_extents_controls_and_solution_status);
DO_TEST(empty_constraint_system_dimensions_are_checked);
DO_TEST(owned_tree_reload_replaces_artificial_parameters_and_retains_context);
DO_TEST(tree_load_rejects_invalid_mapping_and_tableau_metadata);
DO_TEST(
  artificial_parameters_preserve_stored_factors_and_reject_nonpositive_denominators);
DO_TEST(leaf_vectors_are_checked_before_mapping_access);
DO_TEST(decision_load_requires_a_true_child_and_a_single_complement_guard);
DO_TEST(pip_component_extents_and_optimized_prefixes_are_checked);
  DO_TEST(pip_reload_rejects_wrapping_parameter_indices);
  DO_TEST(pip_reload_retains_valid_parameter_index_sets);
END_MAIN
