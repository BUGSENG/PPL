/* Polyhedron class implementation
   (non-inline operators that may change the dimension of the vector space).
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
#include "Polyhedron_defs.hh"
#include "Variables_Set_defs.hh"
#if PPL_COEFFICIENT_BITS == 0
#include "MIP_Problem_defs.hh"
#endif
#include "assertions.hh"
#include <limits>
#include <utility>
#include <vector>

#define BE_LAZY 1

namespace PPL = Parma_Polyhedra_Library;

void
PPL::Polyhedron::add_space_dimensions_and_embed(dimension_type m) {
  // The space dimension of the resulting polyhedron should not
  // overflow the maximum allowed space dimension.
  (void) check_space_dimension_overflow(m, max_space_dimension() - space_dimension(),
                                        topology(),
                                        "add_space_dimensions_and_embed(m)",
                                        "adding m new space dimensions exceeds "
                                        "the maximum allowed space dimension");

  // Adding no dimensions to any polyhedron is a no-op.
  if (m == 0) {
    return;
  }

  // Adding dimensions to an empty polyhedron is obtained by adjusting
  // `space_dim' and clearing `con_sys' (since it can contain the
  // unsatisfiable constraint system of the wrong dimension).
  if (marked_empty()) {
    space_dim += m;
    con_sys.clear();
    return;
  }

  // The case of a zero-dimensional space polyhedron.
  if (space_dim == 0) {
    // Since it is not empty, it has to be the universe polyhedron.
    PPL_ASSERT(status.test_zero_dim_univ());
    // We swap `*this' with a newly created
    // universe polyhedron of dimension `m'.
    Polyhedron ph(topology(), m, UNIVERSE);
    m_swap(ph);
    return;
  }

  // To embed an n-dimension space polyhedron in a (n+m)-dimension space,
  // we just add `m' zero-columns to the rows in the system of constraints;
  // in contrast, the system of generators needs additional rows,
  // corresponding to the vectors of the canonical basis
  // for the added dimensions. That is, for each new dimension `x[k]'
  // we add the line having that direction. This is done by invoking
  // the function add_space_dimensions() giving the system of generators
  // as the second argument.
  if (constraints_are_up_to_date()) {
    if (generators_are_up_to_date()) {
      // `sat_c' must be up to date for add_space_dimensions().
      if (!sat_c_is_up_to_date()) {
        update_sat_c();
      }
      // Adds rows and/or columns to both matrices.
      // `add_space_dimensions' correctly handles pending constraints
      // or generators.
      add_space_dimensions(con_sys, gen_sys, sat_c, sat_g, m);
    }
    else {
      // Only constraints are up-to-date: no need to modify the generators.
      con_sys.set_space_dimension(con_sys.space_dimension() + m);
    }
  }
  else {
    // Only generators are up-to-date: no need to modify the constraints.
    PPL_ASSERT(generators_are_up_to_date());
    gen_sys.add_universe_rows_and_space_dimensions(m);
  }
  // Update the space dimension.
  space_dim += m;

  // Note: we do not check for satisfiability, because the system of
  // constraints may be unsatisfiable.
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::add_space_dimensions_and_project(dimension_type m) {
  // The space dimension of the resulting polyhedron should not
  // overflow the maximum allowed space dimension.
  (void) check_space_dimension_overflow(m, max_space_dimension() - space_dimension(),
                                        topology(),
                                        "add_space_dimensions_and_project(m)",
                                        "adding m new space dimensions exceeds "
                                        "the maximum allowed space dimension");

  // Adding no dimensions to any polyhedron is a no-op.
  if (m == 0) {
    return;
  }

  // Adding dimensions to an empty polyhedron is obtained
  // by merely adjusting `space_dim'.
  if (marked_empty()) {
    space_dim += m;
    con_sys.clear();
    return;
  }

  if (space_dim == 0) {
    PPL_ASSERT(status.test_zero_dim_univ() && gen_sys.has_no_rows());
    // The system of generators for this polyhedron has only
    // the origin as a point.
    // In an NNC polyhedron, all points have to be accompanied
    // by the corresponding closure points
    // (this time, dimensions are automatically adjusted).
    if (!is_necessarily_closed()) {
      gen_sys.insert(Generator::zero_dim_closure_point());
    }
    gen_sys.insert(Generator::zero_dim_point());
    (void) gen_sys.adjust_topology_and_space_dimension(topology(), m);
    set_generators_minimized();
    space_dim = m;
    PPL_ASSERT_HEAVY(OK());
    return;
  }

  // To project an n-dimension space polyhedron in a (n+m)-dimension space,
  // we just add to the system of generators `m' zero-columns;
  // In contrast, in the system of constraints, new rows are needed
  // in order to avoid embedding the old polyhedron in the new space.
  // Thus, for each new dimensions `x[k]', we add the constraint
  // x[k] = 0: this is done by invoking the function add_space_dimensions()
  // giving the system of constraints as the second argument.
  if (constraints_are_up_to_date()) {
    if (generators_are_up_to_date()) {
      // `sat_g' must be up to date for add_space_dimensions().
      if (!sat_g_is_up_to_date()) {
        update_sat_g();
      }
      // Adds rows and/or columns to both matrices.
      // `add_space_dimensions()' correctly handles pending constraints
      // or generators.
      add_space_dimensions(gen_sys, con_sys, sat_g, sat_c, m);
    }
    else {
      // Only constraints are up-to-date: no need to modify the generators.
      con_sys.add_universe_rows_and_space_dimensions(m);
    }
  }
  else {
    // Only generators are up-to-date: no need to modify the constraints.
    PPL_ASSERT(generators_are_up_to_date());
    gen_sys.set_space_dimension(gen_sys.space_dimension() + m);
  }
  // Now we update the space dimension.
  space_dim += m;

  // Note: we do not check for satisfiability, because the system of
  // constraints may be unsatisfiable.
  PPL_ASSERT_HEAVY(OK());
}

/*! @satisfies PPL-SPEC-001355 */
void
PPL::Polyhedron::concatenate_assign(const Polyhedron& y) {
  if (topology() != y.topology()) {
    throw_topology_incompatible("concatenate_assign(y)", "y", y);
  }

  // The space dimension of the resulting polyhedron should not
  // overflow the maximum allowed space dimension.
  const dimension_type added_columns = y.space_dim;
  (void) check_space_dimension_overflow(added_columns,
                                        max_space_dimension() - space_dimension(),
                                        topology(),
                                        "concatenate_assign(y)",
                                        "concatenation exceeds the maximum "
                                        "allowed space dimension");

  // If `*this' or `y' are empty polyhedra, it is sufficient to adjust
  // the dimension of the space.
  if (marked_empty() || y.marked_empty()) {
    space_dim += added_columns;
    set_empty();
    return;
  }

  // If `y' is a non-empty 0-dim space polyhedron, the result is `*this'.
  if (added_columns == 0) {
    return;
  }

  // If `*this' is a non-empty 0-dim space polyhedron, the result is `y'.
  if (space_dim == 0) {
    *this = y;
    return;
  }

  // Keep the donor rows independent of receiver updates and recycling.
  // In particular, self-concatenation must read the original coordinates.
  Constraint_System cs = y.constraints();

  // The constraints of `x' (possibly with pending rows) are required.
  if (has_pending_generators()) {
    process_pending_generators();
  }
  else if (!constraints_are_up_to_date()) {
    update_constraints();
  }
  else {
    // The constraint system is already current and has no pending generators.
  }

  // The matrix for the new system of constraints is obtained
  // by leaving the old system of constraints in the upper left-hand side
  // and placing the constraints of `cs' in the lower right-hand side.
  // NOTE: here topologies agree, whereas dimensions may not agree.
  const dimension_type added_rows = cs.num_rows();

  // We already dealt with the cases of an empty or zero-dim `y' polyhedron;
  // also, `cs' contains the low-level constraints, at least.
  PPL_ASSERT(added_rows > 0 && added_columns > 0);

  con_sys.set_space_dimension(con_sys.space_dimension() + added_columns);

  if (can_have_something_pending()) {
    // Steal the constraints from `cs' and put them in `con_sys'
    // using the right displacement for coefficients.
    for (dimension_type i = 0; i < added_rows; ++i) {
      cs.sys.rows[i].shift_space_dimensions(Variable(dimension_type{0}), space_dim);
      con_sys.insert_pending(cs.sys.rows[i], Recycle_Input());
    }
    cs.clear();

    // If `*this' can support pending constraints, then, since we have
    // resized the system of constraints, we must also add to the generator
    // system those lines corresponding to the newly added dimensions,
    // because the non-pending parts of `con_sys' and `gen_sys' must still
    // be a DD pair in minimal form.
    gen_sys.add_universe_rows_and_space_dimensions(added_columns);
    // Prepending unconstrained lines adds zero saturation columns in sat_g.
    bool update_sat_g = !sat_c_is_up_to_date()
      && (sat_g.num_rows() <= sat_g.num_columns());
    if constexpr (std::numeric_limits<dimension_type>::digits
                  > std::numeric_limits<unsigned long>::digits) {
      const dimension_type bit_limit = C_Integer<unsigned long>::max;
      update_sat_g = update_sat_g
        && std::in_range<unsigned long>(added_columns)
        && (sat_g.num_columns() <= (bit_limit - added_columns));
    }
    if (update_sat_g) {
      sat_g.resize(sat_g.num_rows(), sat_g.num_columns() + added_columns);
      for (dimension_type i = sat_g.num_rows(); i-- > 0; ) {
        sat_g[i].shift_left(static_cast<unsigned long>(added_columns));
      }
    }
    else {
      if (!sat_c_is_up_to_date()) {
        sat_c.transpose_assign(sat_g);
        set_sat_c_up_to_date();
      }
      clear_sat_g_up_to_date();
      sat_c.resize(sat_c.num_rows() + added_columns, sat_c.num_columns());
      // The old saturation rows are copied at the end of the matrix.
      // The newly introduced lines saturate all the non-pending constraints,
      // thus their saturation rows are made of zeroes.
      using std::swap;
      for (dimension_type i = sat_c.num_rows() - added_columns;
        i-- > 0; ) {
        swap(sat_c[i], sat_c[i+added_columns]);
      }
    }
    // Since `added_rows > 0', we now have pending constraints.
    set_constraints_pending();
  }
  else {
    // Steal the constraints from `cs' and put them in `con_sys'
    // using the right displacement for coefficients.
    for (dimension_type i = 0; i < added_rows; ++i) {
      cs.sys.rows[i].shift_space_dimensions(Variable(dimension_type{0}), space_dim);
      con_sys.insert(cs.sys.rows[i], Recycle_Input());
    }
#if !BE_LAZY
    con_sys.sort_rows();
#endif
    clear_constraints_minimized();
    clear_generators_up_to_date();
    clear_sat_g_up_to_date();
    clear_sat_c_up_to_date();
  }
  // Update space dimension.
  space_dim += added_columns;

  // The system of constraints may be unsatisfiable,
  // thus we do not check for satisfiability.
  PPL_ASSERT_HEAVY(OK());
}

