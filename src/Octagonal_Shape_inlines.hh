/* Octagonal_Shape class implementation: inline functions.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#ifndef PPL_OCTAGONAL_SHAPE_INLINES_HH
#define PPL_OCTAGONAL_SHAPE_INLINES_HH 1

#include "Constraint_System_defs.hh"
#include "Constraint_System_inlines.hh"
#include "C_Polyhedron_defs.hh"
#include "Grid_defs.hh"
#include "Shape_Conversion_Support.hh"
#include "Shape_Congruence_Queries.hh"
#include "BD_Shape_defs.hh"
#include "Poly_Con_Relation_defs.hh"
#include "Poly_Gen_Relation_defs.hh"
#include "wrap_assign.hh"
#include "assertions.hh"
#include <algorithm>

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Octagonal_Shapes {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns the index coherent to \p i.
/*! \relates Parma_Polyhedra_Library::Octagonal_Shape */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
inline dimension_type
coherent_index(const dimension_type i) {
  return ((i % 2) != 0) ? (i-1) : (i+1);
}

} // namespace Octagonal_Shapes

} // namespace Implementation

/*!
    @satisfies PPL-SPEC-001147
*/
template <typename T>
inline dimension_type
Octagonal_Shape<T>::max_space_dimension() {
  return OR_Matrix<N>::max_num_rows()/2;
}

/*!
    @satisfies PPL-SPEC-001147
    @satisfies PPL-SPEC-001149
    @satisfies PPL-SPEC-001151
    @satisfies PPL-SPEC-001152
    @satisfies PPL-SPEC-001162
    @satisfies PPL-SPEC-001163
    @satisfies PPL-SPEC-001164
    @satisfies PPL-SPEC-001165
    @satisfies PPL-SPEC-001166
*/
template <typename T>
inline dimension_type
Octagonal_Shape<T>::checked_space_dimension(const dimension_type dimension,
                                            const char* method) {
  return check_space_dimension_overflow(dimension, max_space_dimension(),
                                        "PPL::Octagonal_Shape::", method,
                                        "space dimension exceeds the "
                                        "maximum allowed space dimension");
}

template <typename T>
inline bool
Octagonal_Shape<T>::marked_zero_dim_univ() const {
  return status.test_zero_dim_univ();
}

template <typename T>
inline bool
Octagonal_Shape<T>::marked_strongly_closed() const {
  return status.test_strongly_closed();
}

template <typename T>
inline bool
Octagonal_Shape<T>::marked_empty() const {
  return status.test_empty();
}

template <typename T>
inline void
Octagonal_Shape<T>::set_zero_dim_univ() {
  status.set_zero_dim_univ();
}

template <typename T>
inline void
Octagonal_Shape<T>::set_empty() {
  status.set_empty();
}

template <typename T>
inline void
Octagonal_Shape<T>::set_strongly_closed() {
  status.set_strongly_closed();
}

template <typename T>
inline void
Octagonal_Shape<T>::reset_strongly_closed() {
  status.reset_strongly_closed();
}

/*!
    @satisfies PPL-SPEC-001147
*/
template <typename T>
inline
Octagonal_Shape<T>::Octagonal_Shape(const dimension_type num_dimensions,
                                    const Degenerate_Element kind)
  : matrix(checked_space_dimension(num_dimensions, "Octagonal_Shape(n, k)")),
    space_dim(num_dimensions), status() {
  if (kind == EMPTY) {
    set_empty();
  }
  else if (num_dimensions > 0) {
    // A (non zero-dim) universe octagon is strongly closed.
    set_strongly_closed();
  }
  else {
    // The initialized status already represents the nonempty zero-dimensional universe.
  }
  PPL_ASSERT(OK());
}

/*!
    @satisfies PPL-SPEC-001148
*/
template <typename T>
inline
Octagonal_Shape<T>::Octagonal_Shape(const Octagonal_Shape& y, Complexity_Class)
  : matrix(y.matrix), space_dim(y.space_dim), status(y.status) {
}

/*!
    @satisfies PPL-SPEC-001149
*/
template <typename T>
template <typename U>
inline
Octagonal_Shape<T>::Octagonal_Shape(const Octagonal_Shape<U>& y,
                                    Complexity_Class)
  : matrix([&y]() -> const auto& {
      // Check the destination dimension before strong-closing the source or
      // allocating the converted matrix. Strong closure supplies tight source
      // bounds for the coefficient conversion.
      (void) checked_space_dimension(y.space_dimension(), "Octagonal_Shape(y)");
      y.strong_closure_assign();
      return y.matrix;
    }()),
    space_dim(y.space_dim),
    status() {
  // Closure certificates do not transfer across coefficient types:
  // destination arithmetic can expose tighter paths in the copied matrix.
  if (y.marked_empty()) {
    set_empty();
  }
  else if (y.marked_zero_dim_univ()) {
    set_zero_dim_univ();
  }
  else {
    // The copied matrix needs no empty or zero-dimensional status flag.
  }
}

