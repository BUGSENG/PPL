/* Exact oracles for bounded integer and mixed optimization models.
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
#include "coefficient_test.hh"

#include <algorithm>
#include <array>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
using Values = std::array<mpq_class, 4>;
/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
using Weights = std::array<int, 5>;

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
mpq_class
ratio(int numerator, int denominator) {
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
enum class Model {
  ODD_CYCLE,
  SET_PACKING,
  FACILITY_LINKING,
  WEIGHTED_CAPACITY,
  EXACT_RESOURCES,
  BALANCED_FLOW,
  SIGNED_BALANCE,
  PARITY_CUT,
  MIXED_CAPACITY,
  MIXED_WINDOW
};

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
int
lower(Model model) {
  return model == Model::SIGNED_BALANCE ? -2
         : model == Model::MIXED_WINDOW ? -1
                                        : 0;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
int
upper(Model model) {
  return model == Model::ODD_CYCLE || model == Model::SET_PACKING ||
             model == Model::FACILITY_LINKING
           ? 1
         : model == Model::SIGNED_BALANCE || model == Model::MIXED_CAPACITY ||
             model == Model::MIXED_WINDOW
           ? 2
           : 3;
}

// Scalar predicates are evaluated directly over exact rationals. They do not
// inspect PPL constraints, its tableau, branch choices or selected vertices.
/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
admitted(Model model, const Values& v, bool cut) {
  const auto& a = v.at(0);
  const auto& b = v.at(1);
  const auto& c = v.at(2);
  const auto& d = v.at(3);
  switch (model) {
  case Model::ODD_CYCLE:
    return a + b >= 1 && b + c >= 1 && c + a >= 1 && d == 0;
  case Model::SET_PACKING:
    return a + b <= 1 && b + c <= 1 && c + d <= 1 && d + a <= 1;
  case Model::FACILITY_LINKING:
    return c <= a && d <= a + b && c + d >= 1 && a + b <= 1;
  case Model::WEIGHTED_CAPACITY:
    return 2 * a + 3 * b + 5 * c + 7 * d <= 13 && a + b + c + d >= 2;
  case Model::EXACT_RESOURCES:
    return 2 * a + 3 * b + 5 * c + 7 * d == 17 && a + c >= 1;
  case Model::BALANCED_FLOW:
    return a + b == c + d && 2 * a + c == b + 4 && b + d >= 2;
  case Model::SIGNED_BALANCE:
    return a - b + c - d == 1 && 2 * a + 3 * b - c <= 4 && a + d >= -1;
  case Model::PARITY_CUT:
    return 2 * a + 2 * b + 4 * c + 4 * d == 6 && (!cut || a + b == 2);
  case Model::MIXED_CAPACITY:
    return 3 * a + 4 * b + 5 * c + 2 * d <= 11 && 2 * a + b + c >= 1;
  case Model::MIXED_WINDOW:
    return 2 * d >= a - 2 * b + c + 1 && 3 * d <= 7 - 2 * a + b - c &&
           a + b - c <= 2;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
Constraint_System
rows(Model model) {
  const Variable a(0), b(1), c(2), d(3);
  Constraint_System result;
  for (const Variable variable : {a, b, c, d}) {
    const int lo = variable.id() == d.id() && model == Model::MIXED_WINDOW
                     ? -2
                     : lower(model);
    const int hi =
      variable.id() == d.id() &&
          (model == Model::MIXED_CAPACITY || model == Model::MIXED_WINDOW)
        ? 3
        : upper(model);
    result.insert(variable >= lo);
    result.insert(variable <= hi);
  }
  switch (model) {
  case Model::ODD_CYCLE:
    result.insert(a + b >= 1);
    result.insert(b + c >= 1);
    result.insert(c + a >= 1);
    result.insert(d == 0);
    break;
  case Model::SET_PACKING:
    result.insert(a + b <= 1);
    result.insert(b + c <= 1);
    result.insert(c + d <= 1);
    result.insert(d + a <= 1);
    break;
  case Model::FACILITY_LINKING:
    result.insert(c <= a);
    result.insert(d <= a + b);
    result.insert(c + d >= 1);
    result.insert(a + b <= 1);
    break;
  case Model::WEIGHTED_CAPACITY:
    result.insert(2 * a + 3 * b + 5 * c + 7 * d <= 13);
    result.insert(a + b + c + d >= 2);
    break;
  case Model::EXACT_RESOURCES:
    result.insert(2 * a + 3 * b + 5 * c + 7 * d == 17);
    result.insert(a + c >= 1);
    break;
  case Model::BALANCED_FLOW:
    result.insert(a + b == c + d);
    result.insert(2 * a + c == b + 4);
    result.insert(b + d >= 2);
    break;
  case Model::SIGNED_BALANCE:
    result.insert(a - b + c - d == 1);
    result.insert(2 * a + 3 * b - c <= 4);
    result.insert(a + d >= -1);
    break;
  case Model::PARITY_CUT:
    result.insert(2 * a + 2 * b + 4 * c + 4 * d == 6);
    break;
  case Model::MIXED_CAPACITY:
    result.insert(3 * a + 4 * b + 5 * c + 2 * d <= 11);
    result.insert(2 * a + b + c >= 1);
    break;
  case Model::MIXED_WINDOW:
    result.insert(2 * d >= a - 2 * b + c + 1);
    result.insert(3 * d <= 7 - 2 * a + b - c);
    result.insert(a + b - c <= 2);
    break;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
mpq_class
objective(const Values& values, const Weights& weights) {
  mpq_class result(weights.at(4));
  for (std::size_t i = 0; i != values.size(); ++i) {
    result += values.at(i) * weights.at(i);
  }
  return result;
}

/* @verifies PPL-SPEC-001476
   @verifies PPL-SPEC-001480 */
