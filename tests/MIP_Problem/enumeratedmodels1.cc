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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

#include <algorithm>
#include <array>

namespace {

using Values = std::array<mpq_class, 4>;
using Weights = std::array<int, 5>;

mpq_class ratio(int numerator, int denominator) {
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

enum class Model {
  ODD_CYCLE, SET_PACKING, FACILITY_LINKING, WEIGHTED_CAPACITY,
  EXACT_RESOURCES, BALANCED_FLOW, SIGNED_BALANCE, PARITY_CUT,
  MIXED_CAPACITY, MIXED_WINDOW
};

int lower(Model model) {
  return model == Model::SIGNED_BALANCE ? -2
    : model == Model::MIXED_WINDOW ? -1 : 0;
}

int upper(Model model) {
  return model == Model::ODD_CYCLE || model == Model::SET_PACKING
    || model == Model::FACILITY_LINKING ? 1
    : model == Model::SIGNED_BALANCE || model == Model::MIXED_CAPACITY
      || model == Model::MIXED_WINDOW ? 2 : 3;
}

// Scalar predicates are evaluated directly over exact rationals. They do not
// inspect PPL constraints, its tableau, branch choices or selected vertices.
bool admitted(Model model, const Values& v, bool cut) {
  const auto& a = v.at(0);
  const auto& b = v.at(1);
  const auto& c = v.at(2);
  const auto& d = v.at(3);
  switch (model) {
  case Model::ODD_CYCLE:
    return a+b >= 1 && b+c >= 1 && c+a >= 1 && d == 0;
  case Model::SET_PACKING:
    return a+b <= 1 && b+c <= 1 && c+d <= 1 && d+a <= 1;
  case Model::FACILITY_LINKING:
    return c <= a && d <= a+b && c+d >= 1 && a+b <= 1;
  case Model::WEIGHTED_CAPACITY:
    return 2*a+3*b+5*c+7*d <= 13 && a+b+c+d >= 2;
  case Model::EXACT_RESOURCES:
    return 2*a+3*b+5*c+7*d == 17 && a+c >= 1;
  case Model::BALANCED_FLOW:
    return a+b == c+d && 2*a+c == b+4 && b+d >= 2;
  case Model::SIGNED_BALANCE:
    return a-b+c-d == 1 && 2*a+3*b-c <= 4 && a+d >= -1;
  case Model::PARITY_CUT:
    return 2*a+2*b+4*c+4*d == 6 && (!cut || a+b == 2);
  case Model::MIXED_CAPACITY:
    return 3*a+4*b+5*c+2*d <= 11 && 2*a+b+c >= 1;
  case Model::MIXED_WINDOW:
    return 2*d >= a-2*b+c+1 && 3*d <= 7-2*a+b-c && a+b-c <= 2;
  }
  return false;
}

Constraint_System rows(Model model) {
  const Variable a(0), b(1), c(2), d(3);
  Constraint_System result;
  for (const Variable variable : {a, b, c, d}) {
    const int lo = variable.id() == d.id() && model == Model::MIXED_WINDOW
      ? -2 : lower(model);
    const int hi = variable.id() == d.id()
      && (model == Model::MIXED_CAPACITY || model == Model::MIXED_WINDOW)
      ? 3 : upper(model);
    result.insert(variable >= lo);
    result.insert(variable <= hi);
  }
  switch (model) {
  case Model::ODD_CYCLE:
    result.insert(a+b >= 1); result.insert(b+c >= 1);
    result.insert(c+a >= 1); result.insert(d == 0);
    break;
  case Model::SET_PACKING:
    result.insert(a+b <= 1); result.insert(b+c <= 1);
    result.insert(c+d <= 1); result.insert(d+a <= 1);
    break;
  case Model::FACILITY_LINKING:
    result.insert(c <= a); result.insert(d <= a+b);
    result.insert(c+d >= 1); result.insert(a+b <= 1);
    break;
  case Model::WEIGHTED_CAPACITY:
    result.insert(2*a+3*b+5*c+7*d <= 13);
    result.insert(a+b+c+d >= 2);
    break;
  case Model::EXACT_RESOURCES:
    result.insert(2*a+3*b+5*c+7*d == 17); result.insert(a+c >= 1);
    break;
  case Model::BALANCED_FLOW:
    result.insert(a+b == c+d); result.insert(2*a+c == b+4);
    result.insert(b+d >= 2);
    break;
  case Model::SIGNED_BALANCE:
    result.insert(a-b+c-d == 1); result.insert(2*a+3*b-c <= 4);
    result.insert(a+d >= -1);
    break;
  case Model::PARITY_CUT:
    result.insert(2*a+2*b+4*c+4*d == 6);
    break;
  case Model::MIXED_CAPACITY:
    result.insert(3*a+4*b+5*c+2*d <= 11); result.insert(2*a+b+c >= 1);
    break;
  case Model::MIXED_WINDOW:
    result.insert(2*d >= a-2*b+c+1); result.insert(3*d <= 7-2*a+b-c);
    result.insert(a+b-c <= 2);
    break;
  }
  return result;
}

mpq_class objective(const Values& values, const Weights& weights) {
  mpq_class result(weights.at(4));
  for (std::size_t i = 0; i != values.size(); ++i)
    result += values.at(i)*weights.at(i);
  return result;
}

struct Oracle {
  bool feasible = false;
  mpq_class value;
};

void consider(Oracle& result, const Values& values, const Weights& weights,
              Optimization_Mode mode) {
  const mpq_class value = objective(values, weights);
  if (!result.feasible || (mode == MAXIMIZATION ? value > result.value
                                               : value < result.value))
    result.value = value;
  result.feasible = true;
}

// The four integer-coordinate bounds make this enumeration complete.
// For the two mixed models, fixing a,b,c leaves the exact closed interval
// below for d. A linear function attains an extremum at an endpoint.
Oracle exact_oracle(Model model, const Weights& weights,
                     Optimization_Mode mode, bool cut, bool fourth_integer) {
  Oracle result;
  for (int a = lower(model); a <= upper(model); ++a) {
    for (int b = lower(model); b <= upper(model); ++b) {
      for (int c = lower(model); c <= upper(model); ++c) {
        if (fourth_integer) {
          const int lo = model == Model::MIXED_WINDOW ? -2 : lower(model);
          const int hi = model == Model::MIXED_CAPACITY
            || model == Model::MIXED_WINDOW ? 3 : upper(model);
          for (int d = lo; d <= hi; ++d) {
            const Values values = {{a, b, c, d}};
            if (admitted(model, values, cut))
              consider(result, values, weights, mode);
          }
        }
        else {
          mpq_class lo(0), hi(3);
          if (model == Model::MIXED_CAPACITY) {
            hi = std::min(hi, ratio(11-3*a-4*b-5*c, 2));
          }
          else {
            lo = std::max(mpq_class(-2), ratio(a-2*b+c+1, 2));
            hi = std::min(hi, ratio(7-2*a+b-c, 3));
          }
          if (lo > hi)
            continue;
          for (const mpq_class& d : {lo, hi}) {
            const Values values = {{a, b, c, d}};
            if (admitted(model, values, cut))
              consider(result, values, weights, mode);
          }
        }
      }
    }
  }
  return result;
}

bool check_result(MIP_Problem& problem, Model model, const Weights& weights,
                   Optimization_Mode mode, bool cut, bool fourth_integer) {
  const Oracle expected = exact_oracle(model, weights, mode, cut, fourth_integer);
  const MIP_Problem_Status status = problem.solve();
  if (!problem.OK() || problem.space_dimension() != 4)
    return false;
  if (!expected.feasible)
    return status == UNFEASIBLE_MIP_PROBLEM && !problem.is_satisfiable();
  if (status != OPTIMIZED_MIP_PROBLEM || !problem.is_satisfiable())
    return false;
  const Generator& answer = problem.optimizing_point();
  if (!answer.is_point() || answer.space_dimension() != 4 || !answer.OK())
    return false;
  Values values;
  for (std::size_t i = 0; i != values.size(); ++i) {
    values.at(i) = mpq_class(answer.coefficient(Variable(i)), answer.divisor());
    values.at(i).canonicalize();
    const int lo = i == 3 && model == Model::MIXED_WINDOW ? -2 : lower(model);
    const int hi = i == 3
      && (model == Model::MIXED_CAPACITY || model == Model::MIXED_WINDOW)
      ? 3 : upper(model);
    if (values.at(i) < lo || values.at(i) > hi
        || ((i != 3 || fourth_integer) && values.at(i).get_den() != 1))
      return false;
  }
  // Several models and constant objectives have many optima. Accept every
  // feasible integral witness attaining the exact optimum, not one tie order.
  if (!admitted(model, values, cut)
      || objective(values, weights) != expected.value)
    return false;
  Coefficient numerator, denominator;
  problem.optimal_value(numerator, denominator);
  if (denominator <= 0 || numerator*expected.value.get_den()
      != denominator*expected.value.get_num())
    return false;
  Coefficient evaluated_numerator, evaluated_denominator;
  problem.evaluate_objective_function(answer, evaluated_numerator,
                                       evaluated_denominator);
  return evaluated_denominator > 0
    && evaluated_numerator*expected.value.get_den()
       == evaluated_denominator*expected.value.get_num();
}

bool check_model(Model model) {
  const Variable a(0), b(1), c(2), d(3);
  const Constraint_System constraints = rows(model);
  const bool mixed = model == Model::MIXED_CAPACITY || model == Model::MIXED_WINDOW;
  const std::array<Weights, 3> objectives = {{{{2, -3, 5, 1, 7}},
                                             {{-5, 4, -1, 3, -2}},
                                             {{0, 0, 0, 0, 11}}}};
  for (const auto pricing : {MIP_Problem::PRICING_TEXTBOOK,
                             MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                             MIP_Problem::PRICING_STEEPEST_EDGE_EXACT}) {
    MIP_Problem problem(4, constraints, Linear_Expression(0), MAXIMIZATION);
    Variables_Set integers(a, c);
    if (!mixed)
      integers.insert(d);
    problem.add_to_integer_space_dimensions(integers);
    problem.set_control_parameter(pricing);
    for (const bool fourth_integer : {false, true}) {
      if (!mixed && !fourth_integer)
        continue;
      if (fourth_integer)
        problem.add_to_integer_space_dimensions(Variables_Set(d));
      for (const Weights& weights : objectives) {
        Linear_Expression expression(weights.at(4));
        for (std::size_t i = 0; i != 4; ++i)
          expression += weights.at(i)*Variable(i);
        problem.set_objective_function(expression);
        for (const auto mode : {MAXIMIZATION, MINIMIZATION}) {
          problem.set_optimization_mode(mode);
          if (!check_result(problem, model, weights, mode, false, fourth_integer)) {
            nout << "model=" << static_cast<int>(model) << " pricing=" << pricing
                 << " mode=" << mode << " fourth integral=" << fourth_integer
                 << std::endl;
            return false;
          }
        }
        if (!problem.objective_function().is_equal_to(expression))
          return false;
      }
    }
    if (model == Model::PARITY_CUT) {
      // Before the cut, (3,0,0,0) is feasible. Afterwards, substitution
      // gives 4+4(c+d)=6, impossible for integral c,d.
      problem.add_constraint(a+b == 2);
      if (!check_result(problem, model, objectives.at(0), MINIMIZATION,
                         true, true))
        return false;
    }
    if (problem.get_control_parameter(MIP_Problem::PRICING) != pricing
        || !problem.OK())
      return false;
  }
  return true;
}

bool binary_odd_cycle_cover_optima() { return check_model(Model::ODD_CYCLE); }
bool binary_set_packing_optima() { return check_model(Model::SET_PACKING); }
bool binary_facility_linking_optima() { return check_model(Model::FACILITY_LINKING); }
bool integer_weighted_capacity_optima() { return check_model(Model::WEIGHTED_CAPACITY); }
bool integer_exact_resource_residues() { return check_model(Model::EXACT_RESOURCES); }
bool integer_balanced_flow_optima() { return check_model(Model::BALANCED_FLOW); }
bool integer_signed_balance_optima() { return check_model(Model::SIGNED_BALANCE); }
bool integer_infeasible_parity_after_feasible_cut() { return check_model(Model::PARITY_CUT); }
bool mixed_weighted_capacity_endpoints() { return check_model(Model::MIXED_CAPACITY); }
bool mixed_two_sided_window_endpoints() { return check_model(Model::MIXED_WINDOW); }

} // namespace

BEGIN_MAIN
  DO_TEST(binary_odd_cycle_cover_optima);
  DO_TEST(binary_set_packing_optima);
  DO_TEST(binary_facility_linking_optima);
  DO_TEST(integer_weighted_capacity_optima);
  DO_TEST(integer_exact_resource_residues);
  DO_TEST(integer_balanced_flow_optima);
  DO_TEST(integer_signed_balance_optima);
  DO_TEST(integer_infeasible_parity_after_feasible_cut);
  DO_TEST(mixed_weighted_capacity_endpoints);
  DO_TEST(mixed_two_sided_window_endpoints);
END_MAIN