/*!
    @satisfies PPL-SPEC-001151
*/
template <typename T>
inline
Octagonal_Shape<T>::Octagonal_Shape(const Constraint_System& cs)
  : matrix(checked_space_dimension(cs.space_dimension(), "Octagonal_Shape(cs)")),
    space_dim(cs.space_dimension()),
    status() {
  if (cs.space_dimension() > 0) {
    // A (non zero-dim) universe octagon is strongly closed.
    set_strongly_closed();
  }
  add_constraints(cs);
}

/*!
    @satisfies PPL-SPEC-001152
*/
template <typename T>
inline
Octagonal_Shape<T>::Octagonal_Shape(const Congruence_System& cgs)
  : matrix(checked_space_dimension(cgs.space_dimension(),
                                   "Octagonal_Shape(cgs)")),
    space_dim(cgs.space_dimension()),
    status() {
  if (cgs.space_dimension() > 0) {
    // A (non zero-dim) universe octagon is strongly closed.
    set_strongly_closed();
  }
  add_congruences(cgs);
}

/*!
  @satisfies PPL-SPEC-001164 */
template <typename T>
template <typename Interval>
inline
Octagonal_Shape<T>::Octagonal_Shape(const Box<Interval>& box,
                                    Complexity_Class)
  : matrix(checked_space_dimension(box.space_dimension(),
                                   "Octagonal_Shape(box)")),
    space_dim(box.space_dimension()),
    status() {
  // Check for emptiness for maximum precision.
  if (box.is_empty()) {
    set_empty();
  }
  else if (box.space_dimension() > 0) {
    using namespace Implementation::Shape_Conversion_Support;
    if constexpr (Lossless_Embedding
                    <T, typename Interval::boundary_type>::value) {
      // Exact doubled unary entries embed the source box without loss.
      set_strongly_closed();
      refine_with_constraints(box.constraints());
    }
    else {
      const Box_Support<Interval> support(box);
      if (!support.has_finite_bound()) {
        set_strongly_closed();
        return;
      }
      assign_octagonal_bounds(matrix, space_dim, support);
      set_strongly_closed();
    }
  }
  else {
    // The initialized octagon already represents the nonempty zero-dimensional box.
  }
}

/*!
  @satisfies PPL-SPEC-001165 */
template <typename T>
inline
Octagonal_Shape<T>::Octagonal_Shape(const Grid& grid,
                                    Complexity_Class)
  : matrix(checked_space_dimension(grid.space_dimension(),
                                   "Octagonal_Shape(grid)")),
    space_dim(grid.space_dimension()),
    status() {
  if (grid.is_empty()) {
    set_empty();
  }
  else if (space_dim > 0) {
    // Full affine dimension makes every nonzero normal unbounded. This
    // query reuses either available minimized source representation.
    if (grid.affine_dimension() == space_dim) {
      set_strongly_closed();
      return;
    }
    const Implementation::Shape_Conversion_Support::Grid_Affine_Support
      support(grid);
    Implementation::Shape_Conversion_Support
      ::assign_octagonal_bounds(matrix, space_dim, support);
    set_strongly_closed();
  }
  else {
    // The initialized octagon already represents the nonempty zero-dimensional grid.
  }
}

/*!
  @satisfies PPL-SPEC-001166 */
