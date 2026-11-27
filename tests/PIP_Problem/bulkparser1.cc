/* Exercise the production PIP parser bulk-construction path and controls.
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
#include "pip_test_oracle.hh"
#include "throw_on_allocation.hh"

// Test the actual parser implementation without enabling optional ISL or
// requiring PipLib. Its ordinary main is not invoked by this executable.
int ppl_pips_demo_main_for_bulk_tests(int, char**);
#define main ppl_pips_demo_main_for_bulk_tests
#include "../../demos/ppl_pips/ppl_pips.cc"
#undef main

namespace {

/*!
  @verifies PPL-SPEC-001488
*/
struct Saved_Controls {
  PIP_Problem::Control_Parameter_Value cut = cutting_strategy;
  PIP_Problem::Control_Parameter_Value pivot = pivot_row_strategy;
  /*! \brief
    Restore the cutting and pivot-row strategies saved for the parser test.

    @verifies PPL-SPEC-001488
  */
  ~Saved_Controls() { cutting_strategy = cut; pivot_row_strategy = pivot; }
};

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
class Prepared_Parser : public PIP_PipLib_Parser {
public:
  /*!
    @verifies PPL-SPEC-001484
    @verifies PPL-SPEC-001487
    @verifies PPL-SPEC-001491
  */
  void controls(PIP_Problem::Control_Parameter_Value cut,
                 PIP_Problem::Control_Parameter_Value pivot) {
    pip.set_control_parameter(cut);
    pip.set_control_parameter(pivot);
  }
};

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
std::string problem_dump(const PIP_Problem& problem) {
  std::ostringstream out;
  problem.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001487
  @verifies PPL-SPEC-001491
*/
bool prepare(PIP_Parser& parser, bool equality_context = false,
             dimension_type big = not_a_dimension()) {
  PIP_Parser::Coeff_Vector rows{
     1, 0, -1, 0,  0,
     2, 0,  0,-1,  0,
    -1, 1,  0, 0, -1,
    -1,-1,  1, 1,  5
  };
  PIP_Parser::Coeff_Vector context{-1, 0, 3, 0, -1, 3};
  PIP_Parser::Int_Vector kinds{1, 1, 0, 1};
  PIP_Parser::Int_Vector context_kinds{1, 1};
  if (equality_context) {
    context[4] = 1;
    context[5] = -2;
    context_kinds[1] = 0;
  }
  return parser.update_pip(2, 2, 4, 2, rows, context,
                            kinds, context_kinds, big);
  // The numeric vectors die here: the problem must own every row copy.
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001487
  @verifies PPL-SPEC-001491
*/
bool literal_answers(const PIP_Problem& problem, bool equality_context) {
  const Variable x(0), y(1), p(2), q(3);
  for (int pv = 0; pv <= 4; ++pv) {
    for (int qv = 0; qv <= 4; ++qv) {
      const bool context = pv <= 3 && (equality_context ? qv == 2 : qv <= 3);
      if (!context) {
        PIP_Problem fixed(problem);
        fixed.add_constraint(p == pv);
        fixed.add_constraint(q == qv);
        if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM) return false;
        continue;
      }
      const int xv = std::max(pv, (qv+1)/2);
      const int yv = xv+1;
      const bool expected = context && xv+yv <= pv+qv+5;
      std::vector<Coefficient> actual;
      const bool got = PIP_Test_Oracle::evaluate(problem.solution(),
        {0, 0, pv, qv}, Variables_Set(p, q), {x, y}, actual);
      if (got != expected
          || (got && actual != std::vector<Coefficient>{xv, yv})) return false;
    }
  }
  return problem.OK();
}

/*! @verifies PPL-SPEC-001484
    @verifies PPL-SPEC-001487
    @verifies PPL-SPEC-001491 */
bool lazy_rows_preserve_parameters_controls_and_owned_mixed_rows() {
  Saved_Controls saved;
  for (auto cut : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                   PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                   PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                       PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      for (bool equal_context : {false, true}) {
        cutting_strategy = PIP_Problem::CUTTING_STRATEGY_FIRST;
        pivot_row_strategy = PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;
        Prepared_Parser parser;
        // The existing problem controls, not merely current CLI globals,
        // must survive construction of the replacement problem.
        parser.controls(cut, pivot);
        if (!prepare(parser, equal_context)) return false;
        const PIP_Problem& problem = parser.problem();
        if (problem.get_control_parameter(PIP_Problem::CUTTING_STRATEGY) != cut
            || problem.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY)
                 != pivot
            || problem.parameter_space_dimensions()
                 != Variables_Set(Variable(2), Variable(3))
            || !literal_answers(problem, equal_context)) return false;
      }
    }
  }
  Prepared_Parser big;
  big.controls(PIP_Problem::CUTTING_STRATEGY_ALL,
                PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN);
  return prepare(big, false, 3) && big.problem().get_big_parameter_dimension()==3
    && big.problem().get_control_parameter(PIP_Problem::CUTTING_STRATEGY)
         == PIP_Problem::CUTTING_STRATEGY_ALL
    && big.problem().get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY)
         == PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN;
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
const char dat_input[] =
  "((mixed rows and parameter context) 2 1 3 1 -1 1 "
  "(#[1 0 0 -1] #[-1 1 -1 0] #[1 -1 1 0]) (#[-1 3]))";
