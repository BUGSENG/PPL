/* Polyhedron class implementation: inline functions.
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

#ifndef PPL_POLYHEDRON_INLINES_HH
#define PPL_POLYHEDRON_INLINES_HH 1

#include "Generator_defs.hh"
#include "compiler.hh"
#include <algorithm>
#include <deque>
#include <utility>

namespace Parma_Polyhedra_Library {

inline memory_size_type
Polyhedron::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

inline dimension_type
Polyhedron::space_dimension() const {
  return space_dim;
}

inline int32_t
Polyhedron::hash_code() const {
  return hash_code_from_dimension(space_dimension());
}

inline dimension_type
Polyhedron::max_space_dimension() {
  using std::min;
  // One dimension is reserved to have a value of type dimension_type
  // that does not represent a legal dimension.
  return min(std::numeric_limits<dimension_type>::max() - 1,
             min(Constraint_System::max_space_dimension(),
                 Generator_System::max_space_dimension()
                 )
             );
}

inline Topology
Polyhedron::topology() const {
  // We can check either one of the two matrices.
  // (`con_sys' is slightly better, since it is placed at offset 0.)
  return con_sys.topology();
}

inline bool
Polyhedron::is_discrete() const {
  return affine_dimension() == 0;
}

inline bool
Polyhedron::is_necessarily_closed() const {
  // We can check either one of the two matrices.
  // (`con_sys' is slightly better, since it is placed at offset 0.)
  return con_sys.is_necessarily_closed();
}

inline void
Polyhedron::upper_bound_assign(const Polyhedron& y) {
  poly_hull_assign(y);
}

inline void
Polyhedron::difference_assign(const Polyhedron& y) {
  poly_difference_assign(y);
}

inline void
Polyhedron::widening_assign(const Polyhedron& y, unsigned* tp) {
  H79_widening_assign(y, tp);
}

inline
Polyhedron::~Polyhedron() {
}

inline void
Polyhedron::m_swap(Polyhedron& y) {
  if (topology() != y.topology()) {
    throw_topology_incompatible("swap(y)", "y", y);
  }
  using std::swap;
  swap(con_sys, y.con_sys);
  swap(gen_sys, y.gen_sys);
  swap(sat_c, y.sat_c);
  swap(sat_g, y.sat_g);
  swap(status, y.status);
  swap(space_dim, y.space_dim);
}

/*! \relates Polyhedron
    @satisfies PPL-SPEC-001318
*/
inline void
swap(Polyhedron& x, Polyhedron& y) {
  x.m_swap(y);
}

inline bool
Polyhedron::can_recycle_constraint_systems() {
  return true;
}

inline bool
Polyhedron::can_recycle_congruence_systems() {
  return false;
}

inline bool
Polyhedron::marked_empty() const {
  return status.test_empty();
}

inline bool
Polyhedron::constraints_are_up_to_date() const {
  return status.test_c_up_to_date();
}

inline bool
Polyhedron::generators_are_up_to_date() const {
  return status.test_g_up_to_date();
}

inline bool
Polyhedron::constraints_are_minimized() const {
  return status.test_c_minimized();
}

inline bool
Polyhedron::generators_are_minimized() const {
  return status.test_g_minimized();
}

inline bool
Polyhedron::sat_c_is_up_to_date() const {
  return status.test_sat_c_up_to_date();
}

inline bool
Polyhedron::sat_g_is_up_to_date() const {
  return status.test_sat_g_up_to_date();
}

inline bool
Polyhedron::has_pending_constraints() const {
  return status.test_c_pending();
}

inline bool
Polyhedron::has_pending_generators() const {
  return status.test_g_pending();
}

inline bool
Polyhedron::has_something_pending() const {
  return status.test_c_pending() || status.test_g_pending();
}

inline bool
Polyhedron::can_have_something_pending() const {
  return constraints_are_minimized()
    && generators_are_minimized()
    && (sat_c_is_up_to_date() || sat_g_is_up_to_date());
}

