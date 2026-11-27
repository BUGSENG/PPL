/* MIP_Problem class implementation: non-inline functions.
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

#include "ppl-config.h"
#include "MIP_Problem_defs.hh"
#include "globals_defs.hh"
#include "Checked_Number_defs.hh"
#include "Linear_Expression_defs.hh"
#include "Constraint_defs.hh"
#include "Constraint_System_defs.hh"
#include "Constraint_System_inlines.hh"
#include "Generator_defs.hh"
#include "Scalar_Products_defs.hh"
#include "Scalar_Products_inlines.hh"
#include "math_utilities_defs.hh"
#include "Exact_Arithmetic.hh"
#include <utility>
#include <numeric>
#include <vector>

#ifndef PPL_NOISY_SIMPLEX
#define PPL_NOISY_SIMPLEX 0
#endif

#ifndef PPL_SIMPLEX_USE_MIP_HEURISTIC
#define PPL_SIMPLEX_USE_MIP_HEURISTIC 1
#endif

#include <stdexcept>
#include <deque>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <ranges>

#if PPL_NOISY_SIMPLEX
#include <iostream>
#endif


namespace PPL = Parma_Polyhedra_Library;

namespace {

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
template <typename Row>
uint64_t
row_magnitude_bound(const Row& row) {
  uint64_t maximum = 0;
  for (const auto& coefficient : row) {
    const int64_t value = coefficient.raw_value();
    const uint64_t magnitude
      = value < 0 ? uint64_t(0) - uint64_t(value) : uint64_t(value);
    maximum = std::max(maximum, magnitude);
  }
  return maximum;
}

template <typename Row>
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline))
#endif
void
combine_primitive_row_exact(Row& x, const Row& y,
                             PPL::Coefficient_traits::const_reference x_k,
                             PPL::Coefficient_traits::const_reference y_k) {
  using namespace Parma_Polyhedra_Library;
  using Implementation::Exact_Arithmetic;
  const dimension_type x_size = x.size();
  const auto magnitude = [](int64_t value) -> uint64_t {
    return value < 0 ? uint64_t(0) - uint64_t(value) : uint64_t(value);
  };
  // Simplex rows are projective: finish the entire cancellation and
  // divide its positive common factor before admitting any coefficient.
  // Neither source row is changed until every normalized entry fits.
  PPL_DIRTY_TEMP(std::vector<Exact_Arithmetic>, values);
  PPL_DIRTY_TEMP(std::vector<dimension_type>, indices);
  values.clear();
  indices.clear();
  auto i = x.begin(), i_end = x.end();
  auto j = y.begin(), j_end = y.end();
  while (i != i_end || j != j_end) {
    const dimension_type index = j == j_end ? i.index()
      : i == i_end ? j.index() : std::min(i.index(), j.index());
    Exact_Arithmetic value;
    if (j != j_end && j.index() == index) {
      value.add_product(*j, x_k);
      ++j;
    }
    Exact_Arithmetic subtrahend;
    if (i != i_end && i.index() == index) {
      subtrahend.add_product(*i, y_k);
      ++i;
    }
    value.subtract(subtrahend);
    values.push_back(std::move(value));
    indices.push_back(index);
  }
  const bool small = std::all_of(values.begin(), values.end(),
                                  [](const auto& v) { return v.is_small(); });
  uint64_t common = 0;
  if (small) {
    for (const auto& value : values) {
      common = std::gcd(common, magnitude(value.small_value()));
      if (common == 1) break;
    }
  }
  if (small && common <= uint64_t(std::numeric_limits<int64_t>::max())) {
    if (common > 1) {
      for (auto& value : values)
        value.divide_exact_integer(static_cast<int64_t>(common));
    }
  }
  else {
    PPL_DIRTY_TEMP(mpz_class, divisor);
    PPL_DIRTY_TEMP(mpz_class, value);
    divisor = 0;
    for (const auto& entry : values) {
      entry.export_to(value);
      mpz_gcd(divisor.get_mpz_t(), divisor.get_mpz_t(), value.get_mpz_t());
      if (divisor == 1) break;
    }
    if (divisor > 1) {
      for (auto& entry : values) entry.divide_exact_unbounded(divisor);
    }
  }
  PPL_DIRTY_TEMP(Row, result);
  result.clear();
  result.resize(x_size);
  for (dimension_type position = 0; position != values.size(); ++position) {
    if (values[position] != 0) {
      Coefficient value;
      values[position].assign_to(value);
      result[indices[position]] = value;
    }
  }
  swap(x, result);
}

#endif


/*! Tests whether a finite point coordinate is integral.
    The divisor is positive. Native remainder cannot encounter its only
    signed overflow case (minimum / -1), nor division by zero.
    @satisfies PPL-SPEC-001651
*/
inline bool
coordinate_is_integral(PPL::Coefficient_traits::const_reference numerator,
                       PPL::Coefficient_traits::const_reference divisor) {
#ifdef PPL_GMP_INTEGERS
  return mpz_divisible_p(numerator.get_mpz_t(), divisor.get_mpz_t()) != 0;
#else
  return raw_value(numerator) % raw_value(divisor) == 0;
#endif
}

// Keep expression views and sparse-search state out of the early probes.
#if defined(__GNUC__)
__attribute__((noinline))
#endif
/*!
  \brief Selects the required fractional branching coordinate from the sparse
    row suffix.
  \param point Candidate point whose integrality is being inspected.
  \param variables Integer variables eligible for fractional-coordinate
    selection.
  \param divisor Divisor of the point coordinates.
  \param start First eligible integer-variable index.
  \return First selected variable with a fractional coordinate, or
    not_a_dimension() if none is found.
  @satisfies PPL-SPEC-001652
*/
PPL::dimension_type
first_fractional_sparse_suffix(
    const PPL::Generator& point, const PPL::Variables_Set& variables,
    PPL::Coefficient_traits::const_reference divisor,
    PPL::dimension_type start) {
  // Probe a sparse suffix by jumping over absent coefficients. Stop
  // seeking after consecutive matches indicate a dense region and finish
  // with ordinary variable traversal; absent coordinates are integral zeroes.
  auto variable = variables.lower_bound(start);
  const auto end = variables.end();
  if (variables.size() >= 64 && point.representation() == PPL::SPARSE
      && point.expression().num_zeroes(1, 33) >= 28) {
    const auto expression = point.expression();
    const auto limit = point.space_dimension() + 1;
    unsigned consecutive_matches = 0;
    while (variable != end && consecutive_matches != 4) {
      const auto position = expression.first_nonzero(*variable + 1, limit);
      if (position == limit) {
        return PPL::not_a_dimension();
      }
      if (position != *variable + 1) {
        variable = variables.lower_bound(position - 1);
        consecutive_matches = 0;
        continue;
      }
      const auto variable_id = *variable;
      if (!coordinate_is_integral(
            point.expression().get(PPL::Variable(variable_id)), divisor)) {
        return variable_id;
      }
      ++variable;
      ++consecutive_matches;
    }
  }
  for (; variable != end; ++variable) {
    const auto variable_id = *variable;
    if (!coordinate_is_integral(
          point.expression().get(PPL::Variable(variable_id)), divisor)) {
      return variable_id;
    }
  }
  return PPL::not_a_dimension();
}

/*! Scans valid selected coordinates when the divisor is greater than one.
    @satisfies PPL-SPEC-001651
*/
#if defined(__GNUC__)
__attribute__((noinline))
#endif
PPL::dimension_type
first_fractional_nonunit(const PPL::Generator& point,
                        const PPL::Variables_Set& variables,
                        PPL::Coefficient_traits::const_reference divisor) {
  auto variable = variables.begin();
  const auto end = variables.end();
  if (variable == end) {
    return PPL::not_a_dimension();
  }
  // The selected indices are valid: internal expression access avoids
  // repeating Generator::coefficient()'s dimension check for each one.
  const auto first_id = *variable;
  if (!coordinate_is_integral(
        point.expression().get(PPL::Variable(first_id)), divisor)) {
    return first_id;
  }
  ++variable;
  // Peel three more probes without a counter or a captured iterator.
  if (variable == end) {
    return PPL::not_a_dimension();
  }
  const auto second_id = *variable;
  if (!coordinate_is_integral(
        point.expression().get(PPL::Variable(second_id)), divisor)) {
    return second_id;
  }
  ++variable;
  if (variable == end) {
    return PPL::not_a_dimension();
  }
  const auto third_id = *variable;
  if (!coordinate_is_integral(
        point.expression().get(PPL::Variable(third_id)), divisor)) {
    return third_id;
  }
  ++variable;
  if (variable == end) {
    return PPL::not_a_dimension();
  }
  const auto fourth_id = *variable;
  if (!coordinate_is_integral(
        point.expression().get(PPL::Variable(fourth_id)), divisor)) {
    return fourth_id;
  }
  ++variable;
  if (variable == end) {
    return PPL::not_a_dimension();
  }
  return first_fractional_sparse_suffix(point, variables, divisor, *variable);
}

/*! Finds the first fractional selected coordinate without changing the point.
    @satisfies PPL-SPEC-001651
*/
#if defined(__GNUC__)
__attribute__((always_inline))
#endif
inline PPL::dimension_type
first_fractional_coordinate(const PPL::Generator& point,
                            const PPL::Variables_Set& variables) {
  const auto& divisor = point.divisor();
#ifdef PPL_GMP_INTEGERS
  // The divisor is positive. Test its full limb, without a GMP comparison
  // call or truncating a possibly wider limb to unsigned long.
  const auto d = divisor.get_mpz_t();
  const bool unit_divisor = mpz_size(d) == 1 && mpz_getlimbn(d, 0) == 1;
#else
  const bool unit_divisor = raw_value(divisor) == 1;
#endif
  if (unit_divisor) {
    return PPL::not_a_dimension();
  }
  // Outlining keeps the divisor-one path free of the scan's register saves.
  return first_fractional_nonunit(point, variables, divisor);
}

} // namespace

#if PPL_NOISY_SIMPLEX
namespace {

unsigned long num_iterations = 0;

unsigned mip_recursion_level = 0;

} // namespace
#endif // PPL_NOISY_SIMPLEX


namespace {

/*! Rejects an equality whose integer coefficients have a common divisor that
    does not divide its constant. Every nonzero variable coefficient must
    refer to an integer coordinate.
    @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001476
*/
bool
mip_integer_equality_is_impossible(const PPL::Constraint& row,
                                   const PPL::Variables_Set& integers) {
  using namespace Parma_Polyhedra_Library;
  const Coefficient& constant = row.inhomogeneous_term();
  if (constant == 0) {
    return false;
  }

#ifdef PPL_GMP_INTEGERS
  PPL_DIRTY_TEMP(mpz_class, divisor);
  divisor = 0;
#else
  // The most negative coefficient's magnitude may exceed the positive
  // signed range. Compute magnitudes in uint64_t.
  const auto magnitude = [](Coefficient_traits::const_reference coefficient) {
    const int64_t value = raw_value(coefficient);
    return value < 0 ? uint64_t(0) - uint64_t(value) : uint64_t(value);
  };
  uint64_t divisor = 0;
#endif
  const auto expression = row.expression();
  const dimension_type end = row.space_dimension() + 1;
  for (dimension_type i = expression.first_nonzero(1, end); i != end;
       i = expression.first_nonzero(i + 1, end)) {
    if (integers.find(i - 1) == integers.end()) {
      return false;
    }
    const auto& coefficient = expression.get(Variable(i - 1));
#ifdef PPL_GMP_INTEGERS
    mpz_gcd(divisor.get_mpz_t(), divisor.get_mpz_t(), coefficient.get_mpz_t());
#else
    divisor = std::gcd(divisor, magnitude(coefficient));
#endif
    if (divisor == 1) {
      return false;
    }
  }

  // A nonzero constant with no variable terms is also infeasible.
#ifdef PPL_GMP_INTEGERS
  return divisor == 0
    || !mpz_divisible_p(constant.get_mpz_t(), divisor.get_mpz_t());
#else
  return divisor == 0 || magnitude(constant) % divisor != 0;
#endif
}

bool
mip_has_impossible_integer_equality(const PPL::MIP_Problem& problem) {
  const PPL::Variables_Set& integers = problem.integer_space_dimensions();
  const auto end = problem.constraints_end();
  for (auto it = problem.constraints_begin(); it != end; ++it) {
    if (it->is_equality() && mip_integer_equality_is_impossible(*it, integers)) {
      return true;
    }
  }
  return false;
}

/*! Tests the nonzero variable support, ignoring trailing zero coordinates.
    Require a live constraint and a valid integer-index set.
    @satisfies PPL-SPEC-001671
*/
bool
mip_strict_support_is_integral(const PPL::Constraint& c,
                               const PPL::Variables_Set& integers) {
  const auto expression = c.expression();
  const PPL::dimension_type end = c.space_dimension() + 1;
  PPL::dimension_type position = expression.first_nonzero(1, end);
  while (position != end) {
    if (integers.find(position - 1) == integers.end()) {
      return false;
    }
    position = expression.first_nonzero(position + 1, end);
  }
  return true;
}

/*! Converts a strict row whose variable support is integral to a closed row.
    For homogeneous GCD g, a*x+b>0 is equivalent to
    (a/g)*x >= floor(-b/g)+1. Divide before adjusting the constant to avoid
    unnecessary coefficient growth. Require the admitted exact arithmetic
    profile, including intermediate GCD and quotient values.
    @satisfies PPL-SPEC-001671
*/
PPL::Constraint
mip_closed_integral_strict(const PPL::Constraint& c) {
  const PPL::Coefficient g
    = c.expression().gcd(1, c.space_dimension() + 1);
  if (g == 0) {
    return c.is_tautological() ? PPL::Constraint::zero_dim_positivity()
                              : PPL::Constraint::zero_dim_false();
  }
  PPL::Linear_Expression expression(c.expression());
  if (g != 1) {
    expression /= g;
  }
  if (c.inhomogeneous_term() < 0
      || coordinate_is_integral(c.inhomogeneous_term(), g)) {
    expression -= 1;
  }
  return expression >= 0;
}

} // namespace

/*! Validates, canonicalizes and appends one strict row with integral support.
    Caller has checked dimensions. Validation/conversion failure preserves the
    model; completed append invalidates any cached non-infeasibility result.
    @satisfies PPL-SPEC-001671
*/
#if defined(__GNUC__)
__attribute__((noinline))
#endif
void
PPL::MIP_Problem::add_integral_strict_constraint(const Constraint& c) {
  if (!mip_strict_support_is_integral(c, i_variables)) {
    throw std::invalid_argument("MIP_Problem: a strict inequality constraint "
                                "depends on a continuous coordinate.");
  }
  const Constraint closed = mip_closed_integral_strict(c);
  add_constraint_helper(closed);
  if (status != UNSATISFIABLE) {
    status = PARTIALLY_SATISFIABLE;
  }
}

/*! Preconverts strict rows before appending any part of the supplied system.
    Caller has checked dimensions and the presence of strict rows. Invalid
    support or conversion failure preserves the model. A later allocation
    failure can leave an appended prefix with provisional solution state.
    @satisfies PPL-SPEC-001671
*/
#if defined(__GNUC__)
__attribute__((noinline))
#endif
void
PPL::MIP_Problem::add_integral_strict_constraints(const Constraint_System& cs) {
  std::vector<Constraint> closed;
  for (const Constraint& c : cs) {
    if (c.is_strict_inequality()) {
      if (!mip_strict_support_is_integral(c, i_variables)) {
        throw std::invalid_argument("MIP_Problem: a strict inequality constraint "
                                    "depends on a continuous coordinate.");
      }
      closed.push_back(mip_closed_integral_strict(c));
    }
  }
  if (status != UNSATISFIABLE) {
    status = PARTIALLY_SATISFIABLE;
  }
  std::size_t next = 0;
  for (const Constraint& c : cs) {
    if (c.is_strict_inequality()) {
      add_constraint_helper(closed[next++]);
    }
    else {
      add_constraint_helper(c);
    }
  }
}

PPL::MIP_Problem::MIP_Problem(const dimension_type dim)
  : external_space_dim(dim),
    internal_space_dim(0),
    tableau(),
    working_cost(dimension_type{0}),
    mapping(),
    base(),
    status(PARTIALLY_SATISFIABLE),
    pricing(PRICING_STEEPEST_EDGE_FLOAT),
    opt_mode(MAXIMIZATION),
    initialized(false),
    input_cs(),
    inherited_constraints(0),
    first_pending_constraint(0),
    input_obj_function(),
    last_generator(point()),
    i_variables() {
  // Check for space dimension overflow.
  if (dim > max_space_dimension()) {
    throw std::length_error("PPL::MIP_Problem::MIP_Problem(dim, cs, obj, "
                            "mode):\n"
                            "dim exceeds the maximum allowed "
                            "space dimension.");
  }
  PPL_ASSERT(OK());
}

/*! Owns temporary constraint copies for exact octagonal objective optimization.
  @satisfies PPL-SPEC-001469
  @satisfies PPL-SPEC-001668
*/
PPL::MIP_Problem::MIP_Problem(const dimension_type dim,
                              const Constraint_System& cs,
                              const Linear_Expression& obj,
                              const Optimization_Mode mode)
  : external_space_dim(dim),
    internal_space_dim(0),
    tableau(),
    working_cost(dimension_type{0}),
    mapping(),
    base(),
    status(PARTIALLY_SATISFIABLE),
    pricing(PRICING_STEEPEST_EDGE_FLOAT),
    opt_mode(mode),
    initialized(false),
    input_cs(),
    inherited_constraints(0),
    first_pending_constraint(0),
    input_obj_function(obj),
    last_generator(point()),
    i_variables() {
  // Check for space dimension overflow.
  if (dim > max_space_dimension()) {
    throw std::length_error("PPL::MIP_Problem::MIP_Problem(dim, cs, obj, "
                            "mode):\n"
                            "dim exceeds the maximum allowed"
                            "space dimension.");
  }
  // Check the objective function.
  if (obj.space_dimension() > dim) {
    std::ostringstream s;
    s << "PPL::MIP_Problem::MIP_Problem(dim, cs, obj,"
      << " mode):\n"
      << "obj.space_dimension() == "<< obj.space_dimension()
      << " exceeds dim == "<< dim << ".";
    throw std::invalid_argument(s.str());
  }
  // Check the constraint system.
  if (cs.space_dimension() > dim) {
    std::ostringstream s;
    s << "PPL::MIP_Problem::MIP_Problem(dim, cs, obj, mode):\n"
      << "cs.space_dimension == " << cs.space_dimension()
      << " exceeds dim == " << dim << ".";
    throw std::invalid_argument(s.str());
  }
  // Actually copy the admitted canonical constraints.
  try {
    if (cs.has_strict_inequalities()) {
      add_constraints(cs);
    }
    else {
      for (const Constraint& current_constraint : std::as_const(cs)) {
        add_constraint_helper(current_constraint);
      }
    }
    PPL_ASSERT(OK());
  } catch (...) {
    for (const auto& constraint : std::as_const(input_cs)) {
      delete constraint;
    }
    throw;
  }
}

