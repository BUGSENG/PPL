/* Polyhedron class implementation (non-inline public functions).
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
#include "C_Polyhedron_defs.hh"
#include "NNC_Polyhedron_defs.hh"
#include "Scalar_Products_defs.hh"
#include "Scalar_Products_inlines.hh"
#include "MIP_Problem_defs.hh"
#include "wrap_assign.hh"
#include "assertions.hh"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <utility>

#ifndef ENSURE_SORTEDNESS
#define ENSURE_SORTEDNESS 0
#endif

namespace PPL = Parma_Polyhedra_Library;

PPL_TLS constinit PPL::dimension_type*
PPL::Polyhedron::simplify_num_saturators_p = nullptr;

PPL_TLS constinit size_t PPL::Polyhedron::simplify_num_saturators_size = 0;

void
PPL::Polyhedron::initialize() {
  PPL_ASSERT(simplify_num_saturators_p == nullptr);
  PPL_ASSERT(simplify_num_saturators_size == 0);
  simplify_num_saturators_p = new dimension_type[simplify_num_saturators_size];
}

void
PPL::Polyhedron::finalize() {
  delete [] simplify_num_saturators_p;
  simplify_num_saturators_p = nullptr;
  simplify_num_saturators_size = 0;
}

PPL::dimension_type
PPL::Polyhedron::affine_dimension() const {
  // Count independent equalities in a minimized constraint description;
  // each removes one ambient degree of freedom, while an empty value returns zero.
  if (is_empty()) {
    return 0;
  }

  const Constraint_System& cs = minimized_constraints();
  dimension_type d = space_dim;
  for (const Constraint& current_constraint : std::as_const(cs)) {
    if (current_constraint.is_equality()) {
      --d;
    }
  }
  return d;
}

const PPL::Constraint_System&
PPL::Polyhedron::constraints() const & {
  if (marked_empty()) {
    // We want `con_sys' to only contain the unsatisfiable constraint
    // of the appropriate dimension.
    if (con_sys.has_no_rows()) {
      // The 0-dim unsatisfiable constraint is extended to
      // the appropriate dimension and then stored in `con_sys'.
      Constraint_System unsat_cs = Constraint_System::zero_dim_empty();
      (void) unsat_cs.adjust_topology_and_space_dimension(topology(), space_dim);
      swap(con_sys, unsat_cs);
    }
    else {
      // Checking that `con_sys' contains the right thing.
      PPL_ASSERT(con_sys.space_dimension() == space_dim);
      PPL_ASSERT(con_sys.num_rows() == 1);
      PPL_ASSERT(con_sys[0].is_inconsistent());
    }
    return con_sys;
  }

  if (space_dim == 0) {
    // Zero-dimensional universe.
    PPL_ASSERT(con_sys.num_rows() == 0 && con_sys.space_dimension() == 0);
    return con_sys;
  }

  // If the polyhedron has pending generators, we process them to obtain
  // the constraints. No processing is needed if the polyhedron has
  // pending constraints.
  if (has_pending_generators()) {
    process_pending_generators();
  }
  else if (!constraints_are_up_to_date()) {
    update_constraints();
  }
  else {
    // The constraint system is already current and has no pending generators.
  }

#if ENSURE_SORTEDNESS
  // We insist in returning a sorted system of constraints,
  // but sorting is useless if there are pending constraints.
  if (!has_pending_constraints())
    obtain_sorted_constraints();
#endif
  return con_sys;
}

const PPL::Constraint_System&
PPL::Polyhedron::minimized_constraints() const & {
  // `minimize()' or `strongly_minimize_constraints()'
  // will process any pending constraints or generators.
  if (is_necessarily_closed()) {
    (void) minimize();
  }
  else {
    (void) strongly_minimize_constraints();
  }
  return constraints();
}

const PPL::Generator_System&
PPL::Polyhedron::generators() const & {
  if (marked_empty()) {
    PPL_ASSERT(gen_sys.has_no_rows());
    // We want `gen_sys' to have the appropriate space dimension,
    // even though it is an empty generator system.
    if (gen_sys.space_dimension() != space_dim) {
      Generator_System gs;
      (void) gs.adjust_topology_and_space_dimension(topology(), space_dim);
      swap(gen_sys, gs);
    }
    return gen_sys;
  }

  if (space_dim == 0) {
    PPL_ASSERT(gen_sys.num_rows() == 0 && gen_sys.space_dimension() == 0);
    return Generator_System::zero_dim_univ();
  }

  // If the polyhedron has pending constraints, we process them to obtain
  // the generators (we may discover that the polyhedron is empty).
  // No processing is needed if the polyhedron has pending generators.
  if ((has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    // We have just discovered that `*this' is empty.
    PPL_ASSERT(gen_sys.has_no_rows());
    // We want `gen_sys' to have the appropriate space dimension,
    // even though it is an empty generator system.
    if (gen_sys.space_dimension() != space_dim) {
      Generator_System gs;
      (void) gs.adjust_topology_and_space_dimension(topology(), space_dim);
      swap(gen_sys, gs);
    }
    return gen_sys;
  }

#if ENSURE_SORTEDNESS
  // We insist in returning a sorted system of generators,
  // but sorting is useless if there are pending generators.
  if (!has_pending_generators())
    obtain_sorted_generators();
#else
  // In the case of an NNC polyhedron, if the generator system is fully
  // minimized (i.e., minimized and with no pending generator), then
  // return a sorted system of generators: this is needed so that the
  // const_iterator could correctly filter out the matched closure points.
  if (!is_necessarily_closed()
      && generators_are_minimized() && !has_pending_generators()) {
    obtain_sorted_generators();
  }
#endif
  return gen_sys;
}

const PPL::Generator_System&
PPL::Polyhedron::minimized_generators() const & {
  // `minimize()' or `strongly_minimize_generators()'
  // will process any pending constraints or generators.
  if (is_necessarily_closed()) {
    (void) minimize();
  }
  else {
    (void) strongly_minimize_generators();
  }
  // Note: calling generators() on a strongly minimized NNC generator
  // system will also ensure sortedness, which is required to correctly
  // filter away the matched closure points.
  return generators();
}

PPL::Poly_Con_Relation
PPL::Polyhedron::relation_with(const Constraint& c) const {
  // Dimension-compatibility check.
  if (space_dim < c.space_dimension()) {
    throw_dimension_incompatible("relation_with(c)", "c", c);
  }

  if (marked_empty()) {
    return Poly_Con_Relation::saturates()
      && Poly_Con_Relation::is_included()
      && Poly_Con_Relation::is_disjoint();
  }
  if (space_dim == 0) {
    if (c.is_inconsistent()) {
      if (c.is_strict_inequality() && (c.inhomogeneous_term() == 0)) {
        // The constraint 0 > 0 implicitly defines the hyperplane 0 = 0;
        // thus, the zero-dimensional point also saturates it.
        return Poly_Con_Relation::saturates()
          && Poly_Con_Relation::is_disjoint();
      }
      else {
        return Poly_Con_Relation::is_disjoint();
      }
    }
    else if (c.is_equality() || (c.inhomogeneous_term() == 0)) {
      return Poly_Con_Relation::saturates()
        && Poly_Con_Relation::is_included();
    }
    else {
      // The zero-dimensional point saturates
      // neither the positivity constraint 1 >= 0,
      // nor the strict positivity constraint 1 > 0.
      return Poly_Con_Relation::is_included();
    }
  }

  if ((has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    // The polyhedron is empty.
    return Poly_Con_Relation::saturates()
      && Poly_Con_Relation::is_included()
      && Poly_Con_Relation::is_disjoint();
  }
  return gen_sys.relation_with(c);
}

PPL::Poly_Gen_Relation
PPL::Polyhedron::relation_with(const Generator& g) const {
  // Dimension-compatibility check.
  if (space_dim < g.space_dimension()) {
    throw_dimension_incompatible("relation_with(g)", "g", g);
  }

  // The empty polyhedron cannot subsume a generator.
  if (is_empty()) {
    return Poly_Gen_Relation::nothing();
  }

  // A universe polyhedron in a zero-dimensional space subsumes
  // all the generators of a zero-dimensional space.
  if (space_dim == 0) {
    return Poly_Gen_Relation::subsumes();
  }

  if (has_pending_generators()) {
    process_pending_generators();
  }
  else if (!constraints_are_up_to_date()) {
    update_constraints();
  }
  else {
    // The constraint system is already current and has no pending generators.
  }
  return
    con_sys.satisfies_all_constraints(g)
    ? Poly_Gen_Relation::subsumes()
    : Poly_Gen_Relation::nothing();
}

PPL::Poly_Con_Relation
PPL::Polyhedron::relation_with(const Congruence& cg) const {
  const dimension_type cg_space_dim = cg.space_dimension();
  // Dimension-compatibility check.
  if (space_dim < cg_space_dim) {
    throw_dimension_incompatible("relation_with(cg)", "cg", cg);
  }

  if (cg.is_equality()) {
    const Constraint c(cg);
    return relation_with(c);
  }

  if (marked_empty()) {
    return Poly_Con_Relation::saturates()
      && Poly_Con_Relation::is_included()
      && Poly_Con_Relation::is_disjoint();
  }

  if (space_dim == 0) {
    if (cg.is_inconsistent()) {
      return Poly_Con_Relation::is_disjoint();
    }
    else {
      return Poly_Con_Relation::saturates()
        && Poly_Con_Relation::is_included();
    }
  }

  if ((has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    // The polyhedron is empty.
    return Poly_Con_Relation::saturates()
      && Poly_Con_Relation::is_included()
      && Poly_Con_Relation::is_disjoint();
  }
  // Keep the congruence expression unnormalized: an equality constraint may
  // divide its coefficients by a common factor, changing its value at a point.
  Linear_Expression expr(cg.expression());

  // The polyhedron is non-empty so that there exists a point.
  // For an arbitrary generator point, compute the numerator of the value of
  // the congruence expression, retaining the generator's divisor.
  const Coefficient& modulus = cg.modulus();
  PPL_DIRTY_TEMP_COEFFICIENT(sp_point);
  PPL_DIRTY_TEMP_COEFFICIENT(signed_remainder);
  for (const Generator& current_generator : std::as_const(gen_sys)) {
    if (current_generator.is_point()) {
      Scalar_Products::assign(sp_point, expr, current_generator.expr);
      const Coefficient& divisor = current_generator.divisor();
      if (divisor == 1) {
        signed_remainder = sp_point % modulus;
        sp_point -= signed_remainder;
      }
      else {
        PPL_DIRTY_TEMP_COEFFICIENT(scaled_modulus);
        scaled_modulus = modulus*divisor;
        signed_remainder = sp_point % scaled_modulus;
        sp_point -= signed_remainder;
        exact_div_assign(sp_point, sp_point, divisor);
      }
      expr -= sp_point;
      break;
    }
  }

  // Find two hyperplanes that satisfy the congruence and are near to
  // the generating point (so that the point lies on or between these
  // two hyperplanes).
  // Then classify the generators against these neighboring hyperplanes.
  // Attained boundary points intersect, while excluded closure points at
  // the boundary do not.

  if (signed_remainder == 0) {
    // The point is lying on the hyperplane.
    return relation_with(expr == 0);
  }
  // Orient the two neighboring congruence layers as expr == 0 and
  // expr == modulus, with the selected point strictly between them.
  if (signed_remainder < 0) {
    expr += modulus;
  }
  PPL_DIRTY_TEMP_COEFFICIENT(scaled_modulus);
  for (dimension_type i = gen_sys.num_rows(); i-- > 0; ) {
    const Generator& g = gen_sys[i];
    Scalar_Products::assign(sp_point, expr, g.expr);
    if (g.is_line_or_ray()) {
      if (sp_point != 0) {
        return Poly_Con_Relation::strictly_intersects();
      }
    }
    else {
      const bool is_point = g.is_point();
      if ((sp_point < 0) || (is_point && (sp_point == 0))) {
        return Poly_Con_Relation::strictly_intersects();
      }
      const Coefficient* upper = &modulus;
      const Coefficient& divisor = g.divisor();
      if (divisor != 1) {
        scaled_modulus = modulus*divisor;
        upper = &scaled_modulus;
      }
      if ((sp_point > *upper) || (is_point && (sp_point == *upper))) {
        return Poly_Con_Relation::strictly_intersects();
      }
    }
  }
  return Poly_Con_Relation::is_disjoint();
}

bool
PPL::Polyhedron::is_universe() const {
  if (marked_empty()) {
    return false;
  }

  if (space_dim == 0) {
    return true;
  }
  if (!has_pending_generators() && constraints_are_up_to_date()) {
    // Search for a constraint that is not a tautology.
    for (dimension_type i = con_sys.num_rows(); i-- > 0; ) {
      if (!con_sys[i].is_tautological()) {
        return false;
      }
    }
    // All the constraints are tautologies.
    return true;
  }

  PPL_ASSERT(!has_pending_constraints() && generators_are_up_to_date());

  // Try a fast-fail test.
  dimension_type num_lines = 0;
  dimension_type num_rays = 0;
  const dimension_type first_pending = gen_sys.first_pending_row();
  for (dimension_type i = first_pending; i-- > 0; ) {
    switch (gen_sys[i].type()) {
    case Generator::RAY:
      ++num_rays;
      break;
    case Generator::LINE:
      ++num_lines;
      break;
    default:
      break;
    }
  }

  if (has_pending_generators()) {
    // The non-pending part of `gen_sys' was minimized:
    // a success-first test is possible in this case.
    PPL_ASSERT(generators_are_minimized());
    if (num_lines == space_dim) {
      PPL_ASSERT(num_rays == 0);
      return true;
    }
    PPL_ASSERT(num_lines < space_dim);
    // Now scan the pending generators.
    dimension_type num_pending_lines = 0;
    dimension_type num_pending_rays = 0;
    const dimension_type gs_num_rows = gen_sys.num_rows();
    for (dimension_type i = first_pending; i < gs_num_rows; ++i) {
      switch (gen_sys[i].type()) {
      case Generator::RAY:
        ++num_pending_rays;
        break;
      case Generator::LINE:
        ++num_pending_lines;
        break;
      default:
        break;
      }
    }
    // If no pending rays and lines were found,
    // then it is not the universe polyhedron.
    if ((num_pending_rays == 0) && (num_pending_lines == 0)) {
      return false;
    }
    // Factor away the lines already seen (to be on the safe side,
    // we assume they are all linearly independent).
    if ((num_lines + num_pending_lines) < space_dim) {
      const dimension_type num_dims_missing
        = space_dim - (num_lines + num_pending_lines);
      // In order to span an n dimensional space (where n = num_dims_missing),
      // at least n+1 rays are needed.
      if ((num_rays + num_pending_rays) <= num_dims_missing) {
        return false;
      }
    }
  }
  else {
    // There is nothing pending.
    if (generators_are_minimized()) {
      // The exact test is possible.
      PPL_ASSERT(num_rays == 0 || num_lines < space_dim);
      return num_lines == space_dim;
    }
    else {
      // Only the fast-fail test can be computed: in order to span
      // an n dimensional space (where n = space_dim - num_lines),
      // at least n+1 rays are needed.
      if ((num_lines < space_dim) && ((num_lines + num_rays) <= space_dim)) {
        return false;
      }
    }
  }

  // We need the polyhedron in minimal form.
  if (has_pending_generators()) {
    process_pending_generators();
  }
  else if (!constraints_are_minimized()) {
    (void) minimize();
  }
  else {
    // The constraints are already minimized and no generators are pending.
  }
  if (is_necessarily_closed()) {
    return (con_sys.num_rows() == 1)
      && con_sys[0].is_inequality()
      && con_sys[0].is_tautological();
  }
  else {
    // NNC polyhedron.
    if ((con_sys.num_rows() != 2)
        || con_sys[0].is_equality()
        || con_sys[1].is_equality()) {
      return false;
    }
    else {
      // If the system of constraints contains two rows that
      // are not equalities, we are sure that they are
      // epsilon constraints: in this case we know that
      // the polyhedron is universe.
#ifndef NDEBUG
      obtain_sorted_constraints();
      const Constraint& eps_leq_one = con_sys[0];
      const Constraint& eps_geq_zero = con_sys[1];
      PPL_ASSERT(eps_leq_one.inhomogeneous_term() > 0
                 && eps_leq_one.epsilon_coefficient() < 0
                 && eps_geq_zero.inhomogeneous_term() == 0
                 && eps_geq_zero.epsilon_coefficient() > 0);
      PPL_ASSERT(eps_leq_one.expression().all_homogeneous_terms_are_zero());
      PPL_ASSERT(eps_geq_zero.expression().all_homogeneous_terms_are_zero());
#endif
      return true;
    }
  }
}

bool
PPL::Polyhedron::is_bounded() const {
  // A zero-dimensional or empty polyhedron is bounded.
  if ((space_dim == 0)
      || marked_empty()
      || (has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    return true;
  }

  // If the system of generators contains any line or a ray,
  // then the polyhedron is unbounded.
  for (dimension_type i = gen_sys.num_rows(); i-- > 0; ) {
    if (gen_sys[i].is_line_or_ray()) {
      return false;
    }
  }

  // The system of generators is composed only by
  // points and closure points: the polyhedron is bounded.
  return true;
}

bool
PPL::Polyhedron::is_topologically_closed() const {
  // Necessarily closed polyhedra are trivially closed.
  if (is_necessarily_closed()) {
    return true;
  }
  // Any empty or zero-dimensional polyhedron is closed.
  if (marked_empty()
      || (space_dim == 0)
      || (has_something_pending() && !process_pending())) {
    return true;
  }

  // At this point there are no pending constraints or generators.
  PPL_ASSERT(!has_something_pending());

  if (generators_are_minimized()) {
    // A polyhedron is closed if and only if all of its (non-redundant)
    // closure points are matched by a corresponding point.
    const dimension_type n_rows = gen_sys.num_rows();
    const dimension_type n_lines = gen_sys.num_lines();
    for (dimension_type i = n_rows; i-- > n_lines; ) {
      const Generator& gen_sys_i = gen_sys[i];
      if (gen_sys_i.is_closure_point()) {
        bool gen_sys_i_has_no_matching_point = true;
        for (dimension_type j = n_rows; j-- > n_lines; ) {
          const Generator& gen_sys_j = gen_sys[j];
          if ((i != j)
              && gen_sys_j.is_point()
              && gen_sys_i.is_matching_closure_point(gen_sys_j)) {
            gen_sys_i_has_no_matching_point = false;
            break;
          }
        }
        if (gen_sys_i_has_no_matching_point) {
          return false;
        }
      }
    }
    // All closure points are matched.
    return true;
  }

  // A polyhedron is closed if, after strong minimization
  // of its constraint system, it has no strict inequalities.
  (void) strongly_minimize_constraints();
  return marked_empty() || !con_sys.has_strict_inequalities();
}

namespace {

/*!
  \brief Classifies exact point-coordinate integrality using the specified
    divisor test, with an optional preserved cache.
  @satisfies PPL-SPEC-001651
*/
enum class Generator_Integer_Test { inconclusive, absent, present };