template <typename T>
template <typename U>
inline
Octagonal_Shape<T>::Octagonal_Shape(const BD_Shape<U>& bd,
                                    Complexity_Class)
  : matrix(checked_space_dimension(bd.space_dimension(), "Octagonal_Shape(bd)")),
    space_dim(bd.space_dimension()),
    status() {
  using namespace Implementation::Shape_Conversion_Support;
  if constexpr (Lossless_Embedding<T, U>::value) {
    // Exact target bounds preserve the source representation itself.
    if (bd.is_empty()) {
      set_empty();
    }
    else if (bd.space_dimension() > 0) {
      set_strongly_closed();
      refine_with_constraints(bd.constraints());
    }
    else {
      // The initialized octagon already represents the nonempty zero-dimensional shape.
    }
  }
  else {
    if (bd.marked_empty()) {
      set_empty();
      return;
    }
    if (space_dim == 0) {
      return;
    }
    if (bd.is_universe()) {
      set_strongly_closed();
      return;
    }
    using namespace Implementation::Shape_Congruence_Queries;
    const auto get_bound = [&](dimension_type i, dimension_type j)
      -> const typename BD_Shape<U>::N& { return bd.dbm[i][j]; };
    constexpr bool exact_source
      = std::numeric_limits<U>::is_exact
        && !std::numeric_limits<U>::is_bounded;
    if constexpr (exact_source) {
      bd.shortest_path_closure_assign();
      if (bd.marked_empty()) {
        set_empty();
        return;
      }
      // Closed exact source rows already are exact support values. Their
      // own unbounded type also evaluates doubling and sums without loss.
      using Source_Number = typename BD_Shape<U>::N;
      PPL_DIRTY_TEMP(Source_Number, exact);
      for (dimension_type i = 0; i < space_dim; ++i) {
        if (!is_plus_infinity(get_bound(0, i + 1))) {
          mul_2exp_assign_r(exact, get_bound(0, i + 1), 1, ROUND_NOT_NEEDED);
          assign_r(matrix[(2 * i) + 1][2 * i], exact, ROUND_UP);
        }
        if (!is_plus_infinity(get_bound(i + 1, 0))) {
          mul_2exp_assign_r(exact, get_bound(i + 1, 0), 1, ROUND_NOT_NEEDED);
          assign_r(matrix[2 * i][(2 * i) + 1], exact, ROUND_UP);
        }
        for (dimension_type j = 0; j < i; ++j) {
          if (!is_plus_infinity(get_bound(i + 1, j + 1))) {
            assign_r(matrix[2 * i][2 * j], get_bound(i + 1, j + 1), ROUND_UP);
          }
          if (!is_plus_infinity(get_bound(j + 1, i + 1))) {
            assign_r(matrix[(2 * i) + 1][(2 * j) + 1],
                     get_bound(j + 1, i + 1), ROUND_UP);
          }
          if (!is_plus_infinity(get_bound(0, i + 1))
              && !is_plus_infinity(get_bound(0, j + 1))) {
            add_assign_r(exact, get_bound(0, i + 1), get_bound(0, j + 1),
                         ROUND_NOT_NEEDED);
            assign_r(matrix[(2 * i) + 1][2 * j], exact, ROUND_UP);
          }
          if (!is_plus_infinity(get_bound(i + 1, 0))
              && !is_plus_infinity(get_bound(j + 1, 0))) {
            add_assign_r(exact, get_bound(i + 1, 0), get_bound(j + 1, 0),
                         ROUND_NOT_NEEDED);
            assign_r(matrix[2 * i][(2 * j) + 1], exact, ROUND_UP);
          }
        }
      }
      set_strongly_closed();
    }
    else {
      const dimension_type size = space_dim + 1;
      // The existing feasibility certificate tries native potentials first.
      // Native closure is unnecessary: exact rows operate on the stored graph.
      typename BD_Shape<U>::Affine_Hull_Analysis analysis;
      if (!bd.compute_feasible_potential(analysis)) {
        set_empty();
        return;
      }
      const std::vector<mpq_class> potential
        = exact_potential_from_analysis(analysis);
      PPL_DIRTY_TEMP(mpq_class, weight);
      PPL_DIRTY_TEMP(mpq_class, candidate);
      const auto exact_row = [&](dimension_type source) {
        return exact_shortest_paths(size, get_bound, potential, source,
                                    weight, candidate);
      };
      const Exact_Distances upper = exact_row(0);
      std::vector<mpq_class> minus_lower(space_dim);
      std::vector<bool> finite_lower(space_dim, false);
      PPL_DIRTY_TEMP(mpq_class, exact);
      for (dimension_type i = 0; i < space_dim; ++i) {
        const Exact_Distances row = exact_row(i + 1);
        if (upper.reached[i + 1]) {
          exact = 2 * upper.value[i + 1];
          assign_r(matrix[(2 * i) + 1][2 * i], exact, ROUND_UP);
        }
        if (row.reached[0]) {
          finite_lower[i] = true;
          minus_lower[i] = row.value[0];
          exact = 2 * minus_lower[i];
          assign_r(matrix[2 * i][(2 * i) + 1], exact, ROUND_UP);
        }
        for (dimension_type j = 0; j < space_dim; ++j) {
          if ((i != j) && row.reached[j + 1]) {
            if (i > j) {
              assign_r(matrix[2 * i][2 * j], row.value[j + 1], ROUND_UP);
            }
            else {
              assign_r(matrix[(2 * j) + 1][(2 * i) + 1],
                       row.value[j + 1], ROUND_UP);
            }
          }
        }
      }
      for (dimension_type i = 0; i < space_dim; ++i) {
        for (dimension_type j = 0; j < i; ++j) {
          if (upper.reached[i + 1] && upper.reached[j + 1]) {
            exact = upper.value[i + 1] + upper.value[j + 1];
            assign_r(matrix[(2 * i) + 1][2 * j], exact, ROUND_UP);
          }
          if (finite_lower[i] && finite_lower[j]) {
            exact = minus_lower[i] + minus_lower[j];
            assign_r(matrix[2 * i][(2 * j) + 1], exact, ROUND_UP);
          }
        }
      }
      set_strongly_closed();
    }
  }
}

/*!
    @satisfies PPL-SPEC-001154
*/
template <typename T>
inline Congruence_System
Octagonal_Shape<T>::congruences() const {
  return minimized_congruences();
}

/*!
    @satisfies PPL-SPEC-001148
*/
template <typename T>
inline Octagonal_Shape<T>&
Octagonal_Shape<T>::operator=(const Octagonal_Shape& y) {
  matrix = y.matrix;
  space_dim = y.space_dim;
  status = y.status;
  return *this;
}

/*!
    @satisfies PPL-SPEC-001148
*/
template <typename T>
inline
Octagonal_Shape<T>::~Octagonal_Shape() {
}