/*!
  @satisfies PPL-SPEC-001472
  @satisfies PPL-SPEC-001668
*/
void
PPL::MIP_Problem::add_constraint(const Constraint& c) {
  // Append validated nonstrict constraints while preserving any known
  // infeasibility. Other cached solution states become provisional until
  // the newly pending constraints have been processed.
  if (space_dimension() < c.space_dimension()) {
    std::ostringstream s;
    s << "PPL::MIP_Problem::add_constraint(c):\n"
      << "c.space_dimension() == "<< c.space_dimension() << " exceeds "
         "this->space_dimension == " << space_dimension() << ".";
    throw std::invalid_argument(s.str());
  }
  if (c.is_strict_inequality()) {
    add_integral_strict_constraint(c);
    PPL_ASSERT(OK());
    return;
  }
  add_constraint_helper(c);
  if (status != UNSATISFIABLE) {
    status = PARTIALLY_SATISFIABLE;
  }
  PPL_ASSERT(OK());
}

/*! Conjoins admitted rows, preserving a queryable model after allocation failure.
    A retained prefix invalidates cached non-infeasibility conclusions.
  @satisfies PPL-SPEC-001472
  @satisfies PPL-SPEC-001668
*/
void
PPL::MIP_Problem::add_constraints(const Constraint_System& cs) {
  // Append validated nonstrict constraints while preserving any known
  // infeasibility. Other cached solution states become provisional until
  // the newly pending constraints have been processed.
  if (space_dimension() < cs.space_dimension()) {
    std::ostringstream s;
    s << "PPL::MIP_Problem::add_constraints(cs):\n"
      << "cs.space_dimension() == " << cs.space_dimension()
      << " exceeds this->space_dimension() == " << this->space_dimension()
      << ".";
    throw std::invalid_argument(s.str());
  }
  if (cs.has_strict_inequalities()) {
    add_integral_strict_constraints(cs);
    PPL_ASSERT(OK());
    return;
  }
  if (status != UNSATISFIABLE) {
    status = PARTIALLY_SATISFIABLE;
  }
  for (const Constraint& current_constraint : std::as_const(cs)) {
    add_constraint_helper(current_constraint);
  }
  PPL_ASSERT(OK());
}

void
PPL::MIP_Problem::set_objective_function(const Linear_Expression& obj) {
  // Changing the objective preserves feasibility but invalidates a cached
  // optimum or objective-unboundedness conclusion.
  if (space_dimension() < obj.space_dimension()) {
    std::ostringstream s;
    s << "PPL::MIP_Problem::set_objective_function(obj):\n"
      << "obj.space_dimension() == " << obj.space_dimension()
      << " exceeds this->space_dimension == " << space_dimension()
      << ".";
    throw std::invalid_argument(s.str());
  }
  input_obj_function = obj;
  if ((status == UNBOUNDED) || (status == OPTIMIZED)) {
    status = SATISFIABLE;
  }
  PPL_ASSERT(OK());
}

const PPL::Generator&
PPL::MIP_Problem::feasible_point() const & {
  if (is_satisfiable()) {
    return last_generator;
  }
  else {
    throw std::domain_error("PPL::MIP_Problem::feasible_point():\n"
                            "*this is not satisfiable.");
  }
}

const PPL::Generator&
PPL::MIP_Problem::optimizing_point() const & {
  if (solve() == OPTIMIZED_MIP_PROBLEM) {
    return last_generator;
  }
  else {
    throw std::domain_error("PPL::MIP_Problem::optimizing_point():\n"
                            "*this does not have an optimizing point.");
  }
}

bool
PPL::MIP_Problem::is_satisfiable() const {
  // Check `status' to filter out trivial cases.
  switch (status) {
  case UNSATISFIABLE:
    PPL_ASSERT(OK());
    return false;
  case SATISFIABLE: // Fall through.
  case UNBOUNDED: // Fall through.
  case OPTIMIZED:
    PPL_ASSERT(OK());
    return true;
  case PARTIALLY_SATISFIABLE:
    try {
      MIP_Problem& x = const_cast<MIP_Problem&>(*this);
      // LP case.
      if (x.i_variables.empty()) {
        return x.is_lp_satisfiable();
      }
      if (mip_has_impossible_integer_equality(x)) {
        x.status = UNSATISFIABLE;
        PPL_ASSERT(x.OK());
        return false;
      }
      // Retain the real relaxation's tableau for incremental queries.
      const RAII_Temporary_Real_Relaxation relaxed(x);
      if (!relaxed.lp.is_lp_satisfiable(false)) {
        return false;
      }
      if (first_fractional_coordinate(x.last_generator, relaxed.i_vars)
          == not_a_dimension()) {
        return true;
      }
      // Branch rows and their tableau changes belong to the search.
      // The scratch problem borrows the original constraints.
      MIP_Problem search(relaxed.lp, Inherit_Constraints());
      Generator p = point();
#if PPL_NOISY_SIMPLEX
      mip_recursion_level = 0;
#endif // PPL_NOISY_SIMPLEX
      if (is_mip_satisfiable(search, relaxed.i_vars, p)) {
        x.last_generator = p;
        return true;
      }
      x.status = UNSATISFIABLE;
      return false;
    }
    catch (...) {
      // An interruption or another exception can leave the tableau, the
      // mappings and the pending-constraint bookkeeping out of step.
      // Discard the solver cache so that the next query solves afresh.
      const_cast<MIP_Problem&>(*this).reset_solver_cache();
      throw;
    }
  }
  // We should not be here!
  PPL_UNREACHABLE;
}

PPL::MIP_Problem_Status
PPL::MIP_Problem::solve() const{
  switch (status) {
  case UNSATISFIABLE:
    PPL_ASSERT(OK());
    return UNFEASIBLE_MIP_PROBLEM;
  case UNBOUNDED:
    PPL_ASSERT(OK());
    return UNBOUNDED_MIP_PROBLEM;
  case OPTIMIZED:
    PPL_ASSERT(OK());
    return OPTIMIZED_MIP_PROBLEM;
  case SATISFIABLE: // Fall through.
  case PARTIALLY_SATISFIABLE:
    try {
      MIP_Problem& x = const_cast<MIP_Problem&>(*this);
      if (x.i_variables.empty()) {
        // LP case.
        if (x.is_lp_satisfiable()) {
          x.second_phase();
          if (x.status == UNBOUNDED) {
            return UNBOUNDED_MIP_PROBLEM;
          }
          else {
            PPL_ASSERT(x.status == OPTIMIZED);
            return OPTIMIZED_MIP_PROBLEM;
          }
        }
        return UNFEASIBLE_MIP_PROBLEM;
      }

      // SATISFIABLE already certifies a feasible integer point.
      if (x.status == PARTIALLY_SATISFIABLE
          && mip_has_impossible_integer_equality(x)) {
        x.status = UNSATISFIABLE;
        PPL_ASSERT(x.OK());
        return UNFEASIBLE_MIP_PROBLEM;
      }

      // MIP case.
      MIP_Problem_Status return_value{};
      Generator g = point();
      {
        // Temporarily relax the MIP into an LP problem.
        const RAII_Temporary_Real_Relaxation relaxed(x);
        if (relaxed.lp.is_lp_satisfiable(false)) {
          relaxed.lp.second_phase();
        }
        else {
          x.status = UNSATISFIABLE;
          // NOTE: `relaxed' destroyed: relaxation automatically reset.
          return UNFEASIBLE_MIP_PROBLEM;
        }
        PPL_DIRTY_TEMP(mpq_class, incumbent_solution);
        bool have_incumbent_solution = false;

        MIP_Problem lp_copy(relaxed.lp, Inherit_Constraints());
        PPL_ASSERT(lp_copy.integer_space_dimensions().empty());
        return_value = solve_mip(have_incumbent_solution,
                                 incumbent_solution, g,
                                 lp_copy, relaxed.i_vars);
      } // `relaxed' destroyed here: relaxation automatically reset.

      switch (return_value) {
      case UNFEASIBLE_MIP_PROBLEM:
        x.status = UNSATISFIABLE;
        break;
      case UNBOUNDED_MIP_PROBLEM:
        x.status = UNBOUNDED;
        // A feasible point has been set in `solve_mip()', so that
        // a call to `feasible_point' will be successful.
        x.last_generator = g;
        break;
      case OPTIMIZED_MIP_PROBLEM:
        x.status = OPTIMIZED;
        // Set the internal generator.
        x.last_generator = g;
        break;
      }
      PPL_ASSERT(OK());
      return return_value;
    }
    catch (...) {
      // See is_satisfiable(): discard a possibly inconsistent solver cache.
      const_cast<MIP_Problem&>(*this).reset_solver_cache();
      throw;
    }
  }
  // We should not be here!
  PPL_UNREACHABLE;
}

void
PPL::MIP_Problem::reset_solver_cache() noexcept {
  // Restore the solver state of a newly constructed problem with the same
  // space dimension, stored constraints, integer restrictions, objective,
  // optimization mode and pricing method. Every constraint becomes pending.
  using std::swap;
  Matrix<Row> empty_tableau;
  swap(tableau, empty_tableau);
  working_cost_type empty_cost(dimension_type{0});
  swap(working_cost, empty_cost);
  mapping.clear();
  base.clear();
  internal_space_dim = 0;
  first_pending_constraint = 0;
  initialized = false;
  status = PARTIALLY_SATISFIABLE;
  // Retain the valid old point as inactive storage. A fresh solve will
  // replace it as needed, and this recovery path can run after bad_alloc.
}

void
PPL::MIP_Problem::add_space_dimensions_and_embed(const dimension_type m) {
  // The space dimension of the resulting MIP problem should not
  // overflow the maximum allowed space dimension.
  if (m > (max_space_dimension() - space_dimension())) {
    throw std::length_error("PPL::MIP_Problem::"
                            "add_space_dimensions_and_embed(m):\n"
                            "adding m new space dimensions exceeds "
                            "the maximum allowed space dimension.");
  }
  external_space_dim += m;
  if (status != UNSATISFIABLE) {
    status = PARTIALLY_SATISFIABLE;
  }
  PPL_ASSERT(OK());
}

/*! Preserves query consistency when integer-set allocation retains a prefix.
    Unchanged restrictions retain their cached state; new restrictions invalidate
    non-infeasibility conclusions, including when insertion throws.
    @satisfies PPL-SPEC-001473
*/
void
PPL::MIP_Problem
::add_to_integer_space_dimensions(const Variables_Set& i_vars) {
  if (i_vars.space_dimension() > external_space_dim) {
    throw std::invalid_argument("PPL::MIP_Problem::"
                                "add_to_integer_space_dimension(i_vars):\n"
                                "*this and i_vars are dimension"
                                "incompatible.");
  }
  const dimension_type original_size = i_variables.size();
  try {
    i_variables.insert(i_vars.begin(), i_vars.end());
  } catch (...) {
    if ((i_variables.size() != original_size) && (status != UNSATISFIABLE)) {
      status = PARTIALLY_SATISFIABLE;
    }
    throw;
  }
  // If a new integral variable was inserted, set the internal status to
  // PARTIALLY_SATISFIABLE.
  if ((i_variables.size() != original_size) && (status != UNSATISFIABLE)) {
    status = PARTIALLY_SATISFIABLE;
  }
}

/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
bool
PPL::MIP_Problem::is_in_base(const dimension_type var_index,
                             dimension_type& row_index) const {
  for (row_index = base.size(); row_index-- > 0; ) {
    if (base[row_index] == var_index) {
      return true;
    }
  }
  return false;
}

/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
PPL::dimension_type
PPL::MIP_Problem::merge_split_variable(dimension_type var_index) {
  // Initialize the return value to a dummy index.
  dimension_type unfeasible_tableau_row = not_a_dimension();

  const dimension_type removing_column = mapping[1+var_index].second;

  // Check if the negative part of the split variable is in base:
  // if so, the corresponding row of the tableau becomes non-feasible.
  {
    dimension_type base_index{};
    if (is_in_base(removing_column, base_index)) {
      // Set the return value.
      unfeasible_tableau_row = base_index;
      // Reset base[base_index] to zero to remember non-feasibility.
      base[base_index] = 0;
      // Since the negative part of the variable is in base,
      // the positive part can not be in base too.
      PPL_ASSERT(!is_in_base(mapping[1+var_index].first, base_index));
    }
  }

  tableau.remove_column(removing_column);

  // var_index is no longer split.
  mapping[1+var_index].second = 0;

  // Adjust data structures, `shifting' the proper columns to the left by 1.
  const dimension_type base_size = base.size();
  for (dimension_type i = base_size; i-- > 0; ) {
    if (base[i] > removing_column) {
      --base[i];
    }
  }
  const dimension_type mapping_size = mapping.size();
  for (dimension_type i = mapping_size; i-- > 0; ) {
    if (mapping[i].first > removing_column) {
      --mapping[i].first;
    }
    if (mapping[i].second > removing_column) {
      --mapping[i].second;
    }
  }

  return unfeasible_tableau_row;
}


/*! Compacts split-variable columns while retaining affected-row order.
    @satisfies PPL-SPEC-001475
*/
void
PPL::MIP_Problem::merge_split_variables(
    const std::deque<bool>& merging,
    std::vector<dimension_type>& unfeasible_rows) {
  PPL_ASSERT(merging.size() == internal_space_dim);
  PPL_ASSERT(unfeasible_rows.empty());
  dimension_type count = 0;
  dimension_type small[4];
  for (dimension_type v = internal_space_dim; v-- > 0;) {
    if (merging[v]) {
      if (count < 4) {
        small[count] = v;
      }
      ++count;
    }
  }
  // A few removals cost less than setting up the bulk index map.
  if (count <= 4) {
    for (dimension_type i = 0; i < count; ++i) {
      const auto row = merge_split_variable(small[i]);
      if (row != not_a_dimension()) {
        unfeasible_rows.push_back(row);
      }
    }
    return;
  }

  // First record the descending-variable rank of each removed column.
  const dimension_type width = tableau.num_columns();
  std::vector<dimension_type> renaming(width, not_a_dimension());
  dimension_type rank = 0;
  for (dimension_type v = internal_space_dim; v-- > 0;) {
    if (merging[v]) {
      const auto column = mapping[v + 1].second;
      PPL_ASSERT(column != 0);
      PPL_ASSERT(std::find(base.begin(), base.end(), column) == base.end()
                 || std::find(base.begin(), base.end(), mapping[v + 1].first)
                      == base.end());
      renaming[column] = rank++;
    }
  }
  unfeasible_rows.assign(count, not_a_dimension());
  for (dimension_type i = base.size(); i-- > 0;) {
    const auto r = renaming[base[i]];
    if (r != not_a_dimension()) {
      unfeasible_rows[r] = i;
      base[i] = 0;
    }
  }
  unfeasible_rows.erase(
    std::remove(unfeasible_rows.begin(), unfeasible_rows.end(), not_a_dimension()),
    unfeasible_rows.end());

  // Stable compaction leaves constants and the order of all retained columns.
  dimension_type next = 0;
  for (dimension_type c = 0; c < width; ++c) {
    if (renaming[c] == not_a_dimension()) {
      renaming[c] = next++;
    }
    else {
      renaming[c] = not_a_dimension();
    }
  }
  for (auto& b : base) {
    b = renaming[b];
  }
  for (auto& m : mapping) {
    m.first = renaming[m.first];
    const auto second = renaming[m.second];
    m.second = second == not_a_dimension() ? 0 : second;
  }
  for (dimension_type i = 0; i < tableau.num_rows(); ++i) {
    tableau[i].erase_and_reindex(renaming, width - count);
  }

  tableau.remove_trailing_columns(count);
}

/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
bool
PPL::MIP_Problem::is_satisfied(const Constraint& c, const Generator& g) {
  // Scalar_Products::sign() requires the second argument to be at least
  // as large as the first one.
  const int sp_sign
    = (g.space_dimension() <= c.space_dimension())
    ? Scalar_Products::sign(g, c)
    : Scalar_Products::sign(c, g);
  return c.is_inequality() ? (sp_sign >= 0) : (sp_sign == 0);
}

/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
bool
PPL::MIP_Problem::is_saturated(const Constraint& c, const Generator& g) {
  // Scalar_Products::sign() requires the space dimension of the second
  // argument to be at least as large as the one of the first one.
  const int sp_sign
    = (g.space_dimension() <= c.space_dimension())
    ? Scalar_Products::sign(g, c)
    : Scalar_Products::sign(c, g);
  return sp_sign == 0;
}

/* @satisfies PPL-SPEC-001472
   @satisfies PPL-SPEC-001475 */