// Decide the lattice intersection of a rational anchor plus one integer
// direction. If sum(s_i*r_i)=gcd(r), let A=sum(s_i*a_i), p=a/d and v=r/gcd(r).
// The primitive direction v has an integral Bezout combination equal to one,
// so an integral point exists exactly when every a_i-v_i*A is divisible by d.
// Adding an integral multiple of v can make the ray parameter nonnegative.
/*!
  \brief Classifies exact point-coordinate integrality using the specified
    divisor test, with an optional preserved cache.
  \param anchor Point anchoring the one-direction integer-point search.
  \param direction Line or ray direction of the integer-point search.
  \param dimension Ambient dimension of the geometric search.
  \return Value of the specified query or construction.
  @satisfies PPL-SPEC-001651
*/
Generator_Integer_Test
single_direction_integer_test(const PPL::Generator& anchor,
                              const PPL::Generator& direction,
                              PPL::dimension_type dimension) {
  using namespace Parma_Polyhedra_Library;
  // Exact scratch arithmetic also covers bounded coefficient builds.
  PPL_DIRTY_TEMP(mpz_class, divisor);
  PPL_DIRTY_TEMP(mpz_class, gcd);
  PPL_DIRTY_TEMP(mpz_class, value);
  PPL_DIRTY_TEMP(mpz_class, next_gcd);
  PPL_DIRTY_TEMP(mpz_class, next_value);
  PPL_DIRTY_TEMP(mpz_class, s);
  PPL_DIRTY_TEMP(mpz_class, t);
  PPL_DIRTY_TEMP(mpz_class, direction_value);
  PPL_DIRTY_TEMP(mpz_class, anchor_value);
  gcd = 0;
  value = 0;
  for (dimension_type j = 0; j < dimension; ++j) {
    assign_r(direction_value, direction.coefficient(Variable(j)),
             ROUND_NOT_NEEDED);
    if (direction_value == 0) {
      continue;
    }
    assign_r(anchor_value, anchor.coefficient(Variable(j)), ROUND_NOT_NEEDED);
    mpz_gcdext(next_gcd.get_mpz_t(), s.get_mpz_t(), t.get_mpz_t(),
               gcd.get_mpz_t(), direction_value.get_mpz_t());
    mpz_mul(next_value.get_mpz_t(), s.get_mpz_t(), value.get_mpz_t());
    mpz_addmul(next_value.get_mpz_t(), t.get_mpz_t(), anchor_value.get_mpz_t());
    mpz_swap(gcd.get_mpz_t(), next_gcd.get_mpz_t());
    mpz_swap(value.get_mpz_t(), next_value.get_mpz_t());
    if (gcd == 1) {
      break;
    }
  }
  if (gcd == 0) {
    return Generator_Integer_Test::inconclusive;
  }
  assign_r(divisor, anchor.divisor(), ROUND_NOT_NEEDED);
  for (dimension_type j = 0; j < dimension; ++j) {
    assign_r(direction_value, direction.coefficient(Variable(j)),
             ROUND_NOT_NEEDED);
    mpz_divexact(direction_value.get_mpz_t(), direction_value.get_mpz_t(),
                 gcd.get_mpz_t());
    assign_r(anchor_value, anchor.coefficient(Variable(j)), ROUND_NOT_NEEDED);
    mpz_submul(anchor_value.get_mpz_t(), direction_value.get_mpz_t(),
               value.get_mpz_t());
    if (!mpz_divisible_p(anchor_value.get_mpz_t(), divisor.get_mpz_t())) {
      return Generator_Integer_Test::absent;
    }
  }
  return Generator_Integer_Test::present;
}

// The complete raw range includes unmatched closure points. Restrict this
// certificate to one rational anchor location, so closure faces and convex
// combinations of different anchors retain the complete MIP fallback.
// Keep certificate scratch state out of the immediate point query.
/*!
  \brief Classifies exact point-coordinate integrality using the specified
    divisor test, with an optional preserved cache.
  \tparam Iterator Admitted Iterator type used by the selected operation.
  \param begin First generator iterator in the admitted range.
  \param end One-past-last generator iterator.
  \param dimension Ambient dimension of the geometric search.
  \return Value of the specified query or construction.
  @satisfies PPL-SPEC-001651
*/
template <typename Iterator>
#if defined(__GNUC__)
__attribute__((noinline))
#endif
Generator_Integer_Test
cached_generator_integer_test(Iterator begin, Iterator end,
                              PPL::dimension_type dimension) {
  using namespace Parma_Polyhedra_Library;
  const Generator* anchor = nullptr;
  const Generator* direction = nullptr;
  dimension_type directions = 0;
  for (Iterator i = begin; i != end; ++i) {
    const Generator& g = *i;
    if (g.is_line_or_ray()) {
      direction = &g;
      ++directions;
    }
    else if (anchor == nullptr && g.is_point()) {
      anchor = &g;
    }
    else {
      // Keep the first point as anchor; compare the remaining locations below.
    }
  }
  if (anchor == nullptr || directions == 0) {
    return Generator_Integer_Test::inconclusive;
  }
  for (Iterator i = begin; i != end; ++i) {
    const Generator& g = *i;
    if (g.is_line_or_ray()) {
      continue;
    }
    if (g.divisor() != anchor->divisor()) {
      return Generator_Integer_Test::inconclusive;
    }
    for (dimension_type j = 0; j < dimension; ++j) {
      if (g.coefficient(Variable(j)) != anchor->coefficient(Variable(j))) {
        return Generator_Integer_Test::inconclusive;
      }
    }
  }
  std::vector<bool> flexible;
  bool only_axis_directions = true;
  for (Iterator i = begin; i != end; ++i) {
    const Generator& g = *i;
    if (!g.is_line_or_ray()) {
      continue;
    }
    dimension_type axis = not_a_dimension();
    bool multiple = false;
    for (dimension_type j = 0; j < dimension; ++j) {
      if (g.coefficient(Variable(j)) != 0) {
        if (axis != not_a_dimension()) {
          multiple = true;
          break;
        }
        axis = j;
      }
    }
    if (!multiple && axis != not_a_dimension()) {
      if (flexible.empty()) {
        flexible.assign(dimension, false);
      }
      flexible[axis] = true;
    }
    else {
      only_axis_directions = false;
    }
  }
  // Signed axis rays round their coordinates independently; lines
  // permit either sign. All coordinates without a direction are fixed.
  if (only_axis_directions) {
    PPL_DIRTY_TEMP_COEFFICIENT(remainder);
    for (dimension_type j = 0; j < dimension; ++j) {
      if (!flexible[j]) {
        rem_assign_r(remainder, anchor->coefficient(Variable(j)),
                     anchor->divisor(), ROUND_NOT_NEEDED);
        if (remainder != 0) {
          return Generator_Integer_Test::absent;
        }
      }
    }
    return Generator_Integer_Test::present;
  }
  if (directions == 1) {
    return single_direction_integer_test(*anchor, *direction, dimension);
  }
  return Generator_Integer_Test::inconclusive;
}

} // namespace

bool
PPL::Polyhedron::contains_integer_point() const {
  // Any empty polyhedron does not contain integer points.
  if (marked_empty()) {
    return false;
  }
  // A zero-dimensional, universe polyhedron has, by convention, an
  // integer point.
  if (space_dim == 0) {
    return true;
  }

  // Pending constraints can invalidate cached generators, including an
  // integer point; resolve them before using the generator shortcut below.
  if (has_pending_constraints() && !process_pending()) {
    // Empty again.
    return false;
  }

  // An integral point generator is an immediate witness.  A ray or line
  // alone is insufficient: its rational affine offset can miss the integer
  // lattice. Cached single-anchor axis cones and one-direction affine
  // sets admit exact certificates; other cases use the MIP fallback.
  PPL_ASSERT(!has_pending_constraints());
  if (generators_are_up_to_date()) {
    for (dimension_type i = gen_sys.num_rows(); i-- > 0; ) {
      if (gen_sys[i].is_point() && (gen_sys[i].divisor() == 1)) {
        return true;
      }
    }
    // Avoid conversion to constraints when the cached generating family
    // already gives an exact lattice certificate. A current constraint
    // description retains its existing inexpensive MIP setup path.
    if (!constraints_are_up_to_date() || has_pending_generators()) {
      const Generator_Integer_Test result = cached_generator_integer_test(
        gen_sys.sys.begin(), gen_sys.sys.end(), space_dim);
      if (result != Generator_Integer_Test::inconclusive) {
        return result == Generator_Integer_Test::present;
      }
    }
  }
  const Constraint_System& cs = constraints();
  // MIP accepts equalities and non-strict inequalities. Convert strict
  // integer constraints to non-strict ones and use the homogeneous GCD
  // to tighten inequalities or reject incompatible equalities.
  MIP_Problem mip(space_dim);
  mip.add_to_integer_space_dimensions(Variables_Set(Variable(dimension_type{0}),
                                                    Variable(space_dim-1)));
  PPL_DIRTY_TEMP_COEFFICIENT(homogeneous_gcd);
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
  PPL_DIRTY_TEMP(mpq_class, rational_inhomogeneous);
  PPL_DIRTY_TEMP_COEFFICIENT(tightened_inhomogeneous);
  for (const Constraint& c : std::as_const(cs)) {
    const Constraint::Type c_type = c.type();
    const Coefficient& inhomogeneous = c.inhomogeneous_term();
    if (c_type == Constraint::STRICT_INEQUALITY) {
      // The expression view omits the NNC epsilon coordinate.
      // Compute the GCD of the coefficients of c
      // (disregarding the inhomogeneous term and the epsilon dimension).
      homogeneous_gcd = c.expression().gcd(dimension_type{1}, space_dim + 1);
      if (homogeneous_gcd == 0) {
        // NOTE: since tautological constraints are already filtered away
        // by iterators, here we must have an inconsistent constraint.
        PPL_ASSERT(c.is_inconsistent());
        return false;
      }
      Linear_Expression le(c.expression());
      if (homogeneous_gcd != 1) {
        le /= homogeneous_gcd;
      }
      // Division truncates the constant towards zero. For integral L,
      // L + b/g > 0 needs L + ceil(b/g) - 1 >= 0: decrement the truncated
      // constant when b/g is integral or b is negative.
      gcd_assign(gcd, homogeneous_gcd, inhomogeneous);
      if ((gcd == homogeneous_gcd) || (inhomogeneous < 0)) {
        le -= 1;
      }
      mip.add_constraint(le >= 0);
    }
    else {
      // Equality or non-strict inequality.
      // If possible, avoid useless gcd computations.
      if (inhomogeneous == 0) {
        // The inhomogeneous term cannot be tightened.
        mip.add_constraint(c);
      }
      else {
        // Compute the GCD of the coefficients of c
        // (disregarding the inhomogeneous term)
        // to see whether or not the inhomogeneous term can be tightened.
        homogeneous_gcd = c.expression().gcd(dimension_type{1}, space_dim + 1);
        if (homogeneous_gcd == 0) {
          // NOTE: since tautological constraints are already filtered away
          // by iterators, here we must have an inconsistent constraint.
          PPL_ASSERT(c.is_inconsistent());
          return false;
        }
        else if (homogeneous_gcd == 1) {
          // The normalized inhomogeneous term is integer:
          // add the constraint as-is.
          mip.add_constraint(c);
        }
        else {
          PPL_ASSERT(homogeneous_gcd > 1);
          // Here the normalized inhomogeneous term is rational:
          // the constraint has to be tightened.
#ifndef NDEBUG
          // Normalization makes the constant coprime to the homogeneous
          // GCD.  Check that stronger invariant, rather than just
          // nondivisibility: the rational below relies on canonical form.
          gcd_assign(gcd, homogeneous_gcd, inhomogeneous);
          PPL_ASSERT(gcd == 1);
#endif
          if (c.type() == Constraint::EQUALITY) {
            return false;
          }
          // Extract the homogeneous part of the constraint.
          Linear_Expression le(c.expression());
          le -= inhomogeneous;
          // Tighten the inhomogeneous term.
          (void) assign_r(rational_inhomogeneous.get_num(),
                   inhomogeneous, ROUND_NOT_NEEDED);
          (void) assign_r(rational_inhomogeneous.get_den(),
                   homogeneous_gcd, ROUND_NOT_NEEDED);
          // Note: canonicalization is not needed (as gcd == 1).
          PPL_ASSERT(is_canonical(rational_inhomogeneous));
          (void) assign_r(tightened_inhomogeneous,
                   rational_inhomogeneous, ROUND_DOWN);
          tightened_inhomogeneous *= homogeneous_gcd;
          le += tightened_inhomogeneous;
          mip.add_constraint(le >= 0);
        }
      }
    }
  }
  return mip.is_satisfiable();
}

bool
PPL::Polyhedron::constrains(const Variable var) const {
  // `var' should be one of the dimensions of the polyhedron.
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dim < var_space_dim) {
    throw_dimension_incompatible("constrains(v)", "v", var);
  }

  // An empty polyhedron constrains all variables.
  if (marked_empty()) {
    return true;
  }

  if (generators_are_up_to_date() && !has_pending_constraints()) {
    // Since generators are up-to-date and there are no pending
    // constraints, the generator system (since it is well formed)
    // contains a point.  Hence the polyhedron is not empty.
    if (constraints_are_up_to_date() && !has_pending_generators()) {
      // Here a variable is constrained if and only if it is
      // syntactically constrained.
      goto syntactic_check;
    }
    if (generators_are_minimized()) {
      // Try a quick, incomplete check for the universe polyhedron:
      // a universe polyhedron constrains no variable.
      // Count the number of non-pending
      // (hence, linearly independent) lines.
      dimension_type num_lines = 0;
      const dimension_type first_pending = gen_sys.first_pending_row();
      for (dimension_type i = first_pending; i-- > 0; ) {
        if (gen_sys[i].is_line()) {
          ++num_lines;
        }
      }

      if (num_lines == space_dim) {
        return false;
      }
    }

    // We are still here: at least we know that, since generators are
    // up-to-date and there are no pending constraints, then the
    // generator system (since it is well formed) contains a point.
    // Hence the polyhedron is not empty.
    if (has_pending_generators()) {
      process_pending_generators();
    }
    else if (!constraints_are_up_to_date()) {
      update_constraints();
    }
    else {
      // The constraint system is already current and has no pending generators.
    }
    goto syntactic_check;
  }

  // We must minimize to detect emptiness and obtain constraints.
  if (!minimize()) {
    return true;
  }

 syntactic_check:
  for (dimension_type i = con_sys.num_rows(); i-- > 0; ) {
    if (con_sys[i].coefficient(var) != 0) {
      return true;
    }
  }
  return false;
}

