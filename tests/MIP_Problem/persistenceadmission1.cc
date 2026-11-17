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
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001470
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
template <class T>
std::string
dump(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
std::string
replace_token(std::string text, const std::string& key,
              const std::string& value, unsigned skip = 0) {
  std::size_t at = text.find(key);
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

/*!
  @verifies PPL-SPEC-001470
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
MIP_Problem
problem(unsigned state) {
  const Variable x(0), y(1);
  MIP_Problem value(2);
  value.add_constraint(x >= 0);
  value.add_constraint(y == 1);
  value.set_objective_function(3 * x + y + 2);
  value.add_to_integer_space_dimensions(Variables_Set(x));
  value.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
  if (state == 0) {
    return value;
  }
  if (state == 1) {
    value.add_constraint(x <= 4);
    value.is_satisfiable();
  } else if (state == 2) {
    value.add_constraint(x <= 4);
    value.solve();
  } else if (state == 3) {
    value.add_constraint(x <= (-1));
    value.solve();
  } else if (state == 4) {
    value.solve();
  } else {
    value.add_constraint(x <= 4);
    value.solve();
    value.add_constraint(x <= 2);
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001470
  @verifies PPL-SPEC-001472
  @verifies PPL-SPEC-001474
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
bool
same_answer(MIP_Problem& value, MIP_Problem& expected) {
  const auto result = value.solve();
  if (result != expected.solve() || !value.OK()) {
    return false;
  }
  if (result == OPTIMIZED_MIP_PROBLEM) {
    Coefficient a, b, c, d;
    value.optimal_value(a, b);
    expected.optimal_value(c, d);
    if (a * d != b * c ||
        value.optimizing_point() != expected.optimizing_point()) {
      return false;
    }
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
      if (!restored.ascii_load(input) || !restored.OK() ||
          !(input >> suffix) || suffix != "frame_end" ||
          dump(restored) != dump(original) ||
          !same_answer(restored, expected)) {
        return false;
      }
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
    if (rejected.ascii_load(input)) {
      return false;
    }
    // Failure may leave a partial destination; destruction must remain safe.
  }
  for (const auto& mutation : std::vector<std::pair<unsigned, std::string>>{
         {0, "999"}, {1, "999"}, {2, "999"}}) {
    MIP_Problem rejected;
    const unsigned skip = mutation.first == 0   ? 2
                          : mutation.first == 1 ? 4
                                                : 6;
    std::istringstream input(
      replace_token(valid, "mapping(", mutation.second, skip));
    if (rejected.ascii_load(input)) {
      return false;
    }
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
    if (pending) {
      original.add_constraint(x <= 3);
    }
    MIP_Problem copy(original), assigned;
    assigned = original;
    // Processed-prefix preservation is observable in the reloadable state.
    if (dump(copy) != dump(original) || dump(assigned) != dump(original)) {
      return false;
    }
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
      if (!same_answer(*pair.first, fresh)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001471 */
bool
descriptor_iterators_support_each_declared_operation() {
  const Variable x(0);
  MIP_Problem value(1);
  if (value.constraints_begin() != value.constraints_end()) {
    return false;
  }
  value.add_constraint(x >= 0);
  value.add_constraint(x <= 4);
  value.add_constraint(x == 2);
  const auto begin = value.constraints_begin(), end = value.constraints_end();
  auto i = begin;
  if (end - begin != 3 || i++ != begin || i != begin + 1 ||
      ++i != begin + 2 || i-- != begin + 2 || --i != begin ||
      (i += 3) != end || (i -= 2) != begin + 1 || (end - 3) != begin ||
      &*begin != begin.operator->()) {
    return false;
  }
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
  if (first == std::string::npos || last == std::string::npos) {
    return false;
  }
  broken.replace(first, last - first, dump(ray(Variable(0))) + "\n");
  MIP_Problem rejected;
  std::istringstream input(broken);
  return !rejected.ascii_load(input);
}

/*!
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
std::string
replace_section(std::string text, const std::string& first,
                const std::string& last, const std::string& value) {
  auto begin = text.find(first);
  if (begin == std::string::npos) {
    throw std::logic_error("Missing serialized test section.");
  }
  begin += first.size();
  const auto end = last.empty() ? text.size() : text.find(last, begin);
  if (end == std::string::npos) {
    throw std::logic_error("Missing serialized test section terminator.");
  }
  text.replace(begin, end - begin, value + "\n");
  return text;
}

#if PPL_USE_SPARSE_MATRIX
/*!
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
using Solver_Row = Sparse_Row;
#else
using Solver_Row = Dense_Row;
#endif

/*!
  @verifies PPL-SPEC-001481
  @verifies PPL-SPEC-001482
*/
bool
read_tableau_and_basis(const std::string& text, Matrix<Solver_Row>& matrix,
                       std::vector<dimension_type>& basis) {
  const std::string tableau_key = "tableau\n", base_key = "base(";
  const auto tableau_start = text.find(tableau_key),
             base_start = text.find(base_key);
  if (tableau_start == std::string::npos || base_start == std::string::npos) {
    return false;
  }
  std::istringstream tableau_input(
    text.substr(tableau_start + tableau_key.size()));
  std::istringstream base_input(text.substr(base_start + base_key.size()));
  dimension_type count;
  std::string closing;
  if (!matrix.ascii_load(tableau_input) ||
      !(base_input >> count >> closing) || closing != ")" ||
      count != matrix.num_rows() || count == 0) {
    return false;
  }
  basis.resize(count);
  for (auto& column : basis) {
    if (!(base_input >> column) || column >= matrix.num_columns()) {
      return false;
    }
  }
  return true;
}

/*! Independently valid components can contradict the enclosing MIP record.
    @verifies PPL-SPEC-001481
*/
bool
component_dimensions_relations_and_initialization_are_checked() {
  const Variable x(0), z(2);
  const std::string solved = dump(problem(2));
  const std::string uninitialized = dump(problem(0));
  std::vector<std::string> malformed;
  // The component parsers accept these rows; the enclosing dimension and
  // non-strictness requirements must reject them.
  for (const Constraint& row : {Constraint(z >= 0), Constraint(x > 0)}) {
    Constraint parsed;
    std::istringstream input(dump(row));
    if (!parsed.ascii_load(input) || parsed != row) {
      return false;
    }
    malformed.push_back(replace_section(
      replace_token(solved, "input_cs(", "1"), "input_cs( 1 )\n",
      "inherited_constraints:", dump(row)));
  }
  malformed.push_back(replace_section(
    solved, "input_obj_function\n", "opt_mode", dump(Linear_Expression(z))));
  malformed.push_back(
    replace_section(solved, "integer_variables", "", dump(Variables_Set(z))));
  // With no tableau, the mapping has no dummy slot: a declared size of one
  // has no entries to read, but still contradicts its reconstructed size.
  malformed.push_back(replace_token(uninitialized, "mapping(", "1"));
  malformed.push_back(replace_token(uninitialized, "status:", "SATISFIABLE"));
  malformed.push_back(replace_token(uninitialized, "initialized:", "YES"));
  // An unsatisfiable, uninitialized record is an admissible control for the
  // status check, including when the cached generator is irrelevant.
  // Use the coherent uninitialized arrays, changing only its status.
  const std::string bottom =
    replace_token(uninitialized, "status:", "UNSATISFIABLE");
  MIP_Problem accepted;
  std::istringstream control(bottom);
  if (!accepted.ascii_load(control) || !accepted.OK() ||
      accepted.solve() != UNFEASIBLE_MIP_PROBLEM) {
    return false;
  }
  for (const auto& text : malformed) {
    MIP_Problem rejected = problem(2);
    std::istringstream input(text);
    if (rejected.ascii_load(input)) {
      return false;
    }
  }
  return true;
}

/*! Cached points, bases and costs must agree with the admitted problem.
    @verifies PPL-SPEC-001481
    @verifies PPL-SPEC-001482
*/
bool
inconsistent_points_and_tableaux_are_rejected() {
  const Variable x(0), y(1), z(2);
  const std::string valid = dump(problem(2));
  std::vector<std::string> malformed;
  // Respect the generator's own invariants, but violate respectively the
  // enclosing dimension, a processed constraint, or declared integrality.
  for (const Generator& p : {point(z), point(-x + y), point(x + 2 * y, 2)}) {
    malformed.push_back(
      replace_section(valid, "last_generator\n", "mapping(", dump(p)));
  }
  malformed.push_back(
    replace_section(valid, "base(", "last_generator", " 0 )\n"));
  malformed.push_back(
    replace_section(valid, "mapping(", "integer_variables", " 1 )\n"));
  malformed.push_back(replace_section(valid, "working_cost(", "base(",
                                      " 0 )\n" + dump(Solver_Row(0))));
  const std::string tableau_key = "tableau\n";
  Matrix<Solver_Row> matrix;
  std::vector<dimension_type> basis;
  if (!read_tableau_and_basis(valid, matrix, basis)) {
    return false;
  }
  Matrix<Solver_Row> zero_pivot(matrix), nonzero_artificial(matrix),
    missing_row(matrix);
  zero_pivot[0][basis[0]] = 0;
  nonzero_artificial[0][matrix.num_columns() - 1] = 1;
  missing_row[0] = Solver_Row(matrix.num_columns());
  malformed.push_back(
    replace_section(valid, tableau_key, "working_cost(", dump(zero_pivot)));
  malformed.push_back(replace_section(valid, tableau_key, "working_cost(",
                                      dump(nonzero_artificial)));
  malformed.push_back(
    replace_section(valid, tableau_key, "working_cost(", dump(missing_row)));
  for (const auto& text : malformed) {
    MIP_Problem rejected = problem(2);
    std::istringstream input(text);
    if (rejected.ascii_load(input)) {
      return false;
    }
  }
  return true;
}

/*! Every basic column is zero outside its own pivot row, including when
    the first stored coefficient is the nonzero constant term.
    @verifies PPL-SPEC-001481
    @verifies PPL-SPEC-001482
*/
bool
loaded_basic_columns_require_zero_off_diagonal_coefficients() {
  const std::string valid = dump(problem(2));
  Matrix<Solver_Row> matrix;
  std::vector<dimension_type> basis;
  if (!read_tableau_and_basis(valid, matrix, basis) || basis.size() < 2) {
    return false;
  }
  Matrix<Solver_Row> explicit_zeros(matrix);
  for (dimension_type row = 0; row != matrix.num_rows(); ++row) {
    for (dimension_type other = 0; other != basis.size(); ++other) {
      if (row == other) {
        continue;
      }
      if (basis[row] == basis[other] || matrix[row].get(basis[other]) != 0) {
        return false;
      }
      explicit_zeros[row][basis[other]] = 0;
      for (int nonzero : {-1, 1}) {
        Matrix<Solver_Row> changed(matrix);
        changed[row][basis[other]] = nonzero;
        const auto text =
          replace_section(valid, "tableau\n", "working_cost(", dump(changed));
        for (unsigned state = 0; state != 6; ++state) {
          MIP_Problem rejected = problem(state);
          std::istringstream input(text);
          if (rejected.ascii_load(input)) {
            return false;
          }
        }
      }
    }
  }
  // Stored zero entries preserve the dictionary and subsequent answer.
  const auto text = replace_section(valid, "tableau\n", "working_cost(",
                                    dump(explicit_zeros));
  for (unsigned state = 0; state != 6; ++state) {
    MIP_Problem restored = problem(state), expected = problem(2);
    std::istringstream input(text + " FRAME_END");
    std::string suffix;
    if (!restored.ascii_load(input) || !restored.OK() || !(input >> suffix) ||
        suffix != "FRAME_END" || !same_answer(restored, expected)) {
      return false;
    }
  }
  return true;
}

/*! Equality-only dictionaries need not store any column beyond a pivot.
    @verifies PPL-SPEC-001481
    @verifies PPL-SPEC-001482
    @verifies PPL-SPEC-001479
*/
bool
equality_tableaux_allow_searches_past_the_last_stored_entry() {
  for (dimension_type dimension = 1; dimension != 5; ++dimension) {
    for (int offset : {-1, 0, 1}) {
      MIP_Problem original(dimension);
      Linear_Expression objective;
      int expected_value = 0;
      for (dimension_type i = 0; i != dimension; ++i) {
        const int coordinate = offset + static_cast<int>(i);
        original.add_constraint(Variable(i) == coordinate);
        objective += Coefficient(i + 1) * Variable(i);
        expected_value += static_cast<int>(i + 1) * coordinate;
      }
      original.set_objective_function(objective);
      if (original.solve() != OPTIMIZED_MIP_PROBLEM || !original.OK()) {
        return false;
      }
      Coefficient numerator, denominator;
      original.optimal_value(numerator, denominator);
      if (denominator <= 0 || numerator != expected_value * denominator) {
        return false;
      }
      MIP_Problem restored(5);
      std::istringstream input(dump(original));
      if (!restored.ascii_load(input) || !same_answer(restored, original)) {
        return false;
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001481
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
  const auto begin = result.find("integer_variables");
  result.replace(begin, std::string::npos,
                 "integer_variables\n" + payload.str());
  return result;
}

/*! @verifies PPL-SPEC-001481 */
bool
mip_reload_rejects_wrapping_integer_indices() {
  const dimension_type largest = std::numeric_limits<dimension_type>::max();
  for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                    dimension_type(3)}) {
    for (bool processed : {false, true}) {
      MIP_Problem original(dimension);
      if (processed) {
        (void) original.solve();
      }
      const std::string valid = dump(original);
      const std::vector<std::vector<dimension_type>> invalid = {
        {largest}, {0, largest}, {dimension},
        {Variable::max_space_dimension()}};
      for (const auto& indices : invalid) {
        MIP_Problem value(2);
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

/*! @verifies PPL-SPEC-001481 */
bool
mip_reload_retains_valid_integer_index_sets() {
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
        MIP_Problem original(dimension);
        original.add_to_integer_space_dimensions(expected);
        if (processed) {
          (void) original.solve();
        }
        MIP_Problem value(2);
        std::istringstream input(loaded_index_record(dump(original), indices)
                                 + " END");
        std::string suffix;
        if (!value.ascii_load(input) || !value.OK()
            || value.space_dimension() != dimension
            || value.integer_space_dimensions() != expected
            || !(input >> suffix) || suffix != "END") {
          return false;
        }
      }
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001481 */
bool
mip_reload_rejects_initialized_zero_column_tableaux() {
  const MIP_Problem original(1);
  const std::string valid = dump(original);
  MIP_Problem value(2);
  std::istringstream invalid(replace_token(valid, "initialized:", "YES"));
  if (value.ascii_load(invalid)) {
    return false;
  }
  std::istringstream replacement(valid);
  return value.ascii_load(replacement) && value.OK();
}

/*! \brief Rejects solved status labels while dimensions are pending.
  @verifies PPL-SPEC-001481 Checks pending-dimension status consistency,
  valid reload controls and preservation of bounded and empty results.
*/
bool
pending_dimensions_require_an_admissible_status() {
  const Variable x(0);
  MIP_Problem solved(1);
  solved.add_constraint(x >= 0);
  solved.add_constraint(x <= 2);
  solved.set_objective_function(x);
  if (solved.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  solved.add_space_dimensions_and_embed(1);
  const std::string valid = dump(solved);
  const std::string marker = "status: PARTIALLY_SATISFIABLE";
  const auto position = valid.find(marker);
  if (position == std::string::npos ||
      valid.find(marker, position + 1) != std::string::npos) {
    return false;
  }
  MIP_Problem loaded;
  std::istringstream good(valid);
  if (!loaded.ascii_load(good) || !loaded.OK() ||
      loaded.space_dimension() != 2 ||
      loaded.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  Coefficient n, d;
  loaded.optimal_value(n, d);
  if (n != 2 || d != 1) {
    return false;
  }
  for (const char* status : {"SATISFIABLE", "OPTIMIZED", "UNBOUNDED"}) {
    auto invalid = valid;
    invalid.replace(position, marker.size(),
                    std::string("status: ") + status);
    MIP_Problem rejected;
    std::istringstream input(invalid);
    if (rejected.ascii_load(input)) {
      return false;
    }
  }
  MIP_Problem empty(1);
  empty.add_constraint(x >= 1);
  empty.add_constraint(x <= 0);
  if (empty.solve() != UNFEASIBLE_MIP_PROBLEM) {
    return false;
  }
  empty.add_space_dimensions_and_embed(1);
  MIP_Problem reloaded;
  std::istringstream impossible(dump(empty));
  return reloaded.ascii_load(impossible) && reloaded.OK() &&
         reloaded.space_dimension() == 2 &&
         reloaded.solve() == UNFEASIBLE_MIP_PROBLEM;
}

/*! \brief Checks queries after loading uninitialized generator caches.

  Before the tableau is initialized, the cached generator is not meaningful.
  Locally valid rows in that slot must preserve the represented problem's
  feasibility, witness validity and exact optimum.

  @verifies PPL-SPEC-001481 Checks inactive caches through fresh queries.
*/
bool
unused_cache_forms_do_not_change_fresh_queries() {
  const Variable x(0);
  std::vector<Generator> caches = {
    point(), point(7 * x), ray(x), line(x), closure_point()
  };
  NNC_Polyhedron nnc(1);
  bool found_point = false;
  for (const auto& generator : nnc.generators()) {
    if (generator.is_point()) {
      Generator origin(generator);
      origin.set_space_dimension(0);
      caches.push_back(origin);
      found_point = true;
      break;
    }
  }
  if (!found_point) {
    return false;
  }
  for (const auto& cache : caches) {
    Generator parsed;
    std::istringstream component(dump(cache));
    if (!parsed.ascii_load(component) || parsed != cache) {
      return false;
    }
    for (const auto pricing : {MIP_Problem::PRICING_TEXTBOOK,
                              MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                              MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT}) {
      for (const auto mode : {MINIMIZATION, MAXIMIZATION}) {
        for (unsigned model = 0; model != 3; ++model) {
          MIP_Problem original(1);
          original.add_constraint(x >= 0);
          original.add_constraint(x <= 2);
          if (model == 1) {
            original.add_to_integer_space_dimensions(Variables_Set(x));
          }
          if (model == 2) {
            original.add_constraint(x >= 3);
          }
          original.set_objective_function(x);
          original.set_optimization_mode(mode);
          original.set_control_parameter(pricing);
          const std::string fresh = dump(original);
          if (fresh.find("initialized: NO") == std::string::npos) {
            return false;
          }
          MIP_Problem loaded;
          std::istringstream input(replace_section(
            fresh, "last_generator\n", "mapping(", dump(cache)));
          if (!loaded.ascii_load(input) || !loaded.OK()) {
            return false;
          }
          if (loaded.is_satisfiable() != (model != 2)) {
            return false;
          }
          if (model == 2) {
            if (loaded.solve() != UNFEASIBLE_MIP_PROBLEM) {
              return false;
            }
            continue;
          }
          const auto& feasible = loaded.feasible_point();
          if (!feasible.is_point() || feasible.space_dimension() != 1
              || feasible.coefficient(x) < 0
              || feasible.coefficient(x) > 2 * feasible.divisor()) {
            return false;
          }
          if (loaded.solve() != OPTIMIZED_MIP_PROBLEM) {
            return false;
          }
          Coefficient numerator, denominator;
          loaded.optimal_value(numerator, denominator);
          const int expected = mode == MAXIMIZATION ? 2 : 0;
          if (denominator <= 0 || numerator != expected * denominator) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(unused_cache_forms_do_not_change_fresh_queries);
DO_TEST(pending_dimensions_require_an_admissible_status);
DO_TEST(populated_destinations_replace_all_solver_states);
DO_TEST(malformed_counts_dimensions_and_cached_states_are_rejected);
DO_TEST(solved_copies_keep_processed_and_pending_constraint_histories);
DO_TEST(descriptor_iterators_support_each_declared_operation);
DO_TEST(initialized_mip_rejects_a_nonpoint_cached_generator);
DO_TEST(component_dimensions_relations_and_initialization_are_checked);
DO_TEST(inconsistent_points_and_tableaux_are_rejected);
DO_TEST(loaded_basic_columns_require_zero_off_diagonal_coefficients);
DO_TEST(equality_tableaux_allow_searches_past_the_last_stored_entry);
  DO_TEST(mip_reload_rejects_wrapping_integer_indices);
  DO_TEST(mip_reload_retains_valid_integer_index_sets);
  DO_TEST(mip_reload_rejects_initialized_zero_column_tableaux);
END_MAIN