bool
PPL::MIP_Problem
::parse_constraints(dimension_type& additional_tableau_rows,
                    dimension_type& additional_slack_variables,
                    std::deque<bool>& is_tableau_constraint,
                    std::deque<bool>& is_satisfied_inequality,
                    std::deque<bool>& is_nonnegative_variable,
                    std::deque<bool>& is_remergeable_variable,
                    bool use_cached_point) const {
  // Initially all containers are empty.
  PPL_ASSERT(is_tableau_constraint.empty()
             && is_satisfied_inequality.empty()
             && is_nonnegative_variable.empty()
             && is_remergeable_variable.empty());

  const dimension_type cs_space_dim = external_space_dim;
  const dimension_type cs_num_rows = input_cs.size();
  const dimension_type cs_num_pending
    = cs_num_rows - first_pending_constraint;

  // Counters determining the change in dimensions of the tableau:
  // initialized here, they will be updated while examining `input_cs'.
  additional_tableau_rows = cs_num_pending;
  additional_slack_variables = 0;

  // Resize containers appropriately.

  // On exit, `is_tableau_constraint[i]' will be true if and only if
  // `input_cs[first_pending_constraint + i]' is neither a tautology
  // (e.g., 1 >= 0) nor a non-negativity constraint (e.g., X >= 0).
  (void) is_tableau_constraint.insert(is_tableau_constraint.end(),
                                      cs_num_pending, true);

  // A true `is_satisfied_inequality[i]' records an enabled cached-point
  // hint for a pending multivariable inequality. Disabled hints stay false.
  (void) is_satisfied_inequality.insert(is_satisfied_inequality.end(),
                                        cs_num_pending, false);

  // On exit, `is_nonnegative_variable[j]' will be true if and only if
  // Variable(j) is bound to be nonnegative in `input_cs'.
  (void) is_nonnegative_variable.insert(is_nonnegative_variable.end(),
                                        cs_space_dim, false);

  // On exit, `is_remergeable_variable[j]' will be true if and only if
  // Variable(j) was initially split and is now remergeable.
  (void) is_remergeable_variable.insert(is_remergeable_variable.end(),
                                        internal_space_dim, false);

  // Check for variables that are already known to be nonnegative
  // due to non-pending constraints.
  const dimension_type mapping_size = mapping.size();
  if (mapping_size > 0) {
    // Note: mapping[0] is associated to the cost function.
    for (dimension_type i = std::min(mapping_size - 1, cs_space_dim);
         i-- > 0; ) {
      if (mapping[i + 1].second == 0) {
        is_nonnegative_variable[i] = true;
      }
    }
  }

  // Process each pending constraint in `input_cs' and
  //  - detect variables that are constrained to be nonnegative;
  //  - detect (non-negativity or tautology) pending constraints that
  //    will not be part of the tableau;
  //  - count the number of new slack variables.
  for (dimension_type i = cs_num_rows; i-- > first_pending_constraint; ) {
    const Constraint& cs_i = *(input_cs[i]);
    const dimension_type cs_i_end = cs_i.space_dimension() + 1;

    const dimension_type nonzero_coeff_column_index
      = cs_i.expression().first_nonzero(dimension_type{1}, cs_i_end);
    const bool found_a_nonzero_coeff = (nonzero_coeff_column_index != cs_i_end);
    const bool found_many_nonzero_coeffs
      = (found_a_nonzero_coeff
         && !cs_i.expression().all_zeroes(nonzero_coeff_column_index + 1,
                                               cs_i_end));

    // If more than one coefficient is nonzero,
    // continue with next constraint.
    if (found_many_nonzero_coeffs) {
      if (cs_i.is_inequality()) {
        ++additional_slack_variables;
      }
      // Use the cached point only when it represents the retained LP basis
      // point (or the certified origin of a fresh tableau). A satisfied row
      // can then use its slack without an artificial variable, provided
      // that subsequent variable merges do not invalidate this hint.
      if (use_cached_point
          && cs_i.is_inequality() && is_satisfied(cs_i, last_generator)) {
        is_satisfied_inequality[i - first_pending_constraint] = true;
      }
      continue;
    }

    if (!found_a_nonzero_coeff) {
      // All coefficients are 0.
      // The constraint is either trivially true or trivially false.
      if (cs_i.is_inequality()) {
        if (cs_i.inhomogeneous_term() < 0) {
          // A constraint such as -1 >= 0 is trivially false.
          return false;
        }
      }
      else {
        // The constraint is an equality.
        if (cs_i.inhomogeneous_term() != 0) {
          // A constraint such as 1 == 0 is trivially false.
          return false;
        }
      }
      // Here the constraint is trivially true.
      is_tableau_constraint[i - first_pending_constraint] = false;
      --additional_tableau_rows;
      continue;
    }
    else {
      // Here we have only one nonzero coefficient.
      /*

      We have the following methods:
      A) Do split the variable and do add the constraint
         in the tableau.
      B) Do not split the variable and do add the constraint
         in the tableau.
      C) Do not split the variable and do not add the constraint
         in the tableau.

      Let the constraint be (a*v + b relsym 0).
      These are the 12 possible combinations we can have:
                a |  b | relsym | method
      ----------------------------------
      1)       >0 | >0 |   >=   |   A
      2)       >0 | >0 |   ==   |   A
      3)       <0 | <0 |   >=   |   A
      4)       >0 | =0 |   ==   |   B
      5)       >0 | <0 |   ==   |   B
      Note:    <0 | >0 |   ==   | impossible by strong normalization
      Note:    <0 | =0 |   ==   | impossible by strong normalization
      Note:    <0 | <0 |   ==   | impossible by strong normalization
      6)       >0 | <0 |   >=   |   B
      7)       >0 | =0 |   >=   |   C
      8)       <0 | >0 |   >=   |   A
      9)       <0 | =0 |   >=   |   A

      The next lines will apply the correct method to each case.
      */

      // The variable index is not equal to the column index.
      const dimension_type nonzero_var_index = nonzero_coeff_column_index - 1;

      const int sgn_a = sgn(cs_i.coefficient(Variable(nonzero_var_index)));
      const int sgn_b = sgn(cs_i.inhomogeneous_term());

      // Cases 1-3: apply method A.
      if (sgn_a == sgn_b) {
        if (cs_i.is_inequality()) {
          ++additional_slack_variables;
        }
      }
      // Cases 4-5: apply method B.
      else if (cs_i.is_equality()) {
        is_nonnegative_variable[nonzero_var_index] = true;
      // Case 6: apply method B.
      }
      else if (sgn_b < 0) {
        is_nonnegative_variable[nonzero_var_index] = true;
        ++additional_slack_variables;
      }
      // Case 7: apply method C.
      else if (sgn_a > 0) {
        if (!is_nonnegative_variable[nonzero_var_index]) {
          is_nonnegative_variable[nonzero_var_index] = true;
          if (nonzero_coeff_column_index < mapping_size) {
            // Remember to merge back the positive and negative parts.
            PPL_ASSERT(nonzero_var_index < internal_space_dim);
            is_remergeable_variable[nonzero_var_index] = true;
          }
        }
        is_tableau_constraint[i - first_pending_constraint] = false;
        --additional_tableau_rows;
      }
      // Cases 8-9: apply method A.
      else {
        PPL_ASSERT(cs_i.is_inequality());
        ++additional_slack_variables;
      }
    }
  }
  return true;
}

/* @satisfies PPL-SPEC-001472
   @satisfies PPL-SPEC-001475 */
void
PPL::MIP_Problem::process_pending_constraints(bool use_cached_point) {
  // Check the pending constraints to adjust the data structures.
  // If `false' is returned, they are trivially unfeasible.
  dimension_type additional_tableau_rows = 0;
  dimension_type additional_slack_vars = 0;
  std::deque<bool> is_tableau_constraint;
  std::deque<bool> is_satisfied_inequality;
  std::deque<bool> is_nonnegative_variable;
  std::deque<bool> is_remergeable_variable;
  if (!parse_constraints(additional_tableau_rows,
                         additional_slack_vars,
                         is_tableau_constraint,
                         is_satisfied_inequality,
                         is_nonnegative_variable,
                         is_remergeable_variable,
                         use_cached_point)) {
    status = UNSATISFIABLE;
    return;
  }

  // Merge back any variable that was previously split into a positive
  // and a negative part and is now known to be nonnegative.
  std::vector<dimension_type> unfeasible_tableau_rows;
  merge_split_variables(is_remergeable_variable, unfeasible_tableau_rows);

  // Merging a basic negative part changes the current basis point: the
  // old cached point no longer justifies a feasible new slack variable.
  if (!unfeasible_tableau_rows.empty()) {
    std::fill(is_satisfied_inequality.begin(),
              is_satisfied_inequality.end(), false);
  }

  const dimension_type old_tableau_num_rows = tableau.num_rows();
  const dimension_type old_tableau_num_cols = tableau.num_columns();
  const dimension_type first_free_tableau_index = old_tableau_num_cols - 1;

  // Update mapping for the new problem variables (if any).
  dimension_type additional_problem_vars = 0;
  if (external_space_dim > internal_space_dim) {
    const dimension_type space_diff = external_space_dim - internal_space_dim;
    for (dimension_type i = 0, j = 0; i < space_diff; ++i) {
      // Let `mapping' associate the variable index with the corresponding
      // tableau column: split the variable into positive and negative
      // parts if it is not known to be nonnegative.
      const dimension_type positive = first_free_tableau_index + j;
      if (is_nonnegative_variable[internal_space_dim + i]) {
        // Do not split.
        mapping.push_back(std::make_pair(positive, 0));
        ++j;
        ++additional_problem_vars;
      }
      else {
        // Split: negative index is positive + 1.
        mapping.push_back(std::make_pair(positive, positive + 1));
        j += 2;
        additional_problem_vars += 2;
      }
    }
  }

  // Resize the tableau: first add additional rows ...
  if (additional_tableau_rows > 0) {
    tableau.add_zero_rows(additional_tableau_rows);
  }

  // ... then add additional columns.
  // We need columns for additional (split) problem variables, additional
  // slack variables and additional artificials.
  // The number of artificials to be added is computed as:
  // * number of pending constraints entering the tableau
  //     minus
  // * pending inequalities with a usable cached-point satisfaction hint
  //     plus
  // * number of non-pending constraints that are no longer satisfied
  //   due to re-merging of split variables.

  const dimension_type num_satisfied_inequalities
    = static_cast<dimension_type>(std::count(is_satisfied_inequality.begin(),
                                             is_satisfied_inequality.end(),
                                             true));
  const dimension_type unfeasible_tableau_rows_size
    = unfeasible_tableau_rows.size();

  PPL_ASSERT(additional_tableau_rows >= num_satisfied_inequalities);
  const dimension_type additional_artificial_vars
    = (additional_tableau_rows - num_satisfied_inequalities)
    + unfeasible_tableau_rows_size;

  const dimension_type additional_tableau_columns
    = additional_problem_vars
    + additional_slack_vars
    + additional_artificial_vars;

  if (additional_tableau_columns > 0) {
    tableau.add_zero_columns(additional_tableau_columns);
  }

  // Dimensions of the tableau after resizing.
  const dimension_type tableau_num_rows = tableau.num_rows();
  const dimension_type tableau_num_cols = tableau.num_columns();

  // The following vector will be useful know if a constraint is feasible
  // and does not require an additional artificial variable.
  std::deque<bool> worked_out_row(tableau_num_rows, false);

  // Sync the `base' vector size to the new tableau: fill with zeros
  // to encode that these rows are not OK and must be adjusted.
  (void) base.insert(base.end(), additional_tableau_rows, 0);
  const dimension_type base_size = base.size();

  // These indexes will be used to insert slack and artificial variables
  // in the appropriate position.
  dimension_type slack_index
    = tableau_num_cols - additional_artificial_vars - 1;
  dimension_type artificial_index = slack_index;

  // The first column index of the tableau that contains an
  // artificial variable. Encode with 0 the fact the there are not
  // artificial variables.
  const dimension_type begin_artificials
    = (additional_artificial_vars > 0)
    ? artificial_index
    : 0;

  // Proceed with the insertion of the constraints.
  for (dimension_type k = tableau_num_rows,
       i = input_cs.size() - first_pending_constraint; i-- > 0; ) {
    if (!is_tableau_constraint[i]) {
      continue;
    }
    // Copy the original constraint in the tableau.
    Row& tableau_k = tableau[--k];
    Row::iterator itr = tableau_k.end();

    const Constraint& c = *(input_cs[i + first_pending_constraint]);
    const Constraint::expr_type c_e = c.expression();
    for (auto j = c_e.begin(),
           j_end = c_e.end(); j != j_end; ++j) {
      Coefficient_traits::const_reference coeff_sd = *j;
      const std::pair<dimension_type, dimension_type> mapped
        = mapping[j.variable().space_dimension()];
      itr = tableau_k.insert(itr, mapped.first, coeff_sd);
      // Split if needed.
      if (mapped.second != 0) {
        itr = tableau_k.insert(itr, mapped.second);
        neg_assign(*itr, coeff_sd);
      }
    }
    Coefficient_traits::const_reference inhomo = c.inhomogeneous_term();
    if (inhomo != 0) {
      (void) tableau_k.insert(itr, mapping[0].first, inhomo);
      // Split if needed.
      if (mapping[0].second != 0) {
        itr = tableau_k.insert(itr, mapping[0].second);
        neg_assign(*itr, inhomo);
      }
    }

    // Add the slack variable, if needed.
    if (c.is_inequality()) {
      neg_assign(tableau_k[--slack_index], Coefficient_one());
      // If the constraint is already satisfied, we will not use artificial
      // variables to compute a feasible base: this to speed up
      // the algorithm.
      if (is_satisfied_inequality[i]) {
        base[k] = slack_index;
        worked_out_row[k] = true;
      }
    }
    for (dimension_type j = base_size; j-- > 0; ) {
      if ((k != j) && (base[j] != 0) && (tableau_k.get(base[j]) != 0)) {
        linear_combine(tableau_k, tableau[j], base[j]);
      }
    }
  }

  // Let all inhomogeneous terms in the tableau be nonpositive,
  // so as to simplify the insertion of artificial variables
  // (the coefficient of each artificial variable will be 1).
  for (dimension_type i = tableau_num_rows; i-- > 0 ; ) {
    Row& tableau_i = tableau[i];
    if (tableau_i.get(dimension_type{0}) > 0) {
      for (auto& coefficient : tableau_i) {
        neg_assign(coefficient);
      }
    }
  }

  // Reset the working cost function to have the right size.
  working_cost = working_cost_type(tableau_num_cols);

  // Set up artificial variables: these will have coefficient 1 in the
  // constraint, will enter the base and will have coefficient -1 in
  // the cost function.

  // This is used as a hint for insertions in working_cost.
  working_cost_type::iterator cost_itr = working_cost.end();

  // First go through non-pending constraints that became unfeasible
  // due to re-merging of split variables.
  for (dimension_type i = 0; i < unfeasible_tableau_rows_size; ++i) {
    (void) tableau[unfeasible_tableau_rows[i]].insert(artificial_index,
                                                      Coefficient_one());
    cost_itr = working_cost.insert(cost_itr, artificial_index);
    *cost_itr = -1;
    base[unfeasible_tableau_rows[i]] = artificial_index;
    ++artificial_index;
  }
  // Then go through newly added tableau rows, disregarding inequalities
  // with a usable cached-point hint (encoded in `worked_out_row').
  for (dimension_type i = old_tableau_num_rows; i < tableau_num_rows; ++i) {
    if (worked_out_row[i]) {
      continue;
    }
    (void) tableau[i].insert(artificial_index, Coefficient_one());
    cost_itr = working_cost.insert(cost_itr, artificial_index);
    *cost_itr = -1;
    base[i] = artificial_index;
    ++artificial_index;
  }
  // One past the last tableau column index containing an artificial variable.
  const dimension_type end_artificials = artificial_index;

  // Set the extra-coefficient of the cost functions to record its sign.
  // This is done to keep track of the possible sign's inversion.
  const dimension_type last_obj_index = working_cost.size() - 1;
  (void) working_cost.insert(cost_itr, last_obj_index, Coefficient_one());

  // Express the problem in terms of the variables in base.
  {
    working_cost_type::const_iterator itr = working_cost.end();
    for (dimension_type i = tableau_num_rows; i-- > 0; ) {
      itr = working_cost.lower_bound(itr, base[i]);
      if ((itr != working_cost.end()) && (itr.index() == base[i]) && (*itr != 0)) {
        linear_combine(working_cost, tableau[i], base[i]);
        // itr has been invalidated by the call to linear_combine().
        itr = working_cost.end();
      }
    }
  }

  // Deal with zero dimensional problems.
  if (space_dimension() == 0) {
    status = OPTIMIZED;
    last_generator = point();
    return;
  }
  // Deal with trivial cases.
  // If there is no constraint in the tableau, then the feasible region
  // is only delimited by non-negativity constraints. Therefore,
  // the problem is unbounded as soon as the cost function has
  // a variable with a positive coefficient.
  if (tableau_num_rows == 0) {
    if (is_unbounded_obj_function(input_obj_function, mapping, opt_mode)) {
      // Ensure the right space dimension is obtained.
      last_generator = point();
      last_generator.set_space_dimension(space_dimension());
      status = UNBOUNDED;
      return;
    }

    // The problem is neither trivially unfeasible nor trivially unbounded.
    // The tableau was successful computed and the caller has to figure
    // out which case applies.
    status = OPTIMIZED;
    // Ensure the right space dimension is obtained.
    last_generator = point();
    last_generator.set_space_dimension(space_dimension());
    return;
  }

  // The first-phase objective is minus the sum of nonnegative artificial
  // variables. Zero already attains its upper bound: further pricing would
  // only change the basis through degenerate pivots.
  const bool first_phase_successful
    = working_cost.get(dimension_type{0}) == 0
      || ((get_control_parameter(PRICING) == PRICING_STEEPEST_EDGE_FLOAT)
          ? compute_simplex_using_steepest_edge_float()
          : compute_simplex_using_exact_pricing());

#if PPL_NOISY_SIMPLEX
  std::cout << "MIP_Problem::process_pending_constraints(): "
            << "1st phase ended at iteration " << num_iterations
            << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX

  if (!first_phase_successful || (working_cost.get(dimension_type{0}) != 0)) {
    // The feasible region is empty.
    status = UNSATISFIABLE;
    return;
  }

  // Prepare *this for a possible second phase.
  if (begin_artificials != 0) {
    // The auxiliary objective has served its purpose. Keeping it through
    // cleanup would waste row combinations and could overflow unnecessarily.
    // second_phase() rebuilds the client's objective from input_obj_function.
    working_cost = working_cost_type(tableau_num_cols);
    working_cost[tableau_num_cols - 1] = 1;
    erase_artificials(begin_artificials, end_artificials);
  }
  compute_generator();
  status = SATISFIABLE;
}