inline bool
Polyhedron::is_empty() const {
  if (marked_empty()) {
    return true;
  }
  // Try a fast-fail test: if generators are up-to-date and
  // there are no pending constraints, then the generator system
  // (since it is well formed) contains a point.
  if (generators_are_up_to_date() && !has_pending_constraints()) {
    return false;
  }
  return !minimize();
}

inline void
Polyhedron::set_constraints_up_to_date() const {
  status.set_c_up_to_date();
}

inline void
Polyhedron::set_generators_up_to_date() const {
  status.set_g_up_to_date();
}

inline void
Polyhedron::set_constraints_minimized() const {
  set_constraints_up_to_date();
  status.set_c_minimized();
}

inline void
Polyhedron::set_generators_minimized() const {
  set_generators_up_to_date();
  status.set_g_minimized();
}

inline void
Polyhedron::set_constraints_pending() const {
  status.set_c_pending();
}

inline void
Polyhedron::set_generators_pending() const {
  status.set_g_pending();
}

inline void
Polyhedron::set_sat_c_up_to_date() const {
  status.set_sat_c_up_to_date();
}

inline void
Polyhedron::set_sat_g_up_to_date() const {
  status.set_sat_g_up_to_date();
}

inline void
Polyhedron::clear_empty() const {
  status.reset_empty();
}

inline void
Polyhedron::clear_constraints_minimized() const {
  status.reset_c_minimized();
}

inline void
Polyhedron::clear_generators_minimized() const {
  status.reset_g_minimized();
}

inline void
Polyhedron::clear_pending_constraints() const {
  status.reset_c_pending();
}

inline void
Polyhedron::clear_pending_generators() const {
  status.reset_g_pending();
}

inline void
Polyhedron::clear_sat_c_up_to_date() const {
  status.reset_sat_c_up_to_date();
  // Can get rid of sat_c here.
}

inline void
Polyhedron::clear_sat_g_up_to_date() const {
  status.reset_sat_g_up_to_date();
  // Can get rid of sat_g here.
}

inline void
Polyhedron::clear_constraints_up_to_date() const {
  clear_pending_constraints();
  clear_constraints_minimized();
  clear_sat_c_up_to_date();
  clear_sat_g_up_to_date();
  status.reset_c_up_to_date();
  // Can get rid of con_sys here.
}

inline void
Polyhedron::clear_generators_up_to_date() const {
  clear_pending_generators();
  clear_generators_minimized();
  clear_sat_c_up_to_date();
  clear_sat_g_up_to_date();
  status.reset_g_up_to_date();
  // Can get rid of gen_sys here.
}

inline bool
Polyhedron::process_pending() const {
  // Integrate the pending description and minimize the polyhedron. Constraint
  // processing can discover emptiness; adding generators to a nonempty value
  // cannot make it empty.
  PPL_ASSERT(space_dim > 0 && !marked_empty());
  PPL_ASSERT(has_something_pending());

  if (has_pending_constraints()) {
    return process_pending_constraints();
  }

  PPL_ASSERT(has_pending_generators());
  process_pending_generators();
  return true;
}

inline bool
Polyhedron::bounds_from_above(const Linear_Expression& expr) const {
  return bounds(expr, true);
}

inline bool
Polyhedron::bounds_from_below(const Linear_Expression& expr) const {
  return bounds(expr, false);
}

inline bool
Polyhedron::maximize(const Linear_Expression& expr,
                     Coefficient& sup_n, Coefficient& sup_d,
                     bool& maximum) const {
  Generator g(point());
  return max_min(expr, true, sup_n, sup_d, maximum, g);
}

inline bool
Polyhedron::maximize(const Linear_Expression& expr,
                     Coefficient& sup_n, Coefficient& sup_d, bool& maximum,
                     Generator& g) const {
  return max_min(expr, true, sup_n, sup_d, maximum, g);
}

inline bool
Polyhedron::minimize(const Linear_Expression& expr,
                     Coefficient& inf_n, Coefficient& inf_d,
                     bool& minimum) const {
  Generator g(point());
  return max_min(expr, false, inf_n, inf_d, minimum, g);
}

inline bool
Polyhedron::minimize(const Linear_Expression& expr,
                     Coefficient& inf_n, Coefficient& inf_d, bool& minimum,
                     Generator& g) const {
  return max_min(expr, false, inf_n, inf_d, minimum, g);
}