/*!
    @satisfies PPL-SPEC-001150
*/
template <typename T>
inline void
Octagonal_Shape<T>::m_swap(Octagonal_Shape& y) {
  using std::swap;
  swap(matrix, y.matrix);
  swap(space_dim, y.space_dim);
  swap(status, y.status);
}

/*!
    @satisfies PPL-SPEC-001153
*/
template <typename T>
inline dimension_type
Octagonal_Shape<T>::space_dimension() const {
  return space_dim;
}

/*!
    @satisfies PPL-SPEC-001155
*/
template <typename T>
inline bool
Octagonal_Shape<T>::is_discrete() const {
  return affine_dimension() == 0;
}

/*!
    @satisfies PPL-SPEC-001155
*/
template <typename T>
inline bool
Octagonal_Shape<T>::is_empty() const {
  strong_closure_assign();
  return marked_empty();
}

/*!
    @satisfies PPL-SPEC-001160
*/
template <typename T>
inline bool
Octagonal_Shape<T>::bounds_from_above(const Linear_Expression& expr) const {
  return bounds(expr, true);
}

/*!
    @satisfies PPL-SPEC-001160
*/
template <typename T>
inline bool
Octagonal_Shape<T>::bounds_from_below(const Linear_Expression& expr) const {
  return bounds(expr, false);
}

/*!
    @satisfies PPL-SPEC-001160
*/
template <typename T>
inline bool
Octagonal_Shape<T>::maximize(const Linear_Expression& expr,
                             Coefficient& sup_n, Coefficient& sup_d,
                             bool& maximum) const {
  return max_min(expr, true, sup_n, sup_d, maximum);
}

/*!
    @satisfies PPL-SPEC-001160
*/
template <typename T>
inline bool
Octagonal_Shape<T>::maximize(const Linear_Expression& expr,
                             Coefficient& sup_n, Coefficient& sup_d,
                             bool& maximum,
                             Generator& g) const {
  // Select maximization in the common octagonal extremum implementation,
  // including boundedness, attainment and witness-generator handling.
  return max_min(expr, true, sup_n, sup_d, maximum, g);
}

/*!
    @satisfies PPL-SPEC-001160
*/
template <typename T>
inline bool
Octagonal_Shape<T>::minimize(const Linear_Expression& expr,
                             Coefficient& inf_n, Coefficient& inf_d,
                             bool& minimum) const {
  return max_min(expr, false, inf_n, inf_d, minimum);
}

/*!
    @satisfies PPL-SPEC-001160
*/
template <typename T>
inline bool
Octagonal_Shape<T>::minimize(const Linear_Expression& expr,
                             Coefficient& inf_n, Coefficient& inf_d,
                             bool& minimum,
                             Generator& g) const {
  // Select minimization in the common octagonal extremum implementation,
  // including boundedness, attainment and witness-generator handling.
  return max_min(expr, false, inf_n, inf_d, minimum, g);
}

/*!
    @satisfies PPL-SPEC-001155
*/
template <typename T>
inline bool
Octagonal_Shape<T>::is_topologically_closed() const {
  return true;
}
/*!
  @satisfies PPL-SPEC-001226 */
template <typename T>
inline void
Octagonal_Shape<T>::topological_closure_assign() {
}

/*! \relates Octagonal_Shape
    @satisfies PPL-SPEC-001156
*/
template <typename T>
inline bool
operator==(const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y) {
  if (x.space_dim != y.space_dim) {
    // Dimension-incompatible OSs are different.
    return false;
  }
  // Zero-dim OSs are equal if and only if they are both empty or universe.
  if (x.space_dim == 0) {
    if (x.marked_empty()) {
      return y.marked_empty();
    }
    else {
      return !y.marked_empty();
    }
  }

  x.strong_closure_assign();
  y.strong_closure_assign();
  // If one of two octagons is empty, then they are equal if and only if
  // the other octagon is empty too.
  if (x.marked_empty()) {
    return y.marked_empty();
  }
  if (y.marked_empty()) {
    return false;
  }
  // Strong closure is a canonical form.
  return x.matrix == y.matrix;
}

/*! \relates Octagonal_Shape
    @satisfies PPL-SPEC-001156
*/
template <typename T>
inline bool
operator!=(const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y) {
  return !(x == y);
}

template <typename T>
inline const typename Octagonal_Shape<T>::coefficient_type&
Octagonal_Shape<T>::matrix_at(const dimension_type i,
                              const dimension_type j) const {
  // Map the logical bound to its stored coherent representative. If this row
  // does not own the cell, use the complemented transposed pair.
  PPL_ASSERT(i < matrix.num_rows() && j < matrix.num_rows());
  using namespace Implementation::Octagonal_Shapes;
  return (j < matrix.row_size(i))
    ? matrix[i][j]
    : matrix[coherent_index(j)][coherent_index(i)];
}