#if PPL_COEFFICIENT_BITS == 0
namespace {
/*! Eliminates one real coordinate using a selected equality pivot.
    Require a nonzero pivot coefficient and valid owned rows. Positive
    cancellation factors preserve each relation; tautologies are omitted.
    @satisfies PPL-SPEC-001683
*/
#if defined(__GNUC__)
__attribute__((always_inline))
#endif
inline void
project_constraint_equality(std::vector<PPL::Constraint>& rows,
                            const PPL::Variable v, size_t pivot) {
  using namespace PPL;
  const Linear_Expression equation(rows[pivot].expression());
  const Coefficient a = rows[pivot].coefficient(v);
  std::vector<Constraint> next;
  next.reserve(rows.size() - 1);
  for (size_t i = 0; i != rows.size(); ++i) {
    if (i == pivot) {
      continue;
    }
    const Constraint& c = rows[i];
    if (c.coefficient(v) == 0) {
      next.emplace_back();
      next.back().m_swap(rows[i]);
      continue;
    }
    Coefficient first, second;
    normalize2(a, c.coefficient(v), first, second);
    if (a < 0) {
      first = -first;
    }
    else {
      second = -second;
    }
    Linear_Expression e(c.expression());
    e.linear_combine(equation, first, second);
    Constraint reduced = c.is_equality() ? Constraint(e == 0)
                        : c.is_strict_inequality() ? Constraint(e > 0)
                        : Constraint(e >= 0);
    if (!reduced.is_tautological()) {
      next.emplace_back();
      next.back().m_swap(reduced);
    }
  }
  rows.swap(next);
}
} // namespace
#endif

