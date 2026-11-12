/* Exact semantic checking for ppl_pips.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the Free
Software Foundation; version 3 of the License only. The PPL is distributed WITHOUT ANY WARRANTY; without
even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. See the GNU Affero General Public License for more details.
You should have received a copy of the GNU Affero General Public License along
with the PPL; see the file COPYING. If not, see <https://www.gnu.org/licenses/>.
*/

#include "ppl_pips_check.hh"
#include <ranges>

#include <isl/ctx.h>
#include <isl/map.h>
#include <isl/options.h>
#include <isl/point.h>
#include <isl/set.h>
#include <isl/val.h>

#include <climits>
#include <cstdlib>
#include <limits>
#include <sstream>
#include <utility>

namespace PPL_PIPS_Check {
namespace {

namespace PPL = Parma_Polyhedra_Library;

struct Context_Deleter {
  void operator()(isl_ctx* p) const { isl_ctx_free(p); }
};
struct Set_Deleter {
  void operator()(isl_set* p) const { isl_set_free(p); }
};
struct Map_Deleter {
  void operator()(isl_map* p) const { isl_map_free(p); }
};
struct Point_Deleter {
  void operator()(isl_point* p) const { isl_point_free(p); }
};
struct Value_Deleter {
  void operator()(isl_val* p) const { isl_val_free(p); }
};
struct String_Deleter {
  void operator()(char* p) const { std::free(p); }
};

typedef std::unique_ptr<isl_ctx, Context_Deleter> Context;
typedef std::unique_ptr<isl_set, Set_Deleter> Set;
typedef std::unique_ptr<isl_map, Map_Deleter> Map;
typedef std::unique_ptr<isl_point, Point_Deleter> Point;
typedef std::unique_ptr<isl_val, Value_Deleter> Value;
typedef std::unique_ptr<char, String_Deleter> String;

class Invalid : public std::runtime_error {
public:
  explicit Invalid(const std::string& text) : std::runtime_error(text) {}
};

class Inconclusive : public std::runtime_error {
public:
  explicit Inconclusive(const std::string& text) : std::runtime_error(text) {}
};

void
isl_failure(isl_ctx* ctx, const char* stage) {
  std::string text = "ISL check inconclusive while ";
  text += stage;
  const char* reason = isl_ctx_last_error_msg(ctx);
  if (reason != nullptr) {
    text += ": ";
    text += reason;
  }
  throw Inconclusive(text);
}

void
check_error(isl_ctx* ctx, const char* stage) {
  if (isl_ctx_last_error(ctx) != isl_error_none) {
    isl_failure(ctx, stage);
  }
}

Set
checked_set(isl_set* value, isl_ctx* ctx, const char* stage) {
  Set result(value);
  if (!result) {
    isl_failure(ctx, stage);
  }
  check_error(ctx, stage);
  return result;
}

bool
checked_bool(isl_bool value, isl_ctx* ctx, const char* stage) {
  if (value == isl_bool_error) {
    isl_failure(ctx, stage);
  }
  check_error(ctx, stage);
  return value == isl_bool_true;
}

std::string
join(const std::vector<std::string>& parts, const char* separator) {
  std::string result;
  for (const std::string& part : parts) {
    if (!result.empty()) {
      result += separator;
    }
    result += part;
  }
  return result;
}

std::string
conjunction(const std::vector<std::string>& parts) {
  return parts.empty() ? "true" : "(" + join(parts, " and ") + ")";
}

std::string
integer_affine(const std::vector<mpz_class>& coefficients,
               const std::vector<std::string>& names) {
  if (coefficients.size() != names.size() + 1) {
    throw Invalid("affine expression has an invalid number of coefficients");
  }
  std::ostringstream out;
  out << coefficients.back();
  for (std::size_t i = 0; i < names.size(); ++i) {
    const mpz_class& coefficient = coefficients[i];
    if (coefficient != 0) {
      if (coefficient > 0) {
        out << '+';
      }
      out << coefficient << "*(" << names[i] << ')';
    }
  }
  return out.str();
}

struct Rational_Affine {
  std::string numerator;
  mpz_class denominator;
};

Rational_Affine
rational_affine(const Affine& expression,
                const std::vector<std::string>& names) {
  if (expression.coefficients.size() != names.size() + 1) {
    throw Invalid("reference expression has an invalid number of coefficients");
  }
  std::vector<mpq_class> coefficients = expression.coefficients;
  mpz_class denominator = 1;
  for (mpq_class& coefficient : coefficients) {
    if (coefficient.get_den() == 0) {
      throw Invalid("reference contains a zero rational denominator");
    }
    coefficient.canonicalize();
    mpz_lcm(denominator.get_mpz_t(), denominator.get_mpz_t(),
            coefficient.get_den().get_mpz_t());
  }
  std::vector<mpz_class> scaled;
  for (const mpq_class& coefficient : coefficients) {
    scaled.push_back((denominator/coefficient.get_den())*coefficient.get_num());
  }
  return {integer_affine(scaled, names), denominator};
}

struct Reference_Formula {
  std::string graph;
  std::string claimed_domain;
};

std::string
quantify(const std::vector<std::string>& locals,
          const std::vector<std::string>& definitions, const std::string& body) {
  if (locals.empty()) {
    return body;
  }
  std::vector<std::string> conditions = definitions;
  conditions.push_back(body);
  return "exists (" + join(locals, ",") + " : "
    + conjunction(conditions) + ")";
}

void
define_floor(std::vector<std::string>& conditions, const std::string& local,
              const std::string& numerator, const std::string& denominator) {
  conditions.push_back("(" + denominator + "*" + local + "<=("
                        + numerator + "))");
  conditions.push_back("((" + numerator + ")<" + denominator
                        + "*(" + local + "+1))");
}

Reference_Formula
reference_formula(const Node& node, std::vector<std::string> names,
                  const std::vector<std::string>& variables,
                  std::size_t& next_local, unsigned depth = 0) {
  if (depth > 256) {
    throw Invalid("reference tree exceeds the checker's nesting limit");
  }
  std::vector<std::string> locals, definitions;
  for (const Definition& definition : node.definitions) {
    if (definition.rank != names.size() || definition.denominator <= 0) {
      throw Invalid("reference has an invalid local parameter definition");
    }
    const Rational_Affine value = rational_affine(definition.numerator, names);
    const mpz_class denominator = value.denominator*definition.denominator;
    const std::string local = "r" + std::to_string(next_local++);
    define_floor(definitions, local, value.numerator, denominator.get_str());
    locals.push_back(local);
    names.push_back(local);
  }
  const auto scoped = [&](Reference_Formula result) {
    result.graph = quantify(locals, definitions, result.graph);
    result.claimed_domain = quantify(locals, definitions, result.claimed_domain);
    return result;
  };
  switch (node.kind) {
  case Node::INFEASIBLE:
    return scoped({"false", "false"});
  case Node::SOLUTION:
    {
      if (node.values.size() != variables.size()) {
        throw Invalid("reference solution has an invalid tuple size");
      }
      std::vector<std::string> equations;
      for (std::size_t i = 0; i < variables.size(); ++i) {
        const Rational_Affine value = rational_affine(node.values[i], names);
        equations.push_back(value.denominator.get_str() + "*" + variables[i]
                            + "=(" + value.numerator + ")");
      }
      // Keep the claim independently of the integer graph. A fractional
      // tuple can make the latter empty without making the claim bottom.
      return scoped({conjunction(equations), "true"});
    }
  case Node::DECISION:
    {
      if (!node.true_child || !node.false_child) {
        throw Invalid("reference decision is missing a child");
      }
      const Rational_Affine value = rational_affine(node.condition, names);
      const std::string condition = "(" + value.numerator + ">=0)";
      const Reference_Formula yes
        = reference_formula(*node.true_child, names, variables, next_local,
                             depth + 1);
      const Reference_Formula no
        = reference_formula(*node.false_child, names, variables, next_local,
                             depth + 1);
      return scoped({"((" + condition + " and " + yes.graph + ") or (not "
                + condition + " and " + no.graph + "))",
              "((" + condition + " and " + yes.claimed_domain
                + ") or (not " + condition + " and "
                + no.claimed_domain + "))"});
    }
  }
  throw Invalid("reference contains an invalid node kind");
}

std::string
ppl_affine(const PPL::Linear_Expression& expression,
           const std::vector<std::string>& names) {
  std::ostringstream out;
  out << expression.inhomogeneous_term();
  for (PPL::dimension_type i = 0; i < expression.space_dimension(); ++i) {
    const auto& coefficient = expression.coefficient(PPL::Variable(i));
    if (coefficient != 0) {
      if (i >= names.size()) {
        throw Inconclusive("PPL tree contains an out-of-scope dimension");
      }
      if (coefficient > 0) {
        out << '+';
      }
      out << coefficient << "*(" << names[i] << ')';
    }
  }
  return out.str();
}

std::string
ppl_formula(PPL::PIP_Tree tree, std::vector<std::string> names,
            std::size_t variables, std::size_t& next_local, unsigned depth = 0) {
  if (depth > 256) {
    throw Inconclusive("PPL tree exceeds the checker's nesting limit");
  }
  if (tree == nullptr) {
    return "false";
  }
  std::vector<std::string> locals, definitions;
  for (auto& parameter :
       std::ranges::subrange(tree->art_parameter_begin(),
                             tree->art_parameter_end())) {
    if (parameter.denominator() <= 0) {
      throw Inconclusive("PPL tree contains an invalid artificial denominator");
    }
    std::ostringstream denominator;
    denominator << parameter.denominator();
    const std::string local = "a" + std::to_string(next_local++);
    define_floor(definitions, local, ppl_affine(parameter, names),
                  denominator.str());
    locals.push_back(local);
    names.push_back(local);
  }
  std::vector<std::string> tests;
  for (const PPL::Constraint& constraint : tree->constraints()) {
    const std::string expression
      = ppl_affine(PPL::Linear_Expression(constraint.expression()), names);
    tests.push_back("(" + expression
                    + (constraint.is_equality() ? "=0)"
                       : constraint.is_strict_inequality() ? ">0)" : ">=0)"));
  }
  if (const PPL::PIP_Decision_Node* decision = tree->as_decision()) {
    const std::string condition = conjunction(tests);
    const std::string yes = ppl_formula(decision->child_node(true), names,
                                         variables, next_local, depth + 1);
    const std::string no = ppl_formula(decision->child_node(false), names,
                                        variables, next_local, depth + 1);
    return quantify(locals, definitions, "((" + condition + " and "
      + yes + ") or (not " + condition + " and " + no + "))");
  }
  const PPL::PIP_Solution_Node* solution = tree->as_solution();
  if (solution == nullptr) {
    throw Inconclusive("PPL tree contains an unknown node kind");
  }
  for (std::size_t i = 0; i < variables; ++i) {
    tests.push_back(names[i] + "=("
                    + ppl_affine(solution->parametric_values(PPL::Variable(i)),
                                 names) + ")");
  }
  return quantify(locals, definitions, conjunction(tests));
}

Set
read_set(isl_ctx* ctx, const std::vector<std::string>& parameters,
         const std::vector<std::string>& variables, const std::string& formula) {
  const std::string text = "[" + join(parameters, ",") + "] -> { ["
    + join(variables, ",") + "] : " + formula + " }";
  return checked_set(isl_set_read_from_str(ctx, text.c_str()), ctx,
                     "reading an exact relation");
}

Set
restrict_context(isl_ctx* ctx, Set graph, const Set& context) {
  return checked_set(isl_set_intersect_params(graph.release(),
                                             isl_set_copy(context.get())),
                     ctx, "restricting a relation to the initial context");
}

Set
parameter_domain(isl_ctx* ctx, const Set& graph) {
  return checked_set(isl_set_params(isl_set_copy(graph.get())), ctx,
                     "projecting a parameter domain");
}

std::string
value_string(isl_ctx* ctx, isl_val* raw) {
  Value value(raw);
  if (!value) {
    isl_failure(ctx, "reading a witness coordinate");
  }
  String text(isl_val_to_str(value.get()));
  if (!text) {
    isl_failure(ctx, "printing a witness coordinate");
  }
  check_error(ctx, "printing a witness coordinate");
  return text.get();
}

std::vector<mpz_class>
parameter_witness(isl_ctx* ctx, Set domain, std::size_t parameters) {
  Point point(isl_set_sample_point(domain.release()));
  if (!point || checked_bool(isl_point_is_void(point.get()), ctx,
                             "sampling a parameter witness")) {
    isl_failure(ctx, "sampling a parameter witness");
  }
  std::vector<mpz_class> result;
  for (std::size_t i = 0; i < parameters; ++i) {
    result.emplace_back(value_string(ctx, isl_point_get_coordinate_val(
      point.get(), isl_dim_param, static_cast<int>(i))));
  }
  return result;
}

std::string
parameters_string(const std::vector<mpz_class>& parameters) {
  std::vector<std::string> values;
  for (std::size_t i = 0; i < parameters.size(); ++i) {
    values.push_back("p" + std::to_string(i) + "=" + parameters[i].get_str());
  }
  return "[" + join(values, ", ") + "]";
}

std::string
vector_at(isl_ctx* ctx, const Set& graph,
           const std::vector<mpz_class>& parameters, std::size_t variables) {
  Set fixed = checked_set(isl_set_copy(graph.get()), ctx,
                           "copying a witness relation");
  for (std::size_t i = 0; i < parameters.size(); ++i) {
    Value value(isl_val_read_from_str(ctx, parameters[i].get_str().c_str()));
    if (!value) {
      isl_failure(ctx, "reading a witness parameter");
    }
    fixed = checked_set(isl_set_fix_val(fixed.release(), isl_dim_param,
                                       static_cast<unsigned>(i), value.release()),
                         ctx, "fixing witness parameters");
  }
  if (checked_bool(isl_set_is_empty(fixed.get()), ctx,
                    "checking a witness solution")) {
    return "bottom";
  }
  Point point(isl_set_sample_point(fixed.release()));
  if (!point || checked_bool(isl_point_is_void(point.get()), ctx,
                             "sampling a witness solution")) {
    isl_failure(ctx, "sampling a witness solution");
  }
  std::vector<std::string> values;
  for (std::size_t i = 0; i < variables; ++i) {
    values.push_back(value_string(ctx, isl_point_get_coordinate_val(
      point.get(), isl_dim_set, static_cast<int>(i))));
  }
  return "[" + join(values, ", ") + "]";
}

mpq_class
evaluate(const Affine& expression, const std::vector<mpz_class>& names) {
  if (expression.coefficients.size() != names.size() + 1) {
    throw Invalid("reference expression has an invalid number of coefficients");
  }
  mpq_class value = expression.coefficients.back();
  for (std::size_t i = 0; i < names.size(); ++i) {
    value += expression.coefficients[i]*names[i];
  }
  value.canonicalize();
  return value;
}

std::string
reference_at(const Node& node, std::vector<mpz_class> names) {
  for (const Definition& definition : node.definitions) {
    mpq_class value = evaluate(definition.numerator, names)/definition.denominator;
    value.canonicalize();
    mpz_class integral;
    mpz_fdiv_q(integral.get_mpz_t(), value.get_num().get_mpz_t(),
                value.get_den().get_mpz_t());
    names.push_back(integral);
  }
  switch (node.kind) {
  case Node::INFEASIBLE:
    return "bottom";
  case Node::DECISION:
    return reference_at(evaluate(node.condition, names) >= 0
                         ? *node.true_child : *node.false_child, names);
  case Node::SOLUTION:
    {
      std::vector<std::string> values;
      for (const Affine& expression : node.values) {
        values.push_back(evaluate(expression, names).get_str());
      }
      return "[" + join(values, ", ") + "]";
    }
  }
  throw Invalid("reference contains an invalid node kind");
}

Set
symmetric_difference(isl_ctx* ctx, const Set& first, const Set& second) {
  Set left = checked_set(isl_set_subtract(isl_set_copy(first.get()),
                                         isl_set_copy(second.get())),
                          ctx, "subtracting solution relations");
  Set right = checked_set(isl_set_subtract(isl_set_copy(second.get()),
                                          isl_set_copy(first.get())),
                           ctx, "subtracting solution relations");
  return checked_set(isl_set_union(left.release(), right.release()), ctx,
                     "combining solution differences");
}

Result
mismatch(isl_ctx* ctx, const char* description, Set difference,
          const Set& actual, const Set& minimum, const Reference& reference,
          const Input& input) {
  Set domain = parameter_domain(ctx, difference);
  const std::vector<mpz_class> parameters
    = parameter_witness(ctx, std::move(domain), input.parameters);
  return {1, std::string(description) + " at parameters "
    + parameters_string(parameters) + ": PPL="
    + vector_at(ctx, actual, parameters, input.variables) + "; reference="
    + reference_at(*reference.root, parameters) + "; exact minimum="
    + vector_at(ctx, minimum, parameters, input.variables)};
}

} // namespace

Result
verify(const Input& input, const PPL::PIP_Problem& problem,
        const Reference& reference, unsigned long max_operations) try {
  if (input.big_parameter
      || problem.get_big_parameter_dimension() != PPL::not_a_dimension()) {
    return {2, "Exact checking does not support a big parameter"};
  }
  if (input.variables > static_cast<unsigned>(INT_MAX)
      || input.parameters > static_cast<unsigned>(INT_MAX)
      || input.variables > std::numeric_limits<std::size_t>::max()
                            - input.parameters - 1) {
    throw Invalid("input dimensions exceed the exact checker's limits");
  }
  const std::size_t dimensions = input.variables + input.parameters;
  if (dimensions > static_cast<unsigned>(INT_MAX)) {
    throw Invalid("input dimensions exceed the exact checker's limits");
  }
  if (problem.space_dimension() != dimensions
      || problem.parameter_space_dimensions().size() != input.parameters) {
    throw Invalid("input dimensions disagree with the PPL problem");
  }
  for (std::size_t i = 0; i < dimensions; ++i) {
    if ((problem.parameter_space_dimensions().count(i) != 0)
        != (i >= input.variables)) {
      throw Invalid("input parameter order disagrees with the PPL problem");
    }
  }
  if (reference.void_context ? bool(reference.root) : !reference.root) {
    throw Invalid("reference has no valid solution tree");
  }
  std::vector<std::string> variables, parameters, names;
  for (std::size_t i = 0; i < input.variables; ++i) {
    variables.push_back("x" + std::to_string(i));
  }
  for (std::size_t i = 0; i < input.parameters; ++i) {
    parameters.push_back("p" + std::to_string(i));
  }
  names = variables;
  names.insert(names.end(), parameters.begin(), parameters.end());
  std::vector<std::string> feasibility, context_conditions;
  for (const std::string& name : parameters) {
    context_conditions.push_back(name + ">=0");
  }
  for (const std::string& name : names) {
    feasibility.push_back(name + ">=0");
  }
  for (const Row& row : input.rows) {
    const std::string constraint = "(" + integer_affine(row.coefficients, names)
      + (row.equality ? "=0)" : ">=0)");
    feasibility.push_back(constraint);
    bool parameter_only = true;
    for (std::size_t i = 0; i < input.variables; ++i) {
      parameter_only = parameter_only && row.coefficients[i] == 0;
    }
    if (parameter_only) {
      context_conditions.push_back(constraint);
    }
  }
  Reference_Formula expected_formula;
  if (!reference.void_context) {
    std::size_t next_local = 0;
    expected_formula = reference_formula(*reference.root, parameters, variables,
                                          next_local);
  }

  // The context must outlive every ISL object allocated from it.
  Context ctx(isl_ctx_alloc());
  if (!ctx) {
    throw Inconclusive("cannot allocate an ISL checking context");
  }
  if (isl_options_set_on_error(ctx.get(), ISL_ON_ERROR_CONTINUE) < 0) {
    isl_failure(ctx.get(), "configuring the checking context");
  }
  isl_ctx_set_max_operations(ctx.get(), max_operations);
  isl_ctx_reset_operations(ctx.get());
  Set context_set = read_set(ctx.get(), parameters, {},
                              conjunction(context_conditions));
  Set context = parameter_domain(ctx.get(), context_set);
  const bool empty_context = checked_bool(isl_set_is_empty(context.get()),
                                           ctx.get(), "checking the initial context");
  if (reference.void_context && !empty_context) {
    return {2, "A void-context reference requires an empty initial context"};
  }
  if (empty_context) {
    return {0, "Exact solution check passed vacuously: the initial parameter context is empty"};
  }

  Set feasible = read_set(ctx.get(), parameters, variables,
                           conjunction(feasibility));
  Set minimum = checked_set(isl_set_lexmin(feasible.release()), ctx.get(),
                             "computing the exact lexicographic minimum");
  std::size_t next_local = 0;
  Set actual = restrict_context(ctx.get(), read_set(ctx.get(), parameters,
      variables, ppl_formula(problem.solution(), names, input.variables,
                               next_local)), context);
  // Unlike feasibility, neither answer graph receives x>=0 constraints.
  // Otherwise a claimed negative solution could disappear and look bottom.
  Set expected = restrict_context(ctx.get(), read_set(ctx.get(), parameters,
      variables, expected_formula.graph), context);
  Set claimed_set = read_set(ctx.get(), parameters, {},
                              expected_formula.claimed_domain);
  Set claimed = parameter_domain(ctx.get(), claimed_set);
  claimed = checked_set(isl_set_intersect(claimed.release(),
                                         isl_set_copy(context.get())),
                         ctx.get(), "restricting the reference claim domain");
  Set integral_domain = parameter_domain(ctx.get(), expected);
  Set fractional = checked_set(isl_set_subtract(claimed.release(),
                                                integral_domain.release()),
                                ctx.get(), "proving reference values integral");
  if (!checked_bool(isl_set_is_empty(fractional.get()), ctx.get(),
                      "checking reference integrality")) {
    const std::vector<mpz_class> witness
      = parameter_witness(ctx.get(), std::move(fractional), input.parameters);
    return {1, "Reference claims a nonintegral solution at parameters "
      + parameters_string(witness) + ": reference="
      + reference_at(*reference.root, witness) + "; PPL="
      + vector_at(ctx.get(), actual, witness, input.variables)
      + "; exact minimum=" + vector_at(ctx.get(), minimum, witness, input.variables)};
  }
  Map expected_map(isl_map_from_range(isl_set_copy(expected.get())));
  if (!expected_map) {
    isl_failure(ctx.get(), "checking reference single-valuedness");
  }
  if (!checked_bool(isl_map_is_single_valued(expected_map.get()), ctx.get(),
                      "checking reference single-valuedness")) {
    throw Inconclusive("generated reference relation is not single-valued");
  }
  if (!checked_bool(isl_set_is_equal(expected.get(), minimum.get()), ctx.get(),
                      "comparing the reference to the exact minimum")) {
    return mismatch(ctx.get(), "Reference differs from the lexicographic minimum",
                    symmetric_difference(ctx.get(), expected, minimum),
                    actual, minimum, reference, input);
  }
  if (!checked_bool(isl_set_is_equal(actual.get(), minimum.get()), ctx.get(),
                      "comparing PPL to the exact minimum")) {
    return mismatch(ctx.get(), "PPL differs from the lexicographic minimum",
                    symmetric_difference(ctx.get(), actual, minimum),
                    actual, minimum, reference, input);
  }
  check_error(ctx.get(), "finishing the exact solution check");
  return {0, "Exact solution check passed: PPL, reference and lexicographic minimum agree"};
}
catch (const Invalid& error) {
  return {2, error.what()};
}
catch (const Inconclusive& error) {
  return {3, error.what()};
}
catch (const std::exception& error) {
  return {3, std::string("Exact solution check inconclusive: ") + error.what()};
}
catch (...) {
  return {3, "Exact solution check inconclusive: unexpected failure"};
}

} // namespace PPL_PIPS_Check