template <typename T>
inline typename Octagonal_Shape<T>::coefficient_type&
Octagonal_Shape<T>::matrix_at(const dimension_type i,
                              const dimension_type j) {
  // Map the logical bound to its stored coherent representative. If this row
  // does not own the cell, use the complemented transposed pair.
  PPL_ASSERT(i < matrix.num_rows() && j < matrix.num_rows());
  using namespace Implementation::Octagonal_Shapes;
  return (j < matrix.row_size(i))
    ? matrix[i][j]
    : matrix[coherent_index(j)][coherent_index(i)];
}

/*!
    @satisfies PPL-SPEC-001154
*/
template <typename T>
inline Constraint_System
Octagonal_Shape<T>::minimized_constraints() const {
  strong_reduction_assign();
  return constraints();
}

template <typename T>
inline void
Octagonal_Shape<T>::add_octagonal_constraint(const dimension_type i,
                                             const dimension_type j,
                                             const N& k) {
  // Replace a stored bound only when the new constraint is stronger.
  // A changed cell invalidates the cached closure certificate.
  // Private method: the caller has to ensure the following.
#ifndef NDEBUG
  PPL_ASSERT(i < 2*space_dim && j < 2*space_dim && i != j);
  typename OR_Matrix<N>::row_iterator m_i = matrix.row_begin() + i;
  PPL_ASSERT(j < m_i.row_size());
#endif
  N& r_i_j = matrix[i][j];
  if (r_i_j > k) {
    r_i_j = k;
    if (marked_strongly_closed()) {
      reset_strongly_closed();
    }
  }
}

template <typename T>
inline void
Octagonal_Shape<T>
::add_octagonal_constraint(const dimension_type i,
                           const dimension_type j,
                           Coefficient_traits::const_reference numer,
                           Coefficient_traits::const_reference denom) {
// Convert the rational bound outward before inserting it through the
// shared bound-update path, which also maintains the closure status.
#ifndef NDEBUG
  // Private method: the caller has to ensure the following.
  PPL_ASSERT(i < 2*space_dim && j < 2*space_dim && i != j);
  typename OR_Matrix<N>::row_iterator m_i = matrix.row_begin() + i;
  PPL_ASSERT(j < m_i.row_size());
  PPL_ASSERT(denom != 0);
#endif
  PPL_DIRTY_TEMP(N, k);
  div_round_up(k, numer, denom);
  add_octagonal_constraint(i, j, k);
}

/*! Applies the dimensioned constraint-system rows used by construction.
    @satisfies PPL-SPEC-001151
    @satisfies PPL-SPEC-001167
*/
template <typename T>
inline void
Octagonal_Shape<T>::add_constraints(const Constraint_System& cs) {
  if (cs.space_dimension() > space_dimension()) {
    throw_dimension_incompatible("add_constraints(cs)", cs.space_dimension());
  }
  for (const Constraint& current_constraint : std::as_const(cs)) {
    add_constraint(current_constraint);
  }
}

/*!
  @satisfies PPL-SPEC-001167
*/
template <typename T>
inline void
Octagonal_Shape<T>::add_recycled_constraints(Constraint_System& cs) {
  add_constraints(cs);
}

/*!
  @satisfies PPL-SPEC-001168
*/
template <typename T>
inline void
Octagonal_Shape<T>::add_recycled_congruences(Congruence_System& cgs) {
  add_congruences(cgs);
}

/*! Applies the dimensioned congruence-system rows used by construction.
    @satisfies PPL-SPEC-001152
    @satisfies PPL-SPEC-001168
*/
template <typename T>
inline void
Octagonal_Shape<T>::add_congruences(const Congruence_System& cgs) {
  if (cgs.space_dimension() > space_dimension()) {
    throw_dimension_incompatible("add_congruences(cgs)", cgs.space_dimension());
  }
  for (const Congruence& current_congruence : std::as_const(cgs)) {
    add_congruence(current_congruence);
  }
}

/*!
  @satisfies PPL-SPEC-001169
*/
template <typename T>
inline void
Octagonal_Shape<T>::refine_with_constraint(const Constraint& c) {
  // Dimension-compatibility check.
  if (c.space_dimension() > space_dimension()) {
    throw_dimension_incompatible("refine_with_constraint(c)", c);
  }

  if (!marked_empty()) {
    refine_no_check(c);
  }
}

/*!
  @satisfies PPL-SPEC-001169
*/
template <typename T>
inline void
Octagonal_Shape<T>::refine_with_constraints(const Constraint_System& cs) {
  // Refine with each representable octagonal constraint; unsupported
  // rows may be ignored by the per-constraint refinement path.
  // Dimension-compatibility check.
  if (cs.space_dimension() > space_dimension()) {
    throw_invalid_argument("refine_with_constraints(cs)",
                           "cs and *this are space-dimension incompatible");
  }

  {
    Constraint_System::const_iterator i = cs.begin();
    for (Constraint_System::const_iterator cs_end = cs.end();
         !marked_empty() && i != cs_end; ++i) {
      refine_no_check(*i);
    }
  }
}