/*!
  @verifies PPL-SPEC-001484
*/
const char pip_input[] =
  "1 3\n1 -1 3\n-1\n2 5\n1 1 0 -1 0\n0 -1 1 0 -1\n";

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
bool one_parameter_literal(const PIP_Problem& value) {
  const Variable x(0), y(1), p(2);
  for (int pv = 0; pv <= 4; ++pv) {
    if (pv > 3) {
      PIP_Problem fixed(value);
      fixed.add_constraint(p == pv);
      if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM) return false;
      continue;
    }
    std::vector<Coefficient> result;
    const bool got = PIP_Test_Oracle::evaluate(value.solution(),
      {0, 0, pv}, Variables_Set(p), {x, y}, result);
    if (got != (pv <= 3)
        || (got && result != std::vector<Coefficient>{pv, pv+1})) return false;
  }
  return value.OK();
}

/*! @verifies PPL-SPEC-001484
    @verifies PPL-SPEC-001706 Checks both command input formats against a literal native model.
*/
bool both_input_formats_use_the_same_bulk_model() {
  PIP_PipLib_Parser dat;
  PIP_PolyLib_Parser pip;
  std::istringstream dat_stream(dat_input), pip_stream(pip_input);
  return dat.read(dat_stream) && pip.read(pip_stream)
    && one_parameter_literal(dat.problem()) && one_parameter_literal(pip.problem());
}

/*! @verifies PPL-SPEC-001488 */
bool failed_read_and_parser_reuse_keep_existing_append_semantics() {
  Saved_Controls saved;
  cutting_strategy = PIP_Problem::CUTTING_STRATEGY_DEEPEST;
  pivot_row_strategy = PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN;
  Prepared_Parser parser;
  std::istringstream first(dat_input);
  if (!parser.read(first) || !one_parameter_literal(parser.problem())) return false;
  const std::string before = problem_dump(parser.problem());
  std::istringstream bad("((broken) 2 1 1 0 -1 1 (#[");
  if (parser.read(bad) || problem_dump(parser.problem()) != before) return false;
  cutting_strategy = PIP_Problem::CUTTING_STRATEGY_FIRST;
  pivot_row_strategy = PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;
  std::istringstream second(dat_input);
  if (!parser.read(second)) return false;
  const auto& problem = parser.problem();
  Variables_Set expected_parameters(Variable(2));
  expected_parameters.insert(Variable(5));
  return problem.space_dimension() == 6
    && problem.parameter_space_dimensions() == expected_parameters
    && std::distance(problem.constraints_begin(), problem.constraints_end())==8
    && problem.get_control_parameter(PIP_Problem::CUTTING_STRATEGY)
         == PIP_Problem::CUTTING_STRATEGY_DEEPEST
    && problem.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY)
         == PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN
    && problem.OK();
}

/*! @verifies PPL-SPEC-001484 */
bool parser_extent_overflow_is_rejected_without_row_access() {
  Prepared_Parser parser;
  const auto before = problem_dump(parser.problem());
  const PIP_Parser::Coeff_Vector values;
  const PIP_Parser::Int_Vector kinds;
  try {
    parser.update_pip(PIP_Problem::max_space_dimension(), 1, 0, 0,
                       values, values, kinds, kinds, not_a_dimension());
  } catch (const std::length_error&) {
    return problem_dump(parser.problem())==before;
  }
  return false;
}

/*! @verifies PPL-SPEC-001484 */
bool fresh_parser_allocation_failures_leave_it_retryable() {
  long sites = 0;
  {
    Prepared_Parser parser;
    Test_Allocation::countdown = 4096;
    try { prepare(parser); }
    catch (...) { Test_Allocation::countdown = -1; throw; }
    sites = 4096 - Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
  }
  if (sites <= 0 || sites >= 4096) return false;
  for (long position = 0; position < sites; ++position) {
    Prepared_Parser parser;
    const auto before = problem_dump(parser.problem());
    bool failed = false;
    Test_Allocation::countdown = position;
    try { prepare(parser); }
    catch (const std::bad_alloc&) { failed = true; }
    catch (...) { Test_Allocation::countdown = -1; throw; }
    const auto left = Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    if (!failed || left >= 0 || problem_dump(parser.problem()) != before
        || !prepare(parser) || !literal_answers(parser.problem(), false)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001706 */
bool cli_dimension_limit_counts_only_dimensions_without_rows() {
  const dimension_type limit = 65536;
  const PIP_Parser::Coeff_Vector no_coefficients;
  const PIP_Parser::Int_Vector no_kinds;
  Prepared_Parser without_context;
  if (without_context.update_pip(limit, 1, 0, 0,
                                 no_coefficients, no_coefficients,
                                 no_kinds, no_kinds, not_a_dimension())) {
    return false;
  }
  if (!without_context.update_pip(limit, 0, 0, 0,
                                  no_coefficients, no_coefficients,
                                  no_kinds, no_kinds, not_a_dimension())
      || without_context.problem().space_dimension() != limit) {
    return false;
  }
  Prepared_Parser with_context;
  return with_context.update_pip(limit, 1, 0, 1, no_coefficients, {1, 0},
                                 no_kinds, {1}, not_a_dimension())
    && with_context.problem().space_dimension() == limit + 1
    && with_context.problem().parameter_space_dimensions()
         == Variables_Set(Variable(limit));
}

} // namespace

BEGIN_MAIN
DO_TEST(lazy_rows_preserve_parameters_controls_and_owned_mixed_rows);
DO_TEST(both_input_formats_use_the_same_bulk_model);
DO_TEST(cli_dimension_limit_counts_only_dimensions_without_rows);
DO_TEST(failed_read_and_parser_reuse_keep_existing_append_semantics);
DO_TEST(parser_extent_overflow_is_rejected_without_row_access);
DO_TEST(fresh_parser_allocation_failures_leave_it_retryable);
END_MAIN
