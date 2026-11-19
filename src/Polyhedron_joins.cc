/* Constraint-based polyhedral envelope and weak join.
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
#include "MIP_Problem_defs.hh"
#include <optional>
#include <set>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! Orders normalized candidate rows without changing their values.
    @satisfies PPL-SPEC-001673
*/
struct Polyhedron_Join_Less {
  /*!
    \brief Retains the captured entry constraint rows and scans candidate
      directions for the specified polyhedral envelope/join algorithms.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-001672
    @satisfies PPL-SPEC-001673
  */
  bool operator()(const PPL::Constraint& x, const PPL::Constraint& y) const {
    return PPL::compare(x, y) < 0;
  }
};
/*!
  \brief Retains the captured entry constraint rows and scans candidate
    directions for the specified polyhedral envelope/join algorithms.
  @satisfies PPL-SPEC-001672
  @satisfies PPL-SPEC-001673
*/
using Polyhedron_Join_Rows = std::set<PPL::Constraint, Polyhedron_Join_Less>;

/*! Copies the entry inequalities, splitting equalities in both directions.
    Tautologies are omitted and compare-equivalent rows occur once.
    @satisfies PPL-SPEC-001673
*/
Polyhedron_Join_Rows
polyhedron_join_inequalities(const PPL::Constraint_System& cs) {
  Polyhedron_Join_Rows rows;
  for (const PPL::Constraint& c : cs) {
    // Constraint_System iterators already skip tautologies.
    if (c.is_equality()) {
      const PPL::Linear_Expression e(c.expression());
      rows.insert(e >= 0);
      rows.insert(e <= 0);
    }
    else {
      rows.insert(c);
    }
  }
  return rows;
}

/*! An owned finite lower bound and its generator-side attainment flag.
    Numerical fields and attainment are used only for a finite result;
    the LP backend determines original-set attainment through a face query.
    @satisfies PPL-SPEC-001674
*/
struct Polyhedron_Join_Bound {
  bool finite;
  PPL::Coefficient numerator;
  PPL::Coefficient denominator;
  bool attained;
};

/*! Borrows a polyhedron and owns any temporary closure LP.
    Queries preserve its represented value. The LP backend borrows an
    unchanged constraint description; the generator backend may normalize
    caches. Destruction releases only the owned LP, without querying the
    borrowed source.
    @satisfies PPL-SPEC-001674
*/
class Polyhedron_Join_Support {
  const PPL::Polyhedron& polyhedron;
  const PPL::Constraint_System& original;
  const bool generators;
  const bool strict_rows;
  bool empty_value;
  std::optional<PPL::MIP_Problem> lp;

public:
  /*! Selects the requested backend and checks original-set nonemptiness.
      Weakening strict rows supplies closure bounds only: original strict
      feasibility is checked separately.
      @satisfies PPL-SPEC-001674
  */
  Polyhedron_Join_Support(const PPL::Polyhedron& p, bool use_generators)
    : polyhedron(p), original(p.constraints()), generators(use_generators),
      strict_rows(!use_generators && original.has_strict_inequalities()) {
    if (generators) {
      empty_value = polyhedron.is_empty();
      return;
    }
    PPL::Constraint_System closed;
    closed.set_space_dimension(p.space_dimension());
    for (const PPL::Constraint& c : original) {
      if (c.is_strict_inequality()) {
        closed.insert(PPL::Linear_Expression(c.expression()) >= 0);
      }
      else {
        closed.insert(c);
      }
    }
    lp.emplace(p.space_dimension(), closed, PPL::Linear_Expression(),
               PPL::MINIMIZATION);
    empty_value = !lp->is_satisfiable();
    if (!empty_value && strict_rows) {
      empty_value = !PPL::is_mixed_integer_satisfiable(original,
                                                      PPL::Variables_Set());
    }
  }

  /*! Returns the original-set emptiness established during construction.
      @satisfies PPL-SPEC-001674
  */
  bool empty() const {
    return empty_value;
  }

  /*! Computes a finite infimum or reports downward unboundedness.
      Require a nonempty source and an in-dimension expression.
      @satisfies PPL-SPEC-001674
  */
  Polyhedron_Join_Bound minimum(const PPL::Linear_Expression& e) {
    PPL_ASSERT(!empty_value);
    Polyhedron_Join_Bound result{};
    if (generators) {
      result.finite = polyhedron.minimize(e, result.numerator,
                                          result.denominator, result.attained);
      return result;
    }
    lp->set_objective_function(e);
    const PPL::MIP_Problem_Status status = lp->solve();
    if (status == PPL::UNBOUNDED_MIP_PROBLEM) {
      return result;
    }
    // Changing the objective preserves feasibility of this continuous LP.
    PPL_ASSERT(status == PPL::OPTIMIZED_MIP_PROBLEM);
    result.finite = true;
    lp->optimal_value(result.numerator, result.denominator);
    return result;
  }

  /*! Tests attainment of a corresponding finite infimum in the original set.
      @satisfies PPL-SPEC-001674
  */
  bool attained(const PPL::Linear_Expression& e,
                const Polyhedron_Join_Bound& bound) const {
    PPL_ASSERT(bound.finite);
    if (generators) {
      return bound.attained;
    }
    if (!strict_rows) {
      return true;
    }
    PPL::Constraint_System face(original);
    face.insert(bound.denominator * e == bound.numerator);
    return PPL::is_mixed_integer_satisfiable(face, PPL::Variables_Set());
  }