/*!
  @satisfies PPL-SPEC-001170
*/
template <typename T>
inline void
Octagonal_Shape<T>::refine_with_congruence(const Congruence& cg) {
  // Refine the octagon with equality information from the congruences;
  // proper periodic restrictions need not be representable by an octagon.
  const dimension_type cg_space_dim = cg.space_dimension();
  // Dimension-compatibility check.
  if (cg_space_dim > space_dimension()) {
    throw_dimension_incompatible("refine_with_congruence(cg)", cg);
  }
  if (!marked_empty()) {
    refine_no_check(cg);
  }
}

/*!
  @satisfies PPL-SPEC-001170
*/
template <typename T>
void
Octagonal_Shape<T>::refine_with_congruences(const Congruence_System& cgs) {
  // Refine the octagon with equality information from the congruences;
  // proper periodic restrictions need not be representable by an octagon.
  // Dimension-compatibility check.
  if (cgs.space_dimension() > space_dimension()) {
    throw_invalid_argument("refine_with_congruences(cgs)",
                           "cgs and *this are space-dimension incompatible");
  }

  {
    Congruence_System::const_iterator i = cgs.begin();
    for (Congruence_System::const_iterator cgs_end = cgs.end();
         !marked_empty() && i != cgs_end; ++i) {
      refine_no_check(*i);
    }
  }
}

/*! Applies supported congruence equalities and constant-congruence refinement.
    @satisfies PPL-SPEC-001170
*/
template <typename T>
inline void
Octagonal_Shape<T>::refine_no_check(const Congruence& cg) {
  // Retain the equality information expressible by this domain.
  // An inconsistent congruence makes the shape empty; other proper
  // congruences impose periodic restrictions that this representation omits.
  PPL_ASSERT(!marked_empty());
  PPL_ASSERT(cg.space_dimension() <= space_dimension());

  if (cg.is_proper_congruence()) {
    if (cg.is_inconsistent()) {
      set_empty();
    }
    // Other proper congruences are just ignored.
    return;
  }

  PPL_ASSERT(cg.is_equality());
  Constraint c(cg);
  refine_no_check(c);
}

/*!
    @satisfies PPL-SPEC-001151
*/
template <typename T>
inline bool
Octagonal_Shape<T>::can_recycle_constraint_systems() {
  return false;
}

/*!
    @satisfies PPL-SPEC-001152
*/
template <typename T>
inline bool
Octagonal_Shape<T>::can_recycle_congruence_systems() {
  return false;
}

template <typename T>
inline void
Octagonal_Shape<T>
::remove_higher_space_dimensions(const dimension_type new_dimension) {
  // Dimension-compatibility check.
  if (new_dimension > space_dim) {
    throw_dimension_incompatible("remove_higher_space_dimension(nd)",
                                 new_dimension);
  }
  // The removal of no dimensions from any octagon is a no-op.
  // Note that this case also captures the only legal removal of
  // dimensions from an octagon in a 0-dim space.
  if (new_dimension == space_dim) {
    PPL_ASSERT(OK());
    return;
  }

  strong_closure_assign();
  matrix.shrink(new_dimension);
  // When we remove all dimensions from a non-empty octagon,
  // we obtain the zero-dimensional universe octagon.
  if (new_dimension == 0 && !marked_empty()) {
    set_zero_dim_univ();
  }
  space_dim = new_dimension;
  PPL_ASSERT(OK());
}
/*!
  @satisfies PPL-SPEC-001225 */
template <typename T>
void
Octagonal_Shape<T>::wrap_assign(const Variables_Set& vars,
                                Bounded_Integer_Type_Width w,
                                Bounded_Integer_Type_Representation r,
                                Bounded_Integer_Type_Overflow o,
                                const Constraint_System* cs_p,
                                unsigned complexity_threshold,
                                bool wrap_individually) {
  // Delegate machine-integer wrapping with the octagonal domain name, retaining
  // the shared representation, overflow and complexity policies.
  Implementation::wrap_assign(*this,
                              vars, w, r, o, cs_p,
                              complexity_threshold, wrap_individually,
                              "Octagonal_Shape");
}

template <typename T>
inline void
Octagonal_Shape<T>::widening_assign(const Octagonal_Shape& y, unsigned* tp) {
  BHMZ05_widening_assign(y, tp);
}

template <typename T>
inline void
Octagonal_Shape<T>::CC76_extrapolation_assign(const Octagonal_Shape& y,
                                              unsigned* tp) {
  static PPL_TLS N stop_points[] = {
    N(-2, ROUND_UP),
    N(-1, ROUND_UP),
    N( 0, ROUND_UP),
    N( 1, ROUND_UP),
    N( 2, ROUND_UP)
  };
  CC76_extrapolation_assign(y,
                            stop_points,
                            stop_points
                            + sizeof(stop_points)/sizeof(stop_points[0]),
                            tp);
}

template <typename T>
inline bool
Octagonal_Shape<T>::strictly_contains(const Octagonal_Shape& y) const {
  const Octagonal_Shape<T>& x = *this;
  return x.contains(y) && !y.contains(x);
}
/*!
  @satisfies PPL-SPEC-001238 */