/*! Projects directly from a small current constraint description.
    Rejection precedes row copying and coefficient algebra. Temporary rows
    own their data; only a completed result is swapped into the receiver.
    @satisfies PPL-SPEC-001679
*/
bool
PPL::Polyhedron::try_constraint_projection(const Variables_Set& vars) {
  // This path is called only for current H data with no pending generators.
  PPL_ASSERT(constraints_are_up_to_date() && !has_pending_generators());
  // Avoid speculative algebra on small inputs or large descriptions.
  if (space_dim < 5 || con_sys.num_rows() > 64) {
    return false;
  }
  bool only_one_sided = true;
  for (const dimension_type index : vars) {
    const Variable v(index);
    size_t positive = 0, negative = 0;
    bool equality = false;
    for (const Constraint& c : con_sys) {
      const int sign = sgn(c.coefficient(v));
      positive += sign > 0;
      negative += sign < 0;
      equality |= sign != 0 && c.is_equality();
    }
    if (equality || (positive != 0 && negative != 0)) {
      only_one_sided = false;
#if PPL_COEFFICIENT_BITS == 0
      if (!equality && positive * negative > 16) {
        return false;
      }
#else
      return false;
#endif
    }
  }
  Constraint_System projected;
  projected.set_space_dimension(space_dim - vars.size());
  const auto emit = [&](const Constraint& c) {
    Constraint reduced(c);
    reduced.remove_space_dimensions(vars);
    projected.insert(reduced, Recycle_Input());
  };
  if (only_one_sided) {
    for (const Constraint& c : con_sys) {
      bool retained = true;
      for (const dimension_type index : vars) {
        if (c.coefficient(Variable(index)) != 0) { retained = false; break; }
      }
      if (retained) { emit(c); }
    }
    Polyhedron result(topology(), projected, Recycle_Input());
    m_swap(result);
    PPL_ASSERT_HEAVY(OK());
    return true;
  }
  // Independent selected coordinates permit predictable pair counts.
  // Coupled rows use the separate bounded equality planner.
  if (vars.size() > 1) {
    for (const Constraint& c : con_sys) {
      bool found = false;
      for (const dimension_type index : vars) {
        if (c.coefficient(Variable(index)) != 0) {
          if (found) {
#if PPL_COEFFICIENT_BITS == 0
            return try_coupled_equality_projection(vars);
#else
            return false;
#endif
          }
          found = true;
        }
      }
    }
  }
#if PPL_COEFFICIENT_BITS == 0
  size_t predicted_rows = con_sys.num_rows();
  for (const dimension_type index : vars) {
    const Variable v(index);
    size_t positive = 0, negative = 0;
    bool equality = false;
    for (const Constraint& c : con_sys) {
      const int sign = sgn(c.coefficient(v));
      positive += sign > 0;
      negative += sign < 0;
      equality |= sign != 0 && c.is_equality();
    }
    if (equality) {
      --predicted_rows;
    }
    else {
      predicted_rows = predicted_rows - positive - negative + positive * negative;
      if (predicted_rows > 64) {
        return false;
      }
    }
  }
#endif
  std::vector<Constraint> rows;
  rows.reserve(con_sys.num_rows());
  for (const Constraint& c : con_sys) {
    rows.push_back(c);
  }

  for (const dimension_type index : vars) {
    const Variable v(index);
#if PPL_COEFFICIENT_BITS == 0
    size_t pivot = rows.size();
    for (size_t i = 0; i != rows.size(); ++i) {
      if (rows[i].is_equality() && rows[i].coefficient(v) != 0) {
        pivot = i;
        if (rows[i].coefficient(v) == 1 || rows[i].coefficient(v) == -1) {
          break;
        }
      }
    }
    if (pivot != rows.size()) {
      project_constraint_equality(rows, v, pivot);
      continue;
    }
#endif

    std::vector<size_t> positive, negative, zero;
    for (size_t i = 0; i != rows.size(); ++i) {
      const int sign = sgn(rows[i].coefficient(v));
      (sign > 0 ? positive : sign < 0 ? negative : zero).push_back(i);
    }
    std::vector<Constraint> next;
    if (positive.empty() || negative.empty()) {
      next.reserve(zero.size());
      for (const size_t i : zero) {
        next.emplace_back();
        next.back().m_swap(rows[i]);
      }
    }
    else {
#if PPL_COEFFICIENT_BITS == 0
      const size_t count = positive.size() * negative.size();
      PPL_ASSERT(count <= 16 && zero.size() + count <= 64);
      next.reserve(zero.size() + count);
      for (const size_t i : zero) {
        next.emplace_back();
        next.back().m_swap(rows[i]);
      }
      for (const size_t i : positive) {
        for (const size_t j : negative) {
          Coefficient first, second;
          const Coefficient negated_coefficient = -rows[j].coefficient(v);
          normalize2(negated_coefficient, rows[i].coefficient(v), first, second);
          Linear_Expression e(rows[i].expression());
          const Linear_Expression other(rows[j].expression());
          e.linear_combine(other, first, second);
          const bool strict = rows[i].is_strict_inequality()
                              || rows[j].is_strict_inequality();
          Constraint reduced = strict ? Constraint(e > 0) : Constraint(e >= 0);
          if (!reduced.is_tautological()) {
            next.emplace_back();
            next.back().m_swap(reduced);
          }
        }
      }
#else
      return false;
#endif
    }
    rows.swap(next);
  }
  for (const Constraint& c : rows) {
    emit(c);
  }
  Polyhedron result(topology(), projected, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
  return true;
}

/*! Projects small coupled systems with a structurally triangular equality
    plan and optional residual one-sided coordinates. Rejection uses only bounded stack metadata and sign/support queries;
    row copying and coefficient algebra start only after the plan is complete.
    @satisfies PPL-SPEC-001684
*/
bool
PPL::Polyhedron::try_coupled_equality_projection(const Variables_Set& vars) {
#if PPL_COEFFICIENT_BITS == 0
  if (vars.size() > 4) {
    return topology() == NECESSARILY_CLOSED
           && try_interval_projection(vars);
  }
  const size_t count = vars.size();
  dimension_type indices[4], order[4];
  unsigned masks[64];
  size_t position = 0, equations = 0;
  for (const dimension_type index : vars) {
    indices[position++] = index;
  }
  for (const Constraint& c : con_sys) {
    if (!c.is_equality()) {
      continue;
    }
    unsigned support = 0;
    for (size_t j = 0; j != count; ++j) {
      if (c.coefficient(Variable(indices[j])) != 0) {
        support |= 1U << j;
      }
    }
    masks[equations++] = support;
  }
  unsigned remaining = (1U << count) - 1;
  size_t pivots = 0;
  while (remaining != 0) {
    bool found = false;
    for (size_t i = 0; i != equations; ++i) {
      unsigned active = masks[i] & remaining;
      if (active != 0 && (active & (active - 1)) == 0) {
        size_t j = 0;
        while ((active & 1U) == 0) {
          active >>= 1;
          ++j;
        }
        order[pivots++] = indices[j];
        remaining &= ~(1U << j);
        found = true;
        break;
      }
    }
    if (!found) {
      for (size_t j = 0; j != count; ++j) {
        if ((remaining & (1U << j)) == 0) {
          continue;
        }
        bool positive = false, negative = false;
        for (const Constraint& c : con_sys) {
          const int sign = sgn(c.coefficient(Variable(indices[j])));
          if (sign != 0 && c.is_equality()) {
            return try_binary_equality_projection(vars);
          }
          positive |= sign > 0;
          negative |= sign < 0;
        }
        if (positive && negative) {
          return try_binary_pair_projection(vars);
        }
      }
      break;
    }
  }
  std::vector<Constraint> rows;
  rows.reserve(con_sys.num_rows());
  for (const Constraint& c : con_sys) {
    rows.push_back(c);
  }
  for (size_t step = 0; step != pivots; ++step) {
    const Variable v(order[step]);
    size_t pivot = rows.size();
    for (size_t i = 0; i != rows.size(); ++i) {
      if (!rows[i].is_equality() || rows[i].coefficient(v) == 0) {
        continue;
      }
      bool leaf = true;
      for (size_t j = step + 1; j != pivots; ++j) {
        if (rows[i].coefficient(Variable(order[j])) != 0) {
          leaf = false;
          break;
        }
      }
      for (size_t j = 0; leaf && j != count; ++j) {
        if ((remaining & (1U << j)) != 0
            && rows[i].coefficient(Variable(indices[j])) != 0) {
          leaf = false;
        }
      }
      if (leaf) {
        pivot = i;
        if (rows[i].coefficient(v) == 1 || rows[i].coefficient(v) == -1) {
          break;
        }
      }
    }
    PPL_ASSERT(pivot != rows.size());
    project_constraint_equality(rows, v, pivot);
  }
  Constraint_System projected;
  projected.set_space_dimension(space_dim - vars.size());
  for (Constraint& c : rows) {
    bool retained = true;
    for (size_t j = 0; j != count; ++j) {
      if ((remaining & (1U << j)) != 0
          && c.coefficient(Variable(indices[j])) != 0) {
        retained = false;
        break;
      }
    }
    if (!retained) {
      continue;
    }
    c.remove_space_dimensions(vars);
    projected.insert(c, Recycle_Input());
  }
  Polyhedron result(topology(), projected, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
  return true;
#else
  return false;
#endif
}


/*! Projects two selected coordinates using a full-rank equality pair.
    Preflight tests the exact two-by-two determinant before scratch copying.
    @satisfies PPL-SPEC-001685
*/
bool
PPL::Polyhedron::try_binary_equality_projection(const Variables_Set& vars) {
#if PPL_COEFFICIENT_BITS == 0
  if (vars.size() != 2) { return false; }
  auto it = vars.begin();
  const Variable x(*it++), y(*it);
  size_t position = 0, pivot = 0;
  bool have_pivot = false, independent = false;
  Coefficient a, b;
  for (const Constraint& c : con_sys) {
    if (c.is_equality()) {
      if (!have_pivot) {
        if (c.coefficient(x) != 0) {
          pivot = position;
          a = c.coefficient(x); b = c.coefficient(y);
          have_pivot = true;
        }
      }
      else {
        const Coefficient determinant = a*c.coefficient(y) - b*c.coefficient(x);
        if (determinant != 0) { independent = true; break; }
      }
    }
    ++position;
  }
  if (!independent) { return false; }
  std::vector<Constraint> rows;
  rows.reserve(con_sys.num_rows());
  for (const Constraint& c : con_sys) { rows.push_back(c); }
  project_constraint_equality(rows, x, pivot);
  pivot = rows.size();
  for (size_t i = 0; i != rows.size(); ++i) {
    if (rows[i].is_equality() && rows[i].coefficient(y) != 0) {
      pivot = i;
      if (rows[i].coefficient(y) == 1 || rows[i].coefficient(y) == -1) { break; }
    }
  }
  PPL_ASSERT(pivot != rows.size());
  project_constraint_equality(rows, y, pivot);
  Constraint_System projected;
  projected.set_space_dimension(space_dim - 2);
  for (Constraint& c : rows) {
    c.remove_space_dimensions(vars);
    projected.insert(c, Recycle_Input());
  }
  Polyhedron result(topology(), projected, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
  return true;
#else
  return false;
#endif
}


/*! Projects two coupled inequality coordinates with bounded pair generation.
    Reject excessive pair counts before copying rows; temporary GMP
    coefficients compute only the next-column signs.
    @satisfies PPL-SPEC-001686
*/
bool
PPL::Polyhedron::try_binary_pair_projection(const Variables_Set& vars) {
#if PPL_COEFFICIENT_BITS == 0
  if (vars.size() != 2) { return false; }
  auto it = vars.begin();
  const Variable x(*it++), y(*it);
  size_t positive = 0, negative = 0, zero = 0;
  size_t next_positive = 0, next_negative = 0, next_zero = 0;
  const auto count_next = [&](int sign) {
    next_positive += sign > 0;
    next_negative += sign < 0;
    next_zero += sign == 0;
  };
  for (const Constraint& c : con_sys) {
    if (c.is_equality()) { return false; }
    const int sign = sgn(c.coefficient(x));
    positive += sign > 0; negative += sign < 0; zero += sign == 0;
    if (sign == 0) { count_next(sgn(c.coefficient(y))); }
  }
  if (positive*negative > 16 || zero + positive*negative > 64) {
    return false;
  }
  if (positive != 0 && negative != 0) {
    const Constraint* above[16];
    const Constraint* below[16];
    size_t p = 0, q = 0;
    for (const Constraint& c : con_sys) {
      const int sign = sgn(c.coefficient(x));
      if (sign > 0) { above[p++] = &c; }
      else if (sign < 0) { below[q++] = &c; }
      else {
        // A constraint independent of x belongs to neither pairing list.
      }
    }
    for (size_t i = 0; i != p; ++i) {
      for (size_t j = 0; j != q; ++j) {
        const Coefficient projected_y = -below[j]->coefficient(x)*above[i]->coefficient(y)
                                     + above[i]->coefficient(x)*below[j]->coefficient(y);
        count_next(sgn(projected_y));
      }
    }
  }
  // Tautological pair rows may disappear, so these are conservative counts.
  if (next_positive*next_negative > 16
      || next_zero + next_positive*next_negative > 64) {
    return false;
  }
  std::vector<Constraint> rows;
  rows.reserve(con_sys.num_rows());
  for (const Constraint& c : con_sys) { rows.push_back(c); }
  for (const dimension_type index : vars) {
    const Variable v(index);
    std::vector<size_t> positive_rows, negative_rows, zero_rows;
    for (size_t i = 0; i != rows.size(); ++i) {
      const int sign = sgn(rows[i].coefficient(v));
      (sign > 0 ? positive_rows : sign < 0 ? negative_rows : zero_rows).push_back(i);
    }
    const size_t pairs = positive_rows.size()*negative_rows.size();
    PPL_ASSERT(pairs <= 16 && zero_rows.size() + pairs <= 64);
    std::vector<Constraint> next;
    next.reserve(zero_rows.size() + pairs);
    for (const size_t i : zero_rows) { next.emplace_back(); next.back().m_swap(rows[i]); }
    for (const size_t i : positive_rows) {
      for (const size_t j : negative_rows) {
        Coefficient first, second;
        const Coefficient minus = -rows[j].coefficient(v);
        normalize2(minus, rows[i].coefficient(v), first, second);
        Linear_Expression e(rows[i].expression());
        const Linear_Expression other(rows[j].expression());
        e.linear_combine(other, first, second);
        const bool strict = rows[i].is_strict_inequality()
                         || rows[j].is_strict_inequality();
        Constraint reduced = strict ? Constraint(e > 0) : Constraint(e >= 0);
        if (!reduced.is_tautological()) {
          next.emplace_back(); next.back().m_swap(reduced);
        }
      }
    }
    rows.swap(next);
  }
  Constraint_System projected;
  projected.set_space_dimension(space_dim - 2);
  for (Constraint& c : rows) {
    c.remove_space_dimensions(vars);
    projected.insert(c, Recycle_Input());
  }
  Polyhedron result(topology(), projected, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
  return true;
#else
  return false;
#endif
}


/*! Projects a moderately sized coupled weak-inequality GMP description
    onto one coordinate, reusing one continuous LP model for both bounds.
    @satisfies PPL-SPEC-001687
*/
bool
PPL::Polyhedron::try_interval_projection(const Variables_Set& vars) {
#if PPL_COEFFICIENT_BITS == 0
  if (space_dim < 10 || space_dim > 16 || vars.size() + 1 != space_dim
      || con_sys.num_rows() < 2*space_dim || con_sys.num_rows() > 64) {
    return false;
  }
  for (const Constraint& c : con_sys) {
    if (c.is_equality() || c.is_strict_inequality()) { return false; }
  }
  dimension_type retained = 0;
  while (vars.find(retained) != vars.end()) { ++retained; }
  MIP_Problem problem(space_dim, con_sys, Variable(retained), MINIMIZATION);
  problem.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
  const MIP_Problem_Status low = problem.solve();
  if (low == UNFEASIBLE_MIP_PROBLEM) {
    Polyhedron empty(topology(), 1, EMPTY);
    m_swap(empty);
    return true;
  }
  Constraint_System projected;
  projected.set_space_dimension(1);
  if (low == OPTIMIZED_MIP_PROBLEM) {
    Coefficient numerator, denominator;
    problem.optimal_value(numerator, denominator);
    projected.insert(denominator*Variable(0) >= numerator);
  }
  problem.set_optimization_mode(MAXIMIZATION);
  const MIP_Problem_Status high = problem.solve();
  PPL_ASSERT(high != UNFEASIBLE_MIP_PROBLEM);
  if (high == OPTIMIZED_MIP_PROBLEM) {
    Coefficient numerator, denominator;
    problem.optimal_value(numerator, denominator);
    projected.insert(denominator*Variable(0) <= numerator);
  }
  Polyhedron result(topology(), projected, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
  return true;
#else
  return false;
#endif
}

void
PPL::Polyhedron::remove_space_dimensions(const Variables_Set& vars) {
  // The removal of no dimensions from any polyhedron is a no-op.
  // Note that this case also captures the only legal removal of
  // dimensions from a polyhedron in a 0-dim space.
  if (vars.empty()) {
    PPL_ASSERT_HEAVY(OK());
    return;
  }

  // Dimension-compatibility check.
  const dimension_type min_space_dim = vars.space_dimension();
  if (space_dim < min_space_dim) {
    throw_dimension_incompatible("remove_space_dimensions(vs)", min_space_dim);
  }

  const dimension_type new_space_dim = space_dim - vars.size();

  // Try the bounded constraint path before converting an H description.
  // Otherwise obtain current generators, integrating pending rows.
  bool empty = marked_empty();
  if (!empty) {
    if (has_something_pending()) {
      if (has_pending_constraints() && try_constraint_projection(vars)) {
        return;
      }
      empty = !remove_pending_to_obtain_generators();
    }
    if (!empty && !generators_are_up_to_date()) {
      if (try_constraint_projection(vars)) {
        return;
      }
      empty = !update_generators();
    }
  }
  if (empty) {
    con_sys.clear();
    space_dim = new_space_dim;
    PPL_ASSERT_HEAVY(OK());
    return;
  }

  // When removing _all_ dimensions from a non-empty polyhedron,
  // we obtain the zero-dimensional universe polyhedron.
  if (new_space_dim == 0) {
    set_zero_dim_univ();
    return;
  }

  gen_sys.remove_space_dimensions(vars);

  // Constraints are not up-to-date and generators are not minimized.
  clear_constraints_up_to_date();
  clear_generators_minimized();

  // Update the space dimension.
  space_dim = new_space_dim;

  PPL_ASSERT_HEAVY(OK(true));
}

void
PPL::Polyhedron::remove_higher_space_dimensions(dimension_type new_dimension) {
  // Dimension-compatibility check.
  if (new_dimension > space_dim) {
    throw_dimension_incompatible("remove_higher_space_dimensions(nd)",
                                 new_dimension);
  }

  // The removal of no dimensions from any polyhedron is a no-op.
  // Note that this case also captures the only legal removal of
  // dimensions from a polyhedron in a 0-dim space.
  if (new_dimension == space_dim) {
    PPL_ASSERT_HEAVY(OK());
    return;
  }

  // We need updated generators; note that keeping pending generators
  // is useless because constraints will be dropped anyway.
  if (marked_empty()
      || (has_something_pending() && !remove_pending_to_obtain_generators())
      || (!generators_are_up_to_date() && !update_generators())) {
    // Removing dimensions from the empty polyhedron:
    // just updates the space dimension.
    space_dim = new_dimension;
    con_sys.clear();
    PPL_ASSERT_HEAVY(OK());
    return;
  }

  if (new_dimension == 0) {
    // Removing all dimensions from a non-empty polyhedron:
    // just return the zero-dimensional universe polyhedron.
    set_zero_dim_univ();
    return;
  }

  gen_sys.set_space_dimension(new_dimension);

  // Constraints are not up-to-date and generators are not minimized.
  clear_constraints_up_to_date();
  clear_generators_minimized();

  // Update the space dimension.
  space_dim = new_dimension;

  PPL_ASSERT_HEAVY(OK(true));
}

void
PPL::Polyhedron::expand_space_dimension(Variable var, dimension_type m) {
  // `var' should be one of the dimensions of the vector space.
  if (var.space_dimension() > space_dim) {
    throw_dimension_incompatible("expand_space_dimension(v, m)", "v", var);
  }

  // The space dimension of the resulting polyhedron should not
  // overflow the maximum allowed space dimension.
  (void) check_space_dimension_overflow(m, max_space_dimension() - space_dimension(),
                                        topology(),
                                        "expand_dimension(v, m)",
                                        "adding m new space dimensions exceeds "
                                        "the maximum allowed space dimension");

  // Nothing to do, if no dimensions must be added.
  if (m == 0) {
    return;
  }

  // Keep track of the dimension before adding the new ones.
  const dimension_type old_dim = space_dim;

  // Add the required new dimensions.
  add_space_dimensions_and_embed(m);

  const Constraint_System& cs = constraints();
  Constraint_System new_constraints(cs.topology());
  for (const Constraint& c : std::as_const(cs)) {

    Coefficient_traits::const_reference coeff = c.coefficient(var);

    // If `c' does not constrain `var', skip it.
    if (coeff == 0) {
      continue;
    }

    // A newly embedded coordinate has zero coefficient in the original row.
    if (m == 1) {
      Constraint new_c = c;
      new_c.swap_space_dimensions(var, Variable(old_dim));
      new_constraints.insert(new_c, Recycle_Input());
      continue;
    }

    Constraint c_template = c;
    c_template.expr.set_coefficient(var, Coefficient_zero());

    // Each relevant constraint results in `m' new constraints.
    for (dimension_type dst_d = old_dim; dst_d < (old_dim+m); ++dst_d) {
      Constraint new_c = c_template;
      new_c.expr.set_coefficient(Variable(dst_d), coeff);
      new_c.sign_normalize();
      PPL_ASSERT(new_c.OK());
      new_constraints.insert(new_c, Recycle_Input());
    }
  }
  add_recycled_constraints(new_constraints);
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::fold_space_dimensions(const Variables_Set& vars,
                                       Variable dest) {
  // `dest' should be one of the dimensions of the polyhedron.
  if (dest.space_dimension() > space_dim) {
    throw_dimension_incompatible("fold_space_dimensions(vs, v)", "v", dest);
  }

  // The folding of no dimensions is a no-op.
  if (vars.empty()) {
    return;
  }

  // All variables in `vars' should be dimensions of the polyhedron.
  if (vars.space_dimension() > space_dim) {
    throw_dimension_incompatible("fold_space_dimensions(vs, v)",
                                 "vs.space_dimension()",
                                 vars.space_dimension());
  }

  // Moreover, `dest.id()' should not occur in `vars'.
  if (vars.find(dest.id()) != vars.end()) {
    throw_invalid_argument("fold_space_dimensions(vs, v)",
                           "v should not occur in vs");
  }

  // All of the affine images we are going to compute are not invertible,
  // hence we will need to compute the generators of the polyhedron.
  // Since we keep taking copies, make sure that a single conversion
  // from constraints to generators is computed.
  (void) generators();
  // Having generators, we now know if the polyhedron is empty:
  // in that case, folding is equivalent to just removing space dimensions.
  if (!marked_empty()) {
    if (vars.size() == 1) {
      Polyhedron copy = *this;
      copy.affine_image(dest, Linear_Expression(Variable(*vars.begin())));
      poly_hull_assign(copy);
    }
    else {
      Generator_System image = gen_sys;
      // Each image overwrites only dest, leaving all source coordinates
      // intact, so the same original generator system can be reused.
      for (const dimension_type variable_id : std::as_const(vars)) {
        image.affine_image(dest, Linear_Expression(Variable(variable_id)),
                           Coefficient_one());
        add_generators(image);
      }
    }
  }
  remove_space_dimensions(vars);
  PPL_ASSERT_HEAVY(OK());
}
