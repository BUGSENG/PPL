/* Grid class implementation: inline functions.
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

#ifndef PPL_GRID_INLINES_HH
#define PPL_GRID_INLINES_HH 1

#include "Grid_Generator_defs.hh"
#include "Grid_Generator_System_defs.hh"
#include "Grid_Generator_System_inlines.hh"
#include <algorithm>
#include <utility>

namespace Parma_Polyhedra_Library {

inline
Grid::Grid(Congruence_System&& cgs)
  : Grid(cgs, Recycle_Input()) {
}

inline
Grid::Grid(Constraint_System&& cs)
  : Grid(cs, Recycle_Input()) {
}

inline
Grid::Grid(Grid_Generator_System&& ggs)
  : Grid(ggs, Recycle_Input()) {
}

inline bool
Grid::marked_empty() const {
  return status.test_empty();
}

inline bool
Grid::congruences_are_up_to_date() const {
  return status.test_c_up_to_date();
}

inline bool
Grid::generators_are_up_to_date() const {
  return status.test_g_up_to_date();
}

inline bool
Grid::congruences_are_minimized() const {
  return status.test_c_minimized();
}

inline bool
Grid::generators_are_minimized() const {
  return status.test_g_minimized();
}

inline void
Grid::set_generators_up_to_date() const {
  status.set_g_up_to_date();
}

inline void
Grid::set_congruences_up_to_date() const {
  status.set_c_up_to_date();
}

inline void
Grid::set_congruences_minimized() const {
  set_congruences_up_to_date();
  status.set_c_minimized();
}

inline void
Grid::set_generators_minimized() const {
  set_generators_up_to_date();
  status.set_g_minimized();
}

inline void
Grid::clear_empty() const {
  status.reset_empty();
}

inline void
Grid::clear_congruences_minimized() const {
  status.reset_c_minimized();
}

inline void
Grid::clear_generators_minimized() const {
  status.reset_g_minimized();
}

inline void
Grid::clear_congruences_up_to_date() const {
  clear_congruences_minimized();
  status.reset_c_up_to_date();
  // Can get rid of con_sys here.
}

inline void
Grid::clear_generators_up_to_date() const {
  clear_generators_minimized();
  status.reset_g_up_to_date();
  // Can get rid of gen_sys here.
}

/*! @satisfies PPL-SPEC-001242 */
inline dimension_type
Grid::max_space_dimension() {
  // One dimension is reserved to have a value of type dimension_type
  // that does not represent a legal dimension.
  return std::min(std::numeric_limits<dimension_type>::max() - 1,
                  std::min(Congruence_System::max_space_dimension(),
                           Grid_Generator_System::max_space_dimension()
                           )
                  );
}