template <typename T>
template <typename Interval_Info>
inline void
Octagonal_Shape<T>::generalized_refine_with_linear_form_inequality(
                    const Linear_Form< Interval<T, Interval_Info> >& left,
                    const Linear_Form< Interval<T, Interval_Info> >& right,
                    const Relation_Symbol relsym) {
  // Decompose equality into both inequality directions and reverse the
  // operands for greater-than relations. Disequality cannot be represented
  // by this convex refinement operation.
  switch (relsym) {
  case EQUAL:
    // Keep both directed refinements ordered: general forms can use
    // bounds established by the preceding direction.
    refine_with_linear_form_inequality(left, right);
    refine_with_linear_form_inequality(right, left);
    break;
  case LESS_THAN:
  case LESS_OR_EQUAL:
    refine_with_linear_form_inequality(left, right);
    break;
  case GREATER_THAN:
  case GREATER_OR_EQUAL:
    refine_with_linear_form_inequality(right, left);
    break;
  case NOT_EQUAL: {
    if (space_dim < left.space_dimension()) {
      throw_dimension_incompatible(
          "generalized_refine_with_linear_form_inequality(left, right, relsym)",
          "left", left);
    }
    if (space_dim < right.space_dimension()) {
      throw_dimension_incompatible(
          "generalized_refine_with_linear_form_inequality(left, right, relsym)",
          "right", right);
    }
    break;
  }
  default:
    throw std::runtime_error(
        "Octagonal_Shape::generalized_refine_with_linear_form_inequality: "
        "invalid relation symbol");
  }
}
/*!
  @satisfies PPL-SPEC-001239 */