  /*! Tests a non-strict or strict candidate inequality on a nonempty source.
      @satisfies PPL-SPEC-001674
  */
  bool includes(const PPL::Constraint& c) {
    if (generators) {
      return polyhedron.relation_with(c).implies(
        PPL::Poly_Con_Relation::is_included());
    }
    const PPL::Linear_Expression e(c.expression());
    const Polyhedron_Join_Bound bound = minimum(e);
    return bound.finite
      && (bound.numerator > 0
          || (bound.numerator == 0
              && (!c.is_strict_inequality() || !attained(e, bound))));
  }
};

/*! Extracts distinct normalized homogeneous directions from candidate rows.
    @satisfies PPL-SPEC-001676
*/
Polyhedron_Join_Rows
polyhedron_join_directions(const Polyhedron_Join_Rows& xs,
                           const Polyhedron_Join_Rows& ys) {
  Polyhedron_Join_Rows directions;
  for (const Polyhedron_Join_Rows* const rows : {&xs, &ys}) {
    for (const PPL::Constraint& c : *rows) {
      PPL::Linear_Expression e(c.expression());
      e.set_inhomogeneous_term(0);
      directions.insert(e >= 0);
    }
  }
  return directions;
}

/*! Orders finite rational bounds with positive denominators.
    Equal denominators and unequal numerator signs avoid unnecessary products.
    @satisfies PPL-SPEC-001678
*/
int
polyhedron_join_compare_bounds(const Polyhedron_Join_Bound& x,
                               const Polyhedron_Join_Bound& y) {
  PPL_ASSERT(x.finite && y.finite);
  if (x.denominator == y.denominator) {
    return (x.numerator > y.numerator) - (x.numerator < y.numerator);
  }
  const int x_sign = (x.numerator > 0) - (x.numerator < 0);
  const int y_sign = (y.numerator > 0) - (y.numerator < 0);
  if (x_sign != y_sign) {
    return x_sign - y_sign;
  }
  const PPL::Coefficient left = x.numerator * y.denominator;
  const PPL::Coefficient right = y.numerator * x.denominator;
  return (left > right) - (left < right);
}

} // namespace

/*! Chooses support evaluation without building a large generator system.
    At the LP dimension ceiling use generators so a strict feasibility query
    does not need an unavailable slack coordinate.
*/
bool
PPL::Polyhedron::use_generator_support_for_join(size_t candidates) const {
  return space_dim >= MIP_Problem::max_space_dimension()
    || (generators_are_up_to_date() && !has_pending_constraints()
        && gen_sys.num_rows() <= 64)
    || (space_dim <= 4 && candidates <= 8);
}

void
PPL::Polyhedron::envelope_assign(const Polyhedron& y) {
  if (topology() != y.topology()) {
    throw_topology_incompatible("envelope_assign(y)", "y", y);
  }
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("envelope_assign(y)", "y", y);
  }
  if (this == &y || y.marked_empty()) {
    return;
  }
  if (marked_empty()) {
    Polyhedron result(y);
    m_swap(result);
    return;
  }
  // Capture each description before its support queries can normalize it.
  const Polyhedron_Join_Rows xs = polyhedron_join_inequalities(constraints());
  Polyhedron_Join_Support a(*this, use_generator_support_for_join(xs.size()));
  if (a.empty()) {
    Polyhedron result(y);
    m_swap(result);
    return;
  }
  const Polyhedron_Join_Rows ys = polyhedron_join_inequalities(y.constraints());
  Polyhedron_Join_Support b(y, y.use_generator_support_for_join(ys.size()));
  if (b.empty()) {
    return;
  }
  Constraint_System kept;
  kept.set_space_dimension(space_dim);
  for (const Constraint& c : xs) {
    if (b.includes(c)) {
      kept.insert(c);
    }
  }
  for (const Constraint& c : ys) {
    if (a.includes(c)) {
      kept.insert(c);
    }
  }
  Polyhedron result(topology(), kept, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::weak_join_assign(const Polyhedron& y) {
  if (topology() != y.topology()) {
    throw_topology_incompatible("weak_join_assign(y)", "y", y);
  }
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("weak_join_assign(y)", "y", y);
  }
  if (this == &y || y.marked_empty()) {
    return;
  }
  if (marked_empty()) {
    Polyhedron result(y);
    m_swap(result);
    return;
  }
  const Polyhedron_Join_Rows xs = polyhedron_join_inequalities(constraints());
  Polyhedron_Join_Support a(*this, use_generator_support_for_join(xs.size()));
  if (a.empty()) {
    Polyhedron result(y);
    m_swap(result);
    return;
  }
  const Polyhedron_Join_Rows ys = polyhedron_join_inequalities(y.constraints());
  Polyhedron_Join_Support b(y, y.use_generator_support_for_join(ys.size()));
  if (b.empty()) {
    return;
  }
  Constraint_System bounds;
  bounds.set_space_dimension(space_dim);
  for (const Constraint& c : polyhedron_join_directions(xs, ys)) {
    const Linear_Expression e(c.expression());
    const Polyhedron_Join_Bound x_bound = a.minimum(e);
    const Polyhedron_Join_Bound y_bound = b.minimum(e);
    if (!x_bound.finite || !y_bound.finite) {
      continue;
    }
    const int comparison = polyhedron_join_compare_bounds(x_bound, y_bound);
    const Polyhedron_Join_Bound& bound
      = comparison <= 0 ? x_bound : y_bound;
    const bool included = (comparison <= 0 && a.attained(e, x_bound))
      || (comparison >= 0 && b.attained(e, y_bound));
    if (included) {
      bounds.insert(bound.denominator * e >= bound.numerator);
    }
    else {
      bounds.insert(bound.denominator * e > bound.numerator);
    }
  }
  Polyhedron result(topology(), bounds, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
}