/*! @satisfies PPL-SPEC-001242 */
inline
Grid::Grid(dimension_type num_dimensions,
           const Degenerate_Element kind)
  : con_sys(),
    gen_sys(check_space_dimension_overflow(num_dimensions,
                                           max_space_dimension(),
                                           "PPL::Grid::",
                                           "Grid(n, k)",
                                           "n exceeds the maximum "
                                           "allowed space dimension")) {
  construct(num_dimensions, kind);
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001245 */
inline
Grid::Grid(const Congruence_System& cgs)
  : con_sys(check_space_dimension_overflow(cgs.space_dimension(),
                                           max_space_dimension(),
                                           "PPL::Grid::",
                                           "Grid(cgs)",
                                           "the space dimension of cgs "
                                           "exceeds the maximum allowed "
                                           "space dimension")),
    gen_sys(cgs.space_dimension()) {
  Congruence_System cgs_copy(cgs);
  construct(cgs_copy);
}

/*! @satisfies PPL-SPEC-001245 */
inline
Grid::Grid(Congruence_System& cgs, Recycle_Input)
  : con_sys(check_space_dimension_overflow(cgs.space_dimension(),
                                           max_space_dimension(),
                                           "PPL::Grid::",
                                           "Grid(cgs, recycle)",
                                           "the space dimension of cgs "
                                           "exceeds the maximum allowed "
                                           "space dimension")),
    gen_sys(cgs.space_dimension()) {
  construct(cgs);
}

/*! @satisfies PPL-SPEC-001246 */
inline
Grid::Grid(const Grid_Generator_System& ggs)
  : con_sys(check_space_dimension_overflow(ggs.space_dimension(),
                                           max_space_dimension(),
                                           "PPL::Grid::",
                                           "Grid(ggs)",
                                           "the space dimension of ggs "
                                           "exceeds the maximum allowed "
                                           "space dimension")),
    gen_sys(ggs.space_dimension()) {
  Grid_Generator_System ggs_copy(ggs);
  construct(ggs_copy);
}

/*! @satisfies PPL-SPEC-001246 */
inline
Grid::Grid(Grid_Generator_System& ggs, Recycle_Input)
  : con_sys(check_space_dimension_overflow(ggs.space_dimension(),
                                           max_space_dimension(),
                                           "PPL::Grid::",
                                           "Grid(ggs, recycle)",
                                           "the space dimension of ggs "
                                           "exceeds the maximum allowed "
                                           "space dimension")),
    gen_sys(ggs.space_dimension()) {
  construct(ggs);
}

template <typename U>
inline
Grid::Grid(const BD_Shape<U>& bd, Complexity_Class)
  : con_sys(check_space_dimension_overflow(bd.space_dimension(),
                                           max_space_dimension(),
                                           "PPL::Grid::",
                                           "Grid(bd)",
                                           "the space dimension of bd "
                                           "exceeds the maximum allowed "
                                           "space dimension")),
    gen_sys(bd.space_dimension()) {
  Congruence_System cgs = bd.congruences();
  construct(cgs);
}

template <typename U>
inline
Grid::Grid(const Octagonal_Shape<U>& os, Complexity_Class)
  : con_sys(check_space_dimension_overflow(os.space_dimension(),
                                           max_space_dimension(),
                                           "PPL::Grid::",
                                           "Grid(os)",
                                           "the space dimension of os "
                                           "exceeds the maximum allowed "
                                           "space dimension")),
    gen_sys(os.space_dimension()) {
  Congruence_System cgs = os.congruences();
  construct(cgs);
}

/*! @satisfies PPL-SPEC-001243 */
inline
Grid::~Grid() {
}

/*! @satisfies PPL-SPEC-001248 */
inline dimension_type
Grid::space_dimension() const {
  return space_dim;
}

/*! @satisfies PPL-SPEC-001263 */
inline memory_size_type
Grid::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

/*! @satisfies PPL-SPEC-001252 */
inline int32_t
Grid::hash_code() const {
  return hash_code_from_dimension(space_dimension());
}

inline Constraint_System
Grid::constraints() const {
  if (!marked_empty()
      && !generators_are_up_to_date()
      && !congruences_are_minimized()) {
    (void) minimized_congruences();
  }
  return Constraint_System(congruences());
}

inline Constraint_System
Grid::minimized_constraints() const {
  return Constraint_System(minimized_congruences());
}

/*! @satisfies PPL-SPEC-001244 */
inline void
Grid::m_swap(Grid& y) noexcept {
  // Exchange the complete grid state, including both descriptions and the
  // metadata that records their dimensions, kinds and validity.
  using std::swap;
  swap(con_sys, y.con_sys);
  swap(gen_sys, y.gen_sys);
  swap(status, y.status);
  swap(space_dim, y.space_dim);
  swap(dim_kinds, y.dim_kinds);
}

inline void
Grid::add_congruence(const Congruence& cg) {
  // Dimension-compatibility check.
  if (space_dim < cg.space_dimension()) {
    throw_dimension_incompatible("add_congruence(cg)", "cg", cg);
  }

  if (!marked_empty()) {
    add_congruence_no_check(cg);
  }
}

/*! @satisfies PPL-SPEC-001275 */
inline void
Grid::add_congruences(const Congruence_System& cgs) {
  // Refine by the source congruences, handling empty and zero-dimensional values
  // before updating the receiver's cached congruence description.
  // Space dimension compatibility check.
  if (space_dim < cgs.space_dimension()) {
    throw_dimension_incompatible("add_congruences(cgs)", "cgs", cgs);
  }
  if (marked_empty() || cgs.has_no_rows()) {
    return;
  }
  if (space_dim == 0) {
    if (cgs.begin() != cgs.end()) {
      set_empty();
    }
    return;
  }
  if (!congruences_are_up_to_date()) {
    update_congruences();
  }
  con_sys.insert(cgs);
  clear_congruences_minimized();
  clear_generators_up_to_date();
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001276 */
inline void
Grid::add_congruences(Congruence_System&& cgs) {
  // Refine by the source congruences, handling empty and zero-dimensional values
  // before updating the receiver's cached congruence description.
  // Space dimension compatibility check.
  if (space_dim < cgs.space_dimension()) {
    throw_dimension_incompatible("add_congruences(cgs)", "cgs", cgs);
  }
  if (marked_empty() || cgs.has_no_rows()) {
    return;
  }
  if (space_dim == 0) {
    if (cgs.begin() != cgs.end()) {
      set_empty();
    }
    return;
  }
  if (!congruences_are_up_to_date()) {
    update_congruences();
  }
#if defined(__APPLE__)
  // Darwin's consuming system insertion uses the legacy recycling path.
  // Convert directly into the receiver when that path would first convert
  // the disposable source to a different representation.
  if (cgs.representation() != con_sys.representation()) {
    con_sys.insert(static_cast<const Congruence_System&>(cgs));
  }
  else
#endif
  {
    con_sys.insert(std::move(cgs));
  }
  clear_congruences_minimized();
  clear_generators_up_to_date();
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001272 */
inline void
Grid::add_grid_generators(Grid_Generator_System&& gs) {
  if (gs.has_no_rows()) {
    if (space_dim < gs.space_dimension()) {
      throw_dimension_incompatible("add_grid_generators(gs)", "gs", gs);
    }
    return;
  }
  // An empty receiver can take over the whole input system. Otherwise,
  // preserve the copy path when the receiver needs a different representation.
  if (gs.representation() != gen_sys.representation()
      && space_dim != 0 && !marked_empty()) {
    add_grid_generators(static_cast<const Grid_Generator_System&>(gs));
    return;
  }
#if defined(__APPLE__)
  add_recycled_grid_generators(gs);
#else
  add_grid_generators_consume(gs);
#endif
}

#if !defined(__APPLE__)
/*! @satisfies PPL-SPEC-001272 */
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline, visibility("hidden")))
#endif
inline void
Grid::add_grid_generators_consume(Grid_Generator_System& gs) {
  // The public overload has already handled physically empty inputs and
  // conversions for which copying directly into the receiver is cheaper.
  if (space_dim < gs.space_dimension()) {
    throw_dimension_incompatible("add_grid_generators(gs)", "gs", gs);
  }
  PPL_ASSERT(!gs.has_no_rows());
  if (space_dim == 0) {
    if (marked_empty()) {
      set_zero_dim_univ();
    }
    else {
      PPL_ASSERT(gs.has_points());
    }
    PPL_ASSERT(OK(true));
    return;
  }
  if (!marked_empty()
      && (generators_are_up_to_date() || update_generators())) {
    normalize_divisors(gs, gen_sys);
    gen_sys.insert(std::move(gs));
    clear_congruences_up_to_date();
    clear_generators_minimized();
    PPL_ASSERT(OK(true));
    return;
  }
  if (!gs.has_points()) {
    throw_invalid_generators("add_grid_generators(gs)", "gs");
  }
  gs.set_space_dimension(space_dim);
  gen_sys.m_swap(gs);
  normalize_divisors(gen_sys);
  set_generators_up_to_date();
  clear_empty();
  PPL_ASSERT(OK());
}
#endif

inline void
Grid::refine_with_congruence(const Congruence& cg) {
  add_congruence(cg);
}

inline void
Grid::refine_with_congruences(const Congruence_System& cgs) {
  add_congruences(cgs);
}

/*! @satisfies PPL-SPEC-001247 */
inline bool
Grid::can_recycle_constraint_systems() {
  return true;
}

/*! @satisfies PPL-SPEC-001245 */
inline bool
Grid::can_recycle_congruence_systems() {
  return true;
}

inline void
Grid::add_constraint(const Constraint& c) {
  // Space dimension compatibility check.
  if (space_dim < c.space_dimension()) {
    throw_dimension_incompatible("add_constraint(c)", "c", c);
  }
  if (!marked_empty()) {
    add_constraint_no_check(c);
  }
}

/*! @satisfies PPL-SPEC-001278 */
inline void
Grid::add_recycled_constraints(Constraint_System& cs) {
  if (space_dim < cs.space_dimension()) {
    throw_dimension_incompatible("add_recycled_constraints(cs)", "cs", cs);
  }
  if (marked_empty()) {
    return;
  }

  for (const Constraint& donor : cs) {
    if (donor.is_equality() && (space_dim > 0)) {
      if (!congruences_are_up_to_date()) {
        update_congruences();
      }
      // The donor is writable even though its public iterator is const.
      Constraint& c = const_cast<Constraint&>(donor);
      const dimension_type c_space_dim = c.space_dimension();
      Congruence cg(c.expr, Coefficient_zero(), Recycle_Input());
      // Remove the hidden epsilon coordinate of an NNC equality before
      // insertion extends the row to the grid's ambient dimension.
      cg.set_space_dimension(c_space_dim);
      con_sys.insert(cg, Recycle_Input());
      clear_congruences_minimized();
      set_congruences_up_to_date();
      clear_generators_up_to_date();
      PPL_ASSERT(OK());
    }
    else {
      // Preserve the copying operation's handling of constant conditions
      // and its rejection of nontrivial inequalities in row order.
      add_constraint_no_check(donor);
      if (marked_empty()) {
        return;
      }
    }
  }
}

/*! @satisfies PPL-SPEC-001265 */
inline bool
Grid::bounds_from_above(const Linear_Expression& expr) const {
  return bounds(expr, "bounds_from_above(e)");
}

/*! @satisfies PPL-SPEC-001265 */
inline bool
Grid::bounds_from_below(const Linear_Expression& expr) const {
  return bounds(expr, "bounds_from_below(e)");
}

/*! @satisfies PPL-SPEC-001266 */
inline bool
Grid::maximize(const Linear_Expression& expr,
               Coefficient& sup_n, Coefficient& sup_d, bool& maximum) const {
  return max_min(expr, "maximize(e, ...)", sup_n, sup_d, maximum);
}

/*! @satisfies PPL-SPEC-001268 */
inline bool
Grid::maximize(const Linear_Expression& expr,
               Coefficient& sup_n, Coefficient& sup_d, bool& maximum,
               Generator& point) const {
  return max_min(expr, "maximize(e, ...)", sup_n, sup_d, maximum, &point);
}

/*! @satisfies PPL-SPEC-001267 */
inline bool
Grid::minimize(const Linear_Expression& expr,
               Coefficient& inf_n, Coefficient& inf_d, bool& minimum) const {
  return max_min(expr, "minimize(e, ...)", inf_n, inf_d, minimum);
}

/*! @satisfies PPL-SPEC-001269 */
inline bool
Grid::minimize(const Linear_Expression& expr,
               Coefficient& inf_n, Coefficient& inf_d, bool& minimum,
               Generator& point) const {
  return max_min(expr, "minimize(e, ...)", inf_n, inf_d, minimum, &point);
}

/*! @satisfies PPL-SPEC-001271
 * @satisfies PPL-SPEC-001272
 * @satisfies PPL-SPEC-001273 */
inline void
Grid::normalize_divisors(Grid_Generator_System& sys) {
  PPL_DIRTY_TEMP_COEFFICIENT(divisor);
  divisor = 1;
  normalize_divisors(sys, divisor);
}

/*! \relates Grid */
/*! @satisfies PPL-SPEC-001251 */
inline bool
operator!=(const Grid& x, const Grid& y) {
  return !(x == y);
}

/*! @satisfies PPL-SPEC-001254 */
inline bool
Grid::strictly_contains(const Grid& y) const {
  const Grid& x = *this;
  return x.contains(y) && !y.contains(x);
}

inline void
Grid::topological_closure_assign() {
}

/*! \relates Grid */
/*! @satisfies PPL-SPEC-001244 */
inline void
swap(Grid& x, Grid& y) noexcept {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_GRID_INLINES_HH)