bool
PPL::Polyhedron::OK(bool check_not_empty) const {
  bool constraints_and_duality_checked = false;
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

  // Check whether the topologies of `con_sys' and `gen_sys' agree.
  if (con_sys.topology() != gen_sys.topology()) {
#ifndef NDEBUG
    cerr << "Constraints and generators have different topologies!"
         << endl;
#endif
    goto bomb;
  }

  // Check whether the status information is legal.
  if (!status.OK()) {
    goto bomb;
  }

  if (status.test_zero_dim_univ() != (space_dim == 0 && !marked_empty())) {
    goto bomb;
  }

  if (marked_empty()) {
    if (check_not_empty) {
      // The caller does not want the polyhedron to be empty.
#ifndef NDEBUG
      cerr << "Empty polyhedron!" << endl;
#endif
      goto bomb;
    }

    // An empty polyhedron is allowed if the system of constraints
    // either has no rows or only contains an unsatisfiable constraint
    // and if it has no pending constraints or generators.
    if (has_something_pending()) {
#ifndef NDEBUG
      cerr << "The polyhedron is empty, "
           << "but it has something pending" << endl;
#endif
      goto bomb;
    }
    if (con_sys.has_no_rows()) {
      return true;
    }
    else {
      if (con_sys.space_dimension() != space_dim) {
#ifndef NDEBUG
        cerr << "The polyhedron is in a space of dimension "
             << space_dim
             << " while the system of constraints is in a space of dimension "
             << con_sys.space_dimension()
             << endl;
#endif
        goto bomb;
      }
      if (con_sys.num_rows() != 1) {
#ifndef NDEBUG
        cerr << "The system of constraints for an empty polyhedron "
             << "has more then one row"
             << endl;
#endif
        goto bomb;
      }
      if (!con_sys[0].is_inconsistent()) {
#ifndef NDEBUG
        cerr << "Empty polyhedron with a satisfiable system of constraints"
             << endl;
#endif
        goto bomb;
      }
      // Here we have only one, inconsistent constraint.
      return true;
    }
  }

  // A zero-dimensional, non-empty polyhedron is legal only if the
  // system of constraint `con_sys' and the system of generators
  // `gen_sys' have no rows.
  if (space_dim == 0) {
    if (has_something_pending()) {
#ifndef NDEBUG
      cerr << "Zero-dimensional polyhedron with something pending"
           << endl;
#endif
      goto bomb;
    }
    if (!con_sys.has_no_rows() || !gen_sys.has_no_rows()) {
#ifndef NDEBUG
      cerr << "Zero-dimensional polyhedron with a non-empty"
           << endl
           << "system of constraints or generators."
           << endl;
#endif
      goto bomb;
    }
    return true;
  }

  // A polyhedron is defined by a system of constraints
  // or a system of generators: at least one of them must be up to date.
  if (!constraints_are_up_to_date() && !generators_are_up_to_date()) {
#ifndef NDEBUG
    cerr << "Polyhedron not empty, not zero-dimensional"
         << endl
         << "and with neither constraints nor generators up-to-date!"
         << endl;
#endif
    goto bomb;
  }

  // Here we check if the size of the matrices is consistent.
  // Let us suppose that all the matrices are up-to-date; this means:
  // `con_sys' : number of constraints x poly_num_columns
  // `gen_sys' : number of generators  x poly_num_columns
  // `sat_c'   : number of generators  x number of constraints
  // `sat_g'   : number of constraints x number of generators.
  if (constraints_are_up_to_date()) {
    const dimension_type base_rows = con_sys.first_pending_row();
    if (base_rows == 0 || base_rows > con_sys.num_rows()
        || (has_pending_constraints() != (base_rows != con_sys.num_rows()))) {
      goto bomb;
    }
    if (con_sys.space_dimension() != space_dim) {
#ifndef NDEBUG
      cerr << "Incompatible size! (con_sys and space_dim)"
           << endl;
#endif
      goto bomb;
    }
    if (sat_c_is_up_to_date()) {
      if (con_sys.first_pending_row() != sat_c.num_columns()) {
#ifndef NDEBUG
        cerr << "Incompatible size! (con_sys and sat_c)"
             << endl;
#endif
        goto bomb;
      }
    }
    if (sat_g_is_up_to_date()) {
      if (con_sys.first_pending_row() != sat_g.num_rows()) {
#ifndef NDEBUG
        cerr << "Incompatible size! (con_sys and sat_g)"
             << endl;
#endif
        goto bomb;
      }
    }
    if (generators_are_up_to_date()) {
      if (con_sys.space_dimension() != gen_sys.space_dimension()) {
#ifndef NDEBUG
        cerr << "Incompatible size! (con_sys and gen_sys)"
             << endl;
#endif
        goto bomb;
      }
    }
    // Check the processed base, since the dual conversions below exclude
    // pending constraints. It must contain the homogenizing bounds, or rows
    // from which those bounds can be recovered.
    bool has_inhomogeneous = false;
    bool has_positive_epsilon = is_necessarily_closed();
    for (dimension_type i = 0; i < base_rows; ++i) {
      has_inhomogeneous = has_inhomogeneous
        || con_sys[i].inhomogeneous_term() != 0;
      has_positive_epsilon = has_positive_epsilon
        || con_sys[i].epsilon_coefficient() > 0;
      if (has_inhomogeneous && has_positive_epsilon) {
        break;
      }
    }
    if (!has_inhomogeneous || !has_positive_epsilon) {
      goto bomb;
    }
  }

  if (generators_are_up_to_date()) {
    const dimension_type base_generators = gen_sys.first_pending_row();
    if (base_generators == 0 || base_generators > gen_sys.num_rows()
        || (has_pending_generators()
            != (base_generators != gen_sys.num_rows()))) {
      goto bomb;
    }
    if (gen_sys.space_dimension() != space_dim) {
#ifndef NDEBUG
      cerr << "Incompatible size! (gen_sys and space_dim)"
           << endl;
#endif
      goto bomb;
    }
    if (sat_c_is_up_to_date()) {
      if (gen_sys.first_pending_row() != sat_c.num_rows()) {
#ifndef NDEBUG
        cerr << "Incompatible size! (gen_sys and sat_c)"
             << endl;
#endif
        goto bomb;
      }
    }
    if (sat_g_is_up_to_date()) {
      if (gen_sys.first_pending_row() != sat_g.num_columns()) {
#ifndef NDEBUG
        cerr << "Incompatible size! (gen_sys and sat_g)"
             << endl;
#endif
        goto bomb;
      }
    }
    // A non-empty system of generators describing a polyhedron
    // needs a point. In the NNC representation the homogenized cone
    // also has a closure point on its zero-epsilon face.
    bool base_has_point = false;
    bool base_has_closure = is_necessarily_closed();
    for (dimension_type i = 0; i < base_generators; ++i) {
      base_has_point = base_has_point || gen_sys[i].is_point();
      base_has_closure = base_has_closure || gen_sys[i].is_closure_point();
      if (base_has_point && base_has_closure) {
        break;
      }
    }
    if (!base_has_point || !base_has_closure) {
#ifndef NDEBUG
      cerr << "Non-empty generator system declared up-to-date "
           << "has no required point or closure point!"
           << endl;
#endif
      goto bomb;
    }


    if (generators_are_minimized() || constraints_are_up_to_date()) {
      // If the system of generators is minimized, the number of
      // lines, rays and points of the polyhedron must be the same as
      // of a temporary, minimized one. If this does not happen then
      // the polyhedron is not OK.
      Constraint_System new_con_sys(topology(), default_con_sys_repr);
      Generator_System gs_without_pending = gen_sys;
      gs_without_pending.remove_trailing_rows(gs_without_pending.num_rows()
                                              - gen_sys.first_pending_row());
      gs_without_pending.unset_pending_rows();
      Generator_System copy_of_gen_sys = gs_without_pending;
      Bit_Matrix new_sat_c;
      bool valid_description = true;
      (void) minimize(false, copy_of_gen_sys, new_con_sys, new_sat_c,
                      &valid_description);
      if (!valid_description) {
        goto bomb;
      }
      const dimension_type copy_num_lines = copy_of_gen_sys.num_lines();
      if (generators_are_minimized()
          && ((gs_without_pending.num_rows() != copy_of_gen_sys.num_rows())
              || (gs_without_pending.num_lines() != copy_num_lines)
              || (gs_without_pending.num_rays() != copy_of_gen_sys.num_rays()))) {
#ifndef NDEBUG
        cerr << "Generators are declared minimized, but they are not!\n"
             << "Here is the minimized form of the generators:\n";
        copy_of_gen_sys.ascii_dump(cerr);
        cerr << endl;
#endif
        goto bomb;
      }

      // For NNC polyhedra this argument concerns the closed cone in the
      // homogenizing and epsilon coordinates, rather than the projected
      // NNC polyhedron, whose minimal generator systems need not be unique.

      // If the corresponding polyhedral cone is _pointed_, then
      // a minimal system of generators is unique up to positive scaling.
      // We thus verify if the cone is pointed (i.e., there are no lines)
      // and, after normalizing and sorting a copy of the system `gen_sys'
      // of the polyhedron (we use a copy not to modify the polyhedron's
      // system) and the system `copy_of_gen_sys' that has been just
      // minimized, we check if the two matrices are identical.  If
      // they are different it means that the generators of the
      // polyhedron are declared minimized, but they are not.
      if (generators_are_minimized() && (copy_num_lines == 0)) {
        copy_of_gen_sys.strong_normalize();
        copy_of_gen_sys.sort_rows();
        gs_without_pending.strong_normalize();
        gs_without_pending.sort_rows();
        if (copy_of_gen_sys != gs_without_pending) {
#ifndef NDEBUG
          cerr << "Generators are declared minimized, but they are not!\n"
               << "(we are in the case:\n"
               << "dimension of lineality space equal to 0)\n"
               << "Here is the minimized form of the generators:\n";
          copy_of_gen_sys.ascii_dump(cerr);
          cerr << endl;
#endif
            goto bomb;
        }
      }
      // Reuse the generator conversion to check the matching base constraints.
      if (constraints_are_up_to_date()) {
        const dimension_type base_rows = con_sys.first_pending_row();
        Constraint_System base_constraints(con_sys);
        base_constraints.remove_trailing_rows(con_sys.num_pending_rows());
        base_constraints.unset_pending_rows();
        const dimension_type old_equalities = base_constraints.num_equalities();
        if (constraints_are_minimized()) {
          base_constraints.simplify();
        }
        else {
          Generator_System checked_generators(topology(), default_gen_sys_repr);
          Bit_Matrix checked_saturation;
          bool valid_constraints = true;
          if (minimize(true, base_constraints, checked_generators,
                       checked_saturation, &valid_constraints)
              || !valid_constraints) {
            goto bomb;
          }
        }
        new_con_sys.simplify();
        new_con_sys.strong_normalize();
        new_con_sys.sort_rows();
        base_constraints.strong_normalize();
        base_constraints.sort_rows();
        if ((constraints_are_minimized()
             && ((base_rows != new_con_sys.num_rows())
                 || (old_equalities != new_con_sys.num_equalities())))
            || (base_constraints != new_con_sys)) {
          goto bomb;
        }
        constraints_and_duality_checked = true;
      }
    }
  }

  if (constraints_are_up_to_date() && !constraints_and_duality_checked) {
    Constraint_System cs_without_pending = con_sys;
    cs_without_pending.remove_trailing_rows(cs_without_pending.num_rows()
                                            - con_sys.first_pending_row());
    cs_without_pending.unset_pending_rows();
    Constraint_System copy_of_con_sys = cs_without_pending;
    bool empty = false;
    if (check_not_empty || constraints_are_minimized()) {
      Generator_System new_gen_sys(topology(), default_gen_sys_repr);
      Bit_Matrix new_sat_g;
      bool valid_description = true;
      empty = minimize(true, copy_of_con_sys, new_gen_sys, new_sat_g,
                       &valid_description);
      if (!valid_description) {
        goto bomb;
      }
    }

    if (empty && check_not_empty) {
#ifndef NDEBUG
      cerr << "Unsatisfiable system of constraints!"
           << endl;
#endif
      goto bomb;
    }

    if (constraints_are_minimized()) {
      // If the constraints are minimized, the number of equalities
      // and of inequalities of the system of the polyhedron must be
      // the same of the temporary minimized one.
      // If it does not happen, the polyhedron is not OK.
      if ((cs_without_pending.num_rows() != copy_of_con_sys.num_rows())
          || (cs_without_pending.num_equalities()
          != copy_of_con_sys.num_equalities())) {
#ifndef NDEBUG
        cerr << "Constraints are declared minimized, but they are not!\n"
             << "Here is the minimized form of the constraints:\n";
        copy_of_con_sys.ascii_dump(cerr);
        cerr << endl;
#endif
        goto bomb;
      }
      // The system `copy_of_con_sys' has the form that is obtained
      // after applying methods gauss() and back_substitute().
      // A system of constraints can be minimal even if it does not
      // have this form. So, to verify if the polyhedron is correct,
      // we copy the system `con_sys' in a temporary one and then
      // modify it using method simplify() (which calls both gauss()
      // and back_substitute()).
      // If the temporary system and `copy_of_con_sys' are different,
      // the polyhedron is not OK.
      copy_of_con_sys.strong_normalize();
      copy_of_con_sys.sort_rows();
      cs_without_pending.simplify();
      cs_without_pending.strong_normalize();
      cs_without_pending.sort_rows();
      if (cs_without_pending != copy_of_con_sys) {
#ifndef NDEBUG
        cerr << "Constraints are declared minimized, but they are not!\n"
             << "Here is the minimized form of the constraints:\n";
        copy_of_con_sys.ascii_dump(cerr);
        cerr << endl;
#endif
        goto bomb;
      }
    }
  }

  if (sat_c_is_up_to_date()) {
    for (dimension_type i = sat_c.num_rows(); i-- > 0; ) {
      const Generator tmp_gen = gen_sys[i];
      const Bit_Row tmp_sat = sat_c[i];
      for (dimension_type j = sat_c.num_columns(); j-- > 0; ) {
        const bool sat_j = (Scalar_Products::sign(con_sys[j], tmp_gen) == 0);
        if (sat_j == tmp_sat[j]) {
#ifndef NDEBUG
          cerr << "sat_c is declared up-to-date, but it is not!"
               << endl;
#endif
          goto bomb;
        }
      }
    }
  }
  if (sat_g_is_up_to_date()) {
    for (dimension_type i = sat_g.num_rows(); i-- > 0; ) {
      const Constraint tmp_con = con_sys[i];
      const Bit_Row tmp_sat = sat_g[i];
      for (dimension_type j = sat_g.num_columns(); j-- > 0; ) {
        const bool sat_j = (Scalar_Products::sign(tmp_con, gen_sys[j]) == 0);
        if (sat_j == tmp_sat[j]) {
#ifndef NDEBUG
          cerr << "sat_g is declared up-to-date, but it is not!"
               << endl;
#endif
          goto bomb;
        }
      }
    }
  }
  if (check_not_empty && has_pending_constraints()) {
    const Polyhedron full_constraints(topology(), con_sys);
    if (full_constraints.is_empty()) {
      goto bomb;
    }
  }

  return true;

 bomb:
#ifndef NDEBUG
  cerr << "Here is the guilty polyhedron:"
       << endl;
  ascii_dump(cerr);
#endif
  return false;
}

void
PPL::Polyhedron::add_constraint(const Constraint& c) {
  // Topology-compatibility check.
  if (c.is_strict_inequality() && is_necessarily_closed()) {
    // Trivially true/false strict inequalities are legal.
    if (c.is_tautological()) {
      return;
    }
    if (c.is_inconsistent()) {
      set_empty();
      return;
    }
    // Here c is a non-trivial strict inequality.
    throw_topology_incompatible("add_constraint(c)", "c", c);
  }

  // Dimension-compatibility check:
  // the dimension of `c' can not be greater than space_dim.
  if (space_dim < c.space_dimension()) {
    throw_dimension_incompatible("add_constraint(c)", "c", c);
  }

  if (!marked_empty()) {
    refine_no_check(c);
  }

}

void
PPL::Polyhedron::add_congruence(const Congruence& cg) {
  // Dimension-compatibility check:
  // the dimension of `cg' can not be greater than space_dim.
  if (space_dim < cg.space_dimension()) {
    throw_dimension_incompatible("add_congruence(cg)", "cg", cg);
  }

  // Handle the case of proper congruences first.
  if (cg.is_proper_congruence()) {
    if (cg.is_tautological()) {
      return;
    }
    if (cg.is_inconsistent()) {
      set_empty();
      return;
    }
    // Non-trivial and proper congruences are not allowed.
    throw_invalid_argument("add_congruence(cg)",
                           "cg is a non-trivial, proper congruence");
  }

  PPL_ASSERT(cg.is_equality());
  // Handle empty and 0-dim cases first.
  if (marked_empty()) {
    return;
  }
  if (space_dim == 0) {
    if (cg.is_inconsistent()) {
      set_empty();
    }
    return;
  }

  // Add the equality.
  Linear_Expression le(cg.expression());
  const Constraint c(le, Constraint::EQUALITY, NECESSARILY_CLOSED);
  refine_no_check(c);
}

