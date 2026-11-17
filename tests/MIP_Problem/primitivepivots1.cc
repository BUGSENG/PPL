/* Exact simplex pivots and invocation-local range bounds.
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

namespace {

/*!
  @verifies PPL-SPEC-001476
*/
bool
literal_value(const MIP_Problem& problem, int numerator, int denominator) {
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()) return false;
  Coefficient n, d;
  problem.optimal_value(n, d);
  mpz_class actual_n, actual_d;
  assign_r(actual_n, n, ROUND_NOT_NEEDED);
  assign_r(actual_d, d, ROUND_NOT_NEEDED);
  return actual_d > 0 && actual_n*denominator == numerator*actual_d;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
box_witness(const MIP_Problem& problem, int expected_sum) {
  const Generator& answer = problem.optimizing_point();
  if (!answer.is_point()
      || answer.space_dimension() != problem.space_dimension()) return false;
  mpz_class sum, coordinate, divisor;
  assign_r(divisor, answer.divisor(), ROUND_NOT_NEEDED);
  for (dimension_type i = 0; i != problem.space_dimension(); ++i) {
    assign_r(coordinate, answer.coefficient(Variable(i)), ROUND_NOT_NEEDED);
    if (coordinate < 0 || coordinate > divisor) return false;
    sum += coordinate;
  }
  return divisor > 0 && sum == expected_sum*divisor;
}

/*!
  @verifies PPL-SPEC-001476
*/
Linear_Expression
unit_box(Constraint_System& rows, dimension_type dimension) {
  Linear_Expression sum(rows.representation());
  sum.set_space_dimension(dimension);
  for (dimension_type i = 0; i != dimension; ++i) {
    const Variable x(i);
    rows.insert(x >= 0);
    rows.insert(x <= 1);
    sum += x;
  }
  return sum;
}

/*! @verifies PPL-SPEC-001476 */
bool
box_resource_optima_across_pricing_and_dimensions() {
  for (const auto pricing : {MIP_Problem::PRICING_TEXTBOOK,
                            MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                            MIP_Problem::PRICING_STEEPEST_EDGE_EXACT}) {
    for (Representation representation : {DENSE, SPARSE}) {
      for (dimension_type dimension : {2U, 8U, 32U}) {
        Constraint_System rows(representation);
        const Linear_Expression sum(unit_box(rows, dimension));
        const int limit = static_cast<int>(dimension/2);
        rows.insert(sum <= limit);
        MIP_Problem problem(dimension, rows.begin(), rows.end(), sum,
                              MAXIMIZATION);
        problem.set_control_parameter(pricing);
        // Filling limit coordinates to one attains the explicit sum bound.
        if (!literal_value(problem, limit, 1) || !box_witness(problem, limit))
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001476 */
bool
pending_rows_and_objective_changes_start_with_fresh_range_bounds() {
  for (const auto pricing : {MIP_Problem::PRICING_TEXTBOOK,
                            MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                            MIP_Problem::PRICING_STEEPEST_EDGE_EXACT}) {
    for (Representation representation : {DENSE, SPARSE}) {
      Constraint_System rows(representation);
      const Linear_Expression sum(unit_box(rows, 8));
      rows.insert(sum <= 4);
      MIP_Problem problem(8, rows.begin(), rows.end(), sum, MAXIMIZATION);
      problem.set_control_parameter(pricing);
      if (!literal_value(problem, 4, 1) || !box_witness(problem, 4)) return false;
      const MIP_Problem saved(problem);
      problem.add_constraint(sum <= 3);
      if (!literal_value(problem, 3, 1) || !box_witness(problem, 3)) return false;
      problem.set_objective_function(-sum);
      if (!literal_value(problem, 0, 1) || !box_witness(problem, 0)) return false;
      problem.set_objective_function(sum);
      problem.set_optimization_mode(MINIMIZATION);
      if (!literal_value(problem, 0, 1) || !box_witness(problem, 0)) return false;
      problem.set_optimization_mode(MAXIMIZATION);
      if (!literal_value(problem, 3, 1) || !box_witness(problem, 3)
          || !literal_value(saved, 4, 1) || !box_witness(saved, 4)) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001476 */
bool
nonunit_cyclic_pairs_have_literal_rational_optima() {
  for (const auto pricing : {MIP_Problem::PRICING_TEXTBOOK,
                            MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                            MIP_Problem::PRICING_STEEPEST_EDGE_EXACT}) {
    for (Representation representation : {DENSE, SPARSE}) {
      for (dimension_type dimension : {2U, 4U}) {
        Constraint_System rows(representation);
        const Linear_Expression sum(unit_box(rows, dimension));
        for (dimension_type i = 0; i != dimension; ++i)
          rows.insert(Variable(i) + 2*Variable((i+1)%dimension) <= 2);
        MIP_Problem problem(dimension, rows.begin(), rows.end(), sum,
                              MAXIMIZATION);
        problem.set_control_parameter(pricing);
        // Sum the rows: 3*sum(x)<=2*n. The unique optimum is x_i=2/3.
        if (!literal_value(problem, 2*static_cast<int>(dimension), 3))
          return false;
        const Generator& answer = problem.optimizing_point();
        mpz_class coordinate, divisor;
        assign_r(divisor, answer.divisor(), ROUND_NOT_NEEDED);
        for (dimension_type i = 0; i != dimension; ++i) {
          assign_r(coordinate, answer.coefficient(Variable(i)), ROUND_NOT_NEEDED);
          if (3*coordinate != 2*divisor) return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(box_resource_optima_across_pricing_and_dimensions);
DO_TEST(pending_rows_and_objective_changes_start_with_fresh_range_bounds);
DO_TEST(nonunit_cyclic_pairs_have_literal_rational_optima);
END_MAIN