struct Oracle {
  bool feasible = false;
  mpq_class value;
};

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
void
consider(Oracle& result, const Values& values, const Weights& weights,
         Optimization_Mode mode) {
  const mpq_class value = objective(values, weights);
  if (!result.feasible ||
      (mode == MAXIMIZATION ? value > result.value : value < result.value)) {
    result.value = value;
  }
  result.feasible = true;
}

// The four integer-coordinate bounds make this enumeration complete.
// For the two mixed models, fixing a,b,c leaves the exact closed interval
// below for d. A linear function attains an extremum at an endpoint.
/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
Oracle
exact_oracle(Model model, const Weights& weights, Optimization_Mode mode,
             bool cut, bool fourth_integer) {
  Oracle result;
  for (int a = lower(model); a <= upper(model); ++a) {
    for (int b = lower(model); b <= upper(model); ++b) {
      for (int c = lower(model); c <= upper(model); ++c) {
        if (fourth_integer) {
          const int lo = model == Model::MIXED_WINDOW ? -2 : lower(model);
          const int hi =
            model == Model::MIXED_CAPACITY || model == Model::MIXED_WINDOW
              ? 3
              : upper(model);
          for (int d = lo; d <= hi; ++d) {
            const Values values = {{a, b, c, d}};
            if (admitted(model, values, cut)) {
              consider(result, values, weights, mode);
            }
          }
        } else {
          mpq_class lo(0), hi(3);
          if (model == Model::MIXED_CAPACITY) {
            hi = std::min(hi, ratio(11 - 3 * a - 4 * b - 5 * c, 2));
          } else {
            lo = std::max(mpq_class(-2), ratio(a - 2 * b + c + 1, 2));
            hi = std::min(hi, ratio(7 - 2 * a + b - c, 3));
          }
          if (lo > hi) {
            continue;
          }
          for (const mpq_class& d : {lo, hi}) {
            const Values values = {{a, b, c, d}};
            if (admitted(model, values, cut)) {
              consider(result, values, weights, mode);
            }
          }
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
check_result(MIP_Problem& problem, Model model, const Weights& weights,
             Optimization_Mode mode, bool cut, bool fourth_integer) {
  const Oracle expected =
    exact_oracle(model, weights, mode, cut, fourth_integer);
  const MIP_Problem_Status status = problem.solve();
  if (!problem.OK() || problem.space_dimension() != 4) {
    return false;
  }
  if (!expected.feasible) {
    return status == UNFEASIBLE_MIP_PROBLEM && !problem.is_satisfiable();
  }
  if (status != OPTIMIZED_MIP_PROBLEM || !problem.is_satisfiable()) {
    return false;
  }
  const Generator& answer = problem.optimizing_point();
  if (!answer.is_point() || answer.space_dimension() != 4 || !answer.OK()) {
    return false;
  }
  Values values;
  for (std::size_t i = 0; i != values.size(); ++i) {
    if (assign_r(values.at(i).get_num(), answer.coefficient(Variable(i)),
                 ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(values.at(i).get_den(), answer.divisor(),
                 ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    values.at(i).canonicalize();
    const int lo = i == 3 && model == Model::MIXED_WINDOW ? -2 : lower(model);
    const int hi = i == 3 && (model == Model::MIXED_CAPACITY ||
                              model == Model::MIXED_WINDOW)
                     ? 3
                     : upper(model);
    if (values.at(i) < lo || values.at(i) > hi ||
        ((i != 3 || fourth_integer) && values.at(i).get_den() != 1)) {
      return false;
    }
  }
  // Several models and constant objectives have many optima. Accept every
  // feasible integral witness attaining the exact optimum, not one tie order.
  if (!admitted(model, values, cut) ||
      objective(values, weights) != expected.value) {
    return false;
  }
  Coefficient numerator, denominator;
  problem.optimal_value(numerator, denominator);
  if (denominator <= 0
      || MIP_Coefficient_Test::integer(numerator) * expected.value.get_den()
           != MIP_Coefficient_Test::integer(denominator)
              * expected.value.get_num()) {
    return false;
  }
  Coefficient evaluated_numerator, evaluated_denominator;
  problem.evaluate_objective_function(answer, evaluated_numerator,
                                      evaluated_denominator);
  return evaluated_denominator > 0 &&
         MIP_Coefficient_Test::integer(evaluated_numerator)
           * expected.value.get_den()
         == MIP_Coefficient_Test::integer(evaluated_denominator)
            * expected.value.get_num();
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
check_model(Model model) {
  const Variable a(0), b(1), c(2), d(3);
  const Constraint_System constraints = rows(model);
  const bool mixed =
    model == Model::MIXED_CAPACITY || model == Model::MIXED_WINDOW;
  const std::array<Weights, 3> objectives = {
    {{{2, -3, 5, 1, 7}}, {{-5, 4, -1, 3, -2}}, {{0, 0, 0, 0, 11}}}};
  for (const auto pricing : {MIP_Problem::PRICING_TEXTBOOK,
                             MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                             MIP_Problem::PRICING_STEEPEST_EDGE_EXACT}) {
    MIP_Problem problem(4, constraints, Linear_Expression(0), MAXIMIZATION);
    Variables_Set integers(a, c);
    if (!mixed) {
      integers.insert(d);
    }
    problem.add_to_integer_space_dimensions(integers);
    problem.set_control_parameter(pricing);
    for (const bool fourth_integer : {false, true}) {
      if (!mixed && !fourth_integer) {
        continue;
      }
      if (fourth_integer) {
        problem.add_to_integer_space_dimensions(Variables_Set(d));
      }
      for (const Weights& weights : objectives) {
        Linear_Expression expression(weights.at(4));
        for (std::size_t i = 0; i != 4; ++i) {
          expression += weights.at(i) * Variable(i);
        }
        problem.set_objective_function(expression);
        for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
          problem.set_optimization_mode(mode);
          if (!check_result(problem, model, weights, mode, false,
                            fourth_integer)) {
            nout << "model=" << static_cast<int>(model)
                 << " pricing=" << pricing << " mode=" << mode
                 << " fourth integral=" << fourth_integer << std::endl;
            return false;
          }
        }
        if (!problem.objective_function().is_equal_to(expression)) {
          return false;
        }
      }
    }
    if (model == Model::PARITY_CUT) {
      // Before the cut, (3,0,0,0) is feasible. Afterwards, substitution
      // gives 4+4(c+d)=6, impossible for integral c,d.
      problem.add_constraint(a + b == 2);
      if (!check_result(problem, model, objectives.at(0), MINIMIZATION, true,
                        true)) {
        return false;
      }
    }
    if (problem.get_control_parameter(MIP_Problem::PRICING) != pricing ||
        !problem.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
binary_odd_cycle_cover_optima() {
  return check_model(Model::ODD_CYCLE);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
binary_set_packing_optima() {
  return check_model(Model::SET_PACKING);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
binary_facility_linking_optima() {
  return check_model(Model::FACILITY_LINKING);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
integer_weighted_capacity_optima() {
  return check_model(Model::WEIGHTED_CAPACITY);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
integer_exact_resource_residues() {
  return check_model(Model::EXACT_RESOURCES);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
integer_balanced_flow_optima() {
  return check_model(Model::BALANCED_FLOW);
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
integer_signed_balance_optima() {
  return check_model(Model::SIGNED_BALANCE);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
integer_infeasible_parity_after_feasible_cut() {
  return check_model(Model::PARITY_CUT);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
mixed_weighted_capacity_endpoints() {
  return check_model(Model::MIXED_CAPACITY);
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001467
  @verifies PPL-SPEC-001473
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
mixed_two_sided_window_endpoints() {
  return check_model(Model::MIXED_WINDOW);
}

// A bounded two-dimensional half-plane model has an independent exact oracle:
// continuous optima occur at intersections of two boundary lines; fixing one
// integral coordinate leaves a closed interval; two integral coordinates need
// only the 25 points in [-2,2]^2. Extra PPL coordinates are unconstrained and
// absent from the objective, so they cannot affect feasibility or the
// optimum.
/* @verifies PPL-SPEC-001476
   @verifies PPL-SPEC-001480 */
struct Plane_Row {
  int a, b, c;
};

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
using Plane_Point = std::array<mpq_class, 2>;
/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
using Plane_Objective = std::array<int, 3>;

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
std::vector<Plane_Row>
plane_rows(unsigned family, int c) {
  std::vector<Plane_Row> result = {
    {1, 0, 2}, {-1, 0, 2}, {0, 1, 2}, {0, -1, 2}};
  switch (family) {
  case 0:
    result.push_back({2, 3, c});
    result.push_back({3, -2, c + 1});
    break;
  case 1:
    result.push_back({3, -2, c});
    result.push_back({-2, -3, 1 - c});
    break;
  case 2:
    result.push_back({1, 2, c});
    result.push_back({2, 4, 2 * c + 1});
    break;
  case 3:
    result.push_back({2, -3, c});
    result.push_back({-2, 3, -c + 1});
    break;
  case 4:
    result.push_back({2, 3, c});
    result.push_back({-2, -3, -c});
    result.push_back({1, -1, 1});
    break;
  case 5:
    result.push_back({1, 1, c});
    result.push_back({-2, -2, -2 * c});
    result.push_back({0, 0, 0});
    break;
  case 6:
    result.push_back({0, 0, c});
    result.push_back({1, -2, 1});
    break;
  case 7:
    result.push_back({2, 0, c});
    result.push_back({-2, 0, -c});
    result.push_back({0, 3, c + 1});
    result.push_back({0, -3, -c - 1});
    break;
  case 8:
    result.push_back({3, 2, c});
    result.push_back({5, 3, c + 1});
    break;
  case 9:
    result.push_back({1, 0, c});
    result.push_back({0, -2, c + 1});
    result.push_back({2, -3, 2 - c});
    break;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
mpq_class
plane_ratio(int n, int d) {
  if (d < 0) {
    n = -n;
    d = -d;
  }
  return ratio(n, d);
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
plane_admitted(const std::vector<Plane_Row>& rows, const Plane_Point& p) {
  for (const auto& r : rows) {
    if (r.a * p.at(0) + r.b * p.at(1) > r.c) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
mpq_class
plane_value(const Plane_Point& p, const Plane_Objective& objective) {
  return objective.at(0) * p.at(0) + objective.at(1) * p.at(1) +
         objective.at(2);
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
Oracle
plane_oracle(const std::vector<Plane_Row>& rows, unsigned integer_mask,
             const Plane_Objective& objective, Optimization_Mode mode) {
  Oracle result;
  const auto consider_point = [&](const Plane_Point& p) {
    if (!plane_admitted(rows, p)) {
      return;
    }
    const mpq_class value = plane_value(p, objective);
    if (!result.feasible || (mode == MAXIMIZATION ? value > result.value
                                                  : value < result.value)) {
      result.value = value;
    }
    result.feasible = true;
  };
  if (integer_mask == 0) {
    for (std::size_t i = 0; i != rows.size(); ++i) {
      for (std::size_t j = i + 1; j != rows.size(); ++j) {
        const Plane_Row& r = rows.at(i);
        const Plane_Row& s = rows.at(j);
        const int determinant = r.a * s.b - s.a * r.b;
        if (determinant != 0) {
          consider_point({{plane_ratio(r.c * s.b - s.c * r.b, determinant),
                           plane_ratio(r.a * s.c - s.a * r.c, determinant)}});
        }
      }
    }
  } else if (integer_mask == 3) {
    for (int x = -2; x <= 2; ++x) {
      for (int y = -2; y <= 2; ++y) {
        consider_point({{x, y}});
      }
    }
  } else {
    const bool x_integer = integer_mask == 1;
    for (int fixed = -2; fixed <= 2; ++fixed) {
      mpq_class lo(-2), hi(2);
      bool feasible = true;
      for (const Plane_Row& r : rows) {
        const int a = x_integer ? r.a : r.b;
        const int b = x_integer ? r.b : r.a;
        if (b == 0) {
          if (a * fixed > r.c) {
            feasible = false;
            break;
          }
        } else {
          const mpq_class bound = plane_ratio(r.c - a * fixed, b);
          if (b > 0) {
            hi = std::min(hi, bound);
          } else {
            lo = std::max(lo, bound);
          }
        }
      }
      if (feasible && lo <= hi) {
        for (const mpq_class& free : {lo, hi}) {
          consider_point(x_integer ? Plane_Point{{fixed, free}}
                                   : Plane_Point{{free, fixed}});
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
plane_coefficient(mpq_class& out, const Coefficient& value) {
  return assign_r(out, value, ROUND_NOT_NEEDED) == V_EQ;
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
check_plane_result(MIP_Problem& problem, const std::vector<Plane_Row>& rows,
                   unsigned integer_mask, const Plane_Objective& objective,
                   Optimization_Mode mode, const Variable& x,
                   const Variable& y, dimension_type dimension) {
  const Oracle expected = plane_oracle(rows, integer_mask, objective, mode);
  const MIP_Problem_Status status = problem.solve();
  if (!problem.OK() || problem.space_dimension() != dimension) {
    return false;
  }
  if (!expected.feasible) {
    return status == UNFEASIBLE_MIP_PROBLEM && !problem.is_satisfiable();
  }
  if (status != OPTIMIZED_MIP_PROBLEM || !problem.is_satisfiable()) {
    return false;
  }
  const Generator& point = problem.optimizing_point();
  mpq_class divisor, px, py;
  if (!point.is_point() || !point.OK() ||
      point.space_dimension() != dimension ||
      !plane_coefficient(divisor, point.divisor()) || divisor <= 0 ||
      !plane_coefficient(px, point.coefficient(x)) ||
      !plane_coefficient(py, point.coefficient(y))) {
    return false;
  }
  px /= divisor;
  py /= divisor;
  if (((integer_mask & 1) != 0 && px.get_den() != 1) ||
      ((integer_mask & 2) != 0 && py.get_den() != 1) ||
      !plane_admitted(rows, {{px, py}}) ||
      plane_value({{px, py}}, objective) != expected.value) {
    return false;
  }
  Coefficient numerator, denominator;
  mpq_class n, d;
  problem.optimal_value(numerator, denominator);
  if (!plane_coefficient(n, numerator) ||
      !plane_coefficient(d, denominator) || d <= 0 ||
      n / d != expected.value) {
    return false;
  }
  problem.evaluate_objective_function(point, numerator, denominator);
  return plane_coefficient(n, numerator) &&
         plane_coefficient(d, denominator) && d > 0 &&
         n / d == expected.value;
}

/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
bounded_plane_pricing_matrix(unsigned family) {
  const std::array<Plane_Objective, 4> objectives = {
    {{{1, -1, 1}}, {{2, 3, -2}}, {{-3, 2, 0}}, {{0, 0, 3}}}};
  const MIP_Problem::Control_Parameter_Value pricings[] = {
    MIP_Problem::PRICING_TEXTBOOK, MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
    MIP_Problem::PRICING_STEEPEST_EDGE_EXACT};
  for (int c = -2; c <= 2; ++c) {
    const std::vector<Plane_Row> rows = plane_rows(family, c);
    const bool padded = c % 2 != 0;
    const dimension_type dimension = padded ? 4 : 2;
    const Variable x(padded ? 3 : 0), y(padded ? 0 : 1);
    for (unsigned integer_mask = 0; integer_mask != 4; ++integer_mask) {
      for (const auto pricing : pricings) {
        MIP_Problem problem(dimension);
        problem.set_control_parameter(pricing);
        // Prepare a cached box optimum or cached feasibility before the new
        // rows and integrality are pending. All three histories are public.
        for (std::size_t i = 0; i != 4; ++i) {
          const Plane_Row& r = rows.at(i);
          problem.add_constraint(r.a * x + r.b * y <= r.c);
        }
        if ((c + 2) % 3 == 1) {
          problem.set_objective_function(x - y);
          if (problem.solve() != OPTIMIZED_MIP_PROBLEM) {
            return false;
          }
        } else if ((c + 2) % 3 == 2 && !problem.is_satisfiable()) {
          return false;
        }
        Variables_Set integers;
        if ((integer_mask & 1) != 0) {
          integers.insert(x);
        }
        if ((integer_mask & 2) != 0) {
          integers.insert(y);
        }
        problem.add_to_integer_space_dimensions(integers);
        // Alternate insertion direction without changing the scalar model.
        for (std::size_t i = 4; i != rows.size(); ++i) {
          const Plane_Row& r = rows.at(c < 0 ? rows.size() + 3 - i : i);
          problem.add_constraint(r.a * x + r.b * y <= r.c);
        }
        for (const Plane_Objective& objective : objectives) {
          problem.set_objective_function(
            objective.at(0) * x + objective.at(1) * y + objective.at(2));
          for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
            problem.set_optimization_mode(mode);
            if (!check_plane_result(problem, rows, integer_mask, objective,
                                    mode, x, y, dimension)) {
              nout << "half-plane family=" << family << " c=" << c
                   << " integers=" << integer_mask << " pricing=" << pricing
                   << " mode=" << mode << " objective=" << objective.at(0)
                   << ',' << objective.at(1) << ',' << objective.at(2)
                   << endl;
              return false;
            }
          }
        }
        if (problem.get_control_parameter(MIP_Problem::PRICING) != pricing) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
oblique_plane_optima_match_exact_vertex_and_slice_oracles() {
  return bounded_plane_pricing_matrix(0);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
reflected_plane_optima_match_exact_vertex_and_slice_oracles() {
  return bounded_plane_pricing_matrix(1);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
parallel_rows_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(2);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
thin_strips_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(3);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
oblique_equalities_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(4);
}

/*!
  \brief Check dependent equalities preserve mixed integer pricing answers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001480
*/
bool
dependent_equalities_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(5);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
constant_rows_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(6);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
fractional_singletons_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(7);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
near_parallel_rows_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(8);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
axis_cuts_preserve_mixed_integer_pricing_answers() {
  return bounded_plane_pricing_matrix(9);
}

/*! \brief Checks profile admission without relying on solver arithmetic.

    Wrong results remain failures, exact successes remain successes, and
    only a narrower checked profile admits an overflow exception. Native
    fixtures below their completion width must not invoke their callback.

  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001480
*/
bool
coefficient_profile_preserves_test_outcomes() {
  bool called = false;
  auto wrong = MIP_Coefficient_Test::coefficient_case<1>([&] {
    called = true;
    return false;
  });
  if (wrong() || !called) return false;
  auto correct = MIP_Coefficient_Test::coefficient_case<64>([] {
    return true;
  });
  if (!correct()) return false;
  called = false;
  auto overflow = MIP_Coefficient_Test::coefficient_case<64>([&]() -> bool {
    called = true;
    throw std::overflow_error("coefficient profile control");
  });
  bool propagated = false;
  try {
    if (!overflow()) return false;
  }
  catch (const std::overflow_error&) {
    propagated = true;
  }
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS < 64
  if (called || propagated) return false;
#elif defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS < 64
  if (!called || propagated) return false;
#else
  if (!called || !propagated) return false;
#endif
  auto other = MIP_Coefficient_Test::coefficient_case<1>([]() -> bool {
    throw std::logic_error("coefficient profile control");
  });
  try {
    other();
  }
  catch (const std::logic_error&) {
    return true;
  }
  return false;
}

} // namespace

BEGIN_MAIN
DO_TEST(coefficient_profile_preserves_test_outcomes);
DO_TEST_COEFFICIENT_PROFILE(binary_odd_cycle_cover_optima, 16);
DO_TEST_COEFFICIENT_PROFILE(binary_set_packing_optima, 16);
DO_TEST_COEFFICIENT_PROFILE(binary_facility_linking_optima, 16);
DO_TEST_COEFFICIENT_PROFILE(integer_weighted_capacity_optima, 32);
DO_TEST_COEFFICIENT_PROFILE(integer_exact_resource_residues, 32);
DO_TEST_COEFFICIENT_PROFILE(integer_balanced_flow_optima, 16);
DO_TEST_COEFFICIENT_PROFILE(integer_signed_balance_optima, 16);
DO_TEST_COEFFICIENT_PROFILE(integer_infeasible_parity_after_feasible_cut, 16);
DO_TEST_COEFFICIENT_PROFILE(mixed_weighted_capacity_endpoints, 32);
DO_TEST_COEFFICIENT_PROFILE(mixed_two_sided_window_endpoints, 32);
DO_TEST_COEFFICIENT_PROFILE(oblique_plane_optima_match_exact_vertex_and_slice_oracles, 32);
DO_TEST_COEFFICIENT_PROFILE(reflected_plane_optima_match_exact_vertex_and_slice_oracles, 32);
DO_TEST_COEFFICIENT_PROFILE(parallel_rows_preserve_mixed_integer_pricing_answers, 16);
DO_TEST_COEFFICIENT_PROFILE(thin_strips_preserve_mixed_integer_pricing_answers, 16);
DO_TEST_COEFFICIENT_PROFILE(oblique_equalities_preserve_mixed_integer_pricing_answers, 32);
DO_TEST(dependent_equalities_preserve_mixed_integer_pricing_answers);
DO_TEST_COEFFICIENT_PROFILE(constant_rows_preserve_mixed_integer_pricing_answers, 16);
DO_TEST_COEFFICIENT_PROFILE(fractional_singletons_preserve_mixed_integer_pricing_answers, 16);
DO_TEST_COEFFICIENT_PROFILE(near_parallel_rows_preserve_mixed_integer_pricing_answers, 16);
DO_TEST_COEFFICIENT_PROFILE(axis_cuts_preserve_mixed_integer_pricing_answers, 16);
END_MAIN