namespace {

#if defined(PPL_GMP_INTEGERS) && PPL_USE_SPARSE_MATRIX

// Integer bounds discard only provably inferior exact-pricing candidates.
// Fifteen leading bits per factor keep the squared product within uint64_t;
// a separate power-of-two scale preserves arbitrarily large coefficients.
/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  @satisfies PPL-SPEC-001480
*/
struct Pricing_Bounds {
  std::uint64_t lower;
  std::uint64_t upper;
};
/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  @satisfies PPL-SPEC-001480
*/
struct Pricing_Leading {
  std::uint64_t lower;
  std::uint64_t upper;
  mp_bitcnt_t shift;
};
/*! \brief Bounds an integer magnitude by a scaled leading-bit interval.

    Retain at most fifteen leading bits and keep the discarded binary scale
    separately. If bits are discarded, enlarge the upper endpoint by one
    so the interval encloses the original magnitude without constructing a
    large squared product. Use scratch for the truncated quotient.
@satisfies PPL-SPEC-001480
*/
Pricing_Leading
pricing_leading(const mpz_class& value, mpz_class& scratch) {
  Pricing_Leading r;
  const auto bits = mpz_sizeinbase(value.get_mpz_t(), 2);
  r.shift = bits > 15 ? bits - 15 : 0;
  mpz_tdiv_q_2exp(scratch.get_mpz_t(), value.get_mpz_t(), r.shift);
  r.lower = mpz_get_ui(scratch.get_mpz_t());
  r.upper = r.lower + (r.shift != 0);
  return r;
}

/*! Adds an outward enclosure of a squared product divided by 2^scale.
    On overflow, leave the sum unchanged and retain exact evaluation.
    @satisfies PPL-SPEC-001480
*/
bool
pricing_add_square(Pricing_Bounds& result, const Pricing_Leading& a,
                   const Pricing_Leading& b, mp_bitcnt_t scale) {
  // Accumulate an enclosure of a squared scaled product. Round the lower
  // endpoint down and the upper endpoint up during right shifts; decline
  // the fast path before a shift or sum would overflow its carrier.
  std::uint64_t lo = a.lower * b.lower;
  std::uint64_t hi = a.upper * b.upper;
  lo *= lo;
  hi *= hi;
  const auto shift = 2 * (a.shift + b.shift);
  if (shift >= scale) {
    const auto n = shift - scale;
    if (n >= 64 || hi > (std::numeric_limits<std::uint64_t>::max() >> n)) {
      return false;
    }
    lo <<= n;
    hi <<= n;
  }
  else {
    const auto n = scale - shift;
    if (n >= 64) {
      lo = 0;
      hi = hi != 0;
    }
    else {
      lo >>= n;
      hi = (hi >> n) + ((hi & ((std::uint64_t{1} << n) - 1)) != 0);
    }
  }
#if defined(PPL_TEST_PRICING_ACCUMULATOR_LIMIT)
  constexpr std::uint64_t limit = PPL_TEST_PRICING_ACCUMULATOR_LIMIT;
  if (hi > limit || result.upper > limit - hi) {
#else
  if (result.upper > std::numeric_limits<std::uint64_t>::max() - hi) {
#endif
    return false;
  }
  result.lower += lo;
  result.upper += hi;
  return true;
}

/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \param n Unsigned integer to import without narrowing.
  \return Exact integer equal to the unsigned input.
  @satisfies PPL-SPEC-001480
*/
mpz_class
pricing_integer(std::uint64_t n) {
  mpz_class r;
  // unsigned long can be narrower than uint64_t.
  mpz_import(r.get_mpz_t(), 1, 1, sizeof(n), 0, 0, &n);
  return r;
}

// Compare dyadic bounds without materializing arbitrarily long zero tails.
/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \param x Left operand of the comparison or arithmetic operation.
  \param sx Binary exponent applied to the first nonnegative integer.
  \param y Right operand of the comparison or arithmetic operation.
  \param sy Binary exponent applied to the second nonnegative integer.
  \return A negative value, zero or a positive value according to the order
    of the scaled integers.
  @satisfies PPL-SPEC-001480
*/
int
pricing_compare(const mpz_class& x, mp_bitcnt_t sx, const mpz_class& y,
                mp_bitcnt_t sy) {
  // Compare nonnegative integers with separate binary scale factors.
  // Different total bit lengths decide order without materializing a shift;
  // equal lengths need only the relative scale difference.
  if (x == 0 || y == 0) {
    return mpz_cmp(x.get_mpz_t(), y.get_mpz_t());
  }
  const auto bx = mpz_sizeinbase(x.get_mpz_t(), 2) + sx;
  const auto by = mpz_sizeinbase(y.get_mpz_t(), 2) + sy;
  if (bx != by) {
    return bx > by ? 1 : -1;
  }
  mpz_class z;
  if (sx > sy) {
    mpz_mul_2exp(z.get_mpz_t(), x.get_mpz_t(), sx - sy);
    return mpz_cmp(z.get_mpz_t(), y.get_mpz_t());
  }
  mpz_mul_2exp(z.get_mpz_t(), y.get_mpz_t(), sy - sx);
  return mpz_cmp(x.get_mpz_t(), z.get_mpz_t());
}

/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \param tableau Current simplex tableau used to bound candidate edge norms.
  \param working_cost Current exact simplex objective row.
  \param norm_factor Per-row factors used in exact edge norms.
  \param squared_lcm_basis Squared common denominator of the current basis.
  \param columns Candidate column sequence pruned in place.
  @satisfies PPL-SPEC-001480
*/
void
prune_exact_pricing_columns(
    const PPL::Matrix<PPL::Sparse_Row>& tableau,
    const PPL::Sparse_Row& working_cost,
    const std::vector<PPL::Coefficient>& norm_factor,
    const mpz_class& squared_lcm_basis,
    std::vector<std::pair<PPL::dimension_type, PPL::Coefficient>>& columns) {
  // Prune only pricing candidates whose optimistic score is strictly below
  // a retained candidate's pessimistic score. Overlapping intervals and
  // ties proceed to the original exact comparison.
  const auto tableau_num_rows = tableau.num_rows();

  const size_t count = columns.size();
  PPL_ASSERT(count > 1);
  PPL_ASSERT(mpz_sizeinbase(squared_lcm_basis.get_mpz_t(), 2) > 30);
  std::vector<size_t> max_product(
      count, (mpz_sizeinbase(squared_lcm_basis.get_mpz_t(), 2) + 1) / 2);
  std::vector<Pricing_Leading> factors;
  factors.reserve(tableau_num_rows);
  mpz_class scratch;
  for (PPL::dimension_type i = 0; i < tableau_num_rows; ++i) {
    factors.push_back(pricing_leading(norm_factor[i], scratch));
    const auto fbits = mpz_sizeinbase(norm_factor[i].get_mpz_t(), 2);
    auto j = tableau[i].begin();
    size_t k = 0;
    while (j != tableau[i].end() && k < count) {
      while (k < count && j.index() > columns[k].first) {
        ++k;
      }
      if (k == count) {
        break;
      }
      if (j.index() < columns[k].first) {
        j = tableau[i].lower_bound(j, columns[k].first);
      }
      else {
        max_product[k] = std::max(
          max_product[k], fbits + mpz_sizeinbase((*j).get_mpz_t(), 2));
        ++j;
        ++k;
      }
    }
  }
  std::vector<mp_bitcnt_t> scale(count);
  std::vector<Pricing_Bounds> norms(count, {0, 0});
  std::vector<Pricing_Leading> costs;
  costs.reserve(count);
  for (size_t k = 0; k < count; ++k) {
    // Keep each summand within 30 significant bits. The initial quotient
    // also fits unsigned long on 32-bit platforms.
    scale[k] = 2 * max_product[k] - 30;
    mpz_tdiv_q_2exp(scratch.get_mpz_t(), squared_lcm_basis.get_mpz_t(),
                   scale[k]);
    norms[k].lower = mpz_get_ui(scratch.get_mpz_t());
    mpz_cdiv_q_2exp(scratch.get_mpz_t(), squared_lcm_basis.get_mpz_t(),
                   scale[k]);
    norms[k].upper = mpz_get_ui(scratch.get_mpz_t());
    costs.push_back(
        pricing_leading(working_cost.get(columns[k].first), scratch));
    costs.back().lower *= costs.back().lower;
    costs.back().upper *= costs.back().upper;
    costs.back().shift *= 2;
  }
  for (PPL::dimension_type i = 0; i < tableau_num_rows; ++i) {
    const PPL::Sparse_Row& row = tableau[i];
    auto j = row.begin();
    size_t k = 0;
    while (j != row.end() && k < count) {
      while (k < count && j.index() > columns[k].first) {
        ++k;
      }
      if (k == count) {
        break;
      }
      if (j.index() < columns[k].first) {
        j = row.lower_bound(j, columns[k].first);
      }
      else {
        if (!pricing_add_square(norms[k], pricing_leading(*j, scratch),
                                factors[i], scale[k])) {
          return;
        }
        ++j;
        ++k;
      }
    }
  }
  // The lower score uses the upper norm. Discard a challenger only if its
  // upper score is strictly smaller, keeping ties and overlapping bounds
  // for the original exact calculation and reverse-column tie ordering.
  size_t best = 0;
  for (size_t k = 1; k < count; ++k) {
    if (pricing_compare(mpz_class(pricing_integer(costs[k].lower) *
                                  pricing_integer(norms[best].upper)),
                        costs[k].shift + scale[best],
                        mpz_class(pricing_integer(costs[best].lower) *
                                  pricing_integer(norms[k].upper)),
                        costs[best].shift + scale[k]) > 0) {
      best = k;
    }
  }
  size_t out = 0;
  for (size_t k = 0; k < count; ++k) {
    if (k == best ||
        pricing_compare(mpz_class(pricing_integer(costs[best].lower) *
                                  pricing_integer(norms[k].lower)),
                        costs[best].shift + scale[k],
                        mpz_class(pricing_integer(costs[k].upper) *
                                  pricing_integer(norms[best].upper)),
                        costs[k].shift + scale[best]) <= 0) {
      columns[out++].first = columns[k].first;
    }
  }
  columns.resize(out);
}

#endif // defined(PPL_GMP_INTEGERS) && PPL_USE_SPARSE_MATRIX

// A positive magnitude is represented as fraction * 2^exponent. Keeping
// exponents separate avoids overflowing the conversion of large integers.
/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  @satisfies PPL-SPEC-001480
*/
struct Floating_Magnitude {
  double fraction;
  std::int64_t exponent;
};

/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \param value Exact coefficient whose absolute magnitude is converted.
  \return Absolute coefficient magnitude as a fraction and binary exponent.
  @satisfies PPL-SPEC-001480
*/
Floating_Magnitude
floating_magnitude(PPL::Coefficient_traits::const_reference value) {
#ifdef PPL_GMP_INTEGERS
  long exponent = 0;
  const double fraction = std::abs(mpz_get_d_2exp(&exponent, value.get_mpz_t()));
#else
  int exponent = 0;
  const double fraction = std::frexp(
    std::abs(static_cast<double>(raw_value(value))), &exponent);
#endif
  return {fraction, exponent};
}

// The squared edge length is sum * 2^(2*scale). Its initial 1 term is
// represented exactly, and rescaling keeps each added square bounded.
/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  @satisfies PPL-SPEC-001480
*/
struct Floating_Edge {
  double sum = 1.0;
  std::int64_t scale = 0;
};

/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \param value Scaled nonnegative square contribution.
  \param shift Nonpositive binary scale relative to the accumulator exponent.
  \return The contribution at the requested binary scale, or zero on
    underflow.
  @satisfies PPL-SPEC-001480
*/
double
scale_square(double value, std::int64_t shift) {
  PPL_ASSERT(shift <= 0);
  if (shift == 0) {
    return value;
  }
  if (shift < std::numeric_limits<double>::min_exponent
                - std::numeric_limits<double>::digits) {
    // The omitted square is below the range of the scaled accumulator.
    return 0.0;
  }
  return std::ldexp(value, static_cast<int>(2 * shift));
}

/*! \brief Accumulates a squared coefficient-to-basis ratio for floating pricing.

    The basis magnitude must be nonzero. Keep the sum normalized to a shared
    binary exponent, rescaling the existing sum when a larger exponent is
    encountered. Aligned squares below the double range contribute zero;
    this is the approximate pricing heuristic, not an exact edge norm.
@satisfies PPL-SPEC-001480
*/
void
add_edge_square(Floating_Edge& edge, const Floating_Magnitude& coefficient,
                const Floating_Magnitude& basis) {
  const double ratio = coefficient.fraction / basis.fraction;
  const double square = ratio * ratio;
  const auto exponent = coefficient.exponent - basis.exponent;
  if (exponent > edge.scale) {
    edge.sum = scale_square(edge.sum, edge.scale - exponent) + square;
    edge.scale = exponent;
  }
  else {
    edge.sum += scale_square(square, exponent - edge.scale);
  }
}

/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \param cost Objective coefficient whose cost-to-edge score is computed.
  \param edge Scaled sum of squares representing the candidate edge norm.
  \return Scaled cost-to-edge magnitude for the pricing comparison.
  @satisfies PPL-SPEC-001480
*/
Floating_Magnitude
floating_score(PPL::Coefficient_traits::const_reference cost,
               const Floating_Edge& edge) {
  const auto magnitude = floating_magnitude(cost);
  int adjustment;
  const double fraction = std::frexp(
    magnitude.fraction / std::sqrt(edge.sum), &adjustment);
  return {fraction, magnitude.exponent - edge.scale + adjustment};
}

/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \return True exactly when the first scaled score exceeds the second.
  @satisfies PPL-SPEC-001480
*/
bool
larger_score(const Floating_Magnitude& x, const Floating_Magnitude& y) {
  return x.exponent > y.exponent
         || (x.exponent == y.exponent && x.fraction > y.fraction);
}

// Return 0 for no eligible column, its index for a sole eligible column,
// or not_a_dimension() when pricing really needs to compare candidates.
/*!
  \brief Implements the specified exact or scaled floating cost-to-edge
    pricing, tie order and safe candidate pruning.
  \tparam Row Admitted Row type used by the selected operation.
  \param cost Current objective row to inspect for a unique eligible column.
  \param sign Sign of the eligible nonzero objective coefficients.
  \return The sole eligible column, or not_a_dimension() when there are zero
    or multiple candidates.
  @satisfies PPL-SPEC-001480
*/
template <typename Row>
PPL::dimension_type
sole_pricing_column(const Row& cost, int sign) {
  // Return a column only if exactly one eligible cost has the requested
  // sign. Multiple candidates require the ordinary pricing comparison.
  PPL::dimension_type candidate = 0;
  const auto last = cost.size() - 1;
  for (auto i = cost.lower_bound(1), end = cost.find(last); i != end; ++i) {
    if (sgn(*i) == sign) {
      if (candidate != 0) {
        return PPL::not_a_dimension();
      }
      candidate = i.index();
    }
  }
  return candidate;
}

} // namespace

/*! @satisfies PPL-SPEC-001480 */
PPL::dimension_type
PPL::MIP_Problem::steepest_edge_float_entering_index() const {
  // Score eligible entering columns by cost relative to the scaled edge
  // norm. The reverse traversal supplies the existing highest-column
  // tie ordering without changing the pricing rule.
  const dimension_type rows = tableau.num_rows();
  const dimension_type last = tableau.num_columns() - 1;
  PPL_ASSERT(rows == base.size());
  const int cost_sign = sgn(working_cost.get(last));
#if PPL_USE_SPARSE_MATRIX
  static PPL_TLS std::vector<std::pair<dimension_type, Floating_Edge>> columns;
  columns.clear();
#endif
  const auto candidate = sole_pricing_column(working_cost, cost_sign);
  if (candidate != not_a_dimension()) {
    return candidate;
  }
  dimension_type entering_index = 0;
  Floating_Magnitude current{0.0, 0};

#if PPL_USE_SPARSE_MATRIX

  columns.reserve(working_cost.size() - 2);
  for (auto i = working_cost.lower_bound(1), end = working_cost.find(last);
       i != end; ++i) {
    if (sgn(*i) == cost_sign) {
      columns.emplace_back(i.index(), Floating_Edge{});
    }
  }
  for (dimension_type i = rows; i-- > 0;) {
    const Row& row = tableau[i];
    PPL_ASSERT(row.get(base[i]) != 0);
    const auto basis = floating_magnitude(row.get(base[i]));
    auto j = row.begin();
    auto k = columns.begin();
    while (j != row.end() && k != columns.end()) {
      while (k != columns.end() && j.index() > k->first) {
        ++k;
      }
      if (k == columns.end()) {
        break;
      }
      if (j.index() < k->first) {
        j = row.lower_bound(j, k->first);
      }
      else {
        WEIGHT_BEGIN();
        add_edge_square(k->second, floating_magnitude(*j), basis);
        WEIGHT_ADD(22);
        ++j;
        ++k;
      }
    }
  }
  // Backwards traversal preserves the highest-column tie ordering.
  auto cost = working_cost.end();
  for (auto i = columns.rbegin(); i != columns.rend(); ++i) {
    cost = working_cost.lower_bound(cost, i->first);
    PPL_ASSERT(cost != working_cost.end() && cost.index() == i->first);
    const auto challenger = floating_score(*cost, i->second);
    if (entering_index == 0 || larger_score(challenger, current)) {
      current = challenger;
      entering_index = i->first;
    }
  }

#else // !PPL_USE_SPARSE_MATRIX

  for (dimension_type j = last; j-- > 1;) {
    Coefficient_traits::const_reference cost = working_cost[j];
    if (sgn(cost) == cost_sign) {
      WEIGHT_BEGIN();
      Floating_Edge edge;
      for (dimension_type i = rows; i-- > 0;) {
        Coefficient_traits::const_reference value = tableau[i][j];
        if (value != 0) {
          PPL_ASSERT(tableau[i][base[i]] != 0);
          add_edge_square(edge, floating_magnitude(value),
                          floating_magnitude(tableau[i][base[i]]));
        }
      }
      const auto challenger = floating_score(cost, edge);
      if (entering_index == 0 || larger_score(challenger, current)) {
        current = challenger;
        entering_index = j;
      }
      WEIGHT_ADD_MUL(10, rows);
    }
  }

#endif // !PPL_USE_SPARSE_MATRIX

  return entering_index;
}

/*! Selects the exact squared-cost/edge maximum, retaining highest-index ties.
    Sparse candidate keys belong to the unchanged cost row; pruning removes
    candidate entries without changing those keys.
    @satisfies PPL-SPEC-001480
*/
PPL::dimension_type
PPL::MIP_Problem::steepest_edge_exact_entering_index() const {
  using std::swap;
  const dimension_type tableau_num_rows = tableau.num_rows();
  PPL_ASSERT(tableau_num_rows == base.size());
  const int cost_sign = sgn(working_cost.get(working_cost.size() - 1));
#if PPL_USE_SPARSE_MATRIX
  // Retain column storage between calls, releasing previous coefficient
  // values even when this call can take the unambiguous-choice shortcut.
  static PPL_TLS std::vector<std::pair<dimension_type, Coefficient>> columns;
  columns.clear();
#endif
  const auto candidate = sole_pricing_column(working_cost, cost_sign);
  if (candidate != not_a_dimension()) {
    return candidate;
  }
  // The square of the lcm of all the coefficients of variables in base.
  PPL_DIRTY_TEMP_COEFFICIENT(squared_lcm_basis);
  // The normalization factor for each coefficient in the tableau.
  std::vector<Coefficient> norm_factor(tableau_num_rows);
  {
    WEIGHT_BEGIN();
    // Compute the lcm of all the coefficients of variables in base.
    PPL_DIRTY_TEMP_COEFFICIENT(lcm_basis);
    lcm_basis = 1;
    for (dimension_type i = tableau_num_rows; i-- > 0; ) {
      lcm_assign(lcm_basis, lcm_basis, tableau[i].get(base[i]));
    }
    // Compute normalization factors.
    for (dimension_type i = tableau_num_rows; i-- > 0; ) {
      exact_div_assign(norm_factor[i], lcm_basis, tableau[i].get(base[i]));
    }
    // Compute the square of `lcm_basis', exploiting the fact that
    // `lcm_basis' will no longer be needed.
    lcm_basis *= lcm_basis;
    swap(squared_lcm_basis, lcm_basis);
    WEIGHT_ADD_MUL(444, tableau_num_rows);
  }

  PPL_DIRTY_TEMP_COEFFICIENT(challenger_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(scalar_value);
  PPL_DIRTY_TEMP_COEFFICIENT(challenger_value);
  PPL_DIRTY_TEMP_COEFFICIENT(current_value);

  PPL_DIRTY_TEMP_COEFFICIENT(current_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(current_denom);
  dimension_type entering_index = 0;

  // These two implementation work for both sparse and dense matrices.
  // However, when using sparse matrices the first one is fast and the second
  // one is slow, and when using dense matrices the first one is slow and
  // the second one is fast.
#if PPL_USE_SPARSE_MATRIX

  const dimension_type tableau_num_columns = tableau.num_columns();
  const dimension_type tableau_num_columns_minus_1 = tableau_num_columns - 1;
  // A pair (i, x) means that sgn(working_cost[i]) == cost_sign and x
  // is the denominator of the challenger, for the column i.
  // tableau_num_columns - 2 is only an upper bound on the required elements.
  // This helps to reduce the number of calls to new [] and delete [] and
  // the construction/destruction of Coefficient objects.
  columns.reserve(tableau_num_columns - 2);
  {
    working_cost_type::const_iterator i = working_cost.lower_bound(1);
    // Note that find() is used instead of lower_bound.
    const working_cost_type::const_iterator i_end
      = working_cost.find(tableau_num_columns_minus_1);
    for ( ; i != i_end; ++i) {
      if (sgn(*i) == cost_sign) {
        columns.push_back(std::pair<dimension_type, Coefficient>
                          (i.index(), squared_lcm_basis));
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  // For a short common basis denominator, direct exact arithmetic is cheaper.
  if (columns.size() > 1
      && mpz_sizeinbase(squared_lcm_basis.get_mpz_t(), 2) > 2048) {
    prune_exact_pricing_columns(tableau, working_cost, norm_factor,
                                squared_lcm_basis, columns);
    if (columns.size() == 1) {
      return columns.front().first;
    }
  }
#endif
  for (dimension_type i = tableau_num_rows; i-- > 0; ) {
    const Row& tableau_i = tableau[i];
    Row::const_iterator j = tableau_i.begin();
    const Row::const_iterator j_end = tableau_i.end();
    std::vector<std::pair<dimension_type, Coefficient> >::iterator
      k = columns.begin();
    std::vector<std::pair<dimension_type, Coefficient> >::iterator
      const k_end = columns.end();
    while (j != j_end) {
      while ((k != k_end) && (j.index() > k->first)) {
        ++k;
      }
      if (k == k_end) {
        break;
      }
      PPL_ASSERT(j.index() <= k->first);
      if (j.index() < k->first) {
        j = tableau_i.lower_bound(j, k->first);
      }
      else {
        Coefficient_traits::const_reference tableau_ij = *j;
        WEIGHT_BEGIN();
#if PPL_USE_SPARSE_MATRIX
        scalar_value = tableau_ij * norm_factor[i];
        add_mul_assign(k->second, scalar_value, scalar_value);
#else
        // Skip the square and accumulation when the dense coefficient is zero.
        if (tableau_ij != 0) {
          scalar_value = tableau_ij * norm_factor[i];
          add_mul_assign(k->second, scalar_value, scalar_value);
        }
#endif
        WEIGHT_ADD_MUL(47, tableau_num_rows);
        ++k;
        ++j;
      }
    }
  }
  working_cost_type::const_iterator itr = working_cost.end();
  for (auto& column : std::views::reverse(columns)) {
    itr = working_cost.lower_bound(itr, column.first);
    // Candidate keys come from this unchanged cost row; pruning only
    // removes entries from the candidate vector.
    PPL_ASSERT(itr != working_cost.end() && itr.index() == column.first);
    // We cannot compute the (exact) square root of abs(\Delta x_j).
    // The workaround is to compute the square of `cost[j]'.
    challenger_numer = (*itr) * (*itr);
    // Initialization during the first loop.
    if (entering_index == 0) {
      swap(current_numer, challenger_numer);
      swap(current_denom, column.second);
      entering_index = column.first;
      continue;
    }
    challenger_value = challenger_numer * current_denom;
    current_value = current_numer * column.second;
    // Update the values, if the challenger wins.
    if (challenger_value > current_value) {
      swap(current_numer, challenger_numer);
      swap(current_denom, column.second);
      entering_index = column.first;
    }
  }

#else // !PPL_USE_SPARSE_MATRIX

  PPL_DIRTY_TEMP_COEFFICIENT(challenger_denom);
  for (dimension_type j = tableau.num_columns() - 1; j-- > 1; ) {
    Coefficient_traits::const_reference cost_j = working_cost[j];
    if (sgn(cost_j) == cost_sign) {
      WEIGHT_BEGIN();
      // We cannot compute the (exact) square root of abs(\Delta x_j).
      // The workaround is to compute the square of `cost[j]'.
      challenger_numer = cost_j * cost_j;
      // Due to our integer implementation, the `1' term in the denominator
      // of the original formula has to be replaced by `squared_lcm_basis'.
      challenger_denom = squared_lcm_basis;
      for (dimension_type i = tableau_num_rows; i-- > 0; ) {
        Coefficient_traits::const_reference tableau_ij = tableau[i][j];
        // Skip the square and accumulation when the coefficient is zero.
        if (tableau_ij != 0) {
          scalar_value = tableau_ij * norm_factor[i];
          add_mul_assign(challenger_denom, scalar_value, scalar_value);
        }
      }
      // Initialization during the first loop.
      if (entering_index == 0) {
        swap(current_numer, challenger_numer);
        swap(current_denom, challenger_denom);
        entering_index = j;
        continue;
      }
      challenger_value = challenger_numer * current_denom;
      current_value = current_numer * challenger_denom;
      // Update the values, if the challenger wins.
      if (challenger_value > current_value) {
        swap(current_numer, challenger_numer);
        swap(current_denom, challenger_denom);
        entering_index = j;
      }
      WEIGHT_ADD_MUL(47, tableau_num_rows);
    }
  }

#endif // !PPL_USE_SPARSE_MATRIX

  return entering_index;
}


// See page 47 of [PapadimitriouS98].
/* @satisfies PPL-SPEC-001480 */
PPL::dimension_type
PPL::MIP_Problem::textbook_entering_index() const {
  // The variable entering the base is the first one whose coefficient
  // in the cost function has the same sign the cost function itself.
  // If no such variable exists, then we met the optimality condition
  // (and return 0 to the caller).

  // Get the "sign" of the cost function.
  const dimension_type cost_sign_index = working_cost.size() - 1;
  const int cost_sign = sgn(working_cost.get(cost_sign_index));
  PPL_ASSERT(cost_sign != 0);

  working_cost_type::const_iterator i = working_cost.lower_bound(1);
  // Note that find() is used instead of lower_bound() because they are
  // equivalent when searching the last element in the row.
  const working_cost_type::const_iterator i_end
    = working_cost.find(cost_sign_index);
  for ( ; i != i_end; ++i) {
    if (sgn(*i) == cost_sign) {
      return i.index();
    }
  }
  // No variable has to enter the base:
  // the cost function was optimized.
  return 0;
}

/*! @satisfies PPL-SPEC-001476 */
#if (defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)) \
  && (defined(__GNUC__) || defined(__clang__))
__attribute__((always_inline))
inline
#endif
void
PPL::MIP_Problem::linear_combine(Row& x, const Row& y,
                                 const dimension_type k,
                                 uint64_t donor_bound,
                                 uint64_t* target_bound) {
  PPL_ASSERT(x.size() == y.size());
  WEIGHT_BEGIN();
  const dimension_type x_size = x.size();
  Coefficient_traits::const_reference x_k = x.get(k);
  Coefficient_traits::const_reference y_k = y.get(k);
  PPL_ASSERT(y_k != 0 && x_k != 0);
  // Let g be the GCD between `x[k]' and `y[k]'.
  // For each i the following computes
  //   x[i] = -x[i]*y[k]/g + y[i]*x[k]/g.
  PPL_DIRTY_TEMP_COEFFICIENT(normalized_x_k);
  PPL_DIRTY_TEMP_COEFFICIENT(normalized_y_k);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // A unit pivot already makes this pair primitive. Preserve its signs
  // without a gcd or exact division through the coefficient policy.
  if (x_k.raw_value() == 1 || x_k.raw_value() == -1
      || y_k.raw_value() == 1 || y_k.raw_value() == -1) {
    normalized_x_k.raw_value() = x_k.raw_value();
    normalized_y_k.raw_value() = y_k.raw_value();
  }
  else
#endif
    normalize2(x_k, y_k, normalized_x_k, normalized_y_k);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const auto magnitude = [](int64_t value) -> uint64_t {
    return value < 0 ? uint64_t(0) - uint64_t(value) : uint64_t(value);
  };
  using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;
  const uint64_t left = magnitude(normalized_y_k.raw_value());
  const uint64_t right = magnitude(normalized_x_k.raw_value());
  const uint64_t maximum = std::numeric_limits<Native>::max();
  if (donor_bound == 0) donor_bound = row_magnitude_bound(y);
  // Bound the donor contribution once, then reserve the remaining range
  // for the target. Unlike a common entry bound, this retains direct
  // arithmetic for differently scaled source rows.
  bool direct;
  uint64_t limit = 0;
  if (left == 1 && right == 1) {
    // Unit pivot weights dominate the small-row path. Avoid two runtime
    // divisions when reserving the donor's part of the admitted range.
    direct = donor_bound <= maximum;
    if (direct) limit = maximum - donor_bound;
  }
  else {
    direct = left <= maximum && right <= maximum
      && donor_bound <= maximum / right;
    if (direct) limit = (maximum - right*donor_bound) / left;
  }
  uint64_t target_magnitude = target_bound != nullptr ? *target_bound : 0;
  if (direct) {
    // Bounds belong to this simplex invocation, never to a problem cache.
    // Refresh an unknown or overly conservative target only when needed.
    if (target_magnitude == 0 || target_magnitude > limit)
      target_magnitude = row_magnitude_bound(x);
    direct = target_magnitude <= limit;
  }
  if (direct) {
    neg_assign(normalized_y_k);
#if PPL_USE_SPARSE_MATRIX
    x.linear_combine_representable(y, normalized_y_k, normalized_x_k);
#else
    for (dimension_type index = 0; index != x_size; ++index) {
      x[index].raw_value() = static_cast<Native>(
        normalized_y_k.raw_value() * x.get(index).raw_value()
          + normalized_x_k.raw_value() * y.get(index).raw_value());
    }
#endif
    x.normalize();
    if (target_bound != nullptr)
      *target_bound = left*target_magnitude + right*donor_bound;
  }
  else {
    combine_primitive_row_exact(x, y, normalized_x_k, normalized_y_k);
    if (target_bound != nullptr) *target_bound = row_magnitude_bound(x);
  }
#else
  (void) donor_bound;
  (void) target_bound;
  neg_assign(normalized_y_k);
  x.linear_combine(y, normalized_y_k, normalized_x_k);
  x.normalize();
#endif
#if PPL_USE_SPARSE_MATRIX
  // Physical absence also proves the eliminated coefficient is zero.
  PPL_ASSERT(x.find(k) == x.end());
#else
  PPL_ASSERT(x.get(k) == 0);
#endif

  WEIGHT_ADD_MUL(31, x_size);
}

/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
bool
PPL::MIP_Problem::is_unbounded_obj_function(
  const Linear_Expression& obj_function,
  const std::vector<std::pair<dimension_type, dimension_type> >& coordinate_mapping,
  Optimization_Mode optimization_mode) {

  for (auto i = obj_function.begin(),
         i_end = obj_function.end(); i != i_end; ++i) {
    // If a the value of a variable in the objective function is
    // different from zero, the final status is unbounded.
    // In the first part the variable is constrained to be greater or equal
    // than zero.
    if (coordinate_mapping[i.variable().space_dimension()].second != 0) {
      return true;
    }
    if (optimization_mode == MAXIMIZATION) {
      if (*i > 0) {
        return true;
      }
    }
    else {
      PPL_ASSERT(optimization_mode == MINIMIZATION);
      if (*i < 0) {
        return true;
      }
    }
  }
  return false;
}

// See pages 42-43 of [PapadimitriouS98].
#if (defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)) \
  && (defined(__GNUC__) || defined(__clang__))
__attribute__((always_inline))
inline
#endif
/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
void
PPL::MIP_Problem::pivot(const dimension_type entering_var_index,
                        const dimension_type exiting_base_index,
                          std::vector<uint64_t>* magnitudes) {
  // Eliminate the entering column from every other constraint and the
  // cost row, then replace the exiting basis entry with that variable.
  const Row& tableau_out = tableau[exiting_base_index];
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  uint64_t donor_bound = 0;
  if (magnitudes != nullptr) {
    if (magnitudes->empty()) magnitudes->resize(tableau.num_rows() + 1, 0);
    PPL_ASSERT(magnitudes->size() == tableau.num_rows() + 1);
#if PPL_COEFFICIENT_BITS >= 32
    // A row's conservative bound survives its selection as the donor.
    // Refresh wide estimates before using them for many target rows.
    constexpr uint64_t refresh_limit
      = uint64_t(1) << ((PPL_COEFFICIENT_BITS - 2) / 2);
    donor_bound = (*magnitudes)[exiting_base_index];
    if (donor_bound > refresh_limit) donor_bound = 0;
#endif
  }
  if (donor_bound == 0) donor_bound = row_magnitude_bound(tableau_out);
  if (magnitudes != nullptr)
    (*magnitudes)[exiting_base_index] = donor_bound;
#else
  const uint64_t donor_bound = 0;
  (void) magnitudes;
#endif

  // Linearly combine the constraints.
  for (dimension_type i = tableau.num_rows(); i-- > 0; ) {
    Row& tableau_i = tableau[i];
    if ((i != exiting_base_index) && (tableau_i.get(entering_var_index) != 0)) {
      uint64_t* target_bound = nullptr;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      if (magnitudes != nullptr) target_bound = &(*magnitudes)[i];
#endif
      linear_combine(tableau_i, tableau_out, entering_var_index, donor_bound,
                       target_bound);
    }
  }
  // Linearly combine the cost function.
  if (working_cost.get(entering_var_index) != 0) {
    uint64_t* target_bound = nullptr;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    if (magnitudes != nullptr) target_bound = &magnitudes->back();
#endif
    linear_combine(working_cost, tableau_out, entering_var_index, donor_bound,
                     target_bound);
  }
  // Adjust the base.
  base[exiting_base_index] = entering_var_index;
}

// See pages 47 and 50 of [PapadimitriouS98].
/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
PPL::dimension_type
PPL::MIP_Problem
::get_exiting_base_index(const dimension_type entering_var_index) const {
  // The variable exiting the base should be associated to a tableau
  // constraint such that the ratio
  // tableau[i][entering_var_index] / tableau[i][base[i]]
  // is strictly positive and minimal.

  // Find the first tableau constraint `c' having a positive value for
  // tableau[i][entering_var_index] / tableau[i][base[i]]
  const dimension_type tableau_num_rows = tableau.num_rows();
  dimension_type exiting_base_index = tableau_num_rows;
  for (dimension_type i = 0; i < tableau_num_rows; ++i) {
    const Row& t_i = tableau[i];
    const int num_sign = sgn(t_i.get(entering_var_index));
    if ((num_sign != 0) && (num_sign == sgn(t_i.get(base[i])))) {
      exiting_base_index = i;
      break;
    }
  }
  // Check for unboundedness.
  if (exiting_base_index == tableau_num_rows) {
    return tableau_num_rows;
  }

  // Reaching this point means that a variable will definitely exit the base.
  PPL_DIRTY_TEMP_COEFFICIENT(lcm);
  PPL_DIRTY_TEMP_COEFFICIENT(current_min);
  PPL_DIRTY_TEMP_COEFFICIENT(challenger);
  Coefficient t_e0 = tableau[exiting_base_index].get(dimension_type{0});
  Coefficient t_ee = tableau[exiting_base_index].get(entering_var_index);
  for (dimension_type i = exiting_base_index + 1; i < tableau_num_rows; ++i) {
    const Row& t_i = tableau[i];
    Coefficient_traits::const_reference t_ie = t_i.get(entering_var_index);
    const int t_ie_sign = sgn(t_ie);
    if ((t_ie_sign != 0) && (t_ie_sign == sgn(t_i.get(base[i])))) {
      WEIGHT_BEGIN();
      Coefficient_traits::const_reference t_i0 = t_i.get(0);
      lcm_assign(lcm, t_ee, t_ie);
      exact_div_assign(current_min, lcm, t_ee);
      current_min *= t_e0;
      abs_assign(current_min);
      exact_div_assign(challenger, lcm, t_ie);
      challenger *= t_i0;
      abs_assign(challenger);
      current_min -= challenger;
      const int sign = sgn(current_min);
      if ((sign > 0)
          || ((sign == 0) && (base[i] < base[exiting_base_index]))) {
        exiting_base_index = i;
        t_e0 = t_i0;
        t_ee = t_ie;
      }
      WEIGHT_ADD(642);
    }
  }
  return exiting_base_index;
}

// See page 49 of [PapadimitriouS98].
/* @satisfies PPL-SPEC-001480 */
bool
PPL::MIP_Problem::compute_simplex_using_steepest_edge_float() {
  // We may need to temporarily switch to the textbook pricing.
  const unsigned long allowed_non_increasing_loops = 200;
  unsigned long non_increased_times = 0;
  bool textbook_pricing = false;

  PPL_DIRTY_TEMP_COEFFICIENT(cost_sgn_coeff);
  PPL_DIRTY_TEMP_COEFFICIENT(current_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(current_denom);
  PPL_DIRTY_TEMP_COEFFICIENT(challenger);
  PPL_DIRTY_TEMP_COEFFICIENT(current);

  cost_sgn_coeff = working_cost.get(working_cost.size() - 1);
  current_numer = working_cost.get(dimension_type{0});
  if (cost_sgn_coeff < 0) {
    neg_assign(current_numer);
  }
  abs_assign(current_denom, cost_sgn_coeff);
  PPL_ASSERT(tableau.num_columns() == working_cost.size());
  const dimension_type tableau_num_rows = tableau.num_rows();

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // No row can change outside pivot() while this invocation is active.
  // Lazy bounds avoid allocations when the initial basis is already optimal.
  std::vector<uint64_t> magnitudes;
#endif

  while (true) {
    // Choose the index of the variable entering the base, if any.
    const dimension_type entering_var_index
      = textbook_pricing
      ? textbook_entering_index()
      : steepest_edge_float_entering_index();

    // If no entering index was computed, the problem is solved.
    if (entering_var_index == 0) {
      return true;
    }

    // Choose the index of the row exiting the base.
    const dimension_type exiting_base_index
      = get_exiting_base_index(entering_var_index);
    // If no exiting index was computed, the problem is unbounded.
    if (exiting_base_index == tableau_num_rows) {
      return false;
    }

    // Check if the client has requested abandoning all expensive
    // computations. If so, the exception specified by the client
    // is thrown now.
    maybe_abandon();

    // We have not reached the optimality or unbounded condition:
    // compute the new base and the corresponding vertex of the
    // feasible region.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    pivot(entering_var_index, exiting_base_index, &magnitudes);
#else
    pivot(entering_var_index, exiting_base_index);
#endif

    WEIGHT_BEGIN();
    // Now begins the objective function's value check to choose between
    // the `textbook' and the float `steepest-edge' technique.
    cost_sgn_coeff = working_cost.get(working_cost.size() - 1);

    challenger = working_cost.get(dimension_type{0});
    if (cost_sgn_coeff < 0) {
      neg_assign(challenger);
    }
    challenger *= current_denom;
    abs_assign(current, cost_sgn_coeff);
    current *= current_numer;
#if PPL_NOISY_SIMPLEX
    ++num_iterations;
    if (num_iterations % 200 == 0) {
      std::cout << "Primal simplex: iteration " << num_iterations
                << "." << std::endl;
    }
#endif // PPL_NOISY_SIMPLEX
    // If the following condition fails, probably there's a bug.
    PPL_ASSERT(challenger >= current);
    // If the value of the objective function does not improve,
    // keep track of that.
    if (challenger == current) {
      ++non_increased_times;
      // In the following case we will proceed using the `textbook'
      // technique, until the objective function is not improved.
      if (non_increased_times > allowed_non_increasing_loops) {
        textbook_pricing = true;
      }
    }
    // The objective function has an improvement:
    // reset `non_increased_times' and `textbook_pricing'.
    else {
      non_increased_times = 0;
      textbook_pricing = false;
    }
    current_numer = working_cost.get(dimension_type{0});
    if (cost_sgn_coeff < 0) {
      neg_assign(current_numer);
    }
    abs_assign(current_denom, cost_sgn_coeff);
    WEIGHT_ADD(433);
  }
}

/* @satisfies PPL-SPEC-001480 */
bool
PPL::MIP_Problem::compute_simplex_using_exact_pricing() {
  PPL_ASSERT(tableau.num_columns() == working_cost.size());
  PPL_ASSERT(get_control_parameter(PRICING) == PRICING_STEEPEST_EDGE_EXACT
         || get_control_parameter(PRICING) == PRICING_TEXTBOOK);

  const dimension_type tableau_num_rows = tableau.num_rows();
  const bool textbook_pricing
    = (PRICING_TEXTBOOK == get_control_parameter(PRICING));

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // No row can change outside pivot() while this invocation is active.
  // Lazy bounds avoid allocations when the initial basis is already optimal.
  std::vector<uint64_t> magnitudes;
#endif

  while (true) {
    // Choose the index of the variable entering the base, if any.
    const dimension_type entering_var_index
      = textbook_pricing
      ? textbook_entering_index()
      : steepest_edge_exact_entering_index();
    // If no entering index was computed, the problem is solved.
    if (entering_var_index == 0) {
      return true;
    }

    // Choose the index of the row exiting the base.
    const dimension_type exiting_base_index
      = get_exiting_base_index(entering_var_index);
    // If no exiting index was computed, the problem is unbounded.
    if (exiting_base_index == tableau_num_rows) {
      return false;
    }

    // Check if the client has requested abandoning all expensive
    // computations. If so, the exception specified by the client
    // is thrown now.
    maybe_abandon();

    // We have not reached the optimality or unbounded condition:
    // compute the new base and the corresponding vertex of the
    // feasible region.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    pivot(entering_var_index, exiting_base_index, &magnitudes);
#else
    pivot(entering_var_index, exiting_base_index);
#endif
#if PPL_NOISY_SIMPLEX
    ++num_iterations;
    if (num_iterations % 200 == 0) {
      std::cout << "Primal simplex: iteration " << num_iterations
                << "." << std::endl;
    }
#endif // PPL_NOISY_SIMPLEX
  }
}


// See pages 55-56 of [PapadimitriouS98].
/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
void
PPL::MIP_Problem::erase_artificials(const dimension_type begin_artificials,
                                    const dimension_type end_artificials) {
  PPL_ASSERT(0 < begin_artificials && begin_artificials < end_artificials);

  const dimension_type old_last_column = tableau.num_columns() - 1;
  dimension_type tableau_n_rows = tableau.num_rows();
  std::vector<dimension_type> column_counts;
  // Step 1: remove the remaining artificial variables from the base.
  for (dimension_type i = 0; i < tableau_n_rows; ++i) {
    if ((begin_artificials <= base[i]) && (base[i] < end_artificials)) {
      // Search for a non-zero element to enter the base.
      Row& tableau_i = tableau[i];
      Row::const_iterator j = tableau_i.begin();
      const Row::const_iterator j_end = tableau_i.end();
      // Skip the first element
      if ((j != j_end) && (j.index() == 0)) {
        ++j;
      }
      const auto first = j;
      dimension_type entering = 0;
      dimension_type candidates = 0;
      for ( ; (j != j_end) && (j.index() < begin_artificials); ++j) {
        if (*j != 0) {
          if (entering == 0) {
            entering = j.index();
          }
          ++candidates;
        }
      }
      if (candidates > 1) {
        // All these pivots preserve the feasible point. Prefer the column
        // affecting the fewest rows, to limit fill and integer arithmetic.
        // Recount after each pivot: row supports may have changed.
        column_counts.assign(begin_artificials, 0);
        for (dimension_type k = 0; k < tableau_n_rows; ++k) {
          const Row& row = tableau[k];
          for (auto e = row.lower_bound(1);
               e != row.end() && e.index() < begin_artificials; ++e) {
            if (*e != 0) {
              ++column_counts[e.index()];
            }
          }
        }
        for (j = first; j != j_end && j.index() < begin_artificials; ++j) {
          if (*j != 0
              && column_counts[j.index()] < column_counts[entering]) {
            entering = j.index();
          }
        }
      }
      if (entering != 0) {
        pivot(entering, i);
      }
      else {
        // No original variable entered the base:
        // the constraint is redundant and should be deleted.
        --tableau_n_rows;
        if (i < tableau_n_rows) {
          // Replace the redundant row with the last one,
          // taking care of adjusting the iteration index.
          tableau_i.m_swap(tableau[tableau_n_rows]);
          base[i] = base[tableau_n_rows];
          --i;
        }
        tableau.remove_trailing_rows(1);
        base.pop_back();
      }
    }
  }
  // Step 2: Adjust data structures so as to enter phase 2 of the simplex.

  // Resize the tableau.
  const dimension_type num_artificials = end_artificials - begin_artificials;
  tableau.remove_trailing_columns(num_artificials);

  // Zero the last column of the tableau.
  const dimension_type new_last_column = tableau.num_columns() - 1;
  for (dimension_type i = tableau_n_rows; i-- > 0; ) {
    tableau[i].reset(new_last_column);
  }

  // ... then properly set the element in the (new) last column,
  // encoding the kind of optimization; ...
  {
    // This block is equivalent to
    //
    // <CODE>
    //   working_cost[new_last_column] = working_cost.get(old_last_column);
    // </CODE>
    //
    // but it avoids storing zeroes.
    Coefficient_traits::const_reference old_cost
      = working_cost.get(old_last_column);
    if (old_cost == 0) {
      working_cost.reset(new_last_column);
    }
    else {
      (void) working_cost.insert(new_last_column, old_cost);
    }
  }

  // ... and finally remove redundant columns.
  const dimension_type working_cost_new_size
    = working_cost.size() - num_artificials;
  working_cost.shrink(working_cost_new_size);
}

// See page 55 of [PapadimitriouS98].
/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
void
PPL::MIP_Problem::compute_generator() const {
  // Early exit for 0-dimensional problems.
  if (external_space_dim == 0) {
    MIP_Problem& x = const_cast<MIP_Problem&>(*this);
    x.last_generator = point();
    return;
  }

  // We will store in numer[] and in denom[] the numerators and
  // the denominators of every variable of the original problem.
  std::vector<Coefficient> numer(external_space_dim);
  std::vector<Coefficient> denom(external_space_dim);
  dimension_type row = 0;

  PPL_DIRTY_TEMP_COEFFICIENT(lcm);
  // Speculatively allocate temporaries out of loop.
  PPL_DIRTY_TEMP_COEFFICIENT(split_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(split_denom);

  // We start to compute numer[] and denom[].
  for (dimension_type i = external_space_dim; i-- > 0; ) {
    Coefficient& numer_i = numer[i];
    Coefficient& denom_i = denom[i];
    // Get the value of the variable from the tableau
    // (if it is not a basic variable, the value is 0).
    const dimension_type original_var = mapping[i+1].first;
    if (is_in_base(original_var, row)) {
      const Row& t_row = tableau[row];
      Coefficient_traits::const_reference t_row_original_var
        = t_row.get(original_var);
      if (t_row_original_var > 0) {
        neg_assign(numer_i, t_row.get(0));
        denom_i = t_row_original_var;
      }
      else {
        numer_i = t_row.get(0);
        neg_assign(denom_i, t_row_original_var);
      }
    }
    else {
      numer_i = 0;
      denom_i = 1;
    }
    // Check whether the variable was split.
    const dimension_type split_var = mapping[i+1].second;
    if (split_var != 0) {
      // The variable was split: get the value for the negative component,
      // having index mapping[i+1].second .
      // Like before, we he have to check if the variable is in base.
      if (is_in_base(split_var, row)) {
        const Row& t_row = tableau[row];
        Coefficient_traits::const_reference t_row_split_var
          = t_row.get(split_var);
        if (t_row_split_var > 0) {
          neg_assign(split_numer, t_row.get(0));
          split_denom = t_row_split_var;
        }
        else {
          split_numer = t_row.get(0);
          neg_assign(split_denom, t_row_split_var);
        }
        // We compute the lcm to compute subsequently the difference
        // between the 2 variables.
        lcm_assign(lcm, denom_i, split_denom);
        exact_div_assign(denom_i, lcm, denom_i);
        exact_div_assign(split_denom, lcm, split_denom);
        numer_i *= denom_i;
        sub_mul_assign(numer_i, split_numer, split_denom);
        if (numer_i == 0) {
          denom_i = 1;
        }
        else {
          denom_i = lcm;
        }
      }
      // Note: if the negative component was not in base, then
      // it has value zero and there is nothing left to do.
    }
  }

  // Compute the lcm of all denominators.
  PPL_ASSERT(external_space_dim > 0);
  lcm = denom[0];
  for (dimension_type i = 1; i < external_space_dim; ++i) {
    lcm_assign(lcm, lcm, denom[i]);
  }
  // Use the denominators to store the numerators' multipliers
  // and then compute the normalized numerators.
  for (dimension_type i = external_space_dim; i-- > 0; ) {
    exact_div_assign(denom[i], lcm, denom[i]);
    numer[i] *= denom[i];
  }

  // Finally, build the generator.
  Linear_Expression expr;
  for (dimension_type i = external_space_dim; i-- > 0; ) {
    (void) add_mul_assign(expr, numer[i], Variable(i));
  }

  MIP_Problem& x = const_cast<MIP_Problem&>(*this);
  x.last_generator = point(expr, lcm);
}

/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
void
PPL::MIP_Problem::second_phase() {
  // Second_phase requires that *this is satisfiable.
  PPL_ASSERT(status == SATISFIABLE
             || status == UNBOUNDED
             || status == OPTIMIZED);
  // In the following cases the problem is already solved.
  if ((status == UNBOUNDED) || (status == OPTIMIZED)) {
    return;
  }
  // Build the objective function for the second phase.
  Row new_cost;
  input_obj_function.get_row(new_cost);

  // Negate the cost function if we are minimizing.
  if (opt_mode == MINIMIZATION) {
    for (auto& coefficient : new_cost) {
      neg_assign(coefficient);
    }
  }

  const dimension_type cost_zero_size = working_cost.size();

  // Substitute properly the cost function in the `costs' matrix.
  {
    working_cost_type tmp_cost(cost_zero_size, cost_zero_size);
    swap(tmp_cost, working_cost);
  }

  {
    working_cost_type::iterator itr
      = working_cost.insert(cost_zero_size - 1, Coefficient_one());

    // Split the variables in the cost function.
    for (Row::const_iterator i = new_cost.lower_bound(1),
           i_end = new_cost.end(); i != i_end; ++i) {
      const dimension_type index = i.index();
      const dimension_type original_var = mapping[index].first;
      const dimension_type split_var = mapping[index].second;
      itr = working_cost.insert(itr, original_var, *i);
      if (mapping[index].second != 0) {
        itr = working_cost.insert(itr, split_var);
        neg_assign(*itr, *i);
      }
    }
  }

  // Here the first phase problem succeeded with optimum value zero.
  // Express the old cost function in terms of the computed base.
  {
    working_cost_type::iterator itr = working_cost.end();
    for (dimension_type i = tableau.num_rows(); i-- > 0; ) {
      const dimension_type base_i = base[i];
      itr = working_cost.lower_bound(itr, base_i);
      if ((itr != working_cost.end()) && (itr.index() == base_i) && (*itr != 0)) {
        linear_combine(working_cost, tableau[i], base_i);
        itr = working_cost.end();
      }
    }
  }

  // Solve the second phase problem.
  const bool second_phase_successful
    = (get_control_parameter(PRICING) == PRICING_STEEPEST_EDGE_FLOAT)
    ? compute_simplex_using_steepest_edge_float()
    : compute_simplex_using_exact_pricing();
  compute_generator();
#if PPL_NOISY_SIMPLEX
  std::cout << "MIP_Problem::second_phase(): 2nd phase ended at iteration "
            << num_iterations
            << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX
  status = second_phase_successful ? OPTIMIZED : UNBOUNDED;
  PPL_ASSERT(OK());
}

void
PPL::MIP_Problem
::evaluate_objective_function(const Generator& evaluating_point,
                              Coefficient& numer,
                              Coefficient& denom) const {
  const dimension_type ep_space_dim = evaluating_point.space_dimension();
  if (space_dimension() < ep_space_dim) {
    throw std::invalid_argument("PPL::MIP_Problem::"
                                "evaluate_objective_function(p, n, d):\n"
                                "*this and p are dimension incompatible.");
  }
  if (!evaluating_point.is_point()) {
    throw std::invalid_argument("PPL::MIP_Problem::"
                                "evaluate_objective_function(p, n, d):\n"
                                "p is not a point.");
  }
  // Compute the smallest space dimension  between `input_obj_function'
  // and `evaluating_point'.
  const dimension_type working_space_dim
    = std::min(ep_space_dim, input_obj_function.space_dimension());
  input_obj_function.scalar_product_assign(numer,
                                           evaluating_point.expr,
                                           0, working_space_dim + 1);

  // Numerator and denominator should be coprime.
  normalize2(numer, evaluating_point.divisor(), numer, denom);
}

/* @satisfies PPL-SPEC-001475
   @satisfies PPL-SPEC-001476 */
bool
PPL::MIP_Problem::is_lp_satisfiable(bool use_cached_point) const {
#if PPL_NOISY_SIMPLEX
  num_iterations = 0;
#endif // PPL_NOISY_SIMPLEX
  switch (status) {
  case UNSATISFIABLE:
    return false;
  case SATISFIABLE: // Fall through.
  case UNBOUNDED: // Fall through.
  case OPTIMIZED: // Fall through.
    return true;
  case PARTIALLY_SATISFIABLE:
    {
      MIP_Problem& x = const_cast<MIP_Problem&>(*this);
      // This code tries to handle the case that happens if the tableau is
      // empty, so it must be initialized.
      if (tableau.num_columns() == 0) {
        // Add two columns, the first that handles the inhomogeneous term and
        // the second that represent the `sign'.
        x.tableau.add_zero_columns(2);
        // Sync `mapping' for the inhomogeneous term.
        x.mapping.push_back(std::make_pair(0, 0));
        // The internal data structures are ready, so prepare for more
        // assertion to be checked.
        x.initialized = true;
        // Only a closed zero-dimensional point with positive divisor is known
        // to represent the origin of this newly constructed tableau.
        use_cached_point = (last_generator.is_necessarily_closed()
                            && (last_generator.space_dimension() == 0)
                            && last_generator.is_point()
                            && (last_generator.divisor() > 0));
      }

      // Apply incrementality to the pending constraint system.
      x.process_pending_constraints(use_cached_point);
      // Update `first_pending_constraint': no more pending.
      x.first_pending_constraint = input_cs.size();
      // Update also `internal_space_dim'.
      x.internal_space_dim = x.external_space_dim;
      PPL_ASSERT(OK());
      return status != UNSATISFIABLE;
    }
  }
  // We should not be here!
  PPL_UNREACHABLE;
}

/*! Solves the integer restrictions and updates an exact incumbent.
    @satisfies PPL-SPEC-001476
    @satisfies PPL-SPEC-001478
*/
PPL::MIP_Problem_Status
PPL::MIP_Problem::solve_mip(bool& have_incumbent_solution,
                            mpq_class& incumbent_solution_value,
                            Generator& incumbent_solution_point,
                            MIP_Problem& mip,
                            const Variables_Set& i_vars) {
  // Solve the LP relaxation first, then branch on a fractional integral
  // coordinate. The two integer cuts cover its floor and ceiling sides;
  // optimization additionally prunes branches against the incumbent.
  // Solve the problem as a non MIP one, it must be done internally.
  PPL::MIP_Problem_Status mip_status{};
  if (mip.is_lp_satisfiable()) {
    mip.second_phase();
    mip_status = (mip.status == OPTIMIZED) ? OPTIMIZED_MIP_PROBLEM
      : UNBOUNDED_MIP_PROBLEM;
  }
  else {
    return UNFEASIBLE_MIP_PROBLEM;
  }
  PPL_DIRTY_TEMP(mpq_class, tmp_rational);

  Generator p = point();
  PPL_DIRTY_TEMP_COEFFICIENT(tmp_coeff1);
  PPL_DIRTY_TEMP_COEFFICIENT(tmp_coeff2);

  if (mip_status == UNBOUNDED_MIP_PROBLEM) {
    p = mip.last_generator;
  }
  else {
    PPL_ASSERT(mip_status == OPTIMIZED_MIP_PROBLEM);
    // Do not call optimizing_point().
    p = mip.last_generator;
    mip.evaluate_objective_function(p, tmp_coeff1, tmp_coeff2);
    (void) assign_r(tmp_rational.get_num(), tmp_coeff1, ROUND_NOT_NEEDED);
    (void) assign_r(tmp_rational.get_den(), tmp_coeff2, ROUND_NOT_NEEDED);
    PPL_ASSERT(is_canonical(tmp_rational));
    if (have_incumbent_solution
        && (((mip.optimization_mode() == MAXIMIZATION)
              && (tmp_rational <= incumbent_solution_value))
            || ((mip.optimization_mode() == MINIMIZATION)
                && (tmp_rational >= incumbent_solution_value)))) {
      // Abandon this path.
      return mip_status;
    }
  }

  const dimension_type non_int_dim = first_fractional_coordinate(p, i_vars);
  const bool found_satisfiable_generator = non_int_dim == not_a_dimension();
  if (found_satisfiable_generator) {
    // All the coordinates of `point' are satisfiable.
    if (mip_status == UNBOUNDED_MIP_PROBLEM) {
      // This is a point that belongs to the MIP_Problem.
      // In this way we are sure that we will return every time
      // a feasible point if requested by the user.
      incumbent_solution_point = p;
      return mip_status;
    }
    if (!have_incumbent_solution
        || ((mip.optimization_mode() == MAXIMIZATION)
            && (tmp_rational > incumbent_solution_value))
        || (tmp_rational < incumbent_solution_value)) {
      incumbent_solution_value = tmp_rational;
      incumbent_solution_point = p;
      have_incumbent_solution = true;
#if PPL_NOISY_SIMPLEX
      PPL_DIRTY_TEMP_COEFFICIENT(numer);
      PPL_DIRTY_TEMP_COEFFICIENT(denom);
      mip.evaluate_objective_function(p, numer, denom);
      std::cout << "MIP_Problem::solve_mip(): "
                << "new value found: " << numer << "/" << denom
                << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX
    }
    return mip_status;
  }

  PPL_ASSERT(non_int_dim < mip.space_dimension());

  (void) assign_r(tmp_rational.get_num(), p.coefficient(Variable(non_int_dim)),
           ROUND_NOT_NEEDED);
  (void) assign_r(tmp_rational.get_den(), p.divisor(), ROUND_NOT_NEEDED);
  tmp_rational.canonicalize();
  (void) assign_r(tmp_coeff1, tmp_rational, ROUND_DOWN);
  (void) assign_r(tmp_coeff2, tmp_rational, ROUND_UP);
  {
    MIP_Problem mip_aux(mip, Inherit_Constraints());
    mip_aux.add_constraint(Variable(non_int_dim) <= tmp_coeff1);
#if PPL_NOISY_SIMPLEX
    using namespace IO_Operators;
    std::cout << "MIP_Problem::solve_mip(): "
              << "descending with: "
              << (Variable(non_int_dim) <= tmp_coeff1)
              << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX
    if (solve_mip(have_incumbent_solution, incumbent_solution_value,
                  incumbent_solution_point, mip_aux, i_vars)
        == UNBOUNDED_MIP_PROBLEM) {
      return UNBOUNDED_MIP_PROBLEM;
    }
  }
  mip.add_constraint(Variable(non_int_dim) >= tmp_coeff2);
#if PPL_NOISY_SIMPLEX
  using namespace IO_Operators;
  std::cout << "MIP_Problem::solve_mip(): "
            << "descending with: "
            << (Variable(non_int_dim) >= tmp_coeff2)
            << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX
  if (solve_mip(have_incumbent_solution, incumbent_solution_value,
                incumbent_solution_point, mip, i_vars)
      == UNBOUNDED_MIP_PROBLEM) {
    return UNBOUNDED_MIP_PROBLEM;
  }
  return have_incumbent_solution ? mip_status : UNFEASIBLE_MIP_PROBLEM;
}

/*! Tests selected coordinates for integrality and selects a fractional coordinate.
  @satisfies PPL-SPEC-001652
    @satisfies PPL-SPEC-001475
  */
bool
PPL::MIP_Problem::choose_branching_variable(const MIP_Problem& mip,
                                            const Variables_Set& i_vars,
                                            dimension_type& branching_index) {
  // Insert here the variables that do not satisfy the integrality
  // condition.
  Coefficient_traits::const_reference last_generator_divisor
    = mip.last_generator.divisor();
  if (last_generator_divisor == 1) {
    return true;
  }
  Variables_Set candidate_variables;

  // Use a bounded prefix probe, then stop seeking if a dense suffix appears.
  auto integer_variable = i_vars.begin();
  if (i_vars.size() >= 64 && mip.last_generator.representation() == SPARSE
      && mip.last_generator.expression().num_zeroes(1, 33) >= 28) {
    const auto expression = mip.last_generator.expression();
    const dimension_type end = mip.last_generator.space_dimension() + 1;
    unsigned consecutive_matches = 0;
    while (integer_variable != i_vars.end() && consecutive_matches != 4) {
      const dimension_type position
        = expression.first_nonzero(*integer_variable + 1, end);
      if (position == end) {
        integer_variable = i_vars.end();
        break;
      }
      if (position != *integer_variable + 1) {
        integer_variable = i_vars.lower_bound(position - 1);
        consecutive_matches = 0;
        continue;
      }
      if (!coordinate_is_integral(mip.last_generator.coefficient(Variable(*integer_variable)),
                                  last_generator_divisor)) {
        (void) candidate_variables.insert(*integer_variable);
      }
      ++integer_variable;
      ++consecutive_matches;
    }
  }
  for (; integer_variable != i_vars.end(); ++integer_variable) {
    if (!coordinate_is_integral(mip.last_generator.coefficient(Variable(*integer_variable)),
                                last_generator_divisor)) {
      (void) candidate_variables.insert(*integer_variable);
    }
  }
  // If this set is empty, we have finished.
  if (candidate_variables.empty()) {
    return true;
  }

  // With one candidate, scoring cannot change the chosen variable.
  if (candidate_variables.size() == 1) {
    branching_index = *candidate_variables.begin();
    return false;
  }

  // Check how many `active constraints' we have and track them.
  const dimension_type input_cs_num_rows = mip.input_cs.size();
  std::deque<bool> satisfiable_constraints(input_cs_num_rows, false);
  for (dimension_type i = input_cs_num_rows; i-- > 0; ) {
    // An equality is an `active constraint' by definition.
    // If we have an inequality, check if it is an `active constraint'.
    if (mip.input_cs[i]->is_equality()
        || is_saturated(*(mip.input_cs[i]), mip.last_generator)) {
      satisfiable_constraints[i] = true;
    }
  }

  dimension_type winning_num_appearances = 0;

  std::vector<dimension_type>
    num_appearances(candidate_variables.space_dimension(), dimension_type{0});

  // For every candidate variable, check how many times this appear in the
  // active constraints.
  for (dimension_type i = input_cs_num_rows; i-- > 0; ) {
    if (!satisfiable_constraints[i]) {
      continue;
    }
    const Constraint& constraint = *mip.input_cs[i];
    if (constraint.representation() == SPARSE) {
      const auto expression = constraint.expression();
      const dimension_type end = constraint.space_dimension() + 1;
      auto variable = candidate_variables.begin();
      const auto variables_end = candidate_variables.end();
      while ((variable != variables_end) && (*variable < constraint.space_dimension())) {
        const dimension_type position = expression.first_nonzero(*variable + 1, end);
        if (position == end) {
          break;
        }
        const dimension_type id = position - 1;
        if (id == *variable) {
          ++num_appearances[id];
          ++variable;
        }
        else {
          variable = candidate_variables.lower_bound(id);
        }
      }
    }
    else {
      for (const dimension_type variable_id : std::as_const(candidate_variables)) {
        if (variable_id >= mip.input_cs[i]->space_dimension()) {
          break;
        }
        if (mip.input_cs[i]->coefficient(Variable(variable_id)) != 0) {
          ++num_appearances[variable_id];
        }
      }
    }
  }
  for (const dimension_type variable_id : std::as_const(candidate_variables)) {
    const dimension_type n = num_appearances[variable_id];
    if (n >= winning_num_appearances) {
      winning_num_appearances = n;
      branching_index = variable_id;
    }
  }
  return false;
}

/*! Establishes integer feasibility and supplies a feasible witness.
    @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001478
*/
bool
PPL::MIP_Problem::is_mip_satisfiable(MIP_Problem& mip,
                                     const Variables_Set& i_vars,
                                     Generator& p) {
// Solve the LP relaxation, then split a fractional required-integer
// coordinate at its floor and ceiling. Either successful branch supplies
// a feasible integer point; both failures prove this branch infeasible.
#if PPL_NOISY_SIMPLEX
  ++mip_recursion_level;
  std::cout << "MIP_Problem::is_mip_satisfiable(): "
            << "entering recursion level " << mip_recursion_level
            << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX
  PPL_ASSERT(mip.integer_space_dimensions().empty());

  // Solve the MIP problem.
  if (!mip.is_lp_satisfiable()) {
#if PPL_NOISY_SIMPLEX
    std::cout << "MIP_Problem::is_mip_satisfiable(): "
              << "exiting from recursion level " << mip_recursion_level
              << "." << std::endl;
    --mip_recursion_level;
#endif // PPL_NOISY_SIMPLEX
    return false;
  }

  PPL_DIRTY_TEMP(mpq_class, tmp_rational);
  PPL_DIRTY_TEMP_COEFFICIENT(tmp_coeff1);
  PPL_DIRTY_TEMP_COEFFICIENT(tmp_coeff2);
  bool found_satisfiable_generator = true;
  dimension_type non_int_dim{};
  p = mip.last_generator;
  Coefficient_traits::const_reference p_divisor = p.divisor();

#if PPL_SIMPLEX_USE_MIP_HEURISTIC
  found_satisfiable_generator
    = choose_branching_variable(mip, i_vars, non_int_dim);
#else
  non_int_dim = first_fractional_coordinate(p, i_vars);
  found_satisfiable_generator = non_int_dim == not_a_dimension();
#endif

  if (found_satisfiable_generator) {
    return true;
  }

  PPL_ASSERT(non_int_dim < mip.space_dimension());

  (void) assign_r(tmp_rational.get_num(), p.coefficient(Variable(non_int_dim)),
           ROUND_NOT_NEEDED);
  (void) assign_r(tmp_rational.get_den(), p_divisor, ROUND_NOT_NEEDED);
  tmp_rational.canonicalize();
  (void) assign_r(tmp_coeff1, tmp_rational, ROUND_DOWN);
  (void) assign_r(tmp_coeff2, tmp_rational, ROUND_UP);
  {
    MIP_Problem mip_aux(mip, Inherit_Constraints());
    mip_aux.add_constraint(Variable(non_int_dim) <= tmp_coeff1);
#if PPL_NOISY_SIMPLEX
    using namespace IO_Operators;
    std::cout << "MIP_Problem::is_mip_satisfiable(): "
              << "descending with: "
              << (Variable(non_int_dim) <= tmp_coeff1)
              << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX
    if (is_mip_satisfiable(mip_aux, i_vars, p)) {
#if PPL_NOISY_SIMPLEX
      std::cout << "MIP_Problem::is_mip_satisfiable(): "
                << "exiting from recursion level " << mip_recursion_level
                << "." << std::endl;
      --mip_recursion_level;
#endif // PPL_NOISY_SIMPLEX
      return true;
    }
  }
  mip.add_constraint(Variable(non_int_dim) >= tmp_coeff2);
#if PPL_NOISY_SIMPLEX
  using namespace IO_Operators;
  std::cout << "MIP_Problem::is_mip_satisfiable(): "
            << "descending with: "
            << (Variable(non_int_dim) >= tmp_coeff2)
            << "." << std::endl;
#endif // PPL_NOISY_SIMPLEX
  const bool satisfiable = is_mip_satisfiable(mip, i_vars, p);
#if PPL_NOISY_SIMPLEX
  std::cout << "MIP_Problem::is_mip_satisfiable(): "
            << "exiting from recursion level " << mip_recursion_level
            << "." << std::endl;
  --mip_recursion_level;
#endif // PPL_NOISY_SIMPLEX
  return satisfiable;
}

bool
PPL::MIP_Problem::OK() const {
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif
  const dimension_type input_cs_num_rows = input_cs.size();

  // Check that every member used is OK.

  if (inherited_constraints > input_cs_num_rows) {
#ifndef NDEBUG
    cerr << "The MIP_Problem claims to have inherited from its ancestors "
         << "more constraints than are recorded in this->input_cs."
         << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  if (first_pending_constraint > input_cs_num_rows) {
#ifndef NDEBUG
    cerr << "The MIP_Problem claims to have pending constraints "
         << "that are not recorded in this->input_cs."
         << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  if (!tableau.OK() || !last_generator.OK()) {
    return false;
  }

  // Constraint system should contain no strict inequalities.
  for (dimension_type i = input_cs_num_rows; i-- > 0; ) {
    if (input_cs[i]->is_strict_inequality()) {
#ifndef NDEBUG
      cerr << "The feasible region of the MIP_Problem is defined by "
           << "a constraint system containing strict inequalities."
           << endl;
      ascii_dump(cerr);
#endif
      return false;
    }

  }

  if (external_space_dim < internal_space_dim) {
#ifndef NDEBUG
    cerr << "The MIP_Problem claims to have an internal space dimension "
         << "greater than its external space dimension."
         << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  if ((external_space_dim > internal_space_dim)
      && (status != UNSATISFIABLE)
      && (status != PARTIALLY_SATISFIABLE)) {
#ifndef NDEBUG
    cerr << "The MIP_Problem claims to have a pending space dimension "
         << "addition, but the status is incompatible."
         << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  // Constraint system and objective function should be dimension compatible.
  if (external_space_dim < input_obj_function.space_dimension()) {
#ifndef NDEBUG
    cerr << "The MIP_Problem and the objective function have "
         << "incompatible space dimensions ("
         << external_space_dim << " < "
         << input_obj_function.space_dimension() << ")."
         << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  if ((status != UNSATISFIABLE) && initialized) {
    // Here `last_generator' has to be meaningful.
    // Check for dimension compatibility and actual feasibility.
    if (internal_space_dim != last_generator.space_dimension()) {
#ifndef NDEBUG
      cerr << "The MIP_Problem and the cached feasible point have "
           << "incompatible space dimensions ("
           << internal_space_dim << " != "
           << last_generator.space_dimension() << ")."
           << endl;
      ascii_dump(cerr);
#endif
      return false;
    }

    for (dimension_type i = 0; i < first_pending_constraint; ++i) {
      if (!is_satisfied(*(input_cs[i]), last_generator)) {
#ifndef NDEBUG
        cerr << "The cached feasible point does not belong to "
             << "the feasible region of the MIP_Problem."
             << endl;
        ascii_dump(cerr);
#endif
        return false;
      }
    }

    // Check that every integer declared variable is really integer.
    // in the solution found.
    if ((status != PARTIALLY_SATISFIABLE) && !i_variables.empty()) {
      if (first_fractional_coordinate(last_generator, i_variables)
          != not_a_dimension()) {
        return false;
      }
    }

    const dimension_type tableau_num_rows = tableau.num_rows();
    const dimension_type tableau_num_columns = tableau.num_columns();

    // The number of rows in the tableau and base should be equal.
    if (tableau_num_rows != base.size()) {
#ifndef NDEBUG
      cerr << "tableau and base have incompatible sizes" << endl;
      ascii_dump(cerr);
#endif
      return false;
    }
    // The size of `mapping' should be equal to the internal
    // space dimension plus one.
    if (mapping.size() != (internal_space_dim + 1)) {
#ifndef NDEBUG
      cerr << "The internal space dimension and `mapping' "
           << "have incompatible sizes" << endl;
      ascii_dump(cerr);
#endif
      return false;
    }

    // The number of columns in the tableau and working_cost should be equal.
    if (tableau_num_columns != working_cost.size()) {
#ifndef NDEBUG
      cerr << "tableau and working_cost have incompatible sizes" << endl;
      ascii_dump(cerr);
#endif
      return false;
    }

    // The vector base should contain indices of tableau's columns.
    for (dimension_type i = base.size(); i-- > 0; ) {
      if (base[i] > tableau_num_columns) {
#ifndef NDEBUG
        cerr << "base contains an invalid column index" << endl;
        ascii_dump(cerr);
#endif
        return false;
      }
    }

    {
      // Needed to sort accesses to tableau_j, improving performance.
      typedef std::vector<std::pair<dimension_type, dimension_type> >
        pair_vector_t;
      pair_vector_t vars_in_base;
      for (dimension_type i = base.size(); i-- > 0; ) {
        vars_in_base.push_back(std::make_pair(base[i], i));
      }

      std::sort(vars_in_base.begin(), vars_in_base.end());

      for (dimension_type j = tableau_num_rows; j-- > 0; ) {
        const Row& tableau_j = tableau[j];
        pair_vector_t::iterator i = vars_in_base.begin();
        const pair_vector_t::iterator i_end = vars_in_base.end();
        Row::const_iterator itr = tableau_j.begin();
        const Row::const_iterator itr_end = tableau_j.end();
        for ( ; (i != i_end) && (itr != itr_end); ++i) {
          // tableau[i][base[j]], with i different from j, must be zero.
          if (itr.index() < i->first) {
            itr = tableau_j.lower_bound(itr, i->first);
            if (itr == itr_end) {
              break;
            }
          }
          if ((i->second != j) && (itr.index() == i->first) && (*itr != 0)) {
#ifndef NDEBUG
            cerr << "tableau[i][base[j]], with i different from j, must be "
                 << "zero" << endl;
            ascii_dump(cerr);
#endif
            return false;
          }
        }
      }
    }
    // tableau[i][base[i]] must not be a zero.
    for (dimension_type i = base.size(); i-- > 0; ) {
      if (tableau[i].get(base[i]) == 0) {
#ifndef NDEBUG
        cerr << "tableau[i][base[i]] must not be a zero" << endl;
        ascii_dump(cerr);
#endif
        return false;
      }
    }

    // The last column of the tableau must contain only zeroes.
    for (dimension_type i = tableau_num_rows; i-- > 0; ) {
      if (tableau[i].get(tableau_num_columns - 1) != 0) {
#ifndef NDEBUG
        cerr << "the last column of the tableau must contain only"
          "zeroes"<< endl;
        ascii_dump(cerr);
#endif
        return false;
      }
    }
  }

  // All checks passed.
  return true;
}

void
PPL::MIP_Problem::ascii_dump(std::ostream& s) const {
  // Serialize original problem data together with the incremental solver
  // state, keeping the tableau, mappings and status needed for reloading.
  using namespace IO_Operators;
  s << "\nexternal_space_dim: " << external_space_dim << " \n";
  s << "\ninternal_space_dim: " << internal_space_dim << " \n";

  const dimension_type input_cs_size = input_cs.size();

  s << "\ninput_cs( " << input_cs_size << " )\n";
  for (dimension_type i = 0; i < input_cs_size; ++i) {
    input_cs[i]->ascii_dump(s);
  }

  s << "\ninherited_constraints: " <<  inherited_constraints
    << std::endl;

  s << "\nfirst_pending_constraint: " <<  first_pending_constraint
    << std::endl;

  s << "\ninput_obj_function\n";
  input_obj_function.ascii_dump(s);
  s << "\nopt_mode "
    << ((opt_mode == MAXIMIZATION) ? "MAXIMIZATION" : "MINIMIZATION") << "\n";

  s << "\ninitialized: " << (initialized ? "YES" : "NO") << "\n";
  s << "\npricing: ";
  switch (pricing) {
  case PRICING_STEEPEST_EDGE_FLOAT:
    s << "PRICING_STEEPEST_EDGE_FLOAT";
    break;
  case PRICING_STEEPEST_EDGE_EXACT:
    s << "PRICING_STEEPEST_EDGE_EXACT";
    break;
  case PRICING_TEXTBOOK:
    s << "PRICING_TEXTBOOK";
    break;
  }
  s << "\n";

  s << "\nstatus: ";
  switch (status) {
  case UNSATISFIABLE:
    s << "UNSATISFIABLE";
    break;
  case SATISFIABLE:
    s << "SATISFIABLE";
    break;
  case UNBOUNDED:
    s << "UNBOUNDED";
    break;
  case OPTIMIZED:
    s << "OPTIMIZED";
    break;
  case PARTIALLY_SATISFIABLE:
    s << "PARTIALLY_SATISFIABLE";
    break;
  }
  s << "\n";

  s << "\ntableau\n";
  tableau.ascii_dump(s);
  s << "\nworking_cost( " << working_cost.size()<< " )\n";
  working_cost.ascii_dump(s);

  const dimension_type base_size = base.size();
  s << "\nbase( " << base_size << " )\n";
  for (dimension_type i = 0; i != base_size; ++i) {
    s << base[i] << ' ';
  }

  s << "\nlast_generator\n";
  last_generator.ascii_dump(s);

  const dimension_type mapping_size = mapping.size();
  s << "\nmapping( " << mapping_size << " )\n";
  for (dimension_type i = 1; i < mapping_size; ++i) {
    s << "\n"<< i << " -> " << mapping[i].first << " -> " << mapping[i].second
      << ' ';
  }

  s << "\n\ninteger_variables";
  i_variables.ascii_dump(s);
}

PPL_OUTPUT_DEFINITIONS(MIP_Problem)

bool
PPL::MIP_Problem::ascii_load(std::istream& s) {
  // Load the serialized solver fields in their written order. The state
  // is replaced incrementally; token and structural checks reject malformed
  // records without promising restoration of the previous problem.
  // Release owned constraints and reuse the destination's array capacities.
  const auto owned_constraints = std::ranges::subrange{
    nth_iter(input_cs, inherited_constraints), input_cs.end()};
  for (const auto& constraint : owned_constraints) {
    delete constraint;
  }
  input_cs.clear();
  inherited_constraints = 0;
  base.clear();
  mapping.clear();
  std::string str;
  if (!(s >> str) || (str != "external_space_dim:")) {
    return false;
  }

  if (!Implementation::ascii_load_unsigned(s, external_space_dim)
      || (external_space_dim > max_space_dimension())) {
    return false;
  }

  if (!(s >> str) || (str != "internal_space_dim:")) {
    return false;
  }

  if (!Implementation::ascii_load_unsigned(s, internal_space_dim)
      || (internal_space_dim > external_space_dim)) {
    return false;
  }

  if (!(s >> str) || (str != "input_cs(")) {
    return false;
  }

  dimension_type input_cs_size{};

  if (!Implementation::ascii_load_unsigned(s, input_cs_size)
      || (input_cs_size > input_cs.max_size())) {
    return false;
  }

  if (!(s >> str) || (str != ")")) {
    return false;
  }

  Constraint c(Constraint::zero_dim_positivity());
  for (dimension_type i = 0; i < input_cs_size; ++i) {
    if (!c.ascii_load(s) || (c.space_dimension() > external_space_dim)
        || c.is_strict_inequality()) {
      return false;
    }
    add_constraint_helper(c);
  }

  if (!(s >> str) || (str != "inherited_constraints:")) {
    return false;
  }

  dimension_type inherited_count{};
  if (!Implementation::ascii_load_unsigned(s, inherited_count)
      || (inherited_count > input_cs_size)) {
    return false;
  }
  // NOTE: we loaded the number of inherited constraints, but we nonetheless
  // reset to zero the corresponding data member, since we do not support
  // constraint inheritance via ascii_load.
  inherited_constraints = 0;

  if (!(s >> str) || (str != "first_pending_constraint:")) {
    return false;
  }
  if (!Implementation::ascii_load_unsigned(s, first_pending_constraint)
      || (first_pending_constraint > input_cs_size)) {
    return false;
  }
  for (dimension_type i = 0; i < first_pending_constraint; ++i) {
    if (input_cs[i]->space_dimension() > internal_space_dim) {
      return false;
    }
  }
  if (!(s >> str) || (str != "input_obj_function")) {
    return false;
  }
  if (!input_obj_function.ascii_load(s)
      || (input_obj_function.space_dimension() > external_space_dim)) {
    return false;
  }
  if (!(s >> str) || (str != "opt_mode")) {
    return false;
  }
  if (!(s >> str)) {
    return false;
  }
  if (str == "MAXIMIZATION") {
    opt_mode = MAXIMIZATION;
  }
  else {
    if (str != "MINIMIZATION") {
      return false;
    }
    opt_mode = MINIMIZATION;
  }

  if (!(s >> str) || (str != "initialized:")) {
    return false;
  }
  if (!(s >> str)) {
    return false;
  }
  if (str == "YES") {
    initialized = true;
  }
  else if (str == "NO") {
    initialized = false;
  }
  else {
    return false;
  }

  if (!(s >> str) || (str != "pricing:")) {
    return false;
  }
  if (!(s >> str)) {
    return false;
  }
  if (str == "PRICING_STEEPEST_EDGE_FLOAT") {
    pricing = PRICING_STEEPEST_EDGE_FLOAT;
  }
  else if (str == "PRICING_STEEPEST_EDGE_EXACT") {
    pricing = PRICING_STEEPEST_EDGE_EXACT;
  }
  else if (str == "PRICING_TEXTBOOK") {
    pricing = PRICING_TEXTBOOK;
  }
  else {
    return false;
  }

  if (!(s >> str) || (str != "status:")) {
    return false;
  }

  if (!(s >> str)) {
    return false;
  }

  if (str == "UNSATISFIABLE") {
    status = UNSATISFIABLE;
  }
  else if (str == "SATISFIABLE") {
    status = SATISFIABLE;
  }
  else if (str == "UNBOUNDED") {
    status = UNBOUNDED;
  }
  else if (str == "OPTIMIZED") {
    status = OPTIMIZED;
  }
  else if (str == "PARTIALLY_SATISFIABLE") {
    status = PARTIALLY_SATISFIABLE;
  }
  else {
    return false;
  }

  const bool solved = (status == SATISFIABLE || status == UNBOUNDED
                       || status == OPTIMIZED);
  if ((solved && (!initialized || internal_space_dim != external_space_dim
                  || first_pending_constraint != input_cs_size))
      || (!initialized && status == PARTIALLY_SATISFIABLE
          && (internal_space_dim != 0 || first_pending_constraint != 0))) {
    return false;
  }

  if (!(s >> str) || (str != "tableau")) {
    return false;
  }

  // There is at most one tableau row per constraint and at most two
  // columns per original variable or constraint, plus constant and sign.
  const dimension_type limit = not_a_dimension() / 2 - 1;
  const dimension_type column_limit = !initialized ? 0
    : (input_cs_size <= limit && external_space_dim <= limit - input_cs_size
       ? 2 * (external_space_dim + input_cs_size) + 2 : not_a_dimension());
  if (!tableau.ascii_load(s, initialized ? input_cs_size : 0, column_limit)
      || (initialized && tableau.num_columns() < 2)) {
    return false;
  }

  if (!(s >> str) || (str != "working_cost(")) {
    return false;
  }

  dimension_type working_cost_dim{};

  if (!Implementation::ascii_load_unsigned(s, working_cost_dim)
      || (working_cost_dim > tableau.num_columns())
      || (initialized && status != UNSATISFIABLE
          && working_cost_dim != tableau.num_columns())) {
    return false;
  }

  if (!(s >> str) || (str != ")")) {
    return false;
  }

  if (!working_cost.ascii_load(s) || (working_cost.size() != working_cost_dim)) {
    return false;
  }

  if (!(s >> str) || (str != "base(")) {
    return false;
  }

  dimension_type base_size{};
  if (!Implementation::ascii_load_unsigned(s, base_size)
      || base_size > base.max_size()
      || base_size > tableau.num_rows()
      || (status != UNSATISFIABLE && base_size != tableau.num_rows())) {
    return false;
  }

  if (!(s >> str) || (str != ")")) {
    return false;
  }

  for (dimension_type i = 0; i != base_size; ++i) {
    dimension_type base_value{};
    if (!Implementation::ascii_load_unsigned(s, base_value)
        || base_value == 0 || base_value >= tableau.num_columns() - 1) {
      return false;
    }
    base.push_back(base_value);
  }

  if (!(s >> str) || (str != "last_generator")) {
    return false;
  }

  if (!last_generator.ascii_load(s)) {
    return false;
  }

  if (!(s >> str) || (str != "mapping(")) {
    return false;
  }

  dimension_type mapping_size{};
  if (!Implementation::ascii_load_unsigned(s, mapping_size)
      || mapping_size > mapping.max_size()
      || (!initialized && mapping_size != 0)
      || (initialized && status != UNSATISFIABLE
          && mapping_size != internal_space_dim + 1)) {
    return false;
  }
  if (!(s >> str) || (str != ")")) {
    return false;
  }

  // The first `mapping' index is never used, so we initialize
  // it pushing back a dummy value.
  if (tableau.num_columns() != 0) {
    mapping.push_back(std::make_pair(0, 0));
  }

  Variables_Set used_columns;
  for (dimension_type i = 1; i < mapping_size; ++i) {
    dimension_type index{};
    if (!Implementation::ascii_load_unsigned(s, index) || index != i) {
      return false;
    }

    if (!(s >> str) || (str != "->")) {
      return false;
    }

    dimension_type first_value{};
    if (!Implementation::ascii_load_unsigned(s, first_value)
        || first_value == 0 || first_value >= tableau.num_columns() - 1
        || !used_columns.insert(first_value).second) {
      return false;
    }

    if (!(s >> str) || (str != "->")) {
      return false;
    }

    dimension_type second_value{};
    if (!Implementation::ascii_load_unsigned(s, second_value)
        || (second_value != 0
            && (second_value >= tableau.num_columns() - 1
                || !used_columns.insert(second_value).second))) {
      return false;
    }

    mapping.push_back(std::make_pair(first_value, second_value));
  }

  if (!(s >> str) || (str != "integer_variables")) {
    return false;
  }

  if (!i_variables.ascii_load(s)
      || (!i_variables.empty()
          && (*i_variables.rbegin() >= external_space_dim))
      || (mapping.size() != mapping_size)) {
    return false;
  }

  if ((status != UNSATISFIABLE) && initialized
      && !last_generator.is_point()) {
    return false;
  }
  return OK();
}

/*! \brief Displays constraints, objective, optimization mode and integer variables.

  Return the supplied stream. This description uses formatted mathematical
  descriptors and differs from the reloadable solver-state representation.
  It does not solve the problem; output failure may leave a partial display.

  \relates Parma_Polyhedra_Library::MIP_Problem
*/
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const MIP_Problem& mip) {
  s << "Constraints:";
  for (auto i = mip.constraints_begin(),
         i_end = mip.constraints_end(); i != i_end; ++i) {
    s << "\n" << *i;
  }
  s << "\nObjective function: "
    << mip.objective_function()
    << "\nOptimization mode: "
    << ((mip.optimization_mode() == MAXIMIZATION)
        ? "MAXIMIZATION"
        : "MINIMIZATION");
  s << "\nInteger variables: " << mip.integer_space_dimensions();
  return s;
}

/*! @satisfies PPL-SPEC-001669 */
bool
PPL::is_mixed_integer_satisfiable(const Constraint_System& cs,
                                 const Variables_Set& integer_dimensions) {
  const dimension_type n = cs.space_dimension();
  if (integer_dimensions.space_dimension() > n) {
    throw std::invalid_argument("is_mixed_integer_satisfiable: "
                                "integer coordinate exceeds the ambient dimension.");
  }
  MIP_Problem model(n);
  model.add_to_integer_space_dimensions(integer_dimensions);
  if (!cs.has_strict_inequalities()) {
    model.add_constraints(cs);
    return model.is_satisfiable();
  }
  bool uses_slack = false;
  for (const Constraint& c : cs) {
    if (!c.is_strict_inequality()) {
      model.add_constraint(c);
    }
    else if (mip_strict_support_is_integral(c, integer_dimensions)) {
      model.add_constraint(mip_closed_integral_strict(c));
    }
    else {
      if (!uses_slack) {
        // Dimension growth performs the capacity check before changing state.
        model.add_space_dimensions_and_embed(1);
        uses_slack = true;
      }
      Linear_Expression row(c.expression());
      row.set_space_dimension(n + 1);
      row.set_coefficient(Variable(n), -1);
      model.add_constraint(row >= 0);
    }
  }
  if (!uses_slack) {
    return model.is_satisfiable();
  }
  const Variable slack(n);
  model.add_constraint(slack >= 0);
  model.add_constraint(slack <= 1);
  model.set_objective_function(slack);
  model.set_optimization_mode(MAXIMIZATION);
  if (model.solve() == UNFEASIBLE_MIP_PROBLEM) {
    return false;
  }
  PPL_DIRTY_TEMP_COEFFICIENT(numerator);
  PPL_DIRTY_TEMP_COEFFICIENT(denominator);
  model.optimal_value(numerator, denominator);
  return numerator > 0;
}

/*! Tests exact mixed-integer feasibility and returns a feasible point.
    True assigns a POINT in the original ambient space; false preserves witness.
    The integer-supported normalization and positive shared-slack criterion
    are the same as for the Boolean overload. Resource and configured
    arithmetic failures are exceptions, not false mathematical results.
    @satisfies PPL-SPEC-001680
*/
bool
PPL::is_mixed_integer_satisfiable(const Constraint_System& cs,
                                 const Variables_Set& integer_dimensions,
                                Generator& witness) {
  const dimension_type n = cs.space_dimension();
  if (integer_dimensions.space_dimension() > n) {
    throw std::invalid_argument("is_mixed_integer_satisfiable: "
                                "integer coordinate exceeds the ambient dimension.");
  }
  MIP_Problem model(n);
  model.add_to_integer_space_dimensions(integer_dimensions);
  if (!cs.has_strict_inequalities()) {
    model.add_constraints(cs);
    if (!model.is_satisfiable()) {
      return false;
    }
    witness = model.feasible_point();
    return true;
  }
  bool uses_slack = false;
  for (const Constraint& c : cs) {
    if (!c.is_strict_inequality()) {
      model.add_constraint(c);
    }
    else if (mip_strict_support_is_integral(c, integer_dimensions)) {
      model.add_constraint(mip_closed_integral_strict(c));
    }
    else {
      if (!uses_slack) {
        // Dimension growth performs the capacity check before changing state.
        model.add_space_dimensions_and_embed(1);
        uses_slack = true;
      }
      Linear_Expression row(c.expression());
      row.set_space_dimension(n + 1);
      row.set_coefficient(Variable(n), -1);
      model.add_constraint(row >= 0);
    }
  }
  if (!uses_slack) {
    if (!model.is_satisfiable()) {
      return false;
    }
    witness = model.feasible_point();
    return true;
  }
  const Variable slack(n);
  model.add_constraint(slack >= 0);
  model.add_constraint(slack <= 1);
  model.set_objective_function(slack);
  model.set_optimization_mode(MAXIMIZATION);
  if (model.solve() == UNFEASIBLE_MIP_PROBLEM) {
    return false;
  }
  PPL_DIRTY_TEMP_COEFFICIENT(numerator);
  PPL_DIRTY_TEMP_COEFFICIENT(denominator);
  model.optimal_value(numerator, denominator);
  if (numerator <= 0) {
    return false;
  }
  Generator result(model.optimizing_point());
  result.remove_space_dimensions(Variables_Set(slack));
  witness = result;
  return true;
}

namespace {
/*! Bounds denominators of positive strict-slack optima uniformly over
    fixed integer fibers. Require valid rows and a sorted complete list of
    continuous coordinates, with at least one continuously supported strict row.
    Hadamard bounds minors of the continuous columns and the shared slack
    column; fixed integer coordinates affect only the integral right-hand side.
    Norm sums, products and the ceiling square root use exact GMP integers.
    Throw overflow_error before converting an unrepresentable bounded result.
    @satisfies PPL-SPEC-001681
*/
PPL::Coefficient
strict_margin_denominator(const PPL::Constraint_System& cs,
                          const PPL::Variables_Set& integers,
                          const std::vector<PPL::dimension_type>& continuous) {
  using namespace PPL;
  std::vector<mpz_class> norms(continuous.size());
  mpz_class strict = 2;
  mpz_class coefficient;
  for (const Constraint& c : cs) {
    strict += c.is_strict_inequality()
              && !mip_strict_support_is_integral(c, integers);
    for (size_t j = 0; j != continuous.size()
                       && continuous[j] < c.space_dimension(); ++j) {
      (void) assign_r(coefficient, c.coefficient(Variable(continuous[j])),
                      ROUND_NOT_NEEDED);
      mpz_addmul(norms[j].get_mpz_t(), coefficient.get_mpz_t(),
                 coefficient.get_mpz_t());
    }
  }
  mpz_class product = strict;
  for (const mpz_class& norm : norms) {
    if (norm > 1) {
      product *= norm;
    }
  }
  mpz_class denominator;
  mpz_sqrt(denominator.get_mpz_t(), product.get_mpz_t());
  if (denominator * denominator < product) {
    ++denominator;
  }
#if PPL_COEFFICIENT_BITS == 0
  return denominator;
#else
  if (mpz_sizeinbase(denominator.get_mpz_t(), 2) >= PPL_COEFFICIENT_BITS) {
    throw std::overflow_error("optimize_mixed_integer: "
                              "strict-margin denominator exceeds coefficient range.");
  }
  Coefficient result;
  (void) assign_r(result, denominator, ROUND_NOT_NEEDED);
  return result;
#endif
}
} // namespace

/*! Computes exact bounds with a strictly feasible witness in the same
    integer fiber as the modeled limit point. Finite-face feasibility decides
    whether to return a point or a closure point.
    @satisfies PPL-SPEC-001682
*/
PPL::Mixed_Integer_Optimization_Status
PPL::optimize_mixed_integer(const Constraint_System& cs,
                            const Variables_Set& integers,
                            const Linear_Expression& objective,
                            Optimization_Mode mode,
                            Coefficient& numerator,
                            Coefficient& denominator,
                            Generator& extremum) {
  using Status = Mixed_Integer_Optimization_Status;
  const dimension_type n = cs.space_dimension();
  if (integers.space_dimension() > n || objective.space_dimension() > n) {
    throw std::invalid_argument("optimize_mixed_integer: incompatible dimension.");
  }
  if (objective.all_homogeneous_terms_are_zero()) {
    if (!is_mixed_integer_satisfiable(cs, integers, extremum)) {
      return Status::INFEASIBLE;
    }
    numerator = objective.inhomogeneous_term();
    denominator = 1;
    return Status::ATTAINED;
  }
  bool uses_continuous_strict = false;
  for (const Constraint& c : cs) {
    if (c.is_strict_inequality()
        && !mip_strict_support_is_integral(c, integers)) {
      uses_continuous_strict = true;
      break;
    }
  }
  if (!uses_continuous_strict) {
    const MIP_Problem model(n, cs.begin(), cs.end(), integers, objective, mode);
    const auto status = model.solve();
    if (status == UNFEASIBLE_MIP_PROBLEM) {
      return Status::INFEASIBLE;
    }
    if (status == UNBOUNDED_MIP_PROBLEM) {
      return Status::UNBOUNDED;
    }
    model.optimal_value(numerator, denominator);
    extremum = model.optimizing_point();
    return Status::ATTAINED;
  }
  const dimension_type extra = n - integers.size();
  if (n > MIP_Problem::max_space_dimension()
      || extra > MIP_Problem::max_space_dimension() - n) {
    throw std::length_error("optimize_mixed_integer: strict witness dimension exceeds capacity.");
  }
  std::vector<dimension_type> continuous;
  continuous.reserve(extra);
  for (dimension_type j = 0; j != n; ++j) {
    if (integers.find(j) == integers.end()) {
      continuous.push_back(j);
    }
  }
  const Coefficient margin
    = strict_margin_denominator(cs, integers, continuous);
  MIP_Problem model(n + extra);
  model.add_to_integer_space_dimensions(integers);
  for (const Constraint& c : cs) {
    if (mip_strict_support_is_integral(c, integers)) {
      model.add_constraint(c.is_strict_inequality()
                           ? mip_closed_integral_strict(c) : c);
      continue;
    }
    const Constraint& row = c;
    Linear_Expression limit(row.expression());
    limit.set_space_dimension(n);
    Linear_Expression witness(limit);
    witness.set_space_dimension(n + extra);
    for (size_t j = 0; j != continuous.size(); ++j) {
      const Variable source(continuous[j]);
      witness.set_coefficient(Variable(n + j), limit.coefficient(source));
      witness.set_coefficient(source, 0);
    }
    if (row.is_equality()) {
      model.add_constraint(limit == 0);
      model.add_constraint(witness == 0);
    }
    else {
      model.add_constraint(limit >= 0);
      model.add_constraint(row.is_strict_inequality()
                           ? Constraint(margin * witness >= 1)
                           : Constraint(witness >= 0));
    }
  }
  model.set_objective_function(objective);
  model.set_optimization_mode(mode);
  const auto status = model.solve();
  if (status == UNFEASIBLE_MIP_PROBLEM) {
    return Status::INFEASIBLE;
  }
  if (status == UNBOUNDED_MIP_PROBLEM) {
    return Status::UNBOUNDED;
  }
  Coefficient value, divisor;
  model.optimal_value(value, divisor);
  Constraint_System face(cs);
  face.insert(divisor * objective == value);
  Generator result(Generator::zero_dim_point());
  if (is_mixed_integer_satisfiable(face, integers, result)) {
    numerator = value;
    denominator = divisor;
    extremum = result;
    return Status::ATTAINED;
  }
  result = model.optimizing_point();
  result.remove_space_dimensions(
    Variables_Set(Variable(n), Variable(n + extra - 1)));
  extremum = closure_point(Linear_Expression(result.expression()), result.divisor());
  numerator = value;
  denominator = divisor;
  return Status::UNATTAINED;
}