template <typename T>
template <typename Interval_Info>
inline void
Octagonal_Shape<T>::
refine_fp_interval_abstract_store(
          Box< Interval<T, Interval_Info> >& store) const {

  // Check that T is a floating point type.
  static_assert(!std::numeric_limits<T>::is_exact,
                "Octagonal_Shape<T>::refine_fp_interval_abstract_store:"
                " T not a floating point type.");

  typedef Interval<T, Interval_Info> FP_Interval_Type;
  store.intersection_assign(Box<FP_Interval_Type>(*this));

}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001231 */
template <typename Temp, typename To, typename T>
inline bool
rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                            const Octagonal_Shape<T>& x,
                            const Octagonal_Shape<T>& y,
                            const Rounding_Dir dir,
                            Temp& tmp0,
                            Temp& tmp1,
                            Temp& tmp2) {
  // Compare the strongly closed octagonal matrices with the selected
  // norm, handling empty and zero-dimensional shapes separately.
  // Dimension-compatibility check.
  if (x.space_dim != y.space_dim) {
    return false;
  }
  // Zero-dim OSs are equal if and only if they are both empty or universe.
  if (x.space_dim == 0) {
    if (x.marked_empty() == y.marked_empty()) {
      assign_r(r, 0, ROUND_NOT_NEEDED);
    }
    else {
      assign_r(r, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
    return true;
  }

  // The distance computation requires strong closure.
  x.strong_closure_assign();
  y.strong_closure_assign();

  // If one of two OSs is empty, then they are equal if and only if
  // the other OS is empty too.
  if (x.marked_empty() ||  y.marked_empty()) {
    if (x.marked_empty() == y.marked_empty()) {
      assign_r(r, 0, ROUND_NOT_NEEDED);
    }
    else {
      assign_r(r, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
    return true;
  }

  return rectilinear_distance_assign(r, x.matrix, y.matrix, dir,
                                     tmp0, tmp1, tmp2);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001231 */
template <typename Temp, typename To, typename T>
inline bool
rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                            const Octagonal_Shape<T>& x,
                            const Octagonal_Shape<T>& y,
                            const Rounding_Dir dir) {
  // Borrow checked temporary workspace before invoking the rectilinear
  // distance overload that accepts reusable accumulators.
  typedef Checked_Number<Temp, Extended_Number_Policy> Checked_Temp;
  PPL_DIRTY_TEMP(Checked_Temp, tmp0);
  PPL_DIRTY_TEMP(Checked_Temp, tmp1);
  PPL_DIRTY_TEMP(Checked_Temp, tmp2);
  return rectilinear_distance_assign(r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001231 */
template <typename To, typename T>
inline bool
rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                            const Octagonal_Shape<T>& x,
                            const Octagonal_Shape<T>& y,
                            const Rounding_Dir dir) {
  return rectilinear_distance_assign<To, To, T>(r, x, y, dir);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001232 */
template <typename Temp, typename To, typename T>
inline bool
euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                          const Octagonal_Shape<T>& x,
                          const Octagonal_Shape<T>& y,
                          const Rounding_Dir dir,
                          Temp& tmp0,
                          Temp& tmp1,
                          Temp& tmp2) {
  // Compare the strongly closed octagonal matrices with the selected
  // norm, handling empty and zero-dimensional shapes separately.
  // Dimension-compatibility check.
  if (x.space_dim != y.space_dim) {
    return false;
  }

  // Zero-dim OSs are equal if and only if they are both empty or universe.
  if (x.space_dim == 0) {
    if (x.marked_empty() == y.marked_empty()) {
      assign_r(r, 0, ROUND_NOT_NEEDED);
    }
    else {
      assign_r(r, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
    return true;
  }

  // The distance computation requires strong closure.
  x.strong_closure_assign();
  y.strong_closure_assign();

  // If one of two OSs is empty, then they are equal if and only if
  // the other OS is empty too.
  if (x.marked_empty() ||  y.marked_empty()) {
    if (x.marked_empty() == y.marked_empty()) {
      assign_r(r, 0, ROUND_NOT_NEEDED);
    }
    else {
      assign_r(r, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
    return true;
  }

  return euclidean_distance_assign(r, x.matrix, y.matrix, dir,
                                   tmp0, tmp1, tmp2);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001232 */
template <typename Temp, typename To, typename T>
inline bool
euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                          const Octagonal_Shape<T>& x,
                          const Octagonal_Shape<T>& y,
                          const Rounding_Dir dir) {
  // Borrow checked temporary workspace before invoking the Euclidean
  // distance overload that accepts reusable accumulators.
  typedef Checked_Number<Temp, Extended_Number_Policy> Checked_Temp;
  PPL_DIRTY_TEMP(Checked_Temp, tmp0);
  PPL_DIRTY_TEMP(Checked_Temp, tmp1);
  PPL_DIRTY_TEMP(Checked_Temp, tmp2);
  return euclidean_distance_assign(r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001232 */
template <typename To, typename T>
inline bool
euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                          const Octagonal_Shape<T>& x,
                          const Octagonal_Shape<T>& y,
                          const Rounding_Dir dir) {
  return euclidean_distance_assign<To, To, T>(r, x, y, dir);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001233 */
template <typename Temp, typename To, typename T>
inline bool
l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                           const Octagonal_Shape<T>& x,
                           const Octagonal_Shape<T>& y,
                           const Rounding_Dir dir,
                           Temp& tmp0,
                           Temp& tmp1,
                           Temp& tmp2) {
  // Compare the strongly closed octagonal matrices with the selected
  // norm, handling empty and zero-dimensional shapes separately.
  // Dimension-compatibility check.
  if (x.space_dim != y.space_dim) {
    return false;
  }
  // Zero-dim OSs are equal if and only if they are both empty or universe.
  if (x.space_dim == 0) {
    if (x.marked_empty() == y.marked_empty()) {
      assign_r(r, 0, ROUND_NOT_NEEDED);
    }
    else {
      assign_r(r, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
    return true;
  }

  // The distance computation requires strong closure.
  x.strong_closure_assign();
  y.strong_closure_assign();

  // If one of two OSs is empty, then they are equal if and only if
  // the other OS is empty too.
  if (x.marked_empty() ||  y.marked_empty()) {
    if (x.marked_empty() == y.marked_empty()) {
      assign_r(r, 0, ROUND_NOT_NEEDED);
    }
    else {
      assign_r(r, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
    return true;
  }

  return l_infinity_distance_assign(r, x.matrix, y.matrix, dir,
                                    tmp0, tmp1, tmp2);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001233 */
template <typename Temp, typename To, typename T>
inline bool
l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                           const Octagonal_Shape<T>& x,
                           const Octagonal_Shape<T>& y,
                           const Rounding_Dir dir) {
  // Borrow checked temporary workspace before invoking the maximum-distance
  // overload that accepts reusable accumulators.
  typedef Checked_Number<Temp, Extended_Number_Policy> Checked_Temp;
  PPL_DIRTY_TEMP(Checked_Temp, tmp0);
  PPL_DIRTY_TEMP(Checked_Temp, tmp1);
  PPL_DIRTY_TEMP(Checked_Temp, tmp2);
  return l_infinity_distance_assign(r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Octagonal_Shape
  @satisfies PPL-SPEC-001230
  @satisfies PPL-SPEC-001233 */
template <typename To, typename T>
inline bool
l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                           const Octagonal_Shape<T>& x,
                           const Octagonal_Shape<T>& y,
                           const Rounding_Dir dir) {
  return l_infinity_distance_assign<To, To, T>(r, x, y, dir);
}

template <typename T>
inline memory_size_type
Octagonal_Shape<T>::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

/*!
    @satisfies PPL-SPEC-001156
*/
template <typename T>
inline int32_t
Octagonal_Shape<T>::hash_code() const {
  return hash_code_from_dimension(space_dimension());
}
/*!
  @satisfies PPL-SPEC-001223
  @satisfies PPL-SPEC-001224 */
template <typename T>
inline void
Octagonal_Shape<T>::drop_some_non_integer_points_helper(N& elem) {
  if (!is_integer(elem)) {
#ifndef NDEBUG
    Result r =
#endif
    floor_assign_r(elem, elem, ROUND_DOWN);
    PPL_ASSERT(r == V_EQ);
    reset_strongly_closed();
  }
}

/*! \relates Octagonal_Shape
    @satisfies PPL-SPEC-001150
*/
template <typename T>
inline void
swap(Octagonal_Shape<T>& x, Octagonal_Shape<T>& y) {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_OCTAGONAL_SHAPE_INLINES_HH)