inline Constraint_System
Polyhedron::simplified_constraints() const {
  // Simplify an independent copy of the current constraints. Clear its pending
  // partition so simplification treats every copied row as an ordinary constraint.
  PPL_ASSERT(constraints_are_up_to_date());
  Constraint_System cs(con_sys);
  if (cs.num_pending_rows() > 0) {
    cs.unset_pending_rows();
  }
  if (has_pending_constraints() || !constraints_are_minimized()) {
    cs.simplify();
  }
  return cs;
}

inline Congruence_System
Polyhedron::congruences() const {
  return Congruence_System(minimized_constraints());
}

inline Congruence_System
Polyhedron::minimized_congruences() const {
  return Congruence_System(minimized_constraints());
}

inline void
Polyhedron::add_recycled_congruences(const Congruence_System& cgs) {
  add_congruences(cgs);
}

template <typename FP_Format, typename Interval_Info>
inline void
Polyhedron::generalized_refine_with_linear_form_inequality(
            const Linear_Form< Interval<FP_Format, Interval_Info> >& left,
            const Linear_Form< Interval<FP_Format, Interval_Info> >& right,
            const Relation_Symbol relsym) {
  // Express a supported relation through directed linear-form inequalities.
  // Equality needs both directions, greater-than relations reverse the operands,
  // and disequality has no single supported convex refinement.
  switch (relsym) {
  case EQUAL:
    // Recompute the intervalization box after the first refinement;
    // reusing its entry bounds can weaken the reverse filter.
    refine_with_linear_form_inequality(left, right, false);
    refine_with_linear_form_inequality(right, left, false);
    break;
  case LESS_THAN:
    refine_with_linear_form_inequality(left, right, true);
    break;
  case LESS_OR_EQUAL:
    refine_with_linear_form_inequality(left, right, false);
    break;
  case GREATER_THAN:
    refine_with_linear_form_inequality(right, left, true);
    break;
  case GREATER_OR_EQUAL:
    refine_with_linear_form_inequality(right, left, false);
    break;
  case NOT_EQUAL:
    break;
  default:
    throw std::runtime_error(
      "invalid relation symbol in polyhedral linear-form refinement");
  }
}

template <typename FP_Format, typename Interval_Info>
inline void
Polyhedron::
refine_fp_interval_abstract_store(
       Box< Interval<FP_Format, Interval_Info> >& store) const {

  // Check that FP_Format is indeed a floating point type.
  static_assert(!std::numeric_limits<FP_Format>::is_exact,
                "Polyhedron::refine_fp_interval_abstract_store:"
                " T not a floating point type.");

  typedef Interval<FP_Format, Interval_Info> FP_Interval_Type;
  store.intersection_assign(Box<FP_Interval_Type>(*this));

}

/*! \relates Polyhedron
    @satisfies PPL-SPEC-001331
*/
inline bool
operator!=(const Polyhedron& x, const Polyhedron& y) {
  return !(x == y);
}

inline bool
Polyhedron::strictly_contains(const Polyhedron& y) const {
  const Polyhedron& x = *this;
  return x.contains(y) && !y.contains(x);
}

inline void
Polyhedron::drop_some_non_integer_points(Complexity_Class complexity) {
  const Variables_Set* const p_vs = nullptr;
  drop_some_non_integer_points(p_vs, complexity);
}

inline void
Polyhedron::drop_some_non_integer_points(const Variables_Set& vars,
                                         Complexity_Class complexity) {
  drop_some_non_integer_points(&vars, complexity);
}


/*! @satisfies PPL-SPEC-001338 */
inline void
Polyhedron::add_constraints(Constraint_System&& cs) {
  if (cs.has_no_rows()) {
    if (space_dim < cs.space_dimension()) {
      throw_dimension_incompatible("add_constraints(cs)", "cs", cs);
    }
    return;
  }
  add_constraints_consume(cs);
}