void
PPL::Polyhedron::add_generator(const Generator& g) {
  // Topology-compatibility check.
  if (g.is_closure_point() && is_necessarily_closed()) {
    throw_topology_incompatible("add_generator(g)", "g", g);
  }
  // Dimension-compatibility check:
  // the dimension of `g' can not be greater than space_dim.
  const dimension_type g_space_dim = g.space_dimension();
  if (space_dim < g_space_dim) {
    throw_dimension_incompatible("add_generator(g)", "g", g);
  }
  // Dealing with a zero-dimensional space polyhedron first.
  if (space_dim == 0) {
    // It is not possible to create 0-dim rays or lines.
    PPL_ASSERT(g.is_point() || g.is_closure_point());
    // Closure points can only be inserted in non-empty polyhedra.
    if (marked_empty()) {
      if (g.type() != Generator::POINT) {
        throw_invalid_generator("add_generator(g)", "g");
      }
      else {
        set_zero_dim_univ();
      }
    }
    PPL_ASSERT_HEAVY(OK());
    return;
  }

  if (marked_empty()
      || (has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    // Here the polyhedron is empty:
    // the specification says we can only insert a point.
    if (!g.is_point()) {
      throw_invalid_generator("add_generator(g)", "g");
    }
    if (g.is_necessarily_closed() || !is_necessarily_closed()) {
      gen_sys.insert(g);
      // Since `gen_sys' was empty, after inserting `g' we have to resize
      // the system of generators to have the right dimension.
      (void) gen_sys.adjust_topology_and_space_dimension(topology(), space_dim);
      if (!is_necessarily_closed()) {
        // In the NNC topology, each point has to be matched by
        // a corresponding closure point:
        // turn the just inserted point into the corresponding
        // (normalized) closure point.
        gen_sys.sys.rows.back().set_epsilon_coefficient(0);
        gen_sys.sys.rows.back().expr.normalize();
        PPL_ASSERT(gen_sys.sys.rows.back().OK());
        PPL_ASSERT(gen_sys.sys.OK());
        // Re-insert the point (which is already normalized).
        gen_sys.insert(g);
      }
    }
    else {
      // Note: here we have a _legal_ topology mismatch,
      // because `g' is NOT a closure point (it is a point!)
      // However, by barely invoking `gen_sys.insert(g)' we would
      // cause a change in the topology of `gen_sys', which is wrong.
      // Thus, we insert a "topology corrected" copy of `g'.
      const Linear_Expression nc_expr(g.expression());
      gen_sys.insert(Generator::point(nc_expr, g.divisor()));
      // Since `gen_sys' was empty, after inserting `g' we have to resize
      // the system of generators to have the right dimension.
      (void) gen_sys.adjust_topology_and_space_dimension(topology(), space_dim);
    }
    // No longer empty, generators up-to-date and minimized.
    clear_empty();
    set_generators_minimized();
  }
  else {
    PPL_ASSERT(generators_are_up_to_date());
    const bool has_pending = can_have_something_pending();
    if (g.is_necessarily_closed() || !is_necessarily_closed()) {
      // Since `gen_sys' is not empty, the topology and space dimension
      // of the inserted generator are automatically adjusted.
      if (has_pending) {
        gen_sys.insert_pending(g);
      }
      else {
        gen_sys.insert(g);
      }
      if (!is_necessarily_closed() && g.is_point()) {
        // In the NNC topology, each point has to be matched by
        // a corresponding closure point:
        // turn the just inserted point into the corresponding
        // (normalized) closure point.
        gen_sys.sys.rows.back().set_epsilon_coefficient(0);
        gen_sys.sys.rows.back().expr.normalize();
        PPL_ASSERT(gen_sys.sys.rows.back().OK());
        PPL_ASSERT(gen_sys.sys.OK());
        // Re-insert the point (which is already normalized).
        if (has_pending) {
          gen_sys.insert_pending(g);
        }
        else {
          gen_sys.insert(g);
        }
      }
    }
    else {
      PPL_ASSERT(!g.is_closure_point());
      // Note: here we have a _legal_ topology mismatch, because
      // `g' is NOT a closure point.
      // However, by barely invoking `gen_sys.insert(g)' we would
      // cause a change in the topology of `gen_sys', which is wrong.
      // Thus, we insert a "topology corrected" copy of `g'.
      const Linear_Expression nc_expr(g.expression());
      switch (g.type()) {
      case Generator::LINE:
        if (has_pending) {
          gen_sys.insert_pending(Generator::line(nc_expr));
        }
        else {
          gen_sys.insert(Generator::line(nc_expr));
        }
        break;
      case Generator::RAY:
        if (has_pending) {
          gen_sys.insert_pending(Generator::ray(nc_expr));
        }
        else {
          gen_sys.insert(Generator::ray(nc_expr));
        }
        break;
      case Generator::POINT:
        if (has_pending) {
          gen_sys.insert_pending(Generator::point(nc_expr, g.divisor()));
        }
        else {
          gen_sys.insert(Generator::point(nc_expr, g.divisor()));
        }
        break;
      case Generator::CLOSURE_POINT:
        PPL_UNREACHABLE;
      }
    }

    if (has_pending) {
      set_generators_pending();
    }
    else {
      // After adding the new generator,
      // constraints are no longer up-to-date.
      clear_generators_minimized();
      clear_constraints_up_to_date();
    }
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::add_recycled_constraints(Constraint_System& cs) {
  // Topology compatibility check.
  if (is_necessarily_closed() && cs.has_strict_inequalities()) {
    // We check if _all_ strict inequalities in cs are trivially false.
    // (The iterators already filter away trivially true constraints.)
    for (const Constraint& current_constraint : std::as_const(cs)) {
      if (current_constraint.is_strict_inequality()
          && !current_constraint.is_inconsistent()) {
        throw_topology_incompatible("add_recycled_constraints(cs)",
                                    "cs", cs);
      }
    }
    // If we reach this point, all strict inequalities were inconsistent.
    set_empty();
    return;
  }

  // Dimension-compatibility check:
  // the dimension of `cs' can not be greater than space_dim.
  const dimension_type cs_space_dim = cs.space_dimension();
  if (space_dim < cs_space_dim) {
    throw_dimension_incompatible("add_recycled_constraints(cs)", "cs", cs);
  }
  // Adding no constraints is a no-op.
  if (cs.has_no_rows()) {
    return;
  }

  if (space_dim == 0) {
    // In a 0-dimensional space the constraints are
    // tautologies (e.g., 0 == 0 or 1 >= 0 or 1 > 0) or
    // inconsistent (e.g., 1 == 0 or -1 >= 0 or 0 > 0).
    // In a system of constraints `begin()' and `end()' are equal
    // if and only if the system only contains tautologies.
    if (cs.begin() != cs.end()) {
      // There is a constraint, it must be inconsistent,
      // the polyhedron is empty.
      status.set_empty();
    }
    return;
  }

  if (marked_empty()) {
    return;
  }

  // The constraints (possibly with pending rows) are required.
  if (has_pending_generators()) {
    process_pending_generators();
  }
  else if (!constraints_are_up_to_date()) {
    update_constraints();
  }
  else {
    // The constraint system is already current and has no pending generators.
  }

  // Adjust `cs' to the right topology and space dimension.
  // NOTE: we already checked for topology compatibility.
  (void) cs.adjust_topology_and_space_dimension(topology(), space_dim);

  const bool adding_pending = can_have_something_pending();

  // Here we do not require `con_sys' to be sorted.
  // also, we _recycle_ (instead of copying) the coefficients of `cs'.
  if (adding_pending) {
    con_sys.insert_pending(cs, Recycle_Input());
    set_constraints_pending();
  }
  else {
    con_sys.insert(cs, Recycle_Input());
    // Constraints are not minimized and generators are not up-to-date.
    clear_constraints_minimized();
    clear_generators_up_to_date();
  }

  // Note: the constraint system may have become unsatisfiable, thus
  // we do not check for satisfiability.
  PPL_ASSERT_HEAVY(OK());
}

/*! Intersects with the supplied constraints, preserving const input.
    @satisfies PPL-SPEC-001338
*/
void
PPL::Polyhedron::add_constraints(const Constraint_System& cs) {
  // Copy directly only when dimensions and topology are already compatible.
  // Refresh the required description first, then maintain pending-row and cache
  // certificates as the added constraints are stored.
  if ((space_dim == 0) || (cs.topology() != topology())
      || (cs.space_dimension() != space_dim)) {
    Constraint_System copy = cs;
    add_recycled_constraints(copy);
    return;
  }
  if (cs.has_no_rows() || marked_empty()) {
    return;
  }
  if (has_pending_generators()) {
    process_pending_generators();
  } else if (!constraints_are_up_to_date()) {
    update_constraints();
  }
  else {
    // The constraint system is already current and has no pending generators.
  }
  if (can_have_something_pending()) {
    con_sys.insert_pending(cs);
    set_constraints_pending();
  } else {
    con_sys.insert(cs);
    clear_constraints_minimized();
    clear_generators_up_to_date();
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::add_recycled_generators(Generator_System& gs) {
  // Topology compatibility check.
  if (is_necessarily_closed() && gs.has_closure_points()) {
    throw_topology_incompatible("add_recycled_generators(gs)", "gs", gs);
  }
  // Dimension-compatibility check:
  // the dimension of `gs' can not be greater than space_dim.
  const dimension_type gs_space_dim = gs.space_dimension();
  if (space_dim < gs_space_dim) {
    throw_dimension_incompatible("add_recycled_generators(gs)", "gs", gs);
  }

  // Adding no generators is a no-op.
  if (gs.has_no_rows()) {
    return;
  }

  // Adding valid generators to a zero-dimensional polyhedron
  // transform it in the zero-dimensional universe polyhedron.
  if (space_dim == 0) {
    if (marked_empty() && !gs.has_points()) {
      throw_invalid_generators("add_recycled_generators(gs)", "gs");
    }
    set_zero_dim_univ();
    PPL_ASSERT_HEAVY(OK(true));
    return;
  }

  // Adjust `gs' to the right topology and dimensions.
  // NOTE: we already checked for topology compatibility.
  (void) gs.adjust_topology_and_space_dimension(topology(), space_dim);
  // For NNC polyhedra, each point must be matched by
  // the corresponding closure point.
  if (!is_necessarily_closed()) {
    gs.add_corresponding_closure_points();
  }

  // The generators (possibly with pending rows) are required.
  if ((has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !minimize())) {
    // We have just discovered that `*this' is empty.
    // So `gs' must contain at least one point.
    if (!gs.has_points()) {
      throw_invalid_generators("add_recycled_generators(gs)", "gs");
    }
    // The polyhedron is no longer empty and generators are up-to-date.
    swap(gen_sys, gs);
    if (gen_sys.num_pending_rows() > 0) {
      // Even though `gs' has pending generators, since the constraints
      // of the polyhedron are not up-to-date, the polyhedron cannot
      // have pending generators. By integrating the pending part
      // of `gen_sys' we may loose sortedness.
      gen_sys.sys.index_first_pending = gen_sys.num_rows();
      gen_sys.set_sorted(false);
    }
    set_generators_up_to_date();
    clear_empty();
    PPL_ASSERT_HEAVY(OK());
    return;
  }

  if (can_have_something_pending()) {
    // Here we do not require `gen_sys' to be sorted.
    // also, we _remove_ (instead of copying) the rows of `gs'
    // (which is not a const).
    for (dimension_type i = 0; i < gs.num_rows(); ++i) {
      gs.sys.rows[i].set_topology(topology());
      gen_sys.insert_pending(gs.sys.rows[i], Recycle_Input());
    }
    gs.clear();

    set_generators_pending();
  }
  else {
    // Here we do not require `gen_sys' to be sorted.
    // also, we _remove_ (instead of copying) the coefficients of `gs'
    // (which is not a const).
    for (dimension_type i = 0; i < gs.num_rows(); ++i) {
      gs.sys.rows[i].set_topology(topology());
      gen_sys.insert(gs.sys.rows[i], Recycle_Input());
    }
    gs.clear();

    // Constraints are not up-to-date and generators are not minimized.
    clear_constraints_up_to_date();
    clear_generators_minimized();
  }
  PPL_ASSERT_HEAVY(OK(true));
}

/*! Extends the generating family, preserving const input and topology.
    @satisfies PPL-SPEC-001340
*/
void
PPL::Polyhedron::add_generators(const Generator_System& gs) {
  // Use direct row copying only for the compatible closed-domain fast path.
  // Other topologies or cache states delegate through a recyclable copy; direct
  // insertion must update the pending or stale-description status.
  if (!is_necessarily_closed() || !gs.is_necessarily_closed()
      || (gs.space_dimension() != space_dim) || (space_dim == 0)
      || has_pending_constraints() || !generators_are_up_to_date()) {
    Generator_System copy = gs;
    add_recycled_generators(copy);
    return;
  }
  if (gs.has_no_rows()) {
    return;
  }
  if (can_have_something_pending()) {
    gen_sys.insert_pending(gs);
    set_generators_pending();
  } else {
    gen_sys.insert(gs);
    clear_constraints_up_to_date();
    clear_generators_minimized();
  }
  PPL_ASSERT_HEAVY(OK(true));
}

void
PPL::Polyhedron::add_congruences(const Congruence_System& cgs) {
  // Collect equality congruences as linear constraints. An inconsistent proper
  // congruence forces emptiness; other nontrivial periodic restrictions cannot
  // be added exactly to a polyhedron.
  // Dimension-compatibility check.
  if (space_dim < cgs.space_dimension()) {
    throw_dimension_incompatible("add_congruences(cgs)", "cgs", cgs);
  }

  Constraint_System cs;
  bool inserted = false;
  for (const Congruence& cg : std::as_const(cgs)) {
    if (cg.is_equality()) {
      Linear_Expression le(cg.expression());
      Constraint c(le, Constraint::EQUALITY, NECESSARILY_CLOSED);
      cs.insert(c, Recycle_Input());
      inserted = true;
    }
    else {
      PPL_ASSERT(cg.is_proper_congruence());
      if (cg.is_inconsistent()) {
        set_empty();
        return;
      }
      if (!cg.is_tautological()) {
        throw_invalid_argument("add_congruences(cgs)",
                               "cgs has a non-trivial, proper congruence");
      }
    }
  }
  // Only add cs if it contains something.
  if (inserted) {
    add_recycled_constraints(cs);
  }
}

void
PPL::Polyhedron::refine_with_constraint(const Constraint& c) {
  // Dimension-compatibility check.
  if (space_dim < c.space_dimension()) {
    throw_dimension_incompatible("refine_with_constraint(c)", "c", c);
  }
  // If the polyhedron is known to be empty, do nothing.
  if (!marked_empty()) {
    refine_no_check(c);
  }
}

void
PPL::Polyhedron::refine_with_congruence(const Congruence& cg) {
  // Intersect with equality information, handling proper periodic congruences
  // conservatively because they have no general exact polyhedral representation.
  // Dimension-compatibility check.
  if (space_dim < cg.space_dimension()) {
    throw_dimension_incompatible("refine_with_congruence(cg)", "cg", cg);
  }

  // If the polyhedron is known to be empty, do nothing.
  if (marked_empty()) {
    return;
  }

  // Dealing with a zero-dimensional space polyhedron first.
  if (space_dim == 0) {
    if (!cg.is_tautological()) {
      set_empty();
    }
    return;
  }

  if (cg.is_equality()) {
    Linear_Expression le(cg.expression());
    const Constraint c(le, Constraint::EQUALITY, NECESSARILY_CLOSED);
    refine_no_check(c);
  }
}

/*! @satisfies PPL-SPEC-001338 */
void
PPL::Polyhedron::refine_with_constraints(const Constraint_System& cs) {
  // Dimension-compatibility check.
  const dimension_type cs_space_dim = cs.space_dimension();
  if (space_dim < cs_space_dim) {
    throw_dimension_incompatible("refine_with_constraints(cs)a",
                                 "cs", cs);
  }
  // Adding no constraints is a no-op.
  if (cs.has_no_rows()) {
    return;
  }

  if (space_dim == 0) {
    // In a 0-dimensional space the constraints are
    // tautologies (e.g., 0 == 0 or 1 >= 0 or 1 > 0) or
    // inconsistent (e.g., 1 == 0 or -1 >= 0 or 0 > 0).
    // In a system of constraints `begin()' and `end()' are equal
    // if and only if the system only contains tautologies.
    if (cs.begin() != cs.end()) {
      // There is a constraint, it must be inconsistent,
      // the polyhedron is empty.
      status.set_empty();
    }
    return;
  }

  if (marked_empty()) {
    return;
  }

  // The constraints (possibly with pending rows) are required.
  if (has_pending_generators()) {
    process_pending_generators();
  }
  else if (!constraints_are_up_to_date()) {
    update_constraints();
  }
  else {
    // The constraint system is already current and has no pending generators.
  }

  const bool adding_pending = can_have_something_pending();
  for (dimension_type i = cs.num_rows(); i-- > 0; ) {
    const Constraint& c = cs[i];

    if (c.is_necessarily_closed() || !is_necessarily_closed()) {
      // Since `con_sys' is not empty, the topology and space dimension
      // of the inserted constraint are automatically adjusted.
      if (adding_pending) {
        con_sys.insert_pending(c);
      }
      else {
        con_sys.insert(c);
      }
    }
    else {
      // Here we know that *this is necessarily closed so even if c is
      // topologically closed, by barely invoking `con_sys.insert(c)' we
      // would cause a change in the topology of `con_sys', which is
      // wrong.  Thus, we insert a topology closed and "topology
      // corrected" version of `c'.
      const Linear_Expression nc_expr(c.expression());
      if (c.is_strict_inequality() && nc_expr.is_zero()) {
        set_empty();
        return;
      }
      if (c.is_equality()) {
        if (adding_pending) {
          con_sys.insert_pending(nc_expr == 0);
        }
        else {
          con_sys.insert(nc_expr == 0);
        }
      }
      else {
        if (adding_pending) {
          con_sys.insert_pending(nc_expr >= 0);
        }
        else {
          con_sys.insert(nc_expr >= 0);
        }
      }
    }
  }

  if (adding_pending) {
    set_constraints_pending();
  }
  else {
    // Constraints are not minimized and generators are not up-to-date.
    clear_constraints_minimized();
    clear_generators_up_to_date();
  }

  // Note: the constraint system may have become unsatisfiable, thus
  // we do not check for satisfiability.
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::refine_with_congruences(const Congruence_System& cgs) {
  // Dimension-compatibility check.
  if (space_dim < cgs.space_dimension()) {
    throw_dimension_incompatible("refine_with_congruences(cgs)", "cgs", cgs);
  }

  Constraint_System cs;
  bool inserted = false;
  for (const Congruence& current_congruence : std::as_const(cgs)) {
    if (current_congruence.is_equality()) {
      Linear_Expression le(current_congruence.expression());
      Constraint c(le, Constraint::EQUALITY, NECESSARILY_CLOSED);
      cs.insert(c, Recycle_Input());
      inserted = true;
    }
    else if (current_congruence.is_inconsistent()) {
      set_empty();
      return;
    }
    else {
      // A consistent proper congruence supplies no linear constraint for this polyhedron.
    }
  }
  // Only add cgs if congruences were inserted into cgs, as the
  // dimension of cs must be at most that of the polyhedron.
  if (inserted) {
    add_recycled_constraints(cs);
  }
}

void
PPL::Polyhedron::unconstrain(const Variable var) {
  // Dimension-compatibility check.
  if (space_dim < var.space_dimension()) {
    throw_dimension_incompatible("unconstrain(var)", var.space_dimension());
  }
  // Do something only if the polyhedron is non-empty.
  if (marked_empty()
      || (has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    // Empty: do nothing.
    return;
  }

  PPL_ASSERT(generators_are_up_to_date());
  // Since `gen_sys' is not empty, the topology and space dimension
  // of the inserted generator are automatically adjusted.
  if (can_have_something_pending()) {
    gen_sys.insert_pending(Generator::line(var));
    set_generators_pending();
  }
  else {
    gen_sys.insert(Generator::line(var));
    // After adding the new generator,
    // constraints are no longer up-to-date.
    clear_generators_minimized();
    clear_constraints_up_to_date();
  }
  PPL_ASSERT_HEAVY(OK(true));
}

void
PPL::Polyhedron::unconstrain(const Variables_Set& vars) {
  // The cylindrification with respect to no dimensions is a no-op.
  // This case also captures the only legal cylindrification
  // of a polyhedron in a 0-dim space.
  if (vars.empty()) {
    return;
  }
  // Dimension-compatibility check.
  const dimension_type min_space_dim = vars.space_dimension();
  if (space_dim < min_space_dim) {
    throw_dimension_incompatible("unconstrain(vs)", min_space_dim);
  }

  // Do something only if the polyhedron is non-empty.
  if (marked_empty()
      || (has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    // Empty: do nothing.
    return;
  }

  PPL_ASSERT(generators_are_up_to_date());
  // Since `gen_sys' is not empty, the topology and space dimension
  // of the inserted generators are automatically adjusted.
  Variables_Set::const_iterator vsi = vars.begin();
  const Variables_Set::const_iterator vsi_end = vars.end();
  if (can_have_something_pending()) {
    for ( ; vsi != vsi_end; ++vsi) {
      gen_sys.insert_pending(Generator::line(Variable(*vsi)));
    }
    set_generators_pending();
  }
  else {
    for ( ; vsi != vsi_end; ++vsi) {
      gen_sys.insert(Generator::line(Variable(*vsi)));
    }
    // After adding the new generators,
    // constraints are no longer up-to-date.
    clear_generators_minimized();
    clear_constraints_up_to_date();
  }
  PPL_ASSERT_HEAVY(OK(true));
}

void
PPL::Polyhedron::intersection_assign(const Polyhedron& y) {
  Polyhedron& x = *this;
  // Topology compatibility check.
  if (x.topology() != y.topology()) {
    throw_topology_incompatible("intersection_assign(y)", "y", y);
  }
  // Dimension-compatibility check.
  if (x.space_dim != y.space_dim) {
    throw_dimension_incompatible("intersection_assign(y)", "y", y);
  }
  // If one of the two polyhedra is empty, the intersection is empty.
  if (x.marked_empty()) {
    return;
  }
  if (y.marked_empty()) {
    x.set_empty();
    return;
  }

  // If both polyhedra are zero-dimensional,
  // then at this point they are necessarily non-empty,
  // so that their intersection is non-empty too.
  if (x.space_dim == 0) {
    return;
  }

  // Both systems of constraints have to be up-to-date,
  // possibly having pending constraints.
  if (x.has_pending_generators()) {
    x.process_pending_generators();
  }
  else if (!x.constraints_are_up_to_date()) {
    x.update_constraints();
  }
  else {
    // The constraint system of x is already current and has no pending generators.
  }

  if (y.has_pending_generators()) {
    y.process_pending_generators();
  }
  else if (!y.constraints_are_up_to_date()) {
    y.update_constraints();
  }
  else {
    // The constraint system of y is already current and has no pending generators.
  }

  // Here both systems are up-to-date and possibly have pending constraints
  // (but they cannot have pending generators).
  PPL_ASSERT(!x.has_pending_generators() && x.constraints_are_up_to_date());
  PPL_ASSERT(!y.has_pending_generators() && y.constraints_are_up_to_date());

  // If `x' can support pending constraints,
  // the constraints of `y' are added as pending constraints of `x'.
  if (x.can_have_something_pending()) {
    x.con_sys.insert_pending(y.con_sys);
    x.set_constraints_pending();
  }
  else {
    // `x' cannot support pending constraints.
    // If both constraint systems are (fully) sorted, then we can
    // merge them; otherwise we simply add the second to the first.
    if (x.con_sys.is_sorted()
        && y.con_sys.is_sorted() && !y.has_pending_constraints()) {
      x.con_sys.merge_rows_assign(y.con_sys);
    }
    else {
      x.con_sys.insert(y.con_sys);
    }
    // Generators are no longer up-to-date and constraints are no
    // longer minimized.
    x.clear_generators_up_to_date();
    x.clear_constraints_minimized();
  }
  PPL_ASSERT_HEAVY(x.OK() && y.OK());
}

namespace {

/*!
  \brief Stores excluded search pairs for meet-preserving polyhedral
    simplification in a context.
  @satisfies PPL-SPEC-001344
*/
struct Ruled_Out_Pair {
  PPL::dimension_type constraint_index;
  PPL::dimension_type num_ruled_out;
};

/*!
  \brief Stores excluded search pairs for meet-preserving polyhedral
    simplification in a context.
  @satisfies PPL-SPEC-001344
*/
struct Ruled_Out_Less_Than {
  /*! \brief
    Orders candidates by decreasing number of excluded constraints.

    @satisfies PPL-SPEC-001344
  */
  bool operator()(const Ruled_Out_Pair& x,
                  const Ruled_Out_Pair& y) const {
    return x.num_ruled_out > y.num_ruled_out;
  }
};

/*!
  @satisfies PPL-SPEC-001344 */
/*
  Modifies the vector of pointers \p ineqs_p, setting to 0 those entries
  that point to redundant inequalities or masked equalities.
  The redundancy test is based on saturation matrix \p sat and
  on knowing that there exists \p rank non-redundant equalities
  (they are implicit, i.e., not explicitly listed in \p ineqs_p).
*/
void
drop_redundant_inequalities(std::vector<const PPL::Constraint*>& ineqs_p,
                            const PPL::Topology topology,
                            const PPL::Bit_Matrix& sat,
                            const PPL::dimension_type rank) {
  using namespace Parma_Polyhedra_Library;
  const dimension_type num_rows = ineqs_p.size();
  PPL_ASSERT(num_rows > 0);
  // `rank' is the rank of the (implicit) system of equalities.
  const dimension_type space_dim = ineqs_p[0]->space_dimension();
  PPL_ASSERT(space_dim > 0 && space_dim >= rank);
  const dimension_type num_coefficients
    = space_dim + ((topology == NECESSARILY_CLOSED) ? 0U : 1U);
  const dimension_type min_sat = num_coefficients - rank;
  const dimension_type num_cols_sat = sat.num_columns();

  // Perform quick redundancy test based on the number of saturators.
  for (dimension_type i = num_rows; i-- > 0; ) {
    if (sat[i].empty()) {
      // Masked equalities are redundant.
      ineqs_p[i] = nullptr;
    }
    else {
      const dimension_type num_sat = num_cols_sat - sat[i].count_ones();
      if (num_sat < min_sat) {
        ineqs_p[i] = nullptr;
      }
    }
  }

  // Re-examine remaining inequalities.
  // Iteration index `i' is _intentionally_ increasing.
  for (dimension_type i = 0; i < num_rows; ++i) {
    if (ineqs_p[i] != nullptr) {
      for (dimension_type j = 0; j < num_rows; ++j) {
        bool strict_subset{};
        if ((ineqs_p[j] != nullptr) && (i != j)
            && subset_or_equal(sat[j], sat[i], strict_subset)) {
          if (strict_subset) {
            ineqs_p[i] = nullptr;
            break;
          }
          else {
            // Here `sat[j] == sat[i]'.
            ineqs_p[j] = nullptr;
          }
        }
      }
    }
  }
}

} // namespace

template <typename Linear_System1, typename Row2>
bool
PPL::Polyhedron::add_to_system_and_check_independence(Linear_System1& eq_sys,
                                                      const Row2& eq) {
  // Use elimination rank to distinguish an independent candidate from a
  // redundant row, retaining only an extension that increases the rank.
  // Check if eq is linearly independent from eq_sys.
  PPL_ASSERT(eq.is_line_or_equality());
  eq_sys.insert(eq);
  const PPL::dimension_type eq_sys_num_rows = eq_sys.num_rows();
  const PPL::dimension_type rank = eq_sys.gauss(eq_sys_num_rows);
  if (rank == eq_sys_num_rows) {
    // eq is linearly independent from eq_sys.
    return true;
  }
  else {
    // eq is not linearly independent from eq_sys.
    PPL_ASSERT(rank == eq_sys_num_rows - 1);
    eq_sys.remove_trailing_rows(1);
    return false;
  }
}

bool
PPL::Polyhedron::simplify_using_context_assign(const Polyhedron& y) {
  Polyhedron& x = *this;
  // Topology compatibility check.
  if (x.topology() != y.topology()) {
    throw_topology_incompatible("simplify_using_context_assign(y)", "y", y);
  }
  // Dimension-compatibility check.
  if (x.space_dim != y.space_dim) {
    throw_dimension_incompatible("simplify_using_context_assign(y)", "y", y);
  }

  // Filter away the zero-dimensional case.
  if (x.space_dim == 0) {
    if (y.is_empty()) {
      x.set_zero_dim_univ();
      return false;
    }
    else {
      return !x.is_empty();
    }
  }

  // If `y' is empty, the biggest enlargement for `x' is the universe.
  if (!y.minimize()) {
    Polyhedron ph(x.topology(), x.space_dim, UNIVERSE);
    m_swap(ph);
    return false;
  }

  // In its own nonempty context the universe is a valid simplification.
  // Handle aliasing before strong minimization can invalidate y's generators.
  if (&x == &y) {
    Polyhedron ph(x.topology(), x.space_dim, UNIVERSE);
    m_swap(ph);
    return true;
  }

  // If `x' is empty, the intersection is empty.
  if (!x.minimize()) {
    // Search for a constraint of `y' that is not a tautology.
    PPL_ASSERT(!y.has_pending_generators() && y.constraints_are_up_to_date());
    for (dimension_type i = y.con_sys.num_rows(); i-- > 0; ) {
      const Constraint& y_con_sys_i = y.con_sys[i];
      if (!y_con_sys_i.is_tautological()) {
        // Found: we obtain a constraint `c' contradicting the one we
        // found, and assign to `x' the polyhedron `ph' with `c' as
        // the only constraint.
        Polyhedron ph(x.topology(), x.space_dim, UNIVERSE);
        const Linear_Expression le(y_con_sys_i.expression());
        switch (y_con_sys_i.type()) {
        case Constraint::EQUALITY:
          ph.refine_no_check(le == 1);
          break;
        case Constraint::NONSTRICT_INEQUALITY:
          ph.refine_no_check(le <= -1);
          break;
        case Constraint::STRICT_INEQUALITY:
          ph.refine_no_check(le == 0);
          break;
        }
        m_swap(ph);
        PPL_ASSERT_HEAVY(OK());
        return false;
      }
    }
    // `y' is the universe: `x' cannot be enlarged.
    return false;
  }

  // For NNC polyhedra, select from the strongly minimized constraints
  // (those returned by minimized_constraints()). A weakly minimized
  // system can contain strict inequalities combined with the epsilon
  // dimension; carrying them into the result can make it larger than
  // the minimized constraint system of `x' (not a simplification).
  if (!x.is_necessarily_closed()) {
    (void) x.strongly_minimize_constraints();
  }

  PPL_ASSERT(x.constraints_are_minimized()
         && !x.has_something_pending()
         && y.generators_are_minimized()
         && !y.has_something_pending());
  const Constraint_System& x_cs = x.con_sys;
  const dimension_type x_cs_num_rows = x_cs.num_rows();
  const Generator_System& y_gs = y.gen_sys;

  // Record into `redundant_by_y' the info about which constraints of
  // `x' are redundant in the context `y'.  Count the number of
  // redundancies found.
  std::vector<bool> redundant_by_y(x_cs_num_rows, false);
  dimension_type num_redundant_by_y = 0;
  for (dimension_type i = 0; i < x_cs_num_rows; ++i) {
    if (y_gs.satisfied_by_all_generators(x_cs[i])) {
      redundant_by_y[i] = true;
      ++num_redundant_by_y;
    }
  }

  Constraint_System result_cs;

  if (num_redundant_by_y < x_cs_num_rows) {
    // Some constraints were not identified as redundant (yet?).
    Constraint_System& y_cs = y.con_sys;
    const dimension_type y_cs_num_rows = y_cs.num_rows();
    // Compute into `z' the minimized intersection of `x' and `y'.
    const bool x_first = (x_cs_num_rows > y_cs_num_rows);
    Polyhedron z(x_first ? x : y);
    if (x_first) {
      z.add_constraints(y_cs);
    }
    else {
      // Only copy (and then recycle) the non-redundant constraints.
      Constraint_System tmp_cs;
      for (dimension_type i = 0; i < x_cs_num_rows; ++i) {
        if (!redundant_by_y[i]) {
          tmp_cs.insert(x_cs[i]);
        }
      }
      z.add_recycled_constraints(tmp_cs);
    }
    if (!z.minimize()) {
      // For necessarily closed polyhedra, the objective function is
      // the default, zero.  Moreover, the default maximization mode is
      // OK, since we are only interested in satisfiability.
      MIP_Problem lp;
      if (x.is_necessarily_closed()) {
        lp.add_space_dimensions_and_embed(x.space_dim);
        lp.add_constraints(y_cs);
      }
      else {
        // KLUDGE: temporarily mark `y_cs' if it was necessarily
        // closed, so that we can interpret the epsilon dimension as a
        // standard dimension. Be careful to reset the topology of `cs'
        // even on exceptional execution path.
        y_cs.mark_as_necessarily_closed();
        try {
          lp.add_space_dimensions_and_embed(x.space_dim+1);
          lp.add_constraints(y_cs);
          y_cs.mark_as_not_necessarily_closed();
        }
        catch (...) {
          y_cs.mark_as_not_necessarily_closed();
          throw;
        }
        // For not necessarily closed polyhedra, we maximize the
        // epsilon dimension as we want to rule out the possibility
        // that all solutions have epsilon = 0.  We are in this case
        // if and only if the maximal value for epsilon is 0.
        lp.set_objective_function(Variable(x.space_dim));
      }
      // We apply the following heuristics here: constraints of `x' that
      // are not made redundant by `y' are added to `lp' depending on
      // the number of generators of `y' they rule out (the more generators
      // they rule out, the sooner they are added).  Of course, as soon
      // as `lp' becomes unsatisfiable, we stop adding.
      std::vector<Ruled_Out_Pair>
        ruled_out_vec(x_cs_num_rows - num_redundant_by_y);
      for (dimension_type i = 0, j = 0; i < x_cs_num_rows; ++i) {
        if (!redundant_by_y[i]) {
          const Constraint& c = x_cs[i];
          const Topology_Adjusted_Scalar_Product_Sign sps(c);
          dimension_type num_ruled_out_generators = 0;
          for (const Generator& g : std::as_const(y_gs)) {
            const int sp_sign = sps(g, c);
            if (x.is_necessarily_closed()) {
              if (g.is_line()) {
                // Lines must saturate the constraint.
                if (sp_sign != 0) {
                  goto ruled_out;
                }
              }
              else {
                // `g' is either a ray, a point or a closure point.
                if (c.is_inequality()) {
                  // `c' is a non-strict inequality.
                  if (sp_sign < 0) {
                    goto ruled_out;
                  }
                }
                else {
                  // `c' is an equality.
                  if (sp_sign != 0) {
                    goto ruled_out;
                  }
                }
              }
            }
            else {
              // The topology is not necessarily closed.
              switch (g.type()) {
              case Generator::LINE:
                // Lines must saturate the constraint.
                if (sp_sign != 0) {
                  goto ruled_out;
                }
                break;
              case Generator::POINT:
                // Have to perform the special test when dealing with
                // a strict inequality.
                switch (c.type()) {
                case Constraint::EQUALITY:
                  if (sp_sign != 0) {
                    goto ruled_out;
                  }
                  break;
                case Constraint::NONSTRICT_INEQUALITY:
                  if (sp_sign < 0) {
                    goto ruled_out;
                  }
                  break;
                case Constraint::STRICT_INEQUALITY:
                  if (sp_sign <= 0) {
                    goto ruled_out;
                  }
                  break;
                }
                break;
              case Generator::RAY: // Fall through.
              case Generator::CLOSURE_POINT:
                if (c.is_inequality()) {
                  // Constraint `c' is either a strict or a non-strict
                  // inequality.
                  if (sp_sign < 0) {
                    goto ruled_out;
                  }
                }
                else {
                  // Constraint `c' is an equality.
                  if (sp_sign != 0) {
                    goto ruled_out;
                  }
                }
                break;
              }
            }
            // If we reach this point, `g' satisfies `c'.
            continue;
          ruled_out:
            ++num_ruled_out_generators;
          }
          ruled_out_vec[j].constraint_index = i;
          ruled_out_vec[j].num_ruled_out = num_ruled_out_generators;
          ++j;
        }
      }
      std::sort(ruled_out_vec.begin(), ruled_out_vec.end(),
                Ruled_Out_Less_Than());

      for (const auto& ruled_out : std::as_const(ruled_out_vec)) {
        Constraint& c = x.con_sys.sys.rows[ruled_out.constraint_index];
        result_cs.insert(c);
        if (x.is_necessarily_closed()) {
          lp.add_constraint(c);
        }
        else {
          // KLUDGE: temporarily mark `c' as if it was necessarily
          // closed, so that we can interpret the epsilon dimension as a
          // standard dimension.  Be careful to reset the topology of `c'
          // also on exceptional execution paths.
          c.mark_as_necessarily_closed();
          try {
            lp.add_constraint(c);
            c.mark_as_not_necessarily_closed();
          }
          catch (...) {
            c.mark_as_not_necessarily_closed();
            throw;
          }
        }
        const MIP_Problem_Status lp_status = lp.solve();
        switch (lp_status) {
        case UNFEASIBLE_MIP_PROBLEM:
          break;
        case OPTIMIZED_MIP_PROBLEM:
          if (x.is_necessarily_closed()) {
            continue;
          }
          else {
            Coefficient num;
            Coefficient den;
            lp.optimal_value(num, den);
            if (num != 0) {
              continue;
            }
          }
          break;
        default:
          PPL_UNREACHABLE;
        }
        Polyhedron result_ph(x.topology(), x.space_dim, UNIVERSE);
        result_ph.add_constraints(result_cs);
        swap(x, result_ph);
        PPL_ASSERT_HEAVY(x.OK());
        return false;
      }
      // Cannot exit from here.
      PPL_UNREACHABLE;
    }
    else {
      // Here `z' is not empty and minimized.
      PPL_ASSERT(z.constraints_are_minimized()
             && z.generators_are_minimized()
             && !z.has_something_pending());
      const Constraint_System& z_cs = z.con_sys;
      const Generator_System& z_gs = z.gen_sys;
      const dimension_type z_gs_num_rows = z_gs.num_rows();

      // Compute the number of equalities in x_cs, y_cs and z_cs
      // (exploiting minimal form knowledge).
      dimension_type x_cs_num_eq = 0;
      while (x_cs[x_cs_num_eq].is_equality()) {
        ++x_cs_num_eq;
      }
      dimension_type y_cs_num_eq = 0;
      while (y_cs[y_cs_num_eq].is_equality()) {
        ++y_cs_num_eq;
      }
      dimension_type z_cs_num_eq = 0;
      while (z_cs[z_cs_num_eq].is_equality()) {
        ++z_cs_num_eq;
      }
      PPL_ASSERT(x_cs_num_eq <= z_cs_num_eq && y_cs_num_eq <= z_cs_num_eq);

      // Identify non-redundant equalities.
      Constraint_System non_redundant_eq;
      dimension_type num_non_redundant_eq = 0;
      const dimension_type needed_non_redundant_eq = z_cs_num_eq - y_cs_num_eq;
      Constraint_System eqs(x.topology());
      if (needed_non_redundant_eq > 0) {
        // Populate eqs with the equalities from y.
        for (dimension_type i = 0; i < y_cs_num_eq; ++i) {
          eqs.insert(y_cs[i]);
        }
        // Try to find another `needed_non_redundant_eq' linear independent
        // equalities among those from x.
        for (dimension_type i = 0; i < x_cs_num_eq; ++i) {
          const Constraint& x_cs_i = x_cs[i];
          if (add_to_system_and_check_independence(eqs, x_cs_i)) {
            // x_cs_i is linear independent.
            non_redundant_eq.insert(x_cs_i);
            ++num_non_redundant_eq;
            if (num_non_redundant_eq == needed_non_redundant_eq) {
              // Already found all the needed equalities.
              break;
            }
          }
        }
        // NOTE: if num_non_redundant_eq < needed_non_redundant_eq
        // then we haven't found all the needed equalities yet:
        // this means that some inequalities from x actually holds
        // as "masked" equalities in the context of y.
        PPL_ASSERT(eqs.num_rows() <= z_cs_num_eq);
        PPL_ASSERT(num_non_redundant_eq <= needed_non_redundant_eq);
        PPL_ASSERT(z_cs_num_eq - eqs.num_rows()
               == needed_non_redundant_eq - num_non_redundant_eq);
      }

      // Identify non-redundant inequalities.
      // Avoid useless copies (no modifications are needed).
      std::vector<const Constraint*> non_redundant_ineq_p;
      // Fill non_redundant_ineq_p with (pointers to) inequalities
      // from y_cs ...
      for (dimension_type i = y_cs_num_eq; i < y_cs_num_rows; ++i) {
        non_redundant_ineq_p.push_back(&y_cs[i]);
      }
      // ... and (pointers to) non-redundant inequalities from x_cs.
      for (dimension_type i = x_cs_num_eq; i < x_cs_num_rows; ++i) {
        if (!redundant_by_y[i]) {
          non_redundant_ineq_p.push_back(&x_cs[i]);
        }
      }
      const dimension_type non_redundant_ineq_p_size
        = non_redundant_ineq_p.size();
      const dimension_type y_cs_num_ineq = y_cs_num_rows - y_cs_num_eq;

      // The equalities of x and y fix the affine hull of z unless some
      // inequalities are tight on the whole of z (masked equalities).
      const bool masked_equalities_needed
        = (num_non_redundant_eq < needed_non_redundant_eq);

      // Compute saturation info.
      const dimension_type sat_num_rows = non_redundant_ineq_p_size;
      Bit_Matrix sat(sat_num_rows, z_gs_num_rows);
      for (dimension_type i = sat_num_rows; i-- > 0; ) {
        const Constraint& non_redundant_ineq_i = *(non_redundant_ineq_p[i]);
        Bit_Row& sat_i = sat[i];
        for (dimension_type j = z_gs_num_rows; j-- > 0; ) {
          if (Scalar_Products::sign(non_redundant_ineq_i, z_gs[j]) != 0) {
            sat_i.set(j);
          }
        }
        if (sat_i.empty() && masked_equalities_needed) {
          // `non_redundant_ineq_i' is tight on z, i.e., it is masking
          // an equality.  Count the rank of the equalities found so far.
          if (num_non_redundant_eq < needed_non_redundant_eq) {
            Constraint masked_eq = non_redundant_ineq_i;
            masked_eq.set_is_line_or_equality();
            masked_eq.sign_normalize();
            if (add_to_system_and_check_independence(eqs, masked_eq)) {
              ++num_non_redundant_eq;
            }
          }
          // The affine hull of z is defined by the equalities of x and y
          // together with ALL the inequalities that are tight on z: the
          // opposite of a masked inequality may only follow from other
          // tight inequalities.  Keeping just a rank-increasing subset
          // of them does not preserve the meet with the context, so keep
          // every tight inequality of x (those of y come with the context).
          if (i >= y_cs_num_ineq) {
            non_redundant_eq.insert(non_redundant_ineq_i);
          }
        }
      }
      // Here we have already found all the needed (masked) equalities.
      PPL_ASSERT(num_non_redundant_eq == needed_non_redundant_eq);

      drop_redundant_inequalities(non_redundant_ineq_p, x.topology(),
                                  sat, z_cs_num_eq);

      // Place the non-redundant (masked) equalities into result_cs.
      swap(result_cs, non_redundant_eq);
      // Add to result_cs the non-redundant inequalities from x_cs,
      // i.e., those having indices no smaller than y_cs_num_ineq.
      for (dimension_type i = y_cs_num_ineq;
           i < non_redundant_ineq_p_size;
           ++i) {
        if (non_redundant_ineq_p[i] != nullptr) {
          result_cs.insert(*non_redundant_ineq_p[i]);
        }
      }
    }
  }

  Polyhedron result_ph(x.topology(), x.space_dim, UNIVERSE);
  result_ph.add_recycled_constraints(result_cs);
  swap(x, result_ph);
  PPL_ASSERT_HEAVY(x.OK());
  return true;
}

void
PPL::Polyhedron::poly_hull_assign(const Polyhedron& y) {
  Polyhedron& x = *this;
  // Topology compatibility check.
  if (x.topology() != y.topology()) {
    throw_topology_incompatible("poly_hull_assign(y)", "y", y);
  }
  // Dimension-compatibility check.
  if (x.space_dim != y.space_dim) {
    throw_dimension_incompatible("poly_hull_assign(y)", "y", y);
  }

  // The poly-hull of a polyhedron `p' with an empty polyhedron is `p'.
  if (&x == &y || y.marked_empty()) {
    return;
  }
  if (x.marked_empty()) {
    x = y;
    return;
  }

  // If both polyhedra are zero-dimensional,
  // then at this point they are necessarily universe polyhedra,
  // so that their poly-hull is the universe polyhedron too.
  if (x.space_dim == 0) {
    return;
  }

  // A current description is complete only if the opposite one has no
  // pending changes. Compare the complete stored rows, including any suffix
  // pending in the description being compared, without normalizing either.
  if (x.generators_are_up_to_date() && y.generators_are_up_to_date()
      && !x.has_pending_constraints() && !y.has_pending_constraints()
      && x.gen_sys.first_pending_row() == y.gen_sys.first_pending_row()
      && std::ranges::equal(x.gen_sys.sys, y.gen_sys.sys,
                            &Generator::is_equal_to)) {
    return;
  }
  if (x.constraints_are_up_to_date() && y.constraints_are_up_to_date()
      && !x.has_pending_generators() && !y.has_pending_generators()
      && x.con_sys.first_pending_row() == y.con_sys.first_pending_row()
      && std::ranges::equal(x.con_sys.sys, y.con_sys.sys,
                            &Constraint::is_equal_to)) {
    return;
  }

  // Both systems of generators have to be up-to-date,
  // possibly having pending generators.
  if ((x.has_pending_constraints() && !x.process_pending_constraints())
      || (!x.generators_are_up_to_date() && !x.update_generators())) {
    // Discovered `x' empty when updating generators.
    x = y;
    return;
  }
  if ((y.has_pending_constraints() && !y.process_pending_constraints())
      || (!y.generators_are_up_to_date() && !y.update_generators())) {
    // Discovered `y' empty when updating generators.
    return;
  }
  // Here both systems are up-to-date and possibly have pending generators
  // (but they cannot have pending constraints).
  PPL_ASSERT(!x.has_pending_constraints() && x.generators_are_up_to_date());
  PPL_ASSERT(!y.has_pending_constraints() && y.generators_are_up_to_date());

  // If `x' can support pending generators,
  // the generators of `y' are added as pending generators of `x'.
  if (x.can_have_something_pending()) {
    x.gen_sys.insert_pending(y.gen_sys);
    x.set_generators_pending();
  }
  else {
    // `x' cannot support pending generators.
    // If both generator systems are (fully) sorted, then we can merge
    // them; otherwise we simply add the second to the first.
    if (x.gen_sys.is_sorted()
        && y.gen_sys.is_sorted() && !y.has_pending_generators()) {
      x.gen_sys.merge_rows_assign(y.gen_sys);
    }
    else {
      x.gen_sys.insert(y.gen_sys);
    }
    // Constraints are no longer up-to-date
    // and generators are no longer minimized.
    x.clear_constraints_up_to_date();
    x.clear_generators_minimized();
  }
  // At this point both `x' and `y' are not empty.
  PPL_ASSERT_HEAVY(x.OK(true) && y.OK(true));
}

void
PPL::Polyhedron::poly_difference_assign(const Polyhedron& y) {
  Polyhedron& x = *this;
  // Topology compatibility check.
  if (x.topology() != y.topology()) {
    throw_topology_incompatible("poly_difference_assign(y)", "y", y);
  // Dimension-compatibility check.
  }
  if (x.space_dim != y.space_dim) {
    throw_dimension_incompatible("poly_difference_assign(y)", "y", y);
  }

  // The difference of a polyhedron `p' and an empty polyhedron is `p'.
  if (y.marked_empty()) {
    return;
  }
  // The difference of an empty polyhedron and of a polyhedron `p' is empty.
  if (x.marked_empty()) {
    return;
  }

  // If both polyhedra are zero-dimensional,
  // then at this point they are necessarily universe polyhedra,
  // so that their difference is empty.
  if (x.space_dim == 0) {
    x.set_empty();
    return;
  }

  // Build the representable difference from constraint complements.
  // The implication test below must precede closing a complement, or
  // closed polyhedra could gain spurious boundary points.

  if (y.contains(x)) {
    x.set_empty();
    return;
  }

  // Being lazy here is only harmful.
  // `minimize()' will process any pending constraints or generators.
  if (!y.minimize()) {
    return;
  }
  (void) x.minimize();

  Polyhedron new_polyhedron(topology(), x.space_dim, EMPTY);

  const Constraint_System& y_cs = y.constraints();
  for (const Constraint& c : std::as_const(y_cs)) {
    PPL_ASSERT(!c.is_tautological());
    PPL_ASSERT(!c.is_inconsistent());
    // If the polyhedron `x' is included in the polyhedron defined by
    // `c', then `c' can be skipped, as adding its complement to `x'
    // would result in the empty polyhedron.  Moreover, if we operate
    // on C-polyhedra and `c' is a non-strict inequality, c _must_ be
    // skipped for otherwise we would obtain a result that is less
    // precise than the poly-difference.
    if (x.relation_with(c).implies(Poly_Con_Relation::is_included())) {
      continue;
    }
    Polyhedron z = x;
    const Linear_Expression e(c.expression());
    switch (c.type()) {
    case Constraint::NONSTRICT_INEQUALITY:
      if (is_necessarily_closed()) {
        z.refine_no_check(e <= 0);
      }
      else {
        z.refine_no_check(e < 0);
      }
      break;
    case Constraint::STRICT_INEQUALITY:
      z.refine_no_check(e <= 0);
      break;
    case Constraint::EQUALITY:
      if (is_necessarily_closed()) {
        // We have already filtered out the case
        // when `x' is included in `y': the result is `x'.
        return;
      }
      else {
        Polyhedron w = x;
        w.refine_no_check(e < 0);
        new_polyhedron.poly_hull_assign(w);
        z.refine_no_check(e > 0);
      }
      break;
    }
    new_polyhedron.poly_hull_assign(z);
  }
  m_swap(new_polyhedron);

  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::
affine_image(const Variable var,
             const Linear_Expression& expr,
             Coefficient_traits::const_reference denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("affine_image(v, e, d)", "d == 0");
  }
  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  if (space_dim < expr.space_dimension()) {
    throw_dimension_incompatible("affine_image(v, e, d)", "e", expr);
  // `var' should be one of the dimensions of the polyhedron.
  }
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dim < var_space_dim) {
    throw_dimension_incompatible("affine_image(v, e, d)", "v", var);
  }
  if (marked_empty()) {
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
  working_denominator = denominator;

  if (expr.coefficient(var) != 0) {
    // The transformation is invertible:
    // minimality and saturators are preserved, so that
    // pending rows, if present, are correctly handled.
    if (generators_are_up_to_date()) {
      // Generator_System::affine_image() requires the third argument
      // to be a positive Coefficient.
      if (working_denominator > 0) {
        gen_sys.affine_image(var, expr, working_denominator);
      }
      else {
        gen_sys.affine_image(var, -expr, -working_denominator);
      }
    }
    if (constraints_are_up_to_date()) {
      // To build the inverse transformation,
      // after copying and negating `expr',
      // we exchange the roles of `expr[var_space_dim]' and `denominator'.
      Linear_Expression inverse;
      Coefficient_traits::const_reference c = expr.coefficient(var);
      if (c > 0) {
        inverse = -expr;
        inverse.set_coefficient(var, working_denominator);
        con_sys.affine_preimage(var, inverse, c);
      }
      else {
        // The new denominator is negative: we negate everything once
        // more, as Constraint_System::affine_preimage() requires the
        // third argument to be positive.
        inverse = expr;
        inverse.set_coefficient(var, -working_denominator);
        con_sys.affine_preimage(var, inverse, -c);
      }
    }
  }
  else {
    // The transformation is not invertible.
    // We need an up-to-date system of generators.
    if (has_something_pending()) {
      (void) remove_pending_to_obtain_generators();
    }
    else if (!generators_are_up_to_date()) {
      (void) minimize();
    }
    else {
      // The generator system is already current and neither kind of row is pending.
    }
    if (!marked_empty()) {
      // Generator_System::affine_image() requires the third argument
      // to be a positive Coefficient.
      if (working_denominator > 0) {
        gen_sys.affine_image(var, expr, working_denominator);
      }
      else {
        gen_sys.affine_image(var, -expr, -working_denominator);
      }

      clear_constraints_up_to_date();
      clear_generators_minimized();
      clear_sat_c_up_to_date();
      clear_sat_g_up_to_date();
    }
  }
  PPL_ASSERT_HEAVY(OK());
}


void
PPL::Polyhedron::
affine_preimage(const Variable var,
                const Linear_Expression& expr,
                Coefficient_traits::const_reference denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("affine_preimage(v, e, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  if (space_dim < expr.space_dimension()) {
    throw_dimension_incompatible("affine_preimage(v, e, d)", "e", expr);
  // `var' should be one of the dimensions of the polyhedron.
  }
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dim < var_space_dim) {
    throw_dimension_incompatible("affine_preimage(v, e, d)", "v", var);
  }

  if (marked_empty()) {
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
  working_denominator = denominator;

  if (expr.coefficient(var) != 0) {
    // The transformation is invertible:
    // minimality and saturators are preserved.
    if (constraints_are_up_to_date()) {
      // Constraint_System::affine_preimage() requires the third argument
      // to be a positive Coefficient.
      if (working_denominator > 0) {
        con_sys.affine_preimage(var, expr, working_denominator);
      }
      else {
        con_sys.affine_preimage(var, -expr, -working_denominator);
      }
    }
    if (generators_are_up_to_date()) {
      // To build the inverse transformation,
      // after copying and negating `expr',
      // we exchange the roles of `expr[var_space_dim]' and `denominator'.
      Linear_Expression inverse;
      Coefficient_traits::const_reference c = expr.coefficient(var);
      if (c > 0) {
        inverse = -expr;
        inverse.set_coefficient(var, working_denominator);
        gen_sys.affine_image(var, inverse, c);
      }
      else {
        // The new denominator is negative:
        // we negate everything once more, as Generator_System::affine_image()
        // requires the third argument to be positive.
        inverse = expr;
        inverse.set_coefficient(var, -working_denominator);
        gen_sys.affine_image(var, inverse, -c);
      }
    }
  }
  else {
    // The transformation is not invertible.
    // We need an up-to-date system of constraints.
    if (has_something_pending()) {
      remove_pending_to_obtain_constraints();
    }
    else if (!constraints_are_up_to_date()) {
      (void) minimize();
    }
    else {
      // The constraint system is already current and neither kind of row is pending.
    }
    // Constraint_System::affine_preimage() requires the third argument
    // to be a positive Coefficient.
    if (working_denominator > 0) {
      con_sys.affine_preimage(var, expr, working_denominator);
    }
    else {
      con_sys.affine_preimage(var, -expr, -working_denominator);
    }
    // Generators, minimality and saturators are no longer valid.
    clear_generators_up_to_date();
    clear_constraints_minimized();
    clear_sat_c_up_to_date();
    clear_sat_g_up_to_date();
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::
bounded_affine_image(const Variable var,
                     const Linear_Expression& lb_expr,
                     const Linear_Expression& ub_expr,
                     Coefficient_traits::const_reference denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("bounded_affine_image(v, lb, ub, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // `var' should be one of the dimensions of the polyhedron.
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dim < var_space_dim) {
    throw_dimension_incompatible("bounded_affine_image(v, lb, ub, d)",
                                 "v", var);
  }
  // The dimension of `lb_expr' and `ub_expr' should not be
  // greater than the dimension of `*this'.
  const dimension_type lb_space_dim = lb_expr.space_dimension();
  if (space_dim < lb_space_dim) {
    throw_dimension_incompatible("bounded_affine_image(v, lb, ub, d)",
                                 "lb", lb_expr);
  }
  const dimension_type ub_space_dim = ub_expr.space_dimension();
  if (space_dim < ub_space_dim) {
    throw_dimension_incompatible("bounded_affine_image(v, lb, ub, d)",
                                 "ub", ub_expr);
  }

  // Any image of an empty polyhedron is empty.
  if (marked_empty()) {
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
  working_denominator = denominator;

  // Check whether `var' occurs in `lb_expr' and/or `ub_expr'.
  if (lb_expr.coefficient(var) == 0) {
    // Here `var' may only occur in `ub_expr'.
    generalized_affine_image(var,
                             LESS_OR_EQUAL,
                             ub_expr,
                             working_denominator);
    if (marked_empty()) {
      return;
    }
    if (working_denominator > 0) {
      refine_no_check(lb_expr <= working_denominator*var);
    }
    else {
      refine_no_check(working_denominator*var <= lb_expr);
    }
  }
  else if (ub_expr.coefficient(var) == 0) {
    // Here `var' only occurs in `lb_expr'.
    generalized_affine_image(var,
                             GREATER_OR_EQUAL,
                             lb_expr,
                             working_denominator);
    if (marked_empty()) {
      return;
    }
    if (working_denominator > 0) {
      refine_no_check(working_denominator*var <= ub_expr);
    }
    else {
      refine_no_check(ub_expr <= working_denominator*var);
    }
  }
  else {
    // Here `var' occurs in both `lb_expr' and `ub_expr'.
    // To ease the computation, we add an additional dimension.
    const Variable new_var(space_dim);
    add_space_dimensions_and_embed(dimension_type{1});
    // Constrain the new dimension to be equal to `ub_expr'.
    refine_no_check(working_denominator*new_var == ub_expr);
    // Apply the affine lower bound.
    generalized_affine_image(var,
                             GREATER_OR_EQUAL,
                             lb_expr,
                             working_denominator);
    if (!marked_empty()) {
      // Now apply the affine upper bound, as recorded in `new_var'.
      refine_no_check(new_var >= var);
    }
    // Remove the temporarily added dimension.
    remove_higher_space_dimensions(space_dim-1);
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::
bounded_affine_preimage(const Variable var,
                        const Linear_Expression& lb_expr,
                        const Linear_Expression& ub_expr,
                        Coefficient_traits::const_reference denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("bounded_affine_preimage(v, lb, ub, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // `var' should be one of the dimensions of the polyhedron.
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dim < var_space_dim) {
    throw_dimension_incompatible("bounded_affine_preimage(v, lb, ub, d)",
                                 "v", var);
  }
  // The dimension of `lb_expr' and `ub_expr' should not be
  // greater than the dimension of `*this'.
  const dimension_type lb_space_dim = lb_expr.space_dimension();
  if (space_dim < lb_space_dim) {
    throw_dimension_incompatible("bounded_affine_preimage(v, lb, ub, d)",
                                 "lb", lb_expr);
  }
  const dimension_type ub_space_dim = ub_expr.space_dimension();
  if (space_dim < ub_space_dim) {
    throw_dimension_incompatible("bounded_affine_preimage(v, lb, ub, d)",
                                 "ub", ub_expr);
  }

  // Any preimage of an empty polyhedron is empty.
  if (marked_empty()) {
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
  working_denominator = denominator;

  // Check whether `var' occurs in neither `lb_expr' nor `ub_expr'.
  if ((lb_expr.coefficient(var) == 0) && (ub_expr.coefficient(var) == 0)) {
    if (working_denominator > 0) {
      refine_no_check(lb_expr <= working_denominator*var);
      refine_no_check(working_denominator*var <= ub_expr);
    }
    else {
      refine_no_check(ub_expr <= working_denominator*var);
      refine_no_check(working_denominator*var <= lb_expr);
    }
    unconstrain(var);
  }
  else {
    // Here `var' occurs in `lb_expr' or `ub_expr'.
    // To ease the computation, add an additional dimension.
    const Variable new_var(space_dim);
    add_space_dimensions_and_embed(dimension_type{1});

    // Swap dimensions `var' and `new_var'.
    if (constraints_are_up_to_date()) {
      con_sys.swap_space_dimensions(var, new_var);
    }
    if (generators_are_up_to_date()) {
      gen_sys.swap_space_dimensions(var, new_var);
    }

    // Constrain the new dimension as dictated by `lb_expr' and `ub_expr'.
    // (we force minimization because we will need the generators).
    if (working_denominator > 0) {
      refine_no_check(lb_expr <= working_denominator*new_var);
      refine_no_check(working_denominator*new_var <= ub_expr);
    }
    else {
      refine_no_check(ub_expr <= working_denominator*new_var);
      refine_no_check(working_denominator*new_var <= lb_expr);
    }
    // Remove the temporarily added dimension.
    remove_higher_space_dimensions(space_dim-1);
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::
generalized_affine_image(const Variable var,
                         const Relation_Symbol relsym,
                         const Linear_Expression& expr,
                         Coefficient_traits::const_reference denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("generalized_affine_image(v, r, e, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  if (space_dim < expr.space_dimension()) {
    throw_dimension_incompatible("generalized_affine_image(v, r, e, d)",
                                 "e", expr);
  }
  // `var' should be one of the dimensions of the polyhedron.
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dim < var_space_dim) {
    throw_dimension_incompatible("generalized_affine_image(v, r, e, d)",
                                 "v", var);
  }

  // Strict relation symbols are only admitted for NNC polyhedra.
  if (is_necessarily_closed()
      && ((relsym == LESS_THAN) || (relsym == GREATER_THAN))) {
    throw_invalid_argument("generalized_affine_image(v, r, e, d)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_image(v, r, e, d)",
                           "r is the disequality relation symbol");
  }

  // First compute the affine image.
  affine_image(var, expr, denominator);

  if (relsym == EQUAL) {
    // The affine relation is indeed an affine function.
    return;
  }
  // Any image of an empty polyhedron is empty.
  // Note: DO check for emptiness here, as we will later add a ray.
  if (is_empty()) {
    return;
  }

  switch (relsym) {
  case LESS_OR_EQUAL:
    add_generator(ray(-var));
    break;
  case GREATER_OR_EQUAL:
    add_generator(ray(var));
    break;
  case LESS_THAN: // Fall through.
  case GREATER_THAN:
    {
      // The relation symbol is strict.
      PPL_ASSERT(!is_necessarily_closed());
      // While adding the ray, we minimize the generators
      // in order to avoid adding too many redundant generators later.
      add_generator(ray((relsym == GREATER_THAN) ? var : -var));
      (void) minimize();

      // We split each point of the generator system into two generators:
      // a closure point, having the same coordinates of the given point,
      // and another point, having the same coordinates for all but the
      // `var' dimension, which is displaced along the direction of the
      // newly introduced ray.
      for (dimension_type i = gen_sys.num_rows(); i-- > 0; ) {
        const Generator& gen_i = gen_sys.sys.rows[i];
        if (gen_i.is_point()) {
          // Add a copy of `gen_i' at the end of the system.
          // Note: copying is really meant, to avoid undefined behavior.
          gen_sys.sys.rows.push_back(Generator(gen_i));
          // Note: (re-)compute references (invalidated by push_back).
          Generator& old_gen = gen_sys.sys.rows[i];
          Generator& new_gen = gen_sys.sys.rows.back();
          // Transform `old_gen' into a closure point.
          old_gen.set_epsilon_coefficient(Coefficient_zero());
          old_gen.expr.normalize();
          PPL_ASSERT(old_gen.OK());
          // Displace `new_gen' by `var' (i.e., along the new ray).
          if (relsym == GREATER_THAN) {
            new_gen.expr += var;
          }
          else {
            new_gen.expr -= var;
          }
          new_gen.expr.normalize();
          PPL_ASSERT(new_gen.OK());
        }
      }
      // Sortedness no longer hold.
      gen_sys.set_sorted(false);
      gen_sys.unset_pending_rows();
      PPL_ASSERT(gen_sys.sys.OK());

      clear_constraints_up_to_date();
      clear_generators_minimized();
      clear_sat_c_up_to_date();
      clear_sat_g_up_to_date();
    }
    break;
  default:
    // The EQUAL and NOT_EQUAL cases have been already dealt with.
    PPL_UNREACHABLE;
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::
generalized_affine_preimage(const Variable var,
                            const Relation_Symbol relsym,
                            const Linear_Expression& expr,
                            Coefficient_traits::const_reference denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("generalized_affine_preimage(v, r, e, d)",
                           "d == 0");
  }

  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  if (space_dim < expr.space_dimension()) {
    throw_dimension_incompatible("generalized_affine_preimage(v, r, e, d)",
                                 "e", expr);
  }
  // `var' should be one of the dimensions of the polyhedron.
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dim < var_space_dim) {
    throw_dimension_incompatible("generalized_affine_preimage(v, r, e, d)",
                                 "v", var);
  }

  // Strict relation symbols are only admitted for NNC polyhedra.
  if (is_necessarily_closed()
      && ((relsym == LESS_THAN) || (relsym == GREATER_THAN))) {
    throw_invalid_argument("generalized_affine_preimage(v, r, e, d)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_preimage(v, r, e, d)",
                           "r is the disequality relation symbol");
  }

  // Check whether the affine relation is indeed an affine function.
  if (relsym == EQUAL) {
    affine_preimage(var, expr, denominator);
    return;
  }

  // Compute the reversed relation symbol to simplify later coding.
  Relation_Symbol reversed_relsym{};
  switch (relsym) {
  case LESS_THAN:
    reversed_relsym = GREATER_THAN;
    break;
  case LESS_OR_EQUAL:
    reversed_relsym = GREATER_OR_EQUAL;
    break;
  case GREATER_OR_EQUAL:
    reversed_relsym = LESS_OR_EQUAL;
    break;
  case GREATER_THAN:
    reversed_relsym = LESS_THAN;
    break;
  default:
    // The EQUAL and NOT_EQUAL cases have been already dealt with.
    PPL_UNREACHABLE;
  }

  // Check whether the preimage of this affine relation can be easily
  // computed as the image of its inverse relation.
  const Coefficient& var_coefficient = expr.coefficient(var);
  if (var_coefficient != 0) {
    const Linear_Expression inverse_expr
      = expr - (denominator + var_coefficient) * var;
    PPL_DIRTY_TEMP_COEFFICIENT(inverse_denominator);
    neg_assign(inverse_denominator, var_coefficient);
    const Relation_Symbol inverse_relsym
      = (sgn(denominator) == sgn(inverse_denominator))
      ? relsym : reversed_relsym;
    generalized_affine_image(var, inverse_relsym, inverse_expr,
                             inverse_denominator);
    return;
  }

  if (marked_empty()) {
    return;
  }

  // Here `var_coefficient == 0', so that the preimage cannot
  // be easily computed by inverting the affine relation.
  // Shrink the polyhedron by adding the constraint induced
  // by the affine relation.
  const Relation_Symbol corrected_relsym
    = (denominator > 0) ? relsym : reversed_relsym;
  switch (corrected_relsym) {
  case LESS_THAN:
    refine_no_check(denominator*var < expr);
    break;
  case LESS_OR_EQUAL:
    refine_no_check(denominator*var <= expr);
    break;
  case GREATER_OR_EQUAL:
    refine_no_check(denominator*var >= expr);
    break;
  case GREATER_THAN:
    refine_no_check(denominator*var > expr);
    break;
  default:
    // The EQUAL and NOT_EQUAL cases have been already dealt with.
    PPL_UNREACHABLE;
  }
  unconstrain(var);
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::generalized_affine_image(const Linear_Expression& lhs,
                                          const Relation_Symbol relsym,
                                          const Linear_Expression& rhs) {
  // Dimension-compatibility checks.
  // The dimension of `lhs' should not be greater than the dimension
  // of `*this'.
  dimension_type lhs_space_dim = lhs.space_dimension();
  if (space_dim < lhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_image(e1, r, e2)",
                                 "e1", lhs);
  }
  // The dimension of `rhs' should not be greater than the dimension
  // of `*this'.
  const dimension_type rhs_space_dim = rhs.space_dimension();
  if (space_dim < rhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_image(e1, r, e2)",
                                 "e2", rhs);
  }

  // Strict relation symbols are only admitted for NNC polyhedra.
  if (is_necessarily_closed()
      && ((relsym == LESS_THAN) || (relsym == GREATER_THAN))) {
    throw_invalid_argument("generalized_affine_image(e1, r, e2)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_image(e1, r, e2)",
                           "r is the disequality relation symbol");
  }
  // Any image of an empty polyhedron is empty.
  if (marked_empty()) {
    return;
  }

  // Compute the actual space dimension of `lhs',
  // i.e., the highest dimension having a non-zero coefficient in `lhs'.
  lhs_space_dim = lhs.last_nonzero();

  // If all variables have a zero coefficient, then `lhs' is a constant:
  // we can simply add the constraint `lhs relsym rhs'.
  if (lhs_space_dim == 0) {
    switch (relsym) {
    case LESS_THAN:
      refine_no_check(lhs < rhs);
      break;
    case LESS_OR_EQUAL:
      refine_no_check(lhs <= rhs);
      break;
    case EQUAL:
      refine_no_check(lhs == rhs);
      break;
    case GREATER_OR_EQUAL:
      refine_no_check(lhs >= rhs);
      break;
    case GREATER_THAN:
      refine_no_check(lhs > rhs);
      break;
    case NOT_EQUAL:
      // The NOT_EQUAL case has been already dealt with.
      PPL_UNREACHABLE;
    }
    return;
  }

  // Gather in `new_lines' the collections of all the lines having
  // the direction of variables occurring in `lhs'.
  // While at it, check whether or not there exists a variable
  // occurring in both `lhs' and `rhs'.
  Generator_System new_lines;
  for (auto i = lhs.begin(), i_end = lhs.end();
       i != i_end; ++i) {
    new_lines.insert(line(i.variable()));
  }

  const dimension_type num_common_dims
    = std::min(lhs.space_dimension(), rhs.space_dimension());
  if (lhs.have_a_common_variable(rhs, Variable(dimension_type{0}), Variable(num_common_dims))) {
    // Some variables in `lhs' also occur in `rhs'.
    // To ease the computation, we add an additional dimension.
    const Variable new_var(space_dim);
    add_space_dimensions_and_embed(dimension_type{1});

    // Constrain the new dimension to be equal to the right hand side.
    // (check for emptiness because we will add lines).
    refine_no_check(new_var == rhs);
    if (!is_empty()) {
      // Existentially quantify the variables in the left hand side.
      add_recycled_generators(new_lines);

      // Constrain the new dimension so that it is related to
      // the left hand side as dictated by `relsym'
      // (we force minimization because we will need the generators).
      switch (relsym) {
      case LESS_THAN:
        refine_no_check(lhs < new_var);
        break;
      case LESS_OR_EQUAL:
        refine_no_check(lhs <= new_var);
        break;
      case EQUAL:
        refine_no_check(lhs == new_var);
        break;
      case GREATER_OR_EQUAL:
        refine_no_check(lhs >= new_var);
        break;
      case GREATER_THAN:
        refine_no_check(lhs > new_var);
        break;
      case NOT_EQUAL:
        // The NOT_EQUAL case has been already dealt with.
        PPL_UNREACHABLE;
      }
    }
    // Remove the temporarily added dimension.
    remove_higher_space_dimensions(space_dim-1);
  }
  else {
    // `lhs' and `rhs' variables are disjoint:
    // there is no need to add a further dimension.

    // Any image of an empty polyhedron is empty.
    // Note: DO check for emptiness here, as we will add lines.
    if (is_empty()) {
      return;
    }

    // Existentially quantify the variables in the left hand side.
    add_recycled_generators(new_lines);

    // Constrain the left hand side expression so that it is related to
    // the right hand side expression as dictated by `relsym'.
    switch (relsym) {
    case LESS_THAN:
      refine_no_check(lhs < rhs);
      break;
    case LESS_OR_EQUAL:
      refine_no_check(lhs <= rhs);
      break;
    case EQUAL:
      refine_no_check(lhs == rhs);
      break;
    case GREATER_OR_EQUAL:
      refine_no_check(lhs >= rhs);
      break;
    case GREATER_THAN:
      refine_no_check(lhs > rhs);
      break;
    case NOT_EQUAL:
      // The NOT_EQUAL case has been already dealt with.
      PPL_UNREACHABLE;
    }
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::generalized_affine_preimage(const Linear_Expression& lhs,
                                             const Relation_Symbol relsym,
                                             const Linear_Expression& rhs) {
  // Dimension-compatibility checks.
  // The dimension of `lhs' should not be greater than the dimension
  // of `*this'.
  dimension_type lhs_space_dim = lhs.space_dimension();
  if (space_dim < lhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_preimage(e1, r, e2)",
                                 "e1", lhs);
  }
  // The dimension of `rhs' should not be greater than the dimension
  // of `*this'.
  const dimension_type rhs_space_dim = rhs.space_dimension();
  if (space_dim < rhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_preimage(e1, r, e2)",
                                 "e2", rhs);
  }

  // Strict relation symbols are only admitted for NNC polyhedra.
  if (is_necessarily_closed()
      && ((relsym == LESS_THAN) || (relsym == GREATER_THAN))) {
    throw_invalid_argument("generalized_affine_preimage(e1, r, e2)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_preimage(e1, r, e2)",
                           "r is the disequality relation symbol");
  }
  // Any preimage of an empty polyhedron is empty.
  if (marked_empty()) {
    return;
  }

  // Compute the actual space dimension of `lhs',
  // i.e., the highest dimension having a non-zero coefficient in `lhs'.
  lhs_space_dim = lhs.last_nonzero();

  // If all variables have a zero coefficient, then `lhs' is a constant:
  // in this case, preimage and image happen to be the same.
  if (lhs_space_dim == 0) {
    generalized_affine_image(lhs, relsym, rhs);
    return;
  }

  // Gather in `new_lines' the collections of all the lines having
  // the direction of variables occurring in `lhs'.
  // While at it, check whether or not there exists a variable
  // occurring in both `lhs' and `rhs'.
  Generator_System new_lines;
  for (auto i = lhs.begin(), i_end = lhs.end();
       i != i_end; ++i) {
    new_lines.insert(line(i.variable()));
  }

  const dimension_type num_common_dims
    = std::min(lhs.space_dimension(), rhs.space_dimension());
  if (lhs.have_a_common_variable(rhs, Variable(dimension_type{0}), Variable(num_common_dims))) {
    // Some variables in `lhs' also occur in `rhs'.
    // To ease the computation, we add an additional dimension.
    const Variable new_var(space_dim);
    add_space_dimensions_and_embed(dimension_type{1});

    // Constrain the new dimension to be equal to `lhs'
    // (also check for emptiness because we have to add lines).
    refine_no_check(new_var == lhs);
    if (!is_empty()) {
      // Existentially quantify the variables in the left hand side.
      add_recycled_generators(new_lines);

      // Constrain the new dimension so that it is related to
      // the right hand side as dictated by `relsym'.
      switch (relsym) {
      case LESS_THAN:
        refine_no_check(new_var < rhs);
        break;
      case LESS_OR_EQUAL:
        refine_no_check(new_var <= rhs);
        break;
      case EQUAL:
        refine_no_check(new_var == rhs);
        break;
      case GREATER_OR_EQUAL:
        refine_no_check(new_var >= rhs);
        break;
      case GREATER_THAN:
        refine_no_check(new_var > rhs);
        break;
      case NOT_EQUAL:
        // The NOT_EQUAL case has been already dealt with.
        PPL_UNREACHABLE;
      }
    }
    // Remove the temporarily added dimension.
    remove_higher_space_dimensions(space_dim-1);
  }
  else {
    // `lhs' and `rhs' variables are disjoint:
    // there is no need to add a further dimension.

    // Constrain the left hand side expression so that it is related to
    // the right hand side expression as dictated by `relsym'.
    switch (relsym) {
    case LESS_THAN:
      refine_no_check(lhs < rhs);
      break;
    case LESS_OR_EQUAL:
      refine_no_check(lhs <= rhs);
      break;
    case EQUAL:
      refine_no_check(lhs == rhs);
      break;
    case GREATER_OR_EQUAL:
      refine_no_check(lhs >= rhs);
      break;
    case GREATER_THAN:
      refine_no_check(lhs > rhs);
      break;
    case NOT_EQUAL:
      // The NOT_EQUAL case has been already dealt with.
      PPL_UNREACHABLE;
    }
    // Any image of an empty polyhedron is empty.
    // Note: DO check for emptiness here, as we will add lines.
    if (is_empty()) {
      return;
    }
    // Existentially quantify all the variables occurring in `lhs'.
    add_recycled_generators(new_lines);
  }
  PPL_ASSERT_HEAVY(OK());
}

void
PPL::Polyhedron::time_elapse_assign(const Polyhedron& y) {
  Polyhedron& x = *this;
  // Topology compatibility check.
  if (x.topology() != y.topology()) {
    throw_topology_incompatible("time_elapse_assign(y)", "y", y);
  }
  // Dimension-compatibility checks.
  if (x.space_dim != y.space_dim) {
    throw_dimension_incompatible("time_elapse_assign(y)", "y", y);
  }

  // Dealing with the zero-dimensional case.
  if (x.space_dim == 0) {
    if (y.marked_empty()) {
      x.set_empty();
    }
    return;
  }

  // If either one of `x' or `y' is empty, the result is empty too.
  if (x.marked_empty() || y.marked_empty()
      || (x.has_pending_constraints() && !x.process_pending_constraints())
      || (!x.generators_are_up_to_date() && !x.update_generators())
      || (y.has_pending_constraints() && !y.process_pending_constraints())
      || (!y.generators_are_up_to_date() && !y.update_generators())) {
    x.set_empty();
    return;
  }

  // At this point both generator systems are up-to-date,
  // possibly containing pending generators.
  Generator_System gs = y.gen_sys;
  // Rows are rewritten below: sortedness inherited from y.gen_sys is lost.
  gs.set_sorted(false);
  const dimension_type old_gs_num_rows = gs.num_rows();
  dimension_type gs_num_rows = old_gs_num_rows;

  if (!x.is_necessarily_closed()) {
    // `x' and `y' are NNC polyhedra.
    for (dimension_type i = gs_num_rows; i-- > 0; ) {
      Generator& g = gs.sys.rows[i];
      switch (g.type()) {
      case Generator::POINT:
        // The points of `gs' can be erased,
        // since their role can be played by closure points.
        --gs_num_rows;
        swap(g, gs.sys.rows[gs_num_rows]);
        break;
      case Generator::CLOSURE_POINT:
        {
          // If it is the origin, erase it.
          if (g.expr.all_homogeneous_terms_are_zero()) {
            --gs_num_rows;
            swap(g, gs.sys.rows[gs_num_rows]);
          }
          // Otherwise, transform the closure point into a ray.
          else {
            g.expr.set_inhomogeneous_term(Coefficient_zero());
            // Enforce normalization.
            g.expr.normalize();
            PPL_ASSERT(g.OK());
          }
        }
        break;
      case Generator::RAY:
      case Generator::LINE:
        // For rays and lines, nothing to be done.
        break;
      }
    }
  }
  else {
    // `x' and `y' are C polyhedra.
    for (dimension_type i = gs_num_rows; i-- > 0; ) {
      // For rays and lines, nothing to be done.
      if (gs[i].is_point()) {
        Generator& p = gs.sys.rows[i];
        // If it is the origin, erase it.
        if (p.expression().all_homogeneous_terms_are_zero()) {
          --gs_num_rows;
          swap(p, gs.sys.rows[gs_num_rows]);
        }
        // Otherwise, transform the point into a ray.
        else {
          p.expr.set_inhomogeneous_term(Coefficient_zero());
          // Enforce normalization.
          p.expr.normalize();
          PPL_ASSERT(p.OK());
        }
      }
    }
  }
  // If it was present, erase the origin point or closure point,
  // which cannot be transformed into a valid ray or line.
  // For NNC polyhedra, also erase all the points of `gs',
  // whose role can be played by the closure points.
  // These have been previously moved to the end of `gs'.
  gs.sys.rows.resize(gs_num_rows);

  gs.unset_pending_rows();
  PPL_ASSERT(gs.sys.OK());

  // `gs' may now have no rows.
  // Namely, this happens when `y' was the singleton polyhedron
  // having the origin as the one and only point.
  // In such a case, the resulting polyhedron is equal to `x'.
  if (gs_num_rows == 0) {
    return;
  }
  // If the polyhedron can have something pending, we add `gs'
  // to `gen_sys' as pending rows
  if (x.can_have_something_pending()) {
    x.gen_sys.insert_pending(gs);
    x.set_generators_pending();
  }
  // Otherwise, the two systems are merged.
  // `Linear_System::merge_rows_assign()' requires both systems to be sorted.
  else {
    if (!x.gen_sys.is_sorted()) {
      x.gen_sys.sort_rows();
    }
    gs.sort_rows();
    x.gen_sys.merge_rows_assign(gs);
    // Only the system of generators is up-to-date.
    x.clear_constraints_up_to_date();
    x.clear_generators_minimized();
  }
  PPL_ASSERT_HEAVY(x.OK(true) && y.OK(true));
}

bool
PPL::Polyhedron::frequency(const Linear_Expression& expr,
                           Coefficient& freq_n, Coefficient& freq_d,
                           Coefficient& val_n, Coefficient& val_d) const {
  // The dimension of `expr' must be at most the dimension of *this.
  if (space_dim < expr.space_dimension()) {
    throw_dimension_incompatible("frequency(e, ...)", "e", expr);
  }

  // If the `expr' has a constant value, then the frequency
  // `freq_n' is 0. Otherwise the values for \p expr are not discrete
  // and we return false.

  // Space dimension is 0: if empty, then return false;
  // otherwise the frequency is 1 and the value is 0.
  if (space_dim == 0) {
    if (is_empty()) {
      return false;
    }
    freq_n = 0;
    freq_d = 1;
    val_n = expr.inhomogeneous_term();
    val_d = 1;
    return true;
  }

  // For an empty polyhedron, we simply return false.
  if (marked_empty()
      || (has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    return false;
  }

  // The polyhedron has updated, possibly pending generators.
  // The following loop will iterate through the generator
  // to see if `expr' has a constant value.
  PPL_DIRTY_TEMP(mpq_class, value);

  // True if we have no other candidate value to compare with.
  bool first_candidate = true;

  PPL_DIRTY_TEMP_COEFFICIENT(sp);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  for (dimension_type i = gen_sys.num_rows(); i-- > 0; ) {
    const Generator& gen_sys_i = gen_sys[i];
    Scalar_Products::homogeneous_assign(sp, expr, gen_sys_i);
    // Lines and rays in `*this' can cause `expr' to be non-constant.
    if (gen_sys_i.is_line_or_ray()) {
      const int sp_sign = sgn(sp);
      if (sp_sign != 0) {
        // `expr' is unbounded in `*this'.
        return false;
      }
    }
    else {
      // We have a point or a closure point.
      PPL_ASSERT(gen_sys_i.is_point() || gen_sys_i.is_closure_point());
      // Notice that we are ignoring the constant term in `expr' here.
      // We will add it to the value if there is a constant value.
      (void) assign_r(candidate.get_num(), sp, ROUND_NOT_NEEDED);
      (void) assign_r(candidate.get_den(), gen_sys_i.expr.inhomogeneous_term(), ROUND_NOT_NEEDED);
      candidate.canonicalize();
      if (first_candidate) {
        // We have a (new) candidate value.
        first_candidate = false;
        value = candidate;
      }
      else if (candidate != value) {
        return false;
      }
      else {
        // This generator yields the same constant value, so keep the existing candidate.
      }
    }
  }

  // Add in the constant term in `expr'.
  PPL_DIRTY_TEMP(mpz_class, n);
  (void) assign_r(n, expr.inhomogeneous_term(), ROUND_NOT_NEEDED);
  value += n;
  val_n = value.get_num();
  val_d = value.get_den();

  freq_n = 0;
  freq_d = 1;
  return true;
}

void
PPL::Polyhedron::topological_closure_assign() {
  // Necessarily closed polyhedra are trivially closed.
  if (is_necessarily_closed()) {
    return;
  }
  // Any empty or zero-dimensional polyhedron is closed.
  if (marked_empty() || (space_dim == 0)) {
    return;
  }

  // The computation can be done using constraints or generators.
  // If we use constraints, we will change them, so that having pending
  // constraints would be useless. If we use generators, we add generators,
  // so that having pending generators still makes sense.

  // Process any pending constraints.
  if (has_pending_constraints() && !process_pending_constraints()) {
    return;
  }

  // Use constraints only if they are available and
  // there are no pending generators.
  if (!has_pending_generators() && constraints_are_up_to_date()) {
    // Relaxing strict rows of an unsatisfiable NNC system can make it
    // satisfiable (e.g. A > 1, A <= 1): exclude emptiness first.
    if (con_sys.has_strict_inequalities() && !minimize()) {
      return;
    }
    bool changed = false;

    // Transform all strict inequalities into non-strict ones.
    for (dimension_type i = con_sys.num_rows(); i-- > 0; ) {
      Constraint& c = con_sys.sys.rows[i];
      if ((c.epsilon_coefficient() < 0) && !c.is_tautological()) {
        c.set_epsilon_coefficient(Coefficient_zero());
        // Enforce normalization.
        c.expr.normalize();
        PPL_ASSERT(c.OK());
        changed = true;
      }
    }

    PPL_ASSERT(con_sys.sys.OK());

    if (changed) {
      con_sys.insert(Constraint::epsilon_leq_one());
      con_sys.set_sorted(false);
      // After changing the system of constraints, the generators
      // are no longer up-to-date and the constraints are no longer
      // minimized.
      clear_generators_up_to_date();
      clear_constraints_minimized();
    }
  }
  else {
    // Here we use generators, possibly keeping constraints.
    PPL_ASSERT(generators_are_up_to_date());
    // Add the corresponding point to each closure point.
    gen_sys.add_corresponding_points();
    if (can_have_something_pending()) {
      set_generators_pending();
    }
    else {
      // We cannot have pending generators; this also implies
      // that generators may have lost their sortedness.
      gen_sys.set_sorted(false);
      gen_sys.unset_pending_rows();
      // Constraints are not up-to-date and generators are not minimized.
      clear_constraints_up_to_date();
      clear_generators_minimized();
    }
  }
  PPL_ASSERT_HEAVY(OK());
}

/*! \relates Parma_Polyhedra_Library::Polyhedron
    @satisfies PPL-SPEC-001331
*/
bool
PPL::operator==(const Polyhedron& x, const Polyhedron& y) {
  // Reject incompatible topology or dimensions, use a cached equivalence
  // answer when available, then prove both inclusions while respecting newly
  // discovered emptiness.
  // If the two polyhedra are topology-incompatible or dimension-incompatible,
  // then they cannot be the same polyhedron.
  if ((x.topology() != y.topology()) || (x.space_dim != y.space_dim)) {
    return false;
  }

  if (x.marked_empty()) {
    return y.is_empty();
  }
  else if (y.marked_empty()) {
    return x.is_empty();
  }
  else if (x.space_dim == 0) {
    return true;
  }
  else {
    // The remaining positive-dimensional case needs the equivalence tests below.
  }

  switch (x.quick_equivalence_test(y)) {
  case Polyhedron::TVB_TRUE:
    return true;
  case Polyhedron::TVB_FALSE:
    return false;
  default:
    if (x.is_included_in(y)) {
      if (x.marked_empty()) {
        return y.is_empty();
      }
      return y.is_included_in(x);
    }
    return false;
  }
}

bool
PPL::Polyhedron::contains(const Polyhedron& y) const {
  // Use cached equivalence and known emptiness before testing reverse inclusion;
  // refreshing descriptions can be part of determining semantic containment.
  const Polyhedron& x = *this;

  // Topology compatibility check.
  if (x.topology() != y.topology()) {
    throw_topology_incompatible("contains(y)", "y", y);
  }

  // Dimension-compatibility check.
  if (x.space_dim != y.space_dim) {
    throw_dimension_incompatible("contains(y)", "y", y);
  }

  if (y.marked_empty()) {
    return true;
  }
  else if (x.marked_empty()) {
    return y.is_empty();
  }
  else if (y.space_dim == 0) {
    return true;
  }
  else if (x.quick_equivalence_test(y) == Polyhedron::TVB_TRUE) {
    return true;
  }
  else {
    return y.is_included_in(x);
  }
}

bool
PPL::Polyhedron::is_disjoint_from(const Polyhedron& y) const {
  // A set intersects itself exactly when it is nonempty.
  if (this == &y) {
    return is_empty();
  }
  // Validate compatibility before returning a trivial set relation.
  if (marked_empty() || y.marked_empty() || space_dim == 0) {
    if (topology() != y.topology()) {
      throw_topology_incompatible("intersection_assign(y)", "y", y);
    }
    if (space_dim != y.space_dim) {
      throw_dimension_incompatible("intersection_assign(y)", "y", y);
    }
    return marked_empty() || y.marked_empty();
  }
  Polyhedron z = *this;
  z.intersection_assign(y);
  return z.is_empty();
}

/*! \brief
  Writes the complete polyhedral representation in its reloadable format.

  Includes the dimension, status, stored constraint and generator systems
  with their currency markers, and both saturation matrices. Does not
  minimize the polyhedron. Human-readable constraint output is a separate
  format.
*/
void
PPL::Polyhedron::ascii_dump(std::ostream& s) const {
  s << "space_dim " << space_dim << "\n";
  status.ascii_dump(s);
  s << "\ncon_sys ("
    << (constraints_are_up_to_date() ? "" : "not_")
    << "up-to-date)"
    << "\n";
  con_sys.ascii_dump(s);
  s << "\ngen_sys ("
    << (generators_are_up_to_date() ? "" : "not_")
    << "up-to-date)"
    << "\n";
  gen_sys.ascii_dump(s);
  s << "\nsat_c\n";
  sat_c.ascii_dump(s);
  s << "\nsat_g\n";
  sat_g.ascii_dump(s);
  s << "\n";
}

PPL_OUTPUT_DEFINITIONS(Polyhedron)

bool
PPL::Polyhedron::ascii_load(std::istream& s) {
  // Load the stored descriptions and saturation matrices incrementally while
  // preserving the receiver's topology. Later parse failure does not roll back
  // earlier field replacements.
  const Topology expected_topology = topology();
  std::string str;

  if (!(s >> str) || (str != "space_dim")) {
    return false;
  }

  if (!Implementation::ascii_load_unsigned(s, space_dim)
      || space_dim > max_space_dimension()) {
    return false;
  }

  if (!status.ascii_load(s)) {
    return false;
  }

  // Both description records must use the target topology, even when their
  // status says that a cached description is not current.
  if (!(s >> str) || (str != "con_sys")) {
    return false;
  }

  if (!(s >> str)
      || str != (constraints_are_up_to_date() ? "(up-to-date)"
                                               : "(not_up-to-date)")) {
    return false;
  }

  if (!con_sys.ascii_load(s)
      || (con_sys.topology() != expected_topology)
      || (con_sys.space_dimension() > max_space_dimension())) {
    return false;
  }

  if (!(s >> str) || (str != "gen_sys")) {
    return false;
  }

  if (!(s >> str)
      || str != (generators_are_up_to_date() ? "(up-to-date)"
                                              : "(not_up-to-date)")) {
    return false;
  }

  if (!gen_sys.ascii_load(s)
      || (gen_sys.topology() != expected_topology)
      || (gen_sys.space_dimension() > max_space_dimension())) {
    return false;
  }

  // Check the shape of current caches against the decoded systems before
  // loading entries. Consume obsolete caches without retaining storage.
  if (!(s >> str) || (str != "sat_c")) {
    return false;
  }

  if (!sat_c.ascii_load_cache(s, sat_c_is_up_to_date(),
                             gen_sys.first_pending_row(),
                             con_sys.first_pending_row())) {
    return false;
  }

  if (!(s >> str) || (str != "sat_g")) {
    return false;
  }

  if (!sat_g.ascii_load_cache(s, sat_g_is_up_to_date(),
                             con_sys.first_pending_row(),
                             gen_sys.first_pending_row())) {
    return false;
  }

  return OK();
}

PPL::memory_size_type
PPL::Polyhedron::external_memory_in_bytes() const {
  return
    con_sys.external_memory_in_bytes()
    + gen_sys.external_memory_in_bytes()
    + sat_c.external_memory_in_bytes()
    + sat_g.external_memory_in_bytes();
}

void
PPL::Polyhedron::wrap_assign(const Variables_Set& vars,
                             Bounded_Integer_Type_Width w,
                             Bounded_Integer_Type_Representation r,
                             Bounded_Integer_Type_Overflow o,
                             const Constraint_System* cs_p,
                             unsigned complexity_threshold,
                             bool wrap_individually) {
  // Dispatch to the concrete domain's wrapping implementation so topology
  // rules and diagnostic class names match the receiver.
  if (is_necessarily_closed()) {
    Implementation::wrap_assign(static_cast<C_Polyhedron&>(*this),
                                vars, w, r, o, cs_p,
                                complexity_threshold, wrap_individually,
                                "C_Polyhedron");
  }
  else {
    Implementation::wrap_assign(static_cast<NNC_Polyhedron&>(*this),
                                vars, w, r, o, cs_p,
                                complexity_threshold, wrap_individually,
                                "NNC_Polyhedron");
  }
}

/*! \relates Parma_Polyhedra_Library::Polyhedron
    @satisfies PPL-SPEC-001373
  */
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Polyhedron& ph) {
  // Print the empty value directly; otherwise obtain minimized constraints
  // before formatting the polyhedron's public representation.
  if (ph.is_empty()) {
    s << "false";
  }
  else {
    s << ph.minimized_constraints();
  }
  return s;
}

/*! @satisfies PPL-SPEC-001360 */
void
PPL::Polyhedron::time_elapse_assign(const Generator_System& rates) {
  if (rates.space_dimension() != space_dim) {
    throw_dimension_incompatible("time_elapse_assign(rates)", "rates", rates);
  }
  if (is_necessarily_closed() && rates.has_closure_points()) {
    throw_topology_incompatible("time_elapse_assign(rates)", "rates", rates);
  }
  if (!rates.empty() && !rates.has_points()) {
    throw_invalid_generators("time_elapse_assign(rates)", "rates");
  }
  if (marked_empty() || rates.empty()) {
    set_empty();
    return;
  }
  if (space_dim == 0) {
    return;
  }

  // Finish reading rates before normalizing or modifying the receiver:
  // rates may be its borrowed generator system.
  Generator_System directions;
  directions.set_space_dimension(space_dim);
  directions.sys.rows.reserve(rates.num_rows());
  for (const Generator& rate : rates) {
    Generator direction = rate;
    if (!rate.is_line_or_ray()) {
      direction.expr.set_inhomogeneous_term(Coefficient_zero());
      if (direction.is_not_necessarily_closed()) {
        direction.set_epsilon_coefficient(Coefficient_zero());
      }
      if (direction.expr.all_homogeneous_terms_are_zero()) {
        continue;
      }
      direction.expr.normalize();
    }
    directions.insert(direction, Recycle_Input());
  }
  if ((has_pending_constraints() && !process_pending_constraints())
      || (!generators_are_up_to_date() && !update_generators())) {
    set_empty();
    return;
  }
  if (directions.empty()) {
    return;
  }
  (void) directions.adjust_topology_and_space_dimension(topology(), space_dim);
  if (can_have_something_pending()) {
    gen_sys.sys.insert_pending(directions.sys, Recycle_Input());
    set_generators_pending();
  }
  else {
    gen_sys.sys.insert(directions.sys, Recycle_Input());
    clear_constraints_up_to_date();
    clear_generators_minimized();
  }
  PPL_ASSERT_HEAVY(OK(true));
}

/*! @satisfies PPL-SPEC-001664 */
void
PPL::Polyhedron::minkowski_sum_assign(const Polyhedron& y) {
  if (topology() != y.topology()) {
    throw_topology_incompatible("minkowski_sum_assign(y)", "y", y);
  }
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("minkowski_sum_assign(y)", "y", y);
  }
  if (is_empty() || y.is_empty()) {
    set_empty();
    return;
  }
  if (space_dim == 0) {
    return;
  }
  if (this == &y) {
    // Convexity gives P+P = 2P; avoid the quadratic pair construction.
    Polyhedron result(*this);
    for (dimension_type i = 0; i < space_dim; ++i) {
      const Variable v(i);
      result.affine_image(v, 2*v);
    }
    m_swap(result);
    return;
  }
  const Generator_System* x_generators = &generators();
  const Generator_System* y_generators = &y.generators();
  Generator_System sorted_x;
  Generator_System sorted_y;
  // Sorting pairs closure companions with their included points so the
  // public iterator suppresses redundant finite generators without DD.
  if (!is_necessarily_closed() && !x_generators->is_sorted()) {
    sorted_x.assign_with_pending(*x_generators);
    sorted_x.unset_pending_rows();
    sorted_x.sort_rows();
    x_generators = &sorted_x;
  }
  if (!is_necessarily_closed() && !y_generators->is_sorted()) {
    sorted_y.assign_with_pending(*y_generators);
    sorted_y.unset_pending_rows();
    sorted_y.sort_rows();
    y_generators = &sorted_y;
  }
  const Generator_System& xs = *x_generators;
  const Generator_System& ys = *y_generators;
  Generator_System sums;
  sums.set_space_dimension(space_dim);
  PPL_DIRTY_TEMP_COEFFICIENT(common);
  PPL_DIRTY_TEMP_COEFFICIENT(x_scale);
  PPL_DIRTY_TEMP_COEFFICIENT(y_scale);
  PPL_DIRTY_TEMP_COEFFICIENT(sum_divisor);
  for (const Generator& xg : xs) {
    if (xg.is_line_or_ray()) {
      sums.insert(xg);
      continue;
    }
    for (const Generator& yg : ys) {
      if (yg.is_line_or_ray()) {
        continue;
      }
      Generator sum = xg;
      if (xg.divisor() == yg.divisor()) {
        sum.expr.linear_combine(yg.expr, Coefficient_one(), Coefficient_one(),
                                1, space_dim + 1);
      }
      else {
        gcd_assign(common, xg.divisor(), yg.divisor());
        exact_div_assign(x_scale, yg.divisor(), common);
        exact_div_assign(y_scale, xg.divisor(), common);
        sum_divisor = xg.divisor() * x_scale;
        sum.expr.linear_combine(yg.expr, x_scale, y_scale, 1, space_dim + 1);
        sum.expr.set_inhomogeneous_term(sum_divisor);
      }
      if (sum.is_not_necessarily_closed()) {
        sum.set_epsilon_coefficient((xg.is_point() && yg.is_point())
                                    ? sum.expr.inhomogeneous_term()
                                    : Coefficient_zero());
      }
      sum.expr.normalize();
      PPL_ASSERT_HEAVY(sum.OK());
      sums.insert(sum, Recycle_Input());
    }
  }
  for (const Generator& yg : ys) {
    if (yg.is_line_or_ray()) {
      sums.insert(yg);
    }
  }
  Polyhedron result(topology(), sums, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
}

/*! @satisfies PPL-SPEC-001670 */
bool
PPL::Polyhedron::contains_integer_point(
    const Variables_Set& integer_dimensions) const {
  if (integer_dimensions.space_dimension() > space_dim) {
    throw_dimension_incompatible("contains_integer_point(integer_dimensions)",
                                 integer_dimensions.space_dimension());
  }
  if (integer_dimensions.size() == space_dim) {
    return contains_integer_point();
  }
  return is_mixed_integer_satisfiable(constraints(), integer_dimensions);
}