/*! \brief
  Integrates a nonempty system using prepared ownership transfers.

  \param cs
  The nonempty source to validate, adapt and consume.

  @satisfies PPL-SPEC-001338
*/
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline, visibility("hidden")))
#endif
inline void
Polyhedron::add_constraints_consume(Constraint_System& cs) {
  PPL_ASSERT(!cs.has_no_rows());
  // Topology compatibility check.
  if (is_necessarily_closed() && cs.has_strict_inequalities()) {
    // We check if _all_ strict inequalities in cs are trivially false.
    // (The iterators already filter away trivially true constraints.)
    for (const Constraint& current_constraint : std::as_const(cs)) {
      if (current_constraint.is_strict_inequality()
          && !current_constraint.is_inconsistent()) {
        throw_topology_incompatible("add_constraints(cs)",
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
    throw_dimension_incompatible("add_constraints(cs)", "cs", cs);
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
    if (cs.has_no_rows()) {
      cs.clear();
    }
    else {
      con_sys.sys.insert_pending_consume(cs.sys);
    }
    set_constraints_pending();
  }
  else {
    if (!cs.has_no_rows()) {
      con_sys.sys.insert_consume(cs.sys);
    }
    // Constraints are not minimized and generators are not up-to-date.
    clear_constraints_minimized();
    clear_generators_up_to_date();
  }

  // Note: the constraint system may have become unsatisfiable, thus
  // we do not check for satisfiability.
  PPL_ASSERT_HEAVY(OK());
}

/*! @satisfies PPL-SPEC-001340 */
inline void
Polyhedron::add_generators(Generator_System&& gs) {
  if (gs.has_no_rows()) {
    if (space_dim < gs.space_dimension()) {
      throw_dimension_incompatible("add_generators(gs)", "gs", gs);
    }
    return;
  }
  add_generators_consume(gs);
}

/*! \brief
  Integrates a nonempty system using prepared ownership transfers.

  \param gs
  The nonempty source to validate, adapt and consume.

  @satisfies PPL-SPEC-001340
*/
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline, visibility("hidden")))
#endif
inline void
Polyhedron::add_generators_consume(Generator_System& gs) {
  PPL_ASSERT(!gs.has_no_rows());
  // Topology compatibility check.
  if (is_necessarily_closed() && gs.has_closure_points()) {
    throw_topology_incompatible("add_generators(gs)", "gs", gs);
  }
  // Dimension-compatibility check:
  // the dimension of `gs' can not be greater than space_dim.
  const dimension_type gs_space_dim = gs.space_dimension();
  if (space_dim < gs_space_dim) {
    throw_dimension_incompatible("add_generators(gs)", "gs", gs);
  }


  // Adding valid generators to a zero-dimensional polyhedron
  // transform it in the zero-dimensional universe polyhedron.
  if (space_dim == 0) {
    if (marked_empty() && !gs.has_points()) {
      throw_invalid_generators("add_generators(gs)", "gs");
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
      throw_invalid_generators("add_generators(gs)", "gs");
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
    gen_sys.sys.insert_pending_consume(gs.sys);

    set_generators_pending();
  }
  else {
    // Retain exactly the certificate established by per-row insertion, even
    // when the source has no certificate for its complete sequence.
    bool ordered = gen_sys.sys.is_sorted();
    if (ordered && gen_sys.num_rows() != 0) {
      ordered = compare(gen_sys.sys.rows.back(), gs.sys.rows[0]) <= 0;
    }
    for (dimension_type i = 1; ordered && i < gs.num_rows(); ++i) {
      ordered = compare(gs.sys.rows[i - 1], gs.sys.rows[i]) <= 0;
    }
    gen_sys.sys.insert_pending_consume(gs.sys);
    gen_sys.sys.set_sorted(ordered);
    gen_sys.sys.unset_pending_rows();

    // Constraints are not up-to-date and generators are not minimized.
    clear_constraints_up_to_date();
    clear_generators_minimized();
  }
  PPL_ASSERT_HEAVY(OK(true));
}

namespace Interfaces {

/*! @satisfies PPL-SPEC-001316 */
inline bool
is_necessarily_closed_for_interfaces(const Polyhedron& ph) {
  return ph.is_necessarily_closed();
}

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_POLYHEDRON_INLINES_HH)
